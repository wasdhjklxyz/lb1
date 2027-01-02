# LB1

<!-- progress -->
<img src="docs/badges/fuzzy.svg" alt="fuzzy match: 99.379%" width="194" height="28"> <img src="docs/badges/exact.svg" alt="exact match: 99.379%" width="194" height="28"> <img src="docs/badges/executable.svg" alt="whole exe match: 2.445%" width="218" height="28"> [![build](https://img.shields.io/github/actions/workflow/status/opensagadev/lb1/build.yml?branch=main&style=for-the-badge&label=build)](https://github.com/opensagadev/lb1/actions/workflows/build.yml)

<details>
<summary>What the numbers mean</summary>

- **Fuzzy match**: the share of the original's code and data, by size, that lines up with ours. A function or variable that differs counts for the part that is the same, one that is not written for nothing.
- **Exact match**: 4,675,093 of 4,704,306 bytes of code and data are in functions and variables that are the original's byte for byte, addresses included. One differing byte and the whole function or variable does not count. Code alone: 99.97%, data alone: 97.68%.
- **Whole exe match**: 184,798 of 7,557,088 bytes of the linked program are the same as the original's at the same place in the file. Only the four fields that say when it was linked are left out: the two time stamps, the checksum and the identity of the PDB file.
- **Functions**: 16,605 of 16,605 are exact. 1,460 of them are from the libraries that the original is linked with, such as the C runtime; 1,460 of those are exact.
- Not counted are the bytes that only align the next function or variable, and the tables that the linker makes.

</details>
<!-- /progress -->

LB1 is a matching decompilation of **LEGO® Batman™: The Videogame** (Windows,
2008): C and C++ source that the original compiler turns back into the exact
bytes of the original game code. It builds into an exe you can run. LB1 is part
of [opensaga](https://opensaga.dev/).

**[lb1.dev](https://lb1.dev)** ·
[Contributing](CONTRIBUTING.md) ·
[Documentation](docs/) ·
[opensaga](https://opensaga.dev/)

## Build and play

You need Linux and your own copy of the game from GOG. No game files
are distributed here.

```sh
git clone --recurse-submodules https://github.com/opensagadev/lb1
cd lb1
nix develop                        # or set up by hand: docs/setup.md
mkdir res/orig && cp "/path/to/LEGO Batman/LEGOBatman.exe" res/orig/
ln -s "/path/to/LEGO Batman" game  # the installed game, for its data
make play
```

| command | what it does |
|---|---|
| `make link` | links `src/` into `build/LEGOBatman.exe` |
| `make play` | builds the exe and runs it under wine, from `play/` |
| `make match` | compares every function with the original; should end with `0 differ` |
| `make proof` | before every commit: format, the lists in `config/`, and all checks |

`nix develop`, or the first build by hand, downloads the compiler and the DirectX SDK. The exe's code
comes from `src/` and Microsoft's and NVIDIA's libraries. Its art and some text are
read from your copy, so don't share an exe you built.

`nix build` and `nix run` do the same without a shell, once the nix store has your copy:
`nix-store --add-fixed sha256 res/orig/LEGOBatman.exe`.

Window size and running the original: [docs/setup.md](docs/setup.md).

## Status

- **Code:** every function of the game matches GOG's exe. Addresses the linker fills in are checked separately, as far as they
  can be ([docs/pipeline.md](docs/pipeline.md)).
- **The exe:** it starts and runs levels, but it is not finished: expect crashes.
- **Not yet:** the same file as the original, byte for byte. Data, order and
  link layout still differ ([#468](https://github.com/opensagadev/lb1/issues/468),
  [inventory](docs/mapping/exe-inventory.md)).

| | |
|---|---|
| Binary | `LEGOBatman.exe`, pinned by [`config/checksum.sha1`](config/checksum.sha1) |
| Compiler | Visual C++ 2005 SP1 (VC8), static CRT, no LTCG |
| Engine | TT's NuCore (`nu2api`) with the `gameapi` layer |

More on the binary: [docs/mapping/recon.md](docs/mapping/recon.md).

## Contributing

Help is welcome. The matching is done; what is left is turning it into good
source without losing a match:

- one definition per type ([#55](https://github.com/opensagadev/lb1/issues/55))
- one prototype per function ([#35](https://github.com/opensagadev/lb1/issues/35))
- one `.cpp` per original file ([#12](https://github.com/opensagadev/lb1/issues/12))
- the exe: fix its crashes, then make it the original byte for byte ([#468](https://github.com/opensagadev/lb1/issues/468))

[CONTRIBUTING.md](CONTRIBUTING.md) has the setup
and the workflow. Most of this repository
was written with AI coding agents, and their commits say so in a
`Co-Authored-By` trailer. Agents are welcome ([AGENTS.md](AGENTS.md)); everyone's
code is judged by the same check.

## Repository layout

| path | contents |
|---|---|
| `src/` | the decompiled source; `nu2api/`, `gameapi/` and `batman/` mirror TT's tree |
| `config/` | the address of every function and variable, and the hashes and lists the tools work with |
| `tools/` | matching, analysis and progress scripts |
| `docs/` | setup, toolchain and pipeline, and what is known about the [game](docs/game.md), its [types](docs/types.md) and single [functions](docs/functions/README.md) |
| `res/orig/` | where your own copy of the exe goes (ignored by git) |
| `site/` | everything of [lb1.dev](https://lb1.dev) |

## Related projects and credits

[saga](https://github.com/opensagadev/saga) and
[saga-pc](https://github.com/opensagadev/saga-pc) decompile *LEGO Star Wars: The
Complete Saga*, which is built from the same code tree. Much of the engine code
here started from theirs, and all three share
[decomp-tools](https://github.com/opensagadev/decomp-tools).

Contributors are listed on [lb1.dev](https://lb1.dev/#credits), other sources in
[docs/credits.md](docs/credits.md).

## License and legal

The source is distributed under the [GNU GPL v3](LICENSE).

This project is not affiliated with, endorsed by or sponsored by TT Games,
Warner Bros., DC or the LEGO Group. LEGO, Batman and other names are trademarks
of their owners. The original game remains the property of its owners, and you
need your own copy to use this project: no game files or binaries are
distributed. Of the data inside the game's exe, the shader text, the system font
and three small textures are here as source.
