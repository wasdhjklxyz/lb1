#!/usr/bin/env python3
"""Row lists for lb1 waves. Run in the scratch worktree, inside `nix develop` or with its
toolchain paths set; it runs the tools/ of the tree it is run in.

  rows.py state                                  pools of unmatched functions, others' claims and open PRs excluded
  rows.py pick N --kind todo|stub --max B [--limit 400]
                                                 build/wN/rows.tsv: least tried, then smallest
  rows.py pick N --kind shape --max B            stubs nearest the original by tools/fingerprint.py, not by score
  rows.py batch N [--rows 5] [--bytes 3500]      build/wN/b*.tsv + batches.json, from rows still open
  rows.py table N                                PR table and totals (run in the ship worktree)

What it reads from the scratch tree's build/ is made when missing: sagapc-map.tsv
(tools/twinmap.py), saga-hits.tsv (tools/sagapc_match.py) and sib.json (tools/siblings.py).
Trees: waveconf.py.
"""
import argparse
import collections
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

from waveconf import REPO, SCRATCH

sys.path.insert(0, "tools")
HEAD = "addr\tsize\tname\tfile\tratio\tsaga_pc_twin\n"
ASM = {0x53249A, 0x532846}  # hand-written asm without a known source: stays unmatched (#253)
KINDS = {"todo": "with no code yet", "stub": "that are still stubs",
         "exact": "that saga-pc's own source already compiles to, byte for byte",
         "near": "that are stubs and have a close twin in saga-pc whose source is exact there",
         "close": "that are stubs and are much like a function in saga-pc or a matched one of ours",
         "puzzle": "that are stubs a few instructions away from matching",
         "small": "that are stubs under 85% and no wave has worked on",
         "mid": "that are long stubs and no wave has worked on",
         "giant": "with no code yet that saga-pc has a similar source for",
         "second": "that are stubs with the right instructions and locals in the wrong place",
         "shape": "that are stubs within three structural facts of the original"}


def wave(n):
    return SCRATCH / "build" / f"w{n}"


def load(n):
    rows = []
    for line in (wave(n) / "rows.tsv").read_text().splitlines()[1:]:
        a, size, name, f, ratio, twin = line.split("\t")
        rows.append((int(a, 16), int(size), name, f, ratio, twin))
    return rows


def line(r):
    return f"0x{r[0]:08x}\t{r[1]}\t{r[2]}\t{r[3]}\t{r[4]}\t{r[5]}\n"


def annotations(files):
    out = {}
    for f in files:
        if os.path.exists(f):
            for kind, a in re.findall(r"^\s*// (FUNCTION|SYNTHETIC|STUB): LEGOBATMAN (0x[0-9a-fA-F]+)", open(f, errors="ignore").read(), re.M):
                out[int(a, 16)] = "stub" if kind == "STUB" else "matched"
    return out


def differing(files):
    if not files:
        return set()
    out = subprocess.run(["nix", "develop", "--command", "python3", "tools/manifest.py", "verify", "-s", *files],
                         capture_output=True, text=True).stdout
    if "match the manifest" not in out:
        sys.exit("manifest.py verify gave no result; run it by hand on: " + " ".join(files[:3]))
    return {int(a, 16) for a in re.findall(r"^DIFF\s+([0-9a-f]{8})", out, re.M)}


def in_prs(me):
    """(functions, files) somebody else's open PR writes: theirs, whoever started first,
    and a merge of ours in the same file could leave them a conflict."""
    gh = lambda *a: subprocess.run(["env", "-u", "GH_TOKEN", "gh", *a, "-R", REPO], capture_output=True, text=True, check=True).stdout
    prs = [l.split() for l in gh("pr", "list", "--state", "open", "--limit", "100", "--json", "number,author", "-q", '.[]|"\\(.number) \\(.author.login)"').splitlines()]
    diffs = [gh("pr", "diff", n) for n, who in prs if who != me]
    return ({int(a, 16) for d in diffs for a in re.findall(r"^\+\s*// (?:FUNCTION|STUB): LEGOBATMAN (0x[0-9a-fA-F]+)", d, re.M)},
            {f for d in diffs for f in re.findall(r"^\+\+\+ b/(src/\S+)", d, re.M)})


