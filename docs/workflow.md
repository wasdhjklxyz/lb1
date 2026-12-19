# workflow

How one function goes from `FUN_xxxxxxxx` to matched. Everything below runs
inside `nix develop` (or the manual environment from `docs/setup.md`) with
the compiler fetched (`make vc8`). The Ghidra project (`make ghidra-import`,
`make fid`) is optional: nothing in the loop needs it, but it is the easiest
way to read the original.

## 0. the short way

`make new FUNC=0x...` (or plain `make new` for a random easy todo) does steps
2–4 for you: picks the file (written
neighbours, then subsystem, then saga's file name), inserts saga's body in
address order (pulling missing globals from saga), compiles it and runs the
match. No saga body: it leaves a TODO with the Mac signature. Then fix the
DIFF if there is one, `make fmt`, commit.

## 1. pick a function

`make next` lists the todo functions most ready to match and says why;
`make brief FUNC=0x...` prints everything known about one (name, file,
calls, notes, whether saga-pc has it). Small first. With Ghidra
(`make ghidra`): decompiler for the shape, listing for the truth, callers
for what it is *for*.

## 2. find its home

Source files are laid out in link order and 62 functions reference a leaked
`__FILE__` string, so `docs/linkmap.md` brackets every address between two
known files:

```
tools/linkmap.py 0x0058b6d0
0058b6d0: after [005632c0 terrain.c]  before [0058f350 rtleditor.cpp]
```

- If an anchor pins the file, use it: `src/nu2api/numath/nutrig_gen.cpp`.
- Otherwise use the directory the bracket implies and a placeholder file
  named after the function: `src/gameapi/unk_0058b6d0.cpp`. Move it when
  evidence arrives; the annotation is the identity, not the file.

The tree under `src/` mirrors TT's (`nu2api/`, `gameapi/`, `batman/`), see
`docs/recon.md`.

## 3. write it

reccmp-style annotations, one per function, directly above the definition:

```cpp
// FUNCTION: LEGOBATMAN 0x0058b6d0
int SetUnk0095e230(int value)
{
    int old = g_unk_0095e230;
    g_unk_0095e230 = value;
    return old;
}
```

`// GLOBAL: LEGOBATMAN 0x...` above globals, `// VTABLE:` / `// STRING:`
when those come up (reccmp's grammar).

Naming when the real name is unknown: describe what it does, keep the
address in the name (`SetUnk0095e230`, `struct Unk0051e910`). Rename
everywhere when a caller or a string reveals the real name. Never invent a
plausible-sounding name; that is how wrong names become permanent.

Structs: only declare the fields you have evidence for; pad the rest with
`unsigned char pad[N]` so offsets are explicit. The compiler tells you
types: a field zeroed through `fldz`/`fst` is a float, one zeroed through
`eax` is an int.

## 4. match

```
make match                # every annotated function
make match FUNC=0x0058b6d0
make match-v FUNC=...     # side-by-side disassembly even on a match
```

`tools/match.py` compiles the TU with the VC8 flag set (one place, `CFLAGS`
in the script), finds the function in the `.obj` by demangled name, masks
the 4 bytes at every relocation (the object does not know final addresses;
they show as `??`), and compares against `orig/LEGOBatman.exe` at the
annotated address. Exit code = number of differing functions.

A `DIFF` prints original and recompiled disassembly side by side with `!`
on differing lines. Common causes, in order of likelihood: wrong operation
order or types in the source, a struct field type (`int` vs `float` changes
the instruction), a missing `const`, inlining (`/Ob1` vs `/Ob2`), the
calling convention (`__thiscall` needs a member function).

## 5. commit

`git add src/ && git commit` (no `-m`): with the hooks installed (`make
hooks`, once per clone) the message is pre-filled as `src: <names>` plus the
saga files they came from, and every commit that touches `src/` is
clang-formatted and re-checked three ways: `tools/match.py` (refused if a
`FUNCTION` no longer matches), `tools/reloccheck.py` (refused if a
relocation points somewhere the original's doesn't: match.py masks
relocations, so a wrong global, callee, struct offset or float constant
would otherwise pass) and `tools/manifest.py`, the judge CI runs. The three
share one set of objects in `build/`, recompiled only when the file, a
header it includes or the flags changed. The generated files in
`tools/symbols/` (the manifest, `fuzzy.tsv`, `sizes.tsv`, the name tables)
are regenerated on main by the maintainer with `make refresh`, not in PRs,
so src-only PRs stay src-only (`docs/pipeline.md`). The progress map and
todo list at https://lb1.dev/ are built by CI on every
push to main and never committed; `make progress` builds the same into
`build/site/` (serve it to look: `python3 -m http.server -d build/site`).
The site also counts the stubs by what their `brain/fn/` note says is in the
way and lists the functions `make next` ranks first.

## 6. pick the next one

The todo list (`todo.md` on the map site, or `build/site/todo.md` after
`make progress`) has every function with a known name that is not done,
grouped by subsystem, smallest first, with the saga file when
opensagadev/saga already has a body for it. `make new` picks from the same
list, computed from your `src/`.

## what the numbers mean

`make match` prints `N/M bytes matched` over the annotated functions it
compiled. The project number (https://lb1.dev, `make progress`) is matched
bytes / bytes of game code: every function Ghidra found that isn't a named
library function (`tools/symbols/functions.tsv`), corrected where Ghidra
has a function's size wrong or missed it (`tools/symbols/sizes.tsv`). A
matched function counts the bytes it compiles to, which are the exe's, so
after `make refresh` the two numbers agree to the byte. Only a
`// FUNCTION:` counts; a `// STUB:` adds nothing, however close.

Game code is two runs of `.text` (`GAME` in `tools/progress.py`): the main
one, and the editor library (`src/gameapi/edtools/`) that the linker put
behind the CRT. An annotation outside both is checked like the rest and not
counted; `make progress` then prints `NOT COUNTED`, and the fix is to add
the region, not to leave it out.

## VC8 habits

What the compiler does and how to make it emit the original's bytes lives in
[`brain/vc8/`](../brain/vc8/README.md), one card per topic. Read the card for
whatever your diff looks like before fighting the compiler; add what you learn.
