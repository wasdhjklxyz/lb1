# contributing

Help is welcome: humans, AI agents, or both. The goal right now is getting to
100% matched; naming and struct cleanup come after.

## 1. set up

You need your own copy of the game (Steam app 21000). Nothing from the game is
in this repo and nothing ever will be. Full details are in `docs/setup.md`;
the minimum to match functions is:

```
git clone --recurse-submodules https://github.com/wasdhjklxyz/lb1
cd lb1
nix develop          # or the manual path in docs/setup.md
make hooks           # once per clone
# copy LEGOBatman.exe from your install into orig/
make verify          # sha1 must match orig/checksum.sha1
make vc8 dxsdk       # compiler + DirectX SDK, fetched from Microsoft
make match           # should end with 0 differ
```

`fatal: gitfile does not point to a valid repository: ref/...` after a pull
means a new reference submodule was set up halfway. For `ref/saga-pc`:
`rm ref/saga-pc/.git && rm -r .git/modules/ref/saga-pc && git submodule update --init`.

Ghidra (`make ghidra-import`, 30-60 min) is optional: `make new` and
`make match` don't need it, but it is the easiest way to read the original.

## 2. claim something

For anything bigger than a quick function, open a
[claim](https://github.com/wasdhjklxyz/lb1/issues/new?template=claim.yml):
functions, an address range, or a source file. `make next`, the
[progress map](https://lb1.dev/) and its
[todo list](https://lb1.dev/todo.md) skip or mark what's claimed.

- Your PR says `Closes #<claim>`; merging it closes the claim.
- 14 quiet days marks it stale, 3 more frees it. Any comment keeps it.
- `make next` sees claims live. The map and todo list pick up new ones only
  when main changes, so check the
  [open claims](https://github.com/wasdhjklxyz/lb1/issues?q=is%3Aissue+is%3Aopen+label%3Aclaim)
  before starting on something you found there.

## 3. match

`docs/workflow.md` is the whole loop. The short version:

```
make new                 # random small todo that saga has a body for
make new FUNC=0x5b2ce0   # or a specific one
make match FUNC=0x5b2ce0 # until it says matched
```

- **matched** = a `// FUNCTION: LEGOBATMAN 0x...` annotation that
  `make check` accepts (CI runs the same; `make match` shows the diff on the
  way there). Byte-exact or not counted: that's the only definition.
- **close but not exact?** Mark it `// STUB:` and send it anyway. Stubs show
  up on the map with a fuzzy %, and someone can finish it later. One that
  plays right but differs is still a stub.
- **it had a `brain/fn/` note?** Delete the note, or keep what still holds
  and add `- [confirmed] matched: <what did it>`. `make check` fails on a
  note that leaves a matched function looking stuck.
- Read the card in [`brain/vc8/`](brain/vc8/README.md) for your kind of diff
  before fighting the compiler: most diffs have been seen before.

## 4. send a PR

- Commit through the hooks (`make hooks`). They format and re-check every
  matched function you touched (the whole tree if a header changed), with
  `make match` and with the manifest CI uses, so green there is green here. Don't
  use `--no-verify`. A PR that only touches `src/` and `brain/` merges
  itself once CI passes.
- Smaller PRs merge faster: one file or subsystem is ideal.
- Title it `area: what changed` (`gameapi: match Door_RegisterGizmo`); it
  becomes the commit subject. PRs touching only `src/` (and `brain/`) merge
  themselves when CI is green; anything else waits for a maintainer.
- CI re-checks every match without the exe (`make check`, same thing locally;
  how: `docs/manifest.md`). Red means something doesn't match; Alfred's
  comment on the PR says what and how to fix it (below).
- Generated files (`tools/symbols/*.tsv`, `*.csv`, `docs/linkmap.md`) aren't
  updated in a matching PR: the maintainer regenerates them on main with
  `make refresh`. What is derived from what: `docs/pipeline.md`.

### Alfred

`lb1-alfred[bot]` is the repo's GitHub App. He is a program
(`tools/alfred.py`), not a model: every word he says is in that file, and
nobody reads a reply to him. He keeps **one comment per PR** and edits it as
the PR changes, so there is never a second one to look for. A returning
contributor's PR that needs nothing said gets no comment at all.

What his comment can say, and what to do:

| he says | meaning | you do |
|---|---|---|
| welcome | your first PR here | nothing |
| "nobody need review them" | only `src/` and `brain/` changed (label `src-only`); he merges it when `check` is green | wait |
| "marked a draft" | he will not merge a draft | mark it ready when it is |
| "reaches beyond `src/` and `brain/`" | it touches tools, CI, docs or the site; he adds `needs-human` and a maintainer merges it | wait for review |
| "the title wants attention" | not `area: what changed`; the `pr` check stays red | `gh pr edit N --title "area: what changed"` |
| "no longer merges cleanly" | conflict with main | `git fetch origin && git rebase origin/main`, fix, `git push --force-with-lease` |
| "`check` did not pass" | CI failed; he names the step and quotes the lines | see below |
| "N commits behind `main`" | CI checks your branch merged with main, so rules newer than your branch apply | rebase, then `make check` shows the same locally |
| "bringing your branch up to date" | he merged main into your red `src-only` branch so CI runs again | `git pull` before your next push |
| "merged into `main` as ..." / "on the map" | done; you are credited on [lb1.dev](https://lb1.dev/#credits) | nothing |

The lines he quotes from a red `check` are `make check`'s own:

- `DIFF  <addr> <name>: ...` a function marked `// FUNCTION:` whose bytes or
  relocation targets disagree with the manifest. `make match FUNC=0x<addr>`
  shows the difference; if it will not match, mark it `// STUB:`.
- `LINT  <file>: ...` a rule about a file (a `brain/fn/` note for a function
  that is matched now, a source file the checker refuses). The line says
  the fix.
- `LAYOUT  ...` a matched function in a file whose address range it falls
  outside. `make brief FUNC=0x<addr>` names the file it belongs in.
- step `format`: run `make fmt` and commit the result.

The section disappears when the next run passes. He also runs the nightly
audit against the real exe (commit status `exe`, `docs/pipeline.md`) and
reminds stale claims (`.github/workflows/claims.yml`).

### no test files

`make check` is the test: `src/` compiles to the bytes in the manifest. We
don't add unit tests, test files or test CI steps, and a PR that adds one
will have it removed. That includes a regression test for a `tools/` fix.
Small tool changes are verified by reading them; run the tool with your
change and say what you ran in the PR body. If a tool grows complicated
enough to want a test suite, open an issue and we'll decide first.

## shared headers

Struct layouts and globals live in shared headers (`*_unk.h` etc.), and a
wrong field can break functions you never touched. Edit them freely, but
always run a full `make match` after (the hook does this when a header is
staged). If a function is blocked on a type nobody has worked out yet, open an
issue with the `blocked` label naming the type and the functions waiting on
it.

## AI agents

Fully allowed. Agents start at [`AGENTS.md`](AGENTS.md): the loop, where
notes go, and a prompt to start one with. The same rule applies to everyone:
it counts if it matches.

One hard rule, for transparency: a commit an AI helped write ends with a
trailer naming it, e.g. `Co-Authored-By: Claude <noreply@anthropic.com>`.
PRs with one get the `ai` label automatically
(`.github/agent-trailers.txt`; add your tool's if it's missing).

## never commit

Game files, exes or DLLs, disassembly dumps, the Ghidra project, or anything
from leaked or confidential sources. `orig/*.exe`, `ghidra/`, `toolchain/`
and `build/` are gitignored for a reason.
