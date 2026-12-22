#!/usr/bin/env python3
"""Turn one model reply into a measured candidate, without touching src/.

    parse(reply, name)                  the one function in the reply, or why it is refused
    evaluate(src, addr, name, code, d)  compile it in a copy of its file under `d`, score it

A reply is accepted only as exactly one fenced code block holding exactly one
function definition with the target's name: no preprocessor lines, no goto,
nothing tools/manifest.py forbids (inline asm, naked, code sections). The
function replaces the target's definition in a copy of the source file under
build/loop/tu/, compiled with the file's own flags and its directory on the
include path. So a candidate can change one function body and nothing else,
and src/ only ever sees a winner the caller writes.

Exact means what CI means: bytes equal at our relocations, no code missing
at the end (tools/match.py) and the manifest entry satisfied
(tools/manifest.py check). Otherwise the score is tools/fuzzy.py's.
"""
import io
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import diffclass  # noqa: E402
import fuzzy  # noqa: E402
import manifest  # noqa: E402
import match  # noqa: E402
import whyline  # noqa: E402

TU = match.BUILD / "loop" / "tu"
FENCE = re.compile(r"```[\w+]*[ \t]*\n(.*?)```", re.S)


def code_chars(text, start=0, end=None):
    """(index, char) of every character outside comments and string/char literals."""
    i, end = start, len(text) if end is None else end
    while i < end:
        c = text[i]
        if text.startswith("//", i):
            i = text.find("\n", i)
            i = end if i < 0 else i
        elif text.startswith("/*", i):
            i = text.find("*/", i + 2)
            i = end if i < 0 else i + 2
        elif c in "\"'":
            j = i + 1
            while j < end and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
        else:
            yield i, c
            i += 1


def body(text, start):
    """(index of the opening brace, index past the closing one) of the definition at `start`."""
    paren = depth = 0
    opened = None
    for i, c in code_chars(text, start):
        if opened is None:
            if c == "(":
                paren += 1
            elif c == ")":
                paren -= 1
            elif c == ";" and not paren:
                raise LookupError("a declaration, not a definition")
            elif c == "{" and not paren:
                opened, depth = i, 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if not depth:
                return opened, i + 1
    raise LookupError("no complete function body")


def span(text, addr):
    """(start, opening brace, end) of the definition annotated with `addr`; comments above it stay outside."""
    m = re.search(rf"//\s*(?:FUNCTION|STUB):\s*{match.MODULE}\s+0x0*{addr:x}\b[^\n]*\n", text, re.I)
    if not m:
        raise LookupError(f"no annotation for {addr:#x}")
    start = m.end()
    while True:
        line = text[start:text.find("\n", start) + 1 or len(text)]
        if not line or (line.strip() and not line.lstrip().startswith("//")):
            break
        start += len(line)
    opened, end = body(text, start)
    return start, opened, end


def parse(reply, name):
    """(code, None) or (None, why the reply is refused). Of several code
    blocks the last usable one is the answer."""
    why = "no code block"
    for block in reversed(FENCE.findall(reply)):
        code, why = check(block.strip(), name)
        if code:
            return code, None
    return None, why


def check(code, name):
    """(code, None) when `code` is one natural definition of `name`, else (None, why not)."""
    if manifest.FORBIDDEN.search(code):
        return None, "forbidden construct " + manifest.FORBIDDEN.search(code).group(0)
    bare = "".join(c for _, c in code_chars(code))
    if re.search(r"^\s*#", bare, re.M):
        return None, "preprocessor line"
    if re.search(r"\bgoto\b", bare):
        return None, "goto"
    try:
        opened, end = body(code, 0)
    except LookupError as e:
        return None, str(e)
    if any(not c.isspace() for _, c in code_chars(code, end)):
        return None, "more than one definition"
    head = "".join(c for _, c in code_chars(code, 0, opened))
    if not re.search(r"(?:^|[\s*&])" + r"\s*::\s*".join(map(re.escape, name.split("::"))) + r"\s*\(", head):
        return None, f"the function is not {name}"
    return code, None


def cl(src, copy, *args):
    """match.cl for a copy of `src` somewhere else: src's flags, src's directory searched for includes."""
    cmd = ["wibo", str(match.VC8 / "Bin/cl.exe")] + match.cflags(src) + [
        f"/IZ:{match.VC8 / 'INCLUDE'}", f"/IZ:{match.DXSDK / 'Include'}", f"/IZ:{match.WINSDK6 / 'Include'}",
        f"/IZ:{src.parent}", *args, f"Z:{copy}"]
    return subprocess.run(cmd, capture_output=True, text=True)


class Judge:
    """Holds what every evaluation needs: the original and the manifest."""

    def __init__(self):
        self.original = diffclass.Original()
        self.sig = set()

    def evaluate(self, src, addr, name, code, workdir, text=None):
        """{"exact", "score", "class", "hunks", "first_diff", "spots"} or {"error"} for `code` as the function at addr.
        `text` stands in for the file when the function is not in it yet."""
        if src not in self.sig:  # fills match.SIG for this file
            match.annotations(src)
            match.annotations(src, stubs=True)
            self.sig.add(src)
        text = text or src.read_text()
        start, _, end = span(text, addr)
        workdir.mkdir(parents=True, exist_ok=True)
        copy, obj, listing = workdir / src.name, workdir / "out.obj", workdir / "out.cod"
        copy.write_text(text[:start] + code + text[end:])
        obj.unlink(missing_ok=True)
        r = cl(src, copy, "/FAsc", f"/FaZ:{listing}", f"/FoZ:{obj}")
        if r.returncode or not obj.is_file():
            errors = [l.split(" : ", 1)[-1].strip() for l in (r.stdout + r.stderr).splitlines() if " error " in l]
            return {"error": "compile: " + "; ".join(errors[:3])[:500]}
        try:
            (compiled, relocs), key = match.find(match.functions_in_obj(obj), name, match.SIG.get((src, addr)))
        except LookupError as e:
            return {"error": f"not in the object: {e}"[:300]}
        o = self.original
        target, ours, exact = o.sides(addr, compiled, relocs)
        entries = o.ends.get(addr)
        if exact and entries and manifest.check(entries, compiled, relocs):
            exact = False
        out = {"exact": exact, "score": 100.0, "class": "exact", "hunks": 0, "spots": 0, "first_diff": ""}
        if exact:
            return out
        raw = o.pe.get_data(addr - o.base, o.size(addr, len(compiled)))
        d = diffclass.describe(target, ours)
        entries = whyline.parse_listing(listing.read_text(errors="replace"), whyline.linker_name(obj, key))
        lines = copy.read_text().splitlines()

        def source_line(file, line):
            mine = file is None or file.replace("\\", "/").lower().endswith("/" + copy.name.lower())
            return lines[line - 1].strip() if mine and 0 < line <= len(lines) else "(in a header)"

        buf = io.StringIO()
        found = whyline.report(target, ours, entries, source_line, context=2, out=buf)
        first = buf.getvalue().split("\n== spot 2 ")[0].split("\n", 2)[-1].strip()
        out.update(score=min(round(fuzzy.score(compiled, relocs, raw, addr, o.names), 1), 99.9),
                   hunks=d["diff_hunks"], spots=len(found), first_diff=first)
        out["class"] = d["diff_class"]
        return out


def better(a, b):
    """Is result `a` better than `b` (None or a result)? Exact, then score, then fewer hunks."""
    if "error" in a:
        return False
    if b is None or "error" in b:
        return True
    return (a["exact"], a["score"], -a["hunks"]) > (b["exact"], b["score"], -b["hunks"])