def built(name, tool, *args):
    """SCRATCH/build/`name`, made by tools/`tool` when it is missing or the saga-pc pin moved since."""
    import lb
    out = SCRATCH / "build" / name
    pin = subprocess.run(["git", "-C", lb.SAGA_PC, "rev-parse", "--path-format=absolute", "--git-path", "HEAD"],
                         capture_output=True, text=True, check=True).stdout.strip()
    if not out.exists() or out.stat().st_mtime < os.path.getmtime(pin):
        out.parent.mkdir(exist_ok=True)
        print(f"making build/{name} (tools/{tool})", file=sys.stderr)
        subprocess.run([sys.executable, f"tools/{tool}", *args], cwd=SCRATCH, stdout=subprocess.DEVNULL, check=True)
        os.utime(out)
    return out


def twin_map():
    """The rows of build/sagapc-map.tsv: game address first, ratio, unit and function last."""
    return [p for l in built("sagapc-map.tsv", "twinmap.py").read_text().splitlines()[1:] if len(p := l.split("\t")) > 8]


def pool():
    import brief
    import manifest
    import progress

    me = subprocess.run(["env", "-u", "GH_TOKEN", "gh", "api", "user", "-q", ".login"], capture_output=True, text=True).stdout.strip()
    w = brief.World()
    if w.claims is None:
        sys.exit("cannot read open claims (gh offline?); not picking blind")
    theirs, busy = in_prs(me)
    taken = theirs | {a for a, (_, who) in w.claims.items() if who != me}
    twins = {int(p[0], 16): (p[6], f"{p[8]}:{p[7]}") for p in twin_map()}  # function:file, what lb.py's twin() takes apart
    starts = manifest.known_starts()  # an annotation anywhere else can never count
    for a in w.funcs:
        st = w.status(a)
        if a in w.lib or a in taken or a in ASM or a not in starts or st not in ("todo", "stub"):
            continue
        fs = [w.where[a]] if a in w.where else re.findall(r"src/[\w./-]+\.(?:cpp|c)\b", w.home(a))
        if fs and fs[0] in busy:
            continue
        ratio, twin = twins.get(a, ("-", "-"))
        yield st, (a, w.size(a), w.name(a)[:50].replace("\t", " "), fs[0] if fs else "", ratio, twin)


def tries(driven=False):
    """{addr: how many waves gave it to a worker}. `driven`: only waves wave.py ran (they have a wave.json)."""
    c = collections.Counter()
    for d in (d for d in SCRATCH.glob("build/w*/") if int(re.match(r"w(\d*)", d.name)[1] or 0) < 9000 and (not driven or (d / "wave.json").exists())):
        c.update({int(a, 16) for f in d.glob("*.tsv") if f.name != "rows.tsv"
                  for a in re.findall(r"^0x([0-9a-f]{8})\t", f.read_text(), re.M)})
    return c


has_twin = lambda r, floor=0.85: r[4] != "-" and float(r[4]) >= floor


def state(_):
    c, seen = collections.defaultdict(lambda: [0, 0, 0, 0]), tries()
    for st, r in pool():
        size = next((f"<={s}" for s in (200, 400, 800, 1500) if r[1] <= s), ">1500")
        x = c[st, size]
        x[0] += 1
        x[1] += r[1]
        x[2] += has_twin(r)
        x[3] += not seen[r[0]]
    print("kind  size    funcs    bytes  saga-pc twin >=.85  never tried")
    for (st, size), (n, b, t, new) in sorted(c.items(), key=lambda x: (x[0][0], x[0][1][0] == ">", int(x[0][1].strip("<=>")))):
        print(f"{st:5} {size:7} {n:5} {b:8} {t:19} {new:12}")


def exact_twins():
    """{addr: function:file} of the functions saga-pc's unit compiles to exactly
    (tools/sagapc_match.py, a minute and a half)."""
    best = {}
    hits = built("saga-hits.tsv", "sagapc_match.py", "-o", "build/saga-hits.tsv")
    for l in hits.read_text().splitlines()[1:]:
        p = l.split("\t")  # addr len ours name unit function status unique callees saga
        a, rank = int(p[0], 16), (p[8] == "yes", p[7] == "yes", p[9] == "yes")
        if any(rank[:2]) and rank > best.get(a, ((), ""))[0]:
            best[a] = rank, f"{p[5]}:{p[4]}"
    return {a: t for a, (_, t) in best.items()}


