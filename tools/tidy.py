#!/usr/bin/env python3
"""Bring an exact function back to the wording it had, keeping it exact.

    tidy.py ADDR... [--base REV]     REV (default HEAD) has the wording to go back to

The permuter's finds hold edits that do nothing: moved declarations, a `switch`
with one case, `x = x;`. Three moves, each kept only while the function is exact,
until none helps:

- take back a run of changed lines, then single tokens;
- one of tools/mutate.py's rewrites, if the text gets closer to the old one;
- delete a statement, or put a temporary's value where it is read.

Needs libclang, as the permuter does. Writes src/.
"""
import argparse
import difflib
import multiprocessing
import re
import shutil
import subprocess
import sys

import permute
from permute import WORK, Scorer, attempt, match, mutate, reduced, rewrite

K = mutate.K


def formatted(code, src):
    out = subprocess.run(["clang-format", f"--assume-filename={src}"], input=code, capture_output=True, text=True, check=True)
    return out.stdout.strip("\n")


def words(code):
    return re.findall(r"\w+|[^\w\s]", code)


def distance(code, wanted):
    """Tokens that differ, by place: the same brackets elsewhere are not the old wording."""
    have = words(code)
    head = next((i for i, (a, b) in enumerate(zip(have, wanted)) if a != b), min(len(have), len(wanted)))
    have, wanted = have[head:][::-1], wanted[head:][::-1]
    tail = next((i for i, (a, b) in enumerate(zip(have, wanted)) if a != b), min(len(have), len(wanted)))
    ops = difflib.SequenceMatcher(None, have[tail:], wanted[tail:], autojunk=False).get_opcodes()
    return sum(i2 - i1 + j2 - j1 for op, i1, i2, j1, j2 in ops if op != "equal")


