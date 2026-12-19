# plan

How this decompilation is approached and what "done" means. `docs/recon.md`
has the findings, `docs/toolchain.md` the tooling, `docs/setup.md` the
environment.

## recon (done)

- Packed? Steam builds get a SteamStub wrapper; `steamless` strips it.
- Rich header in the PE gives the exact MSVC build numbers that compiled and
  linked it.
- RTTI? C++ from 2008, so expected: type descriptors give class names,
  vtables give hierarchies for free.
- Debug/assert strings with source paths leak the original directory layout.
- Import table lists external libs. Statically linked libs get identified
  via Ghidra FunctionID (or IDA FLIRT) and excluded from the work.

## toolchain and compare harness (done)

The matching `cl.exe` runs on Linux under wibo (`make vc8`), and
`make match` compiles every annotated function and diffs its bytes against
the original (`docs/workflow.md`). CI has no exe, so it checks the same
thing against hashes of the original (`make check`, `docs/manifest.md`);
`docs/pipeline.md` says which file is derived from what. `objdiff` + the
Ghidra delinker remain available for object-level diffs.
https://decomp.me has `msvc8.0p` for scratch-matching.

## where to start in the binary

Leaf functions first: tiny, no calls out, math / containers / string utils.
Learn the compiler's codegen habits on things with one obvious answer. Then
walk up: constructors (vtables tell the classes), then subsystems. The first
hundred functions are slow; then pattern recognition kicks in.

## definition of done

Matched bytes / total non-library bytes. Not function count. A function is
in exactly one bucket: matched (`// FUNCTION:`, byte-exact, the only one
that counts), stub (`// STUB:`, compiles but isn't exact), todo, or library
(excluded). `tools/progress.py` computes the number from the annotations;
https://lb1.dev shows it.

## testing

For a matching decomp, the match *is* the test: identical bytes, identical
behavior. The final test is a full rebuild diffing clean.

There is no "behaviourally right" bucket. A stub that plays fine is still a
stub: nothing here can check that claim, and the goal is the bytes. An idea
for sanity-checking a stub, never built: function replacement. Inject a DLL
into the original game (a proxy `dinput8.dll` would do, see
`docs/toolchain.md`), detour one original function to the reimplementation,
play. If you try it, say what you saw in the stub's `brain/fn/` note.

## long-term ideas

Not goals, just where a finished decomp could go:

- Native Linux build: `nu2api`'s `pc/` layer is the platform boundary;
  replace Win32/D3D9 behind it. The macOS port proves the engine survives it.
- Online co-op (the game only has local co-op).