def near_twins():
    """Functions whose saga-pc twin is at least 0.85 alike and exact over there: what
    differs is the game, not the source, so tools/twindiff.py can list it."""
    import match
    import lb
    theirs = json.loads((lb.SAGA_PC / "matching.json").read_text())["functions"]
    readable = match.demangle([f["symbol"] for f in theirs])
    exact = {readable.get(f["symbol"], f["symbol"]) for f in theirs if f["status"] == "exact"}
    return {int(p[0], 16) for p in twin_map() if float(p[6]) >= 0.85 and p[8] in exact and "std::" not in p[8]}


def close_twins():
    """Any twin from 0.75 on, exact over there or not, or a matched function of ours from
    0.8 on (build/sib.json). Rows an earlier `near` wave already gave a worker are left out."""
    out = {int(p[0], 16) for p in twin_map() if float(p[6]) >= 0.75 and "std::" not in p[8]}
    out |= {int(n[:8], 16) for n, _, best in json.loads(built("sib.json", "siblings.py").read_text()) if best["O"][0] >= 0.8}
    for f in SCRATCH.glob("build/w*/wave.json"):
        if json.loads(f.read_text()).get("kind") in ("near", "close") and (t := f.with_name("tried.txt")).exists():
            out -= {int(a, 16) for a in t.read_text().split()}
    return out


def scores():
    """{addr: fuzzy score} of every stub (tools/fuzzy.py, cached there)."""
    import fuzzy
    import match
    return fuzzy.stub_scores(match.orig_sizes().get)


def swept(floor=85):
    """Stubs tools/sweep.py left at `floor` or better: {addr: score}. A row a puzzle wave had is left out,
    and one a small wave had, unless a later wave's permuter got 2 points further."""
    out, gains = {}, collections.defaultdict(list)  # {addr: [(wave, points gained)]}
    wave_of = lambda f: int(re.match(r"w(\d*)", f.parent.name)[1] or 0)
    for f in [*SCRATCH.glob("build/w*/perm*.txt"), *SCRATCH.glob("build/w*/sweep.log")]:
        for m in re.finditer(r"^([0-9a-f]{8}) ([\d.]+) \S+: best ([\d.]+)", f.read_text(), re.M):
            a = int(m[1], 16)
            out[a] = max(float(m[3]), out.get(a, 0))
            gains[a].append((wave_of(f), float(m[3]) - float(m[2])))
    for f in SCRATCH.glob("build/w*/wave.json"):
        if (kind := json.loads(f.read_text()).get("kind")) in ("puzzle", "small") and (t := f.with_name("tried.txt")).exists():
            for a in (int(a, 16) for a in t.read_text().split()):
                if kind == "puzzle" or not any(k > wave_of(f) and g >= 2 for k, g in gains[a]):
                    out.pop(a, None)
    return {a: s for a, s in out.items() if s >= floor}


def misplaced(stubs, floor=70):
    """Those of these stubs with as many instructions as the original, give or take one, and locals in
    other stack slots (tools/whyline.py on each): {addr: score}. `stubs`: {addr: row}."""
    score = scores()
    files = collections.defaultdict(list)  # whyline.py builds a file's listing in one place: a file at a time
    for a, r in stubs.items():
        if score.get(a, 0) >= floor:
            files[r[3]].append(a)

    def look(addrs):
        for a in addrs:
            text = subprocess.run([sys.executable, "tools/whyline.py", f"{a:#x}"], capture_output=True, text=True).stdout
            n = re.search(r"\(original (\d+) instructions, ours (\d+)", text)
            if n and "== locals" in text and abs(int(n[1]) - int(n[2])) <= 1:
                yield a

    with ThreadPoolExecutor(os.cpu_count()) as ex:
        return {a: score[a] for found in ex.map(lambda x: list(look(x)), files.values()) for a in found}


