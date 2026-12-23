"""Where the twin's source is put together differently from ours.

Their names are not ours, so statements are compared by shape: a name both bodies
use stays, any other is `v`, casts and `!= 0` are gone. Aligned statements of the
same shape are dropped, and so are the differences that are only in constants or
arguments (tools/twindiff.py has those): what is left is a `?:` for an `if`, a
loop of another kind, a statement one side lacks or has elsewhere, another local.
"""
import collections
import difflib
import itertools
import re

LINES = 15  # all of the output
WIDE = 150
CONTROL = frozenset("if else for while do switch case default return break continue goto".split())
KEPT = CONTROL | {"sizeof", "new", "delete"}
PLAIN = r"(?:const\s+)?(?:unsigned\s+)?(?:[iu](?:8|16|32|64)|f32|f64|int|float|double|char|void|short|long|bool)"
CAST = re.compile(rf"\(\s*(?:{PLAIN}\s*\**|(?:const\s+|struct\s+)?[\w:]+(?:\s+\*+|\*+))\s*\)(?=\s*[\w&*(\-!.])")
DECL = re.compile(r"^(?:(?:static|const|volatile|register|struct|unsigned|signed)\s+)*"
                  r"(?!(?:return|else|delete|goto|case)\b)([A-Za-z_][\w:]*(?:<[^<>;=]*>)?)(?:\s+|\s*[*&]+\s*)+"
                  r"([A-Za-z_]\w*)\s*(\[[^\]]*\]\s*)*(=(?!=)\s*|$|,)")
TOKEN = re.compile(r"[A-Za-z_]\w*|\d+\.?\d*(?:e-?\d+)?[fFuUlL]*|0x[0-9a-fA-F]+|->|&&|\|\||\+\+|--|[=!<>+\-*/&|^]=|<<|>>|::|\S")

Statement = collections.namedtuple("Statement", "line text tokens")


def statements(lines, first):
    """([(line, text)] of a body whose first line is number `first`, {local: line})."""
    text = "\n".join(lines)
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m[0].count("\n"), text, flags=re.S)
    text = re.sub(r"//[^\n]*|^\s*#[^\n]*", "", text, flags=re.M)
    out, locals_, depth, at, line, begun, opened = [], {}, 0, 0, first, first, False
    body = text.index("{") + 1
    line += text[:body].count("\n")
    piece = ""
    for c in text[body:]:
        if c == "\n":
            line += 1
        depth += (c == "(") - (c == ")")
        if depth == 0 and c in ";{}":
            said = " ".join(piece.split())
            if said:
                if m := DECL.match(said):
                    locals_.setdefault(m[2], begun)
                    said = f"{m[2]} = {said[m.end():]}" if m[4].startswith("=") else ""
                if said:
                    out.append((begun, said))
            piece = ""
        else:
            if not piece.strip() and not c.isspace():
                begun = line
            piece += c
    return out, locals_


def shape(said, shared):
    said = CAST.sub("", said)
    said = re.sub(r"\b(?:static|reinterpret|const)_cast<[^<>]*>", "", said)
    said = re.sub(r"\bNULL\b|\bnullptr\b", "0", said)
    said = re.sub(r"\s*!=\s*0(?:\.0f?)?\b(?![.x])", "", said)
    said = re.sub(r"(\+\+|--)([\w.>-]+)", r"\2\1", said)
    out = []
    for t in TOKEN.findall(said):
        if t[0].isdigit():
            t = re.sub(r"(?<!0x)[fFuUlL]+$", "", t)
            t = str(int(t, 16)) if t.startswith("0x") else t.rstrip("0").rstrip(".") if "." in t else t
        elif (t[0].isalpha() or t[0] == "_") and t not in KEPT and t not in shared:
            t = "v"
        out.append(t)
    return out


def build(said):
    """What a compiler would see as another construction, not another constant or name."""
    t = said.tokens
    return (tuple(x for x in t if x in CONTROL), t.count("?"), t.count("&&"), t.count("||"),
            sum(x == "=" or (len(x) == 2 and x[1] == "=" and x[0] in "+-*/&|^") or x in ("++", "--") for x in t),
            sum(a != "if" and a not in CONTROL and (a == "v" or a[0].isalpha()) and b == "(" for a, b in zip(t, t[1:])))


