# MS Saga Recomp

This project is recovering readable C source for the US PlayStation 2 release of *MS Saga: A New Dawn* (SLUS-212.70). The long-term goal is to build a native Windows PC port directly from that source, with keyboard, mouse, and gamepad controls.

## Decompilation progress

Counts at [ef554eb](https://github.com/Spamroach/MSSagaRecomp/tree/ef554eb), the last fully verified state (2026-11-29). They cover the game-code segment of the main executable and all eight overlays the retail game loads. Every counted function is merged into its module's C source, and the whole module compiles back to the PS2 original byte for byte ([matching checker](decomp/tools/check.py), [progress table](decomp/PROGRESS.md)). Each function counts once per module, even when several modules share its code.

| Module | Total functions | Verified C | Left | Code bytes done |
| --- | ---: | ---: | ---: | ---: |
| [Main executable](decomp/src/game.c) | 706 | 693 | 13 | 99.0% |
| [title](decomp/ovl/title/src/) | 279 | 279 | 0 | 100% |
| [staff](decomp/ovl/staff/src/) | 53 | 53 | 0 | 100% |
| [emov](decomp/ovl/emov/src/) | 142 | 142 | 0 | 100% |
| [sub](decomp/ovl/sub/src/) | 585 | 585 | 0 | 100% |
| [sento](decomp/ovl/sento/src/) (battle) | 896 | 615 | 281 | 63.5% |
| [bmap](decomp/ovl/bmap/src/) | 1,216 | 1,111 | 105 | 75.0% |
| [fmap](decomp/ovl/fmap/src/) | 1,034 | 663 | 371 | 54.8% |
| [tmap](decomp/ovl/tmap/src/) | 1,243 | 874 | 369 | 61.5% |
| **Total** | **6,154** | **5,015** | **1,139** | **72.3%** |

Counts include each overlay's libgcc and SDK objects. The main executable's 13 left are crt startup, six handwritten-assembly routines and one function still being matched. Most of what is left in `fmap` and `tmap` repeats `bmap` code and is filled in automatically as `bmap` completes ([port tool](decomp/tools/port.py)). More functions are already decompiled as staging files under `decomp/ovl/*/work/` and are waiting to be merged and verified.

Claude does the decompilation in scheduled multi-agent runs ([runbook](decomp/SCHEDULE.md)); `sento` is the current focus, then `bmap`, `tmap` and `fmap`.

- **Title screen.** The last 34 routines in the title module have been matched. A match means the recovered C compiles to the same machine code as the original routine with the PS2 toolchain. [Title module source](decomp/ovl/title/src/)
- **Main executable.** Recovered functions sit in their original order alongside assembly placeholders for unfinished routines. The font-loading code is one example where you can follow the original task setup in C. [Main game source](decomp/src/game.c)
- **Menus and character data.** The shared menu module includes recovered routines for character status, combat stats, experience awards, and menu panels. Source recovery also spans the map and battle modules. [Shared menu source](decomp/ovl/sub/src/sub.c) · [Game modules](decomp/ovl/)

## From recovered source to a playable PC port

1. Recover the remaining game routines and verify them against the PS2 release. As structures and function signatures become clear, use them to make the C easier to follow.
2. Build the recovered game logic with a Windows compiler. Replace dependencies on PS2 memory addresses, hardware, and libraries with PC implementations for rendering, audio and video, input, file access, and saves.
3. Connect keyboard, mouse, and gamepad input to the game's actions. Test menu navigation, exploration, and battles with each planned control scheme.
4. Verify a full playthrough of the native build, including area transitions, cutscenes, and saving and resuming after a restart. Compare behavior and timing with the PS2 release.

## Working with the source

Start with the [decompilation guide](decomp/README.md) for the compiler setup and the commands to check a routine or verify a merged source file. The [shared headers](decomp/include/) define types used across the game, and the [symbol list](analysis/main_symbols.txt) maps known names to addresses in the original executable.
