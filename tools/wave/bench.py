#!/usr/bin/env python3
"""What a wave cost and what it got, from omp's own transcripts: no model call, a few seconds.

    bench.py N       measure wave N into LOG/wN.tsv (waveconf.py), then compare the waves and list the pain
    bench.py         only compare the waves measured so far

One line per worker in LOG/wN.tsv. Compare waves within one size class: a wave of
larger functions costs more a match whatever the tools do. A batch counts in the
class of its largest row.
"""
import collections
import csv
import json
import re
import statistics
import sys
from datetime import datetime
from pathlib import Path

import rows
from waveconf import LOG, SHIP

SESSIONS = Path.home() / ".omp/agent/sessions"
CLASSES = (200, 400, 800, 1500, 3000, 10**9)
COLS = ("batch kit rows bytes largest matched stub todo sweep usd turns lookup_turns out_tok tool_chars "
        "row_chars why_calls compactions minutes start").split()


# a turn with none of these, no edit and no write only looked something up
CHECK = re.compile(r"lb\.py (row|page|why|more|end)|(match|manifest|whyline|diffclass|idiomscan|permute|fuzzy|reloccheck|brief|short)\.py|"
                   r"lb\.py perm|clang-format|<<|\bsed -i|\brm ")


def lines(path):
    for l in path.open(errors="replace"):
        try:
            yield json.loads(l)
        except ValueError:  # a line cut off by a crash
            pass


def when(s):
    return datetime.fromisoformat(s.replace("Z", "+00:00")).timestamp()


def size_class(b):
    return next(c for c in CLASSES if b <= c)


def label(c):
    return ">3000" if c == CLASSES[-1] else f"<={c}"


def worker(paths):
    """Totals over a batch's transcripts."""
    t, stamps, calls = collections.Counter(), [], {}
    for m in (l for p in paths for l in lines(p)):
        if m.get("type") == "compaction":
            t["compactions"] += 1
        if m.get("type") != "message":
            continue
        stamps.append(when(m["timestamp"]))
        msg = m["message"]
        parts = msg["content"] if isinstance(msg.get("content"), list) else []
        if msg["role"] == "assistant":
            u = msg.get("usage") or {}
            t["usd"] += (u.get("cost") or {}).get("total", 0)
            t["out_tok"] += u.get("output", 0)
            t["turns"] += 1
            used = [c for c in parts if c.get("type") == "toolCall"]
            acts = False
            for c in used:
                line = str((c.get("arguments") or {}).get("command", ""))
                calls[c.get("id")] = line
                t["why_calls"] += "lb.py why" in line
                acts |= c["name"] in ("edit", "write", "yield") or bool(CHECK.search(line))
            t["lookup_turns"] += bool(used) and not acts
        elif msg["role"] == "toolResult":
            n = sum(len(c.get("text") or "") for c in parts)
            t["tool_chars"] += n
            if re.search(r"lb\.py (row|page)", calls.get(msg.get("toolCallId"), "")):
                t["row_chars"] += n
    t["minutes"] = round((max(stamps) - min(stamps)) / 60, 1) if stamps else 0
    return t, min(stamps, default=0), max(stamps, default=0)


def events(n):
    path = rows.wave(n) / "events.jsonl"
    return list(lines(path)) if path.exists() else []


def coordinator(paths, begin, end):
    """The CEO session's own cost while the wave ran."""
    return sum(((m["message"].get("usage") or {}).get("cost") or {}).get("total", 0)
               for p in paths if p.exists() for m in lines(p)
               if m.get("type") == "message" and m["message"]["role"] == "assistant" and begin <= when(m["timestamp"]) <= end)