def structural(addrs, most=3):
    """Those of these stubs tools/fingerprint.py puts within `most` facts of the original, whatever
    they score: {addr: (distance, its lines)}. Rows an earlier `shape` wave had are left out."""
    for f in SCRATCH.glob("build/w*/wave.json"):
        if json.loads(f.read_text()).get("kind") == "shape" and (t := f.with_name("tried.txt")).exists():
            addrs = set(addrs) - {int(a, 16) for a in t.read_text().split()}
    subprocess.run(["make", "match"], capture_output=True)  # without it, names other files define stay unresolved
    out = subprocess.run([sys.executable, "tools/fingerprint.py", *(f"{a:#x}" for a in sorted(addrs))],
                         capture_output=True, text=True, check=True).stdout
    found = re.finditer(r"^([0-9a-f]{8})  group [A-D]  distance +(\d+).*(?:\n  .*)*", out, re.M)
    return {int(m[1], 16): (int(m[2]), m[0]) for m in found if int(m[2]) <= most}


def pick(o):
    seen, shapes = tries(), {}
    if o.kind == "exact":
        twins = exact_twins()
        rows = sorted(((*r[:4], "1.000", twins[r[0]]) for _, r in pool() if r[3] and r[1] <= o.max and r[0] in twins),
                      key=lambda r: r[1])[:o.limit]
    elif o.kind == "shape":
        stubs = {r[0]: r for st, r in pool() if st == "stub" and r[3] and r[1] <= o.max}
        shapes = structural(stubs)
        rows = sorted((stubs[a] for a in shapes), key=lambda r: (shapes[r[0]][0], r[1]))[:o.limit]
    elif o.kind in ("puzzle", "second"):
        stubs = {r[0]: r for st, r in pool() if st == "stub" and r[3] and r[1] <= o.max}
        close = swept() if o.kind == "puzzle" else misplaced(stubs)
        rows = sorted((stubs[a] for a in close if a in stubs), key=lambda r: (-close[r[0]], r[1]))[:o.limit]
    elif o.kind in ("small", "mid"):
        low = {a for a, s in scores().items() if o.kind == "mid" or s < 85}
        seen = tries(driven=True)
        rows = sorted((r for st, r in pool() if st == "stub" and r[3] and r[1] <= o.max and r[0] in low and not seen[r[0]]),
                      key=lambda r: r[1])[:o.limit]
    elif o.kind == "giant":
        rows = sorted((r for st, r in pool() if st == "todo" and r[3] and 1000 < r[1] <= o.max and r[4] != "-" and float(r[4]) >= 0.7),
                      key=lambda r: -float(r[4]))[:o.limit]
    elif o.kind in ("near", "close"):
        twins = near_twins() if o.kind == "near" else close_twins()
        rows = sorted((r for st, r in pool() if st == "stub" and r[3] and r[1] <= o.max and r[0] in twins),
                      key=lambda r: -float(r[4]) if r[4] != "-" else 0)[:o.limit]
    else:
        rows = sorted((r for st, r in pool() if st == o.kind and r[3] and r[1] <= o.max),
                      key=lambda r: (seen[r[0]], o.kind == "todo" and not has_twin(r, 0.6), r[1]))[:o.limit]
    if (hold := SCRATCH / "build/hold.txt").exists():  # files a sweep still works on
        rows = [r for r in rows if r[3] not in hold.read_text().split()]
    files = {r[3] for r in rows}
    d = wave(o.wave)
    if (d / "rows.tsv").exists():
        sys.exit(f"{d}/rows.tsv exists: this wave is already picked")
    d.mkdir(parents=True, exist_ok=True)
    (d / "rows.tsv").write_text(HEAD + "".join(map(line, sorted(rows))))
    if shapes:  # wave.py hands each worker the blocks of its rows
        (d / "shape.txt").write_text("".join(shapes[r[0]][1] + "\n" for r in sorted(rows)))
    print(f"wave {o.wave}: {len(rows)} rows, {sum(r[1] for r in rows)} B, {len(files)} files -> {d}/rows.tsv")


