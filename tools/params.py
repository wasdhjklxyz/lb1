#!/usr/bin/env python3
"""Stubs that match with their parameters in another order, or as a `static`.

    tools/params.py [-j N] [-o OUT.jsonl] [ADDR|FILE...]     try; src/ is only read
    tools/params.py --apply OUT.jsonl                         write the hits into src/

A `static` function gets its arguments in registers VC8 picks, so nothing in the
exe shows the order of its parameters. The order still decides code: x87 operands
read at offset 0 sort by it (ref/saga-pc/docs/compiler/x87.md), and so do loads.
And VC8 loads the stack arguments of a `static` earlier than an external one's.

For a stub that only its own file names this tries every order of its (2 to 4)
parameters, `static` or as it is, with the calls and prototypes in the file
rewritten along, and tests every function of the file with manifest.check().
"""
import argparse
import itertools
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import manifest  # noqa: E402
import match  # noqa: E402
import statics  # noqa: E402
from statics import blank  # noqa: E402


def split(code, at):
    """The spans of the arguments in the parentheses that open at `at`, and the end."""
    depth, spans, start = 0, [], at + 1
    for i in range(at, len(code)):
        c = code[i]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if not depth:
                return spans + [(start, i)], i + 1
        elif c == "," and depth == 1:
            spans.append((start, i))
            start = i + 1
    return [], len(code)


def uses(code, name):
    """[(start of the declaration or None, argument spans)] of every `name(...)`; None if it is named otherwise."""
    out = []
    for m in re.finditer(rf"\b{name}\b", code):
        rest = re.match(r"\s*\(", code[m.end():])
        if not rest:
            return None
        spans, _ = split(code, m.end() + rest.end() - 1)
        line = code.rfind("\n", 0, m.start()) + 1
        before = code[line:m.start()]
        decl = line if re.fullmatch(r"(?:[A-Za-z_][\w:<>]*[\s*&]+)+", before) and "return" not in before.split() else None
        out.append((decl, spans))
    return out


def rewrite(text, name, order, static):
    code = blank(text)
    edits = []
    for decl, spans in uses(code, name):
        if len(spans) == len(order):
            old = [text[a:b].strip() for a, b in spans]
            edits.append((spans[0][0], spans[-1][1], ", ".join(old[k] for k in order)))
        if static and decl is not None and "static" not in code[decl:spans[0][0]].split():
            word = re.match(r"extern\s+", code[decl:])
            edits.append((decl, decl + (word.end() if word else 0), "static "))
    for a, b, new in sorted(edits, reverse=True):  # calls inside calls: the inner one is rewritten by the next pass
        text = text[:a] + new + text[b:]
    return text


def candidates(f, elsewhere):
    code = blank(f.text)
    for a, n, stub in f.ann:
        if not stub or "::" in n or f.base[a] == 100.0 or elsewhere(n, f.src):
            continue
        found = uses(code, n)
        if not found:
            continue
        decls = [(d, s) for d, s in found if d is not None]
        k = len(decls[0][1]) if decls else 0
        nested = any(re.search(rf"\b{n}\b", code[x:y]) for _, s in found for x, y in s)
        if not decls or len(found) == len(decls) or nested or any(len(s) != k for _, s in found):
            continue
        is_static = any("static" in code[d:s[0][0]].split() for d, s in decls)
        yield a, n, k, is_static


