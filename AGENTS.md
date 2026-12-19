# AGENTS.md

For AI agents (and the people running them). LB1 is a byte-matching
decompilation of LEGO Batman (PC): C/C++ that VC8 compiles to the exact bytes
of the original. Set up as in `CONTRIBUTING.md` and work inside `nix develop`.

## the loop

```
make next                 # the todo functions most ready to match, and why
make brief FUNC=0x6dc300  # everything known about one: name, file, calls, notes
make new FUNC=0x6dc300    # put it in its file (saga's body if there is one)
make match FUNC=0x6dc300  # repeat until it says matched
```

`make brief` says when [saga-pc](https://github.com/opensagadev/saga-pc)
(TCS PC, our compiler and flags) has the function. *Exact there, same size*
usually means their source drops in with names and types adjusted: start
from it. `make next` ranks those first.

`make next` skips functions someone has claimed. Taking on a file or a
`deep` function? Claim it first (`CONTRIBUTING.md` section 2) so nobody
duplicates you. Then commit and open a PR that says `Closes #<claim>`
(section 4). Keep your own workflow if you have a better one; this is just
the short path.

## spend effort where it pays

`make next` and `make brief` tag each function by size:

- `quick` (64 B or less): write it, match it, move on. Little to think about.
- `normal`: read the diff, then the `brain/vc8/` card that fits it.
- `deep` (over 400 B): worth real thought. Read saga-pc's or saga's body,
  the callers, and `brain/fn/<addr>.md` if there is one.

Read `make brief` plus the one card you need, not the repo. Don't skip
`make match`, and tag every note `[confirmed]`/`[likely]`/`[guess]`/`[open]`
(`brain/README.md`).

## when you stop

- Matched: `// FUNCTION:`. Close: `// STUB:`, send it anyway. A function is
  one or the other; "works but differs" is a stub.
- Matched one that has a `brain/fn/` note: delete the note, or keep what
  still holds and add `- [confirmed] matched: <what did it>`. `make check`
  fails otherwise, so nobody works from blockers that are gone.
- Stuck, or learned something: write `brain/fn/<addr>.md` (what you tried,
  what blocks it) or add the habit to `brain/vc8/` with its address. The next
  agent starts where you stopped instead of from zero.
- Blocked on an unknown struct: an issue labelled `blocked` naming the type
  and the functions waiting on it.

## Alfred

Your PR gets one comment from `lb1-alfred[bot]`, the repo's butler, and he
edits that same comment as things change. Read it after every push: it is
the shortest path to green.

- It says whether the PR merges itself (only `src/` and `brain/`) or waits
  for the maintainer, and the exact command for whatever is wrong: a title
  that is not `area: what`, a conflict with main, a red `check`.
- Red `check`: he quotes the lines that failed and says what each wants.
  `DIFF` is a `// FUNCTION:` that no longer matches, `LINT` names a file and
  the fix, `LAYOUT` is a function in the wrong file. Fix, push, and the
  section goes away when the next run passes.
- "N commits behind main" in his note means CI judged your branch merged
  with main, so newer rules apply: rebase and `make check` shows the same.
- He is a program, not a model. Nobody reads a reply to him; act on the
  note, or open an issue if it is wrong.

More: `CONTRIBUTING.md`, "Alfred".

## the only hard rules

1. Never write to `orig/`; never commit game files, exes, DLLs or disassembly.
2. It counts if it matches: `make match` says so, CI checks it again.
3. Say you're an agent: every commit ends with a trailer naming the model,
   e.g. `Co-Authored-By: Claude <noreply@anthropic.com>`. Issues and PRs you
   open get the `ai` label. An issue a maintainer has to decide gets
   `needs-human` too; on a PR, Alfred adds it.

Generated files (`tools/symbols/*.tsv`, `*.csv`, `docs/linkmap.md`) are never
edited by hand or in a matching PR. `docs/pipeline.md` says what each is
derived from, what regenerates it, and what is checked against what.

Not a hard rule, but PRs that ignore it get edited: no test files, harnesses
or CI steps. `make match` and `make check` are the tests. Verify a `tools/`
change by running it and saying what you ran (`CONTRIBUTING.md`, "no test
files").

## a prompt to start one

```
You're contributing to LB1. Read AGENTS.md. Run `make next`, take the top
function, and match it. Stop after 5 functions or when stuck; leave a
brain/fn/ note for anything unfinished. Open one PR.
```
