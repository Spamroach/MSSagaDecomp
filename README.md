# MS Saga Recomp

This project is recovering readable C source for the US PlayStation 2 release of *MS Saga: A New Dawn* (SLUS-212.70). The long-term goal is to build a native Windows PC port directly from that source, with keyboard, mouse, and gamepad controls.

## Decompilation progress

Function counts at [c04939da](https://github.com/Spamroach/MSSagaRecomp/tree/c04939da) cover the game-code segment of the main executable and all eight overlays used by the retail game. Each function counts once per module, even when several modules share its code.

| Module | Total functions | Readable C | Verified matches | Left to recover | Left to verify |
| --- | ---: | ---: | ---: | ---: | ---: |
| [Main executable](decomp/src/game.c) | 706 | 693 | 693 | 13 | 13 |
| [title](decomp/ovl/title/src/) | 279 | 279 | 279 | 0 | 0 |
| [staff](decomp/ovl/staff/src/) | 53 | 53 | 53 | 0 | 0 |
| [bmap](decomp/ovl/bmap/src/) | 1,216 | 1,178 | 1,178 | 38 | 38 |
| [fmap](decomp/ovl/fmap/src/) | 1,034 | 95 | 71 | 939 | 963 |
| [sento](decomp/ovl/sento/src/) | 896 | 530 | 472 | 366 | 424 |
| [sub](decomp/ovl/sub/src/) | 585 | 585 | 585 | 0 | 0 |
| [tmap](decomp/ovl/tmap/src/) | 1,243 | 207 | 170 | 1,036 | 1,073 |
| [emov](decomp/ovl/emov/src/) | 142 | 142 | 142 | 0 | 0 |
| **Total** | **6,154** | **3,762** | **3,643** | **2,392** | **2,511** |

**Readable C** includes merged definitions and committed staging files with a C implementation. **Verified matches** is the subset that passed the project's byte-for-byte check against the PS2 original, either in the merged module or as a standalone staging file. **Left to recover** counts functions still missing a C implementation. **Left to verify** counts all functions still missing a verified match, including those left to recover. See the [matching checker](decomp/tools/check.py).

The combined `bmap` build matches 1,106 functions. Another 72 match when compiled individually, leaving 38 functions to verify. All 585 `sub` functions and all 53 `staff` functions match the retail binary.

Codex is working on `bmap` while Claude works on `sento`. Once all 1,216 `bmap` routines match in the combined build, Codex will claim `fmap`.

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