def run(f, elsewhere, only):
    if f.base is None:
        return
    found = [c for c in candidates(f, elsewhere) if not only or c[0] in only]
    for a in only & {a for a, _, stub in f.ann if stub} - {c[0] for c in found}:
        print(f"{a:08x}: nothing to try, it is a member or other files name it")
    for a, n, k, is_static in found:
        orders = list(itertools.permutations(range(k))) if 2 <= k <= 4 else [tuple(range(k))]
        best = None
        for static in ((True,) if is_static else (True, False)):
            for order in orders:
                if order == tuple(range(k)) and static == is_static:
                    continue
                got = f.test(rewrite(f.text, n, order, static))
                if got and got[a] > (best[2][a] if best else f.base[a]):
                    best = order, static, got
                if got and got[a] == 100.0:
                    break
            if best and best[2][a] == 100.0:
                break
        if only and not best:
            print(f"{a:08x}: no order of its {k} parameters is better, static or not")
        if best:
            order, static, got = best
            yield dict(addr=f"{a:08x}", name=n, file=str(f.src.relative_to(match.ROOT)), order=order, static=static,
                       before=f.base[a], after=got[a], exact=got[a] == 100.0,
                       lost=[f"{x:08x}" for x in got if f.base[x] == 100.0 and got[x] < 100.0],
                       gained=[f"{x:08x}" for x in got if x != a and f.base[x] < 100.0 and got[x] == 100.0])


def apply(f, hits):
    text, now = f.text, f.base
    for h in sorted(hits, key=lambda h: -h["after"]):
        new = rewrite(text, h["name"], h["order"], h["static"])
        got = f.test(new)
        if got and got[int(h["addr"], 16)] >= h["after"] and all(got[x] == 100.0 for x in now if now[x] == 100.0):
            text, now = new, got
    closed = [a for a, _, stub in f.ann if stub and now[a] == 100.0]
    for a in closed:
        text = re.sub(rf"// STUB: (LEGOBATMAN 0x0*{a:x}\b)", r"// FUNCTION: \1", text, flags=re.I)
        (match.ROOT / f"brain/fn/{a:08x}.md").unlink(missing_ok=True)
    if text != f.text:
        f.src.write_text(text)
        subprocess.run(["clang-format", "-i", str(f.src)])
        print(f"{f.src.relative_to(match.ROOT)}: closed {[f'{a:08x}' for a in closed]}", flush=True)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("what", nargs="*")
    p.add_argument("-j", type=int, default=4)
    p.add_argument("-o", default="build/params.jsonl")
    p.add_argument("--apply")
    o = p.parse_args()
    import pefile
    pe = pefile.PE(str(match.EXE), fast_load=True)
    man, sizes = manifest.load(), match.orig_sizes()
    make = lambda src: statics.File(src, man, pe, sizes)
    if o.apply:
        hits = {}
        for h in map(json.loads, open(o.apply)):
            if not h["lost"]:
                hits.setdefault(h["file"], []).append(h)
        for file, some in hits.items():
            if (f := make(match.ROOT / file)).base:
                apply(f, some)
        return
    only = {int(w, 16) for w in o.what if re.fullmatch(r"(?:0x)?[0-9a-fA-F]{6,8}", w)}
    srcs = sorted(s for s in (*match.SRC.rglob("*.c"), *match.SRC.rglob("*.cpp")))
    words = {s: set(re.findall(r"\w+", blank(s.read_text(errors="replace")))) for s in srcs}
    count = {}
    for w in words.values():
        for x in w:
            count[x] = count.get(x, 0) + 1
    files = [s for s in srcs if (not o.what or str(s.relative_to(match.ROOT)) in o.what
                                 or only & {a for a, _ in match.annotations(s, stubs=True)}) and match.annotations(s, stubs=True)]

    def one(src):
        return list(run(make(src), lambda n, _: count.get(n, 0) > 1, only))
    with open(o.o, "w") as out, ThreadPoolExecutor(o.j) as pool:
        for hits in pool.map(one, files):
            for h in hits:
                out.write(json.dumps(h) + "\n")
                out.flush()
                print(f"{'EXACT' if h['exact'] else 'closer'} {h['addr']} {h['before']} -> {h['after']} order {h['order']} "
                      f"{'static' if h['static'] else 'external'} lost {h['lost']} gained {h['gained']} {h['file']}", flush=True)


if __name__ == "__main__":
    main()
