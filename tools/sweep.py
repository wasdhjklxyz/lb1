#!/usr/bin/env python3
"""Permute a wave's near misses once their workers are done; keep the exact finds.

    tools/sweep.py N [FILE...] [--floor 85] [--minutes 1] [--seed 0]    stubs of wave N at 85% or closer (in those files)

A find is applied, formatted, tidied (tools/tidy.py) and kept only if the function
then matches and no other function in its file stops matching. Without FILE, files whose worker has
not reported yet are left alone.
"""
import argparse
import json
import os
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor

import lb

JOBS = max(1, (os.cpu_count() or 2) // 2)  # two compile processes each


def rows(path):
    return [l.split("\t") for l in path.read_text().splitlines()[1:]]


def busy():
    """Files of the batches no worker has reported on, in any wave with a plan newer than a day."""
    new = [p.parent for p in lb.ROOT.glob("build/w*/batches.json") if time.time() - p.stat().st_mtime < 86400]
    return {r[3] for d in new for b in d.glob("b*.tsv") if not (d / f"report.{b.stem}.md").exists() for r in rows(b)}


def stubs(n, files):
    d = lb.ROOT / f"build/w{n}"
    mine = {int(r[0], 16): r[3] for r in rows(d / "rows.tsv")}
    for f in files or sorted(set(mine.values())):
        if (lb.ROOT / f).is_file():
            for line in (lb.ROOT / f).read_text(errors="replace").splitlines():
                m = lb.MARK.match(line)
                if m and m[1] == "STUB" and mine.get(int(m[2], 16)) == f:
                    yield int(m[2], 16), f


def differing(file):
    out = lb.tool("manifest", "verify", "-s", file, keep=10**6).splitlines()
    out += lb.tool("reloccheck", file, keep=10**6).splitlines()  # a wrong constant: the manifest skips it for one file
    return {l for l in out if l.startswith(("DIFF", "BAD"))}


def keep(addr, file):
    """Apply the find; undo it unless the whole file still holds."""
    path, note = lb.ROOT / file, lb.ROOT / f"brain/fn/{addr:08x}.md"
    before, bad = path.read_bytes(), differing(file)
    patch = lb.ROOT / f"build/permute/{addr:08x}.patch"
    out = lb.run("git", "apply", "-C1", patch)
    lines = path.read_text(errors="surrogateescape").splitlines(True)
    for i, line in enumerate(lines):
        if (m := lb.MARK.match(line)) and int(m[2], 16) == addr:
            lines[i] = line.replace("STUB", "FUNCTION", 1)
    path.write_text("".join(lines), errors="surrogateescape")
    lb.run("clang-format", "-i", file)
    wrong = differing(file) - bad
    if out or wrong:
        path.write_bytes(before)
        return f"exact, but not kept: {patch}: {out[:80] or ' | '.join(sorted(wrong))[:300]}"
    note.unlink(missing_ok=True)
    exact = path.read_bytes()
    out = lb.run(sys.executable, "tools/tidy.py", f"{addr:#x}", keep=10**6)
    if differing(file) - bad:
        path.write_bytes(exact)
    return "MATCHED " + "".join(out.strip().splitlines()[-1:])[-90:]


locks = {}


def work(job):
    addr, file = job
    if file in busy():
        print(f"{addr:08x} busy: a worker has {file}", flush=True)
        return None
    _, pct = lb.score(addr)
    if pct < o.floor:
        return None
    out = lb.run("nice", "-n", "19", sys.executable, "tools/permute.py",
                 f"{addr:#x}", "--minutes", str(o.minutes), "--seed", str(o.seed), "--workers", "2", keep=10**7)
    # the first `{"` line: after it permute.py prints the found source, whose braces can stand at column 0
    got = next((json.loads(l) for l in out.splitlines() if l.startswith('{"')), {"error": out[-200:]})
    if "error" in got:
        say = "FAILED " + got["error"][:160]
    elif not got["exact"]:
        say = f"best {got['score']}, {got['tried']} tries"
    else:
        with locks[file]:
            say = f"exact, not applied, a worker has the file: {got.get('patch', '')}" if file in busy() else keep(addr, file)
    print(f"{addr:08x} {pct:g} {file}: {say}", flush=True)
    return "failed" if say.startswith("FAILED") else say.startswith("MATCHED")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("wave", type=int)
    p.add_argument("files", nargs="*")
    p.add_argument("--floor", type=float, default=85)  # below it the permuter closed 7 of 294, above it 50 of 473
    p.add_argument("--minutes", type=float, default=1)
    p.add_argument("--seed", type=int, default=0)
    o = p.parse_args()
    jobs = list(stubs(o.wave, o.files))
    locks.update({f: threading.Lock() for _, f in jobs})
    with ThreadPoolExecutor(JOBS) as pool:
        got = list(pool.map(work, jobs))
    if failed := sum(g == "failed" for g in got):  # without "swept", so the driver shows it
        raise SystemExit(f"{failed} of {len(jobs)} permuter runs FAILED, {sum(g is True for g in got)} matched")
    print(f"swept {len(jobs)} stubs: {sum(g is None for g in got)} under {o.floor:g}%, {sum(g is True for g in got)} matched")
