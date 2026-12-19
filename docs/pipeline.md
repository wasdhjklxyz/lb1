# pipeline

What is checked against what, which files are generated, and who regenerates
them. Read this before changing a tool, or when you wonder whether something
is out of date.

## what decides

One thing decides whether a function is matched: **`make check`**
(`tools/manifest.py verify -s`). It compiles `src/` with VC8 and compares
every `// FUNCTION:` with `tools/symbols/manifest.tsv`, hashes of the
original (`docs/manifest.md`). It needs no exe, so CI runs exactly that: on
every PR, on every push to main and once a day, from a fresh checkout with
nothing cached. CI's answer is the final one.

The rest are closer or faster looks at the same question:

| run | what it adds | needs |
|---|---|---|
| `make match FUNC=0x...` | the diff against the real bytes, instruction by instruction | VC8, exe |
| `tools/reloccheck.py` | what each relocation points at, read from the exe | VC8, exe |
| the pre-commit hook | both of those and `make check`, on the files you staged (every file when a header is staged) | VC8, exe |

A function in `src/` is in one of two states: `// FUNCTION:` (byte-exact,
counted) or `// STUB:` (compiles, not exact, not counted; the site shows how
close it is and what its note says is in the way). There is no third. A stub
that plays correctly is a stub.

## written by hand

| file | what |
|---|---|
| `src/**` | the code and its `// FUNCTION:` / `// STUB:` / `// GLOBAL:` annotations. The annotation is a function's identity; the file it sits in can change |
| `brain/**` | notes (`brain/README.md`) |
| `tools/symbols/confirmed.txt`, `rejected.txt` | names checked by hand, and Mac pairings proven wrong |
| `tools/symbols/starts.txt` | function starts the manifest generator can't find by itself |
| `tools/symbols/skip.txt` | addresses `make new` shouldn't offer at random |
| `tools/symbols/functions.tsv` | Ghidra's function list for the game region: address, size, name. No tool writes it; it is replaced by hand when the Ghidra analysis is redone |
| `tools/symbols/mac-1.0.1.nm`, `.demangled.nm` | the Mac build's symbol table |

## generated and committed

Never edited by hand. `make refresh` regenerates all of them, in this order.
It needs the exe, so the maintainer runs it on main and commits what changed.

| file | made from | by |
|---|---|---|
| `tools/symbols/pc-names.csv` | exe, Mac binary, `mac-1.0.1.nm`, Ghidra's stats dump, `confirmed.txt`, `rejected.txt` | `tools/macnames.py` (skipped without the Mac binary or the Ghidra project) |
| `tools/symbols/manifest.tsv`, `consts.tsv` | exe, `functions.tsv`, `starts.txt` | `tools/manifest.py generate` |
| `tools/symbols/sagapc-names.csv` | the manifest, `ref/saga-pc`, the names above, `src/` | `tools/sagapc_match.py --names` |
| `docs/linkmap.md` | exe, Ghidra's stats dump | `tools/linkmap.py` (skipped without the Ghidra project) |
| `tools/symbols/sizes.tsv` | exe, the annotations in `src/` | `tools/progress.py --refresh` |
| `tools/symbols/fuzzy.tsv` | exe, the stubs in `src/` | `tools/progress.py --refresh` |

The manifest is never made from `src/`, so a PR can't change what it is
judged against, and a PR that touches `tools/`, `.github/` or the `Makefile`
needs the maintainer (`.github/CODEOWNERS`).

Two inputs are neither tracked nor pinned by a checksum: the Mac binary
(`orig/donors/mac/LEGO Batman`) and Ghidra's stats dump
(`ghidra/LEGOBatman.exe.stats.tsv`, written by `make ghidra-import`).
`functions.tsv` is the dump's game-region rows, so the two must agree: after
a new import, replace `functions.tsv` from the dump before `make refresh`,
or the names and the link map are paired against other function bounds than
the manifest's.

Three of them fall behind as `src/` moves. None can make a wrong match pass;
they feed the site and `make next`:

- `sizes.tsv` lacks a newly annotated function Ghidra missed: its size comes
  from the manifest instead.
- `fuzzy.tsv` keeps each stub's score with the sha1 of its file. When the
  file changes, the site still shows the score, marked as older.
  `tools/progress.py` prints how many are current, older and never scored.
- `sagapc-names.csv` still lists a name for a function `src/` has since
  matched; the name in `src/` wins.

`make refresh` followed by an empty `git status` means nothing was stale.

## generated, never committed

- `build/`: one object per source file, shared by `tools/match.py`,
  `tools/reloccheck.py`, `tools/manifest.py` and `tools/fuzzy.py`. Each
  records the files the compiler read for it and is rebuilt when the source,
  one of those files, the flags or the toolchain changes, or when a file of
  the same name appears in `src/` (it could be found first). `rm -r build`
  is always safe; CI never has one.
- The site, `todo.md`, `data.json`, `badge.json`: CI builds them on every
  push to main (`.github/workflows/progress.yml`). `make progress` builds the
  same into `build/site/`, from tracked files only, so it shows what CI
  will.

## when something big changes

| what changed | what to do | what catches a miss |
|---|---|---|
| a shared header or struct layout | nothing extra: every file that includes it is recompiled | the hook and CI print `DIFF` for each function that no longer matches; fix it or mark it `// STUB:` |
| a function moves to another file | move it with its annotation | `make check`: `LAYOUT` if the file's functions now interleave with another file's |
| a real name turns up | rename it in `src/`; for a function nobody has written yet, add it to `confirmed.txt` | the hook warns when `src/` contradicts `confirmed.txt` |
| a function Ghidra missed | annotate it. If `make check` says `no manifest entry`, add the address to `starts.txt`; the maintainer runs `make refresh` | `make check` fails until the manifest has it |
| a stub becomes matched | `// STUB:` → `// FUNCTION:`; delete its `brain/fn/` note, or add `[confirmed] matched` to it | `make check`: `LINT` naming the note |
| the Ghidra analysis is redone | replace `functions.tsv`, `make refresh` | the diff of `manifest.tsv` shows every function whose bounds moved, and `make check` judges all of `src/` against the new one |
| a tool changes what it writes | `make refresh` in the same PR | the PR's `check` job runs the new tool on the new files |