class Tidy:
    def __init__(self, sel, rev, workers):
        self.src, self.addr, self.name = permute.locate(sel)
        self.text = self.src.read_text(encoding="latin-1")
        rel = self.src.relative_to(match.ROOT).as_posix()
        old = subprocess.run(["git", "show", f"{rev}:{rel}"], cwd=match.ROOT, capture_output=True, check=True).stdout.decode("latin-1")
        start, _, end = attempt.span(old, self.addr)
        self.old = formatted(old[start:end], self.src)
        start, _, end = attempt.span(self.text, self.addr)
        self.prefix, self.suffix = self.text[:start], self.text[end:]
        self.code = self.text[start:end]
        self.wanted = words(self.old)
        judge = attempt.Judge()
        shutil.rmtree(WORK, ignore_errors=True)
        got = judge.evaluate(self.src, self.addr, self.name, self.code, WORK / "main", text=self.text)
        if not got.get("exact"):
            raise SystemExit(f"{self.addr:08x}: not exact now")
        self.parser = mutate.Parser(self.src, rewrite.analysis_args(self.src))
        tu = self.parser.parse(self.text)
        obj = WORK / "main" / "out.obj"
        symbol = judge.symbol(self.src, self.addr, self.name, obj)
        try:
            unit = reduced.Unit(self.src, self.text, start, end, tu, WORK / "unit")
            unit.fit(self.code, symbol, attempt.read_function(obj, symbol))
        except LookupError:
            unit = None
        self.job = (judge, self.src, self.addr, self.name, self.text, symbol, unit)
        self.pool = multiprocessing.get_context("fork").Pool(workers, permute._init, self.job)
        self.width = workers * 2
        self.seen = {self.code}

    def first_exact(self, codes):
        """The first of `codes`, best first, that keeps the function exact."""
        codes = [c for c in dict.fromkeys(codes) if c not in self.seen]
        self.seen.update(codes)
        for i in range(0, len(codes), self.width):
            some = codes[i:i + self.width]
            floor = (False, 100.1, 0)  # only what is exact goes to the whole file
            results = self.pool.starmap(permute._score, [([c], floor) for c in some])
            for code, (r,) in zip(some, results):
                if r.get("exact") and self.holds(code):
                    return code
        return None

    def holds(self, code):
        """The manifest agrees: the permuter's "exact" does not look at what relocations point to."""
        self.src.write_text(self.prefix + code + self.suffix, encoding="latin-1")
        file = str(self.src.relative_to(match.ROOT))
        out = "".join(subprocess.run([sys.executable, *check, file], cwd=match.ROOT, capture_output=True, text=True, check=False).stdout
                      for check in (["tools/manifest.py", "verify", "-s"], ["tools/reloccheck.py"]))
        good = not re.search(rf"^(DIFF|BAD)\b.*{self.addr:08x}", out, re.M) and "functions match" in out
        if not good:
            self.src.write_text(self.text, encoding="latin-1")
        return good

    def reverted(self, split):
        a, b, ops = permute.hunks_of(self.old, self.code, split)
        n = len(ops)
        every = set(range(n))
        runs = [every - set(range(i, i + size)) for size in range(n, 0, -1) for i in range(n - size + 1)
                if size == n or size <= 12 or split is permute.lines and n <= 40]
        runs += [every - group for group in permute.hunk_groups(a, b, ops, self.old)]
        runs += [every - {i, j} for i in range(n) for j in range(i + 2, n if n <= 24 else min(n, i + 7))]
        for keep in runs:
            yield permute.rebuild(a, b, ops, keep)

    def rewritten(self):
        text = self.prefix + self.code + self.suffix
        func = mutate.Function(self.parser.parse(text), text, self.src, self.name.split("::")[-1],
                               offset=attempt.span(text, self.addr)[1])
        edits = [s.edits for s in mutate.sites(func)]
        for node in func.nodes:
            up = func.up(node)
            if up is not None and up.kind == K.COMPOUND_STMT and node.kind not in (K.LABEL_STMT, K.CASE_STMT, K.DEFAULT_STMT):
                edits.append(((*func.full(node), ""),))
            if node.kind == K.PAREN_EXPR:
                edits.append(((*func.span(node), func.src(node)[1:-1]),))
            if node.kind == K.CSTYLE_CAST_EXPR:
                edits.append(((*func.span(node), func.src(func.children(node)[-1])),))
            if node.kind == K.IF_STMT and len(func.children(node)) == 2:
                edits += self.loops(func, node)
        old_names = set(self.wanted)
        for var in func.locals:
            if var.spelling in old_names:
                continue
            uses, sets, reads = func.uses(var), [], []
            for use in uses:
                up = func.up(use)
                plain = up is not None and up.kind == K.BINARY_OPERATOR and func.operator(up) == "=" and func.children(up)[0] == use
                (sets if plain else reads).append((up, use))
            holder = func.up(var)
            drop = [(*func.full(holder), "")] if len(func.children(holder)) == 1 else []
            if len(sets) == 1:
                value = func.src(func.children(sets[0][0])[1])
                drop.append((*func.full(sets[0][0]), ""))
            elif not sets and "=" in func.src(var):
                value = func.src(var).split("=", 1)[1].strip()
            else:
                continue
            for text_value in (value, f"({value})"):
                edits.append(tuple(drop + [(*func.span(use), text_value) for _, use in reads]))
        out = []
        now = distance(self.code, self.wanted)
        for edit in edits:
            try:
                new = mutate.apply(text, [mutate.Site(edit, "tidy")])
            except ValueError:
                continue
            code = new[len(self.prefix):len(new) - len(self.suffix)]
            if (d := distance(code, self.wanted)) < now:
                out.append((d, code))
        return [c for _, c in sorted(out)]

    @staticmethod
    def loops(func, node):
        """`i = 0; if (c) { do { S; i++; } while (c); }` as the `for` or `while` it came from."""
        test, body = func.children(node)
        inner = func.children(body) if body.kind == K.COMPOUND_STMT else [body]
        if len(inner) != 1 or inner[0].kind != K.DO_STMT:
            return
        loop, again = func.children(inner[0])
        if func.src(test).split() != func.src(again).split() or loop.kind != K.COMPOUND_STMT:
            return
        whole, (a, b) = func.full(node), func.span(loop)
        yield ((*whole, f"while ({func.src(test)}) {func.src(loop)}"),)
        stmts, up = func.children(loop), func.up(node)
        around = func.children(up) if up is not None else []
        at = next((i for i, s in enumerate(around) if func.key(s) == func.key(node)), 0)
        if at and stmts:
            step = func.full(stmts[-1])
            rest = func.data[a:step[0]] + func.data[step[1]:b]
            yield ((func.full(around[at - 1])[0], whole[1],
                    f"for ({func.src(around[at - 1])}; {func.src(test)}; {func.src(stmts[-1])}) {rest.decode('latin-1')}"),)

    def run(self):
        before = distance(self.code, self.wanted)
        if not self.holds(self.code):
            raise SystemExit(f"{self.addr:08x}: a relocation is wrong, so there is nothing to keep")
        self.settle(formatted(self.code, self.src))
        moved = True
        while moved:
            moved = False
            for tries in (lambda: self.reverted(permute.lines), lambda: self.reverted(permute.tokens), self.rewritten):
                while (code := self.first_exact(tries())) is not None:
                    moved = self.settle(code) or moved
        self.pool.terminate()
        text = self.prefix + self.code + self.suffix
        shutil.rmtree(WORK, ignore_errors=True)
        self.src.write_text(text, encoding="latin-1")
        print(f"{self.addr:08x}: {before} -> {distance(self.code, self.wanted)} tokens from {self.name}'s old wording")

    def settle(self, code):
        tidy = formatted(code, self.src)
        self.seen.add(tidy)
        changed = tidy != self.code
        self.code = tidy
        return changed


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__.split("\n", 1)[0])
    p.add_argument("addr", nargs="+")
    p.add_argument("--base", default="HEAD")
    p.add_argument("--workers", type=int, default=4)
    args = p.parse_args()
    for sel in args.addr:
        try:
            Tidy(sel, args.base, args.workers).run()
        except (ValueError, LookupError, subprocess.CalledProcessError) as error:
            print(f"{sel}: {error}", file=sys.stderr)