def align(ours, theirs):
    """[(i, j)] of the statements that pair, in order, by the most alike in all."""
    matcher = difflib.SequenceMatcher(autojunk=False)
    like = {}
    for j, b in enumerate(theirs):
        matcher.set_seq2(b.tokens)
        for i, a in enumerate(ours):
            matcher.set_seq1(a.tokens)
            if matcher.real_quick_ratio() > 0.6 and matcher.quick_ratio() > 0.6 and (r := matcher.ratio()) > 0.6:
                like[i, j] = r * r * min(len(a.tokens), len(b.tokens))
    best = [[0.0] * (len(theirs) + 1) for _ in range(len(ours) + 1)]
    for i in range(len(ours) - 1, -1, -1):
        for j in range(len(theirs) - 1, -1, -1):
            best[i][j] = max(best[i + 1][j], best[i][j + 1], best[i + 1][j + 1] + like.get((i, j), -1e9))
    out, i, j = [], 0, 0
    while i < len(ours) and j < len(theirs):
        if (i, j) in like and best[i][j] == best[i + 1][j + 1] + like[i, j]:
            out.append((i, j))
            i, j = i + 1, j + 1
        elif best[i][j] == best[i + 1][j]:
            i += 1
        else:
            j += 1
    return out


def said(side):
    out = "; ".join(s.text for s in side[:6]) + (f"; ... {len(side) - 6} more" if len(side) > 6 else "")
    return out if len(out) <= WIDE else out[:WIDE - 3] + "..."


def differences(ours, theirs):
    """[(our statements, theirs, our line)] built differently."""
    pairs = [(-1, -1), *align(ours, theirs), (len(ours), len(theirs))]
    hunks = []
    for (a, b), (c, d) in zip(pairs, pairs[1:]):
        left, right = ours[a + 1:c], theirs[b + 1:d]
        if left or right:
            line = left[0].line if left else ours[min(c, len(ours) - 1)].line
            hunks.append((left, right, line))
        if c < len(ours) and build(ours[c]) != build(theirs[d]):
            hunks.append(([ours[c]], [theirs[d]], ours[c].line))
    return [h for h in hunks if collections.Counter(map(build, h[0])) != collections.Counter(map(build, h[1]))]


def compare(our_lines, our_first, their_lines, spots):
    """The text to print, "" if the two are built alike. `spots`: our lines that differ from the original."""
    (ours, our_locals), (theirs, their_locals) = statements(our_lines, our_first), statements(their_lines, 1)
    if not ours or not theirs:
        return ""
    words = lambda side: {w for _, s in side for w in re.findall(r"[A-Za-z_]\w*", s)}
    shared = words(ours) & words(theirs)
    ours = [Statement(n, s, shape(s, shared)) for n, s in ours]
    theirs = [Statement(n, s, shape(s, shared)) for n, s in theirs]
    out = []
    lacking, extra = [n for n in their_locals if n not in our_locals], [n for n in our_locals if n not in their_locals]
    if lacking or extra:
        out.append(f"locals: theirs {len(their_locals)}, ours {len(our_locals)}"
                   + (f"; only theirs: {' '.join(lacking[:10])}" if lacking else "")
                   + (f"; only ours: {' '.join(extra[:10])}" if extra else ""))
    found = differences(ours, theirs)
    near = sorted(range(len(found)), key=lambda i: (min((abs(found[i][2] - s) for s in spots), default=0), found[i][2]))
    paired = [i for i in near if len(found[i][0]) == len(found[i][1]) == 1]
    # the two orders in turn: the blocks nearest the spots, and the single statements built otherwise
    order = list(dict.fromkeys(i for two in itertools.zip_longest(paired, near) for i in two if i is not None))
    shown = order[:(LINES - len(out) - 1) // 2]
    for left, right, line in (found[i] for i in shown):
        out.append(f"line {line}".ljust(10) + f"ours:   {said(left) if left else '(nothing)'}")
        out.append(f"          theirs: {said(right) if right else '(nothing)'}")
    if len(order) > len(shown):
        out.append(f"({len(order) - len(shown)} more, not shown)")
    return "\n".join(out)
