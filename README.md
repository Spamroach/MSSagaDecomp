# MS Saga Recomp

This project is recovering readable C source for the US PlayStation 2 release of *MS Saga: A New Dawn* (SLUS-212.70). The long-term goal is to build a native Windows PC port directly from that source, with keyboard, mouse, and gamepad controls.

## Decompilation progress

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