def batch(o):
    """Open rows, at most --rows per worker. A file belongs to one chain; a
    chain's batches run one after another, so no two workers share a file."""
    d = wave(o.wave)
    if json.loads((d / "wave.json").read_text()).get("kind") == "puzzle":  # its work is in the spots, not the size
        o.rows, o.bytes = 3, 6000
    elif json.loads((d / "wave.json").read_text()).get("kind") == "small":  # 13 turns a row; the fourth pays for 100K of context
        o.rows = 3
    elif json.loads((d / "wave.json").read_text()).get("kind") == "second":
        o.rows, o.bytes = 2, 2000
    elif json.loads((d / "wave.json").read_text()).get("kind") == "shape":
        o.rows, o.bytes = 3, 4000
    rows = load(o.wave)
    files = sorted({r[3] for r in rows})
    ann = annotations(files)
    bad = differing([f for f in files if os.path.exists(f)])
    tried = set((d / "tried.txt").read_text().split()) if (d / "tried.txt").exists() else set()
    is_open = lambda r: f"{r[0]:08x}" not in tried and (ann.get(r[0]) != "matched" or r[0] in bad)
    group = dict(re.findall(r"^([0-9a-f]{8})  group (\w)", (d / "shape.txt").read_text(), re.M)) if o.groups else {}
    by = collections.defaultdict(list)
    for r in sorted(rows, key=lambda r: r[1]):
        if is_open(r) and (not o.groups or group.get(f"{r[0]:08x}", "-") in o.groups):
            by[r[3]].append(r)
    chains, cur = [], []
    # tiny rows: a worker's start costs more than the rows do
    fits = lambda A: (len(A) <= o.rows and sum(r[1] for r in A) <= o.bytes) or (len(A) <= 10 and sum(r[1] for r in A) <= 600)
    for A in sorted(by.values(), key=lambda A: (-len(A), A[0][3])):
        if not fits(A) and len(A) > 1:
            parts = [[]]
            for r in A:
                if parts[-1] and not fits(parts[-1] + [r]):
                    parts.append([])
                parts[-1].append(r)
            chains.append(parts)
            continue
        home = next((c for c in cur if fits(c + A)), None)
        if home is None:
            cur.append(home := [])
        home += A
    chains += [[c] for c in cur]
    # a finished batch keeps its number: its report, transcript and cost go by it
    k = max((int(f.stem[1:]) + 1 for f in d.glob("b*.tsv")), default=0)
    for old in d.glob("b*.tsv"):
        if not (d / f"report.{old.stem}.md").exists():
            old.unlink()
    ids, first = [], k
    for parts in chains:
        ids.append([])
        for p in parts:
            (d / f"b{k:02d}.tsv").write_text(HEAD + "".join(map(line, sorted(p, key=lambda r: r[1]))))
            ids[-1].append(f"b{k:02d}")
            k += 1
    idle = sorted(set(files) - {r[3] for r in rows if is_open(r)})
    (d / "batches.json").write_text(json.dumps({"chains": ids, "done_files": idle}))
    left = [r for A in by.values() for r in A]
    print(f"{len(rows)} rows, {len(rows) - len(left)} closed; {len(left)} open in {k - first} batches, {len(ids)} chains; {len(idle)} files need no worker")


def table(o):
    rows = load(o.wave)
    ann = annotations(sorted({r[3] for r in rows}))
    by = collections.defaultdict(collections.Counter)
    total, size = collections.Counter(), collections.Counter()
    for r in rows:
        k = ann.get(r[0], "todo")
        by[r[3]][k] += 1
        total[k] += 1
        size[k] += r[1]
    print("| file | matched | still stub |\n|---|---|---|")
    for f, c in sorted(by.items()):
        if c["matched"] or c["stub"]:
            print(f"| `{f}` | {c['matched']} | {c['stub']} |")
    print("\n" + ", ".join(f"{total[k]} {n} ({size[k]:,} B)" for k, n in (("matched", "matched"), ("stub", "stubs"), ("todo", "not started"))) + ".")


p = argparse.ArgumentParser()
s = p.add_subparsers(dest="cmd", required=True)
s.add_parser("state").set_defaults(fn=state)
q = s.add_parser("pick")
q.add_argument("wave", type=int)
q.add_argument("--kind", choices=list(KINDS), required=True)
q.add_argument("--max", type=int, required=True)
q.add_argument("--limit", type=int, default=400)
q.set_defaults(fn=pick)
q = s.add_parser("batch")
q.add_argument("wave", type=int)
# one large function, or a few small ones: a worker re-reads every row it has done
q.add_argument("--rows", type=int, default=4)
q.add_argument("--bytes", type=int, default=1500)
q.add_argument("--groups", help="shape waves: cut only these groups of shape.txt, e.g. AB; the other rows stay open for a later cut")
q.set_defaults(fn=batch)
q = s.add_parser("table")
q.add_argument("wave", type=int)
q.set_defaults(fn=table)
if __name__ == "__main__":
    o = p.parse_args()
    o.fn(o)
