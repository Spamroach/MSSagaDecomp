# MS Saga: A New Dawn decompilation

A matching decompilation of the US PlayStation 2 release of *MS Saga: A New Dawn* (SLUS-212.70): hand-written, readable C source for the game's code that the original compiler (SN Systems ee-gcc 2.95.3) turns back into the original machine code, byte for byte. Every function counted below is checked against the retail binary.

The long-term goal is a native PC port built from this source, with keyboard, mouse and gamepad controls. Porting starts once everything that can be matched has been matched.

No game data is included. You need your own copy of the disc to verify the source against it.

## Decompilation progress

Counts at the last fully verified state (2026-12-05, with bmap reverified on 2026-12-06, see the commit that last changed this table). They cover the game-code segment of the main executable and all eight overlays the retail game loads. Every counted function is merged into its module's C source, and the whole module compiles back to the PS2 original byte for byte ([matching checker](decomp/tools/check.py), [progress table](decomp/PROGRESS.md)). Each function counts once per module, even when several modules share its code.

| Module | Total functions | Verified C | Left | Code bytes done |
| --- | ---: | ---: | ---: | ---: |
| [Main executable](decomp/src/game.c) | 706 | 693 | 13 | 99.0% |
| [title](decomp/ovl/title/src/) | 279 | 279 | 0 | 100% |
| [staff](decomp/ovl/staff/src/) | 53 | 53 | 0 | 100% |
| [emov](decomp/ovl/emov/src/) | 142 | 142 | 0 | 100% |
| [sub](decomp/ovl/sub/src/) | 585 | 585 | 0 | 100% |
| [sento](decomp/ovl/sento/src/) (battle) | 896 | 895 | 1 | 99.6% |
| [bmap](decomp/ovl/bmap/src/) | 1,216 | 1,208 | 8 | 98.5% |
| [fmap](decomp/ovl/fmap/src/) | 1,034 | 765 | 269 | 70.3% |
| [tmap](decomp/ovl/tmap/src/) | 1,243 | 980 | 263 | 74.2% |
| **Total** | **6,154** | **5,600** | **554** | **89.6%** |

Counts include each overlay's libgcc and SDK objects. The main executable's 13 left are crt startup, six handwritten-assembly routines and one function kept as non-matching C. Most of what is left in `fmap` and `tmap` repeats `bmap` code and is filled in automatically as `bmap` completes ([port tool](decomp/tools/port.py)). More functions are already decompiled as staging files under `decomp/ovl/*/work/` and are waiting to be merged and verified.

Matching is the default, but it does not hold up the port: a function that still differs after a dedicated hard attempt is kept as readable C that does not match byte for byte ([list](decomp/config/nonmatching.txt), sources under `decomp/ovl/*/nonmatching/`). Those are never counted as verified; the table above counts matching functions only.

Claude does the decompilation in scheduled multi-agent runs ([runbook](decomp/SCHEDULE.md)); `sento` (battle) is done apart from one function kept as non-matching C; `bmap`, `tmap` and `fmap` are next.

- **Title screen.** The last 34 routines in the title module have been matched. A match means the recovered C compiles to the same machine code as the original routine with the PS2 toolchain. [Title module source](decomp/ovl/title/src/)
- **Main executable.** Recovered functions sit in their original order alongside assembly placeholders for unfinished routines. The font-loading code is one example where you can follow the original task setup in C. [Main game source](decomp/src/game.c)
- **Menus and character data.** The shared menu module includes recovered routines for character status, combat stats, experience awards, and menu panels. Source recovery also spans the map and battle modules. [Shared menu source](decomp/ovl/sub/src/sub.c) · [Game modules](decomp/ovl/)

## From recovered source to a playable PC port

1. Recover the remaining game routines and verify them against the PS2 release. As structures and function signatures become clear, use them to make the C easier to follow.
2. Build the recovered game logic with a Windows compiler. Replace dependencies on PS2 memory addresses, hardware, and libraries with PC implementations for rendering, audio and video, input, file access, and saves.
3. Connect keyboard, mouse, and gamepad input to the game's actions. Test menu navigation, exploration, and battles with each planned control scheme.
4. Verify a full playthrough of the native build, including area transitions, cutscenes, and saving and resuming after a restart. Compare behavior and timing with the PS2 release.

## Repository layout

- [`decomp/`](decomp/) - the decompilation: C sources for the main executable (`decomp/src/`) and the eight overlay modules (`decomp/ovl/*/src/`), shared headers, and the tools that verify and merge them.
- [`tools/`](tools/), [`analysis/`](analysis/), [`patches/`](patches/) - disc extraction and decompression scripts, symbol lists and analysis notes from earlier reverse-engineering work. The decompilation uses the symbol list and some of the scripts.

The native PC port will be a separate project built from this source once the decompilation is finished.

## Working with the source

Start with the [decompilation guide](decomp/README.md) for the compiler setup and the commands to check a routine or verify a merged source file. The [shared headers](decomp/include/) define types used across the game, and the [symbol list](analysis/main_symbols.txt) maps known names to addresses in the original executable.

## Licence

The project's own work (tools, scripts, build setup, notes and documentation) is released under the [MIT License](LICENSE).

*MS Saga: A New Dawn* and its code, characters and assets belong to their respective owners. The C sources under `decomp/src/` and `decomp/ovl/` are a reconstruction of the game's code, published for preservation, study and interoperability; the MIT License does not grant any rights to the game itself. This repository contains no game data, and you need your own copy of the disc to build or verify anything.

The floating-point and startup sources in `decomp/libgcc/` come from GCC and keep their own licence (see [`decomp/libgcc/COPYING`](decomp/libgcc/COPYING)).