def measure(n):
    d, found = rows.wave(n), collections.defaultdict(list)
    for p in SESSIONS.glob(f"*/*/W{n}_b*.jsonl"):
        found[re.match(rf"W{n}_(b\d+)", p.name)[1]].append(p)
    if not found:
        sys.exit(f"no transcripts of wave {n} under {SESSIONS}")
    todo = rows.load(n)
    ann = rows.annotations([str(SHIP / f) for f in {r[3] for r in todo}])
    ev = events(n)
    kit = {e["b"]: e["kit"] for e in ev if e["ev"] == "worker"}
    swept = {int(a, 16) for e in ev if e["ev"] == "sweep" for a in e["matched"]}
    out, first, last = [], [], []
    for b, paths in sorted(found.items()):
        t, begin, end = worker(paths)
        mine = [l.split("\t") for l in (d / f"{b}.tsv").read_text().splitlines()[1:]] if (d / f"{b}.tsv").exists() else []
        got = collections.Counter("sweep" if int(r[0], 16) in swept else ann.get(int(r[0], 16), "todo") for r in mine)
        t.update(got)
        t.update(rows=len(mine), bytes=sum(int(r[1]) for r in mine))
        t["largest"] = max((int(r[1]) for r in mine), default=0)
        first.append(begin)
        last.append(end)
        text = {"batch": b, "kit": kit.get(b, "-"), "usd": f"{t['usd']:.3f}", "start": int(begin)}
        out.append("\t".join(str(text.get(c, t[c])) for c in COLS))
    mains = {p.parent.with_suffix(".jsonl") if p.parent.suffix else p.parent.parent / f"{p.parent.name}.jsonl"
             for ps in found.values() for p in ps}
    ceo = coordinator(mains, min(first), max(last + [e["t"] for e in ev]))
    ships = [e["s"] for e in ev if e["ev"] == "ship"]
    LOG.mkdir(parents=True, exist_ok=True)
    (LOG / f"w{n}.tsv").write_text("\t".join(COLS) + "\n" + "\n".join(out) + "\n")
    (LOG / f"w{n}.json").write_text(json.dumps({
        "hours": round((max(last) - min(first)) / 3600, 2), "ceo_usd": round(ceo, 2),
        "ship_s": round(statistics.median(ships)) if ships else None}))


def compare():
    print(f"{'wave kit':16} {'largest':8} {'rows':>4} {'match':>5} {'%':>4} {'sweep':>5} {'$':>7} {'$/match':>7} {'$/KB':>6} "
          f"{'turns/row':>9} {'lookup%':>7} {'min/row':>7} {'compact':>7}")
    for path in sorted(LOG.glob("w*.tsv"), key=lambda p: int(p.stem[1:])):
        with path.open() as f:
            batches = list(csv.DictReader(f, delimiter="\t"))
        groups = collections.defaultdict(list)
        for b in batches:
            groups[b["kit"], size_class(int(b["largest"]))].append(b)
        order = {k: min(int(b["start"]) for b in batches if b["kit"] == k) for k, _ in groups}
        for (kit, c), g in [*sorted(groups.items(), key=lambda x: (order[x[0][0]], x[0][1])), (("all", None), batches)]:
            s = lambda k: sum(float(b[k]) for b in g)
            n, m = s("rows"), s("matched")
            size = s("bytes") * m / n if n else 0  # matched bytes, near enough for a class of like sizes
            div = lambda a, b, p=2: f"{a / b:.{p}f}" if b else "-"
            print(f"{path.stem + ' ' + kit:16} {label(c) if c else 'all':8} {n:4.0f} {m:5.0f} {div(100 * m, n, 0):>4} {s('sweep'):5.0f} "
                  f"{s('usd'):7.2f} {div(s('usd'), m):>7} {div(s('usd') * 1000, size):>6} {div(s('turns'), n, 1):>9} "
                  f"{div(100 * s('lookup_turns'), s('turns'), 0):>7} {div(s('minutes'), n, 1):>7} {s('compactions'):7.0f}")
        w = json.loads(path.with_suffix(".json").read_text())
        print(f"{'':16} {w['hours']} h, coordinator ${w['ceo_usd']}, a ship takes {w['ship_s'] or '?'} s")


def pain(n):
    """Workers' complaints, those with the largest score x count first."""
    got = []
    for f in rows.wave(n).glob("report.b*.md"):
        text = f.read_text().partition("## Pain")[2]
        for l in text.splitlines():
            p = [x.strip() for x in l.strip(" -|`").split("|")]
            if len(p) >= 3 and p[0].isdigit():
                k = re.search(r"\d+", p[2])
                got.append((int(p[0]) * min(int(k[0]) if k else 1, 10), f.stem[7:], " | ".join(p)))
    for e in events(n):
        if e["ev"] == "failed":
            print(f"CUT OFF {e['b']} attempt {e['attempt']}, unwritten {' '.join(e['left']) or 'none'}: {' '.join(e['why'].split())[:260]}")
    print(f"\npain, worst of {len(got)}:")
    for _, b, l in sorted(got, reverse=True)[:15]:
        print(f"{b} {l[:260]}")


if __name__ == "__main__":
    if len(sys.argv) > 1:
        measure(int(sys.argv[1]))
    compare()
    if len(sys.argv) > 1:
        pain(int(sys.argv[1]))
