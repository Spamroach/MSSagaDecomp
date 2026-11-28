# MS Saga Recomp

The goal is a native Windows PC port of *MS Saga: A New Dawn*, based on the US PlayStation 2 release (SLUS-212.70), with keyboard, mouse, and gamepad support.

The port is in development. The static recompilation work translates the PS2 executable and its loadable game modules (overlays) into code that can run on a PC. Alongside it, the decompilation work recovers readable C source and checks individual routines against the original PS2 machine code. The long-term aim is to build the recovered source natively.

## Progress

### What works today

- **Boot and early gameplay.** The recompiled Windows executable reaches the title screen. Keyboard input works through the menus and name entry. After skipping the opening movie, the game loads the map and menu overlays and renders the story intro, including the first 3D cutscene.
- **Rendering.** Lighter scenes reach the 30 fps target. In a recorded test of the intro, the optimized build averaged about 23 fps across the measured 3D sequence and reached about 19–20 fps in the demanding tower shot. See the [runtime test notes](NOTES.md) for the route and measurements.
- **Source recovery.** All routines in the title overlay now have C versions that compile back to the original PS2 machine code. Recovery has also progressed in the shared menu module (`sub`). The [decompilation guide](decomp/README.md) explains how matches are checked.

### What still needs to happen

- **Verify a complete playthrough.** Extend testing beyond the intro to field exploration, battles, area transitions, and later story events. Check that a save can be loaded after restarting the port, and exercise keyboard, mouse, and gamepad controls throughout those sequences.
- **Finish movie playback and verify audio.** Implement the PS2 video decoding needed for Sofdec cutscenes so the opening movie can play. Check music, sound effects, and synchronization during longer sessions.
- **Sustain 30 fps in demanding scenes.** Profile slow shots like the tower sequence, improve geometry processing and rendering, and repeat the same route to check both frame rate and graphics.
- **Bring the recovered C code into the native build.** Continue recovering game logic from the main executable and remaining overlays, integrate it with the Windows runtime, and compare its behavior with the original game.

## Planned PC controls

The port aims to preserve the PS2 layout on a gamepad and let players use a keyboard and mouse alongside it. The current runtime patch defines editable keyboard and mouse bindings in `<exe name>_controls.ini` beside the executable. Selected defaults are shown below.

| PS2 input | Keyboard | Mouse |
| --- | --- | --- |
| D-pad | WASD or arrow keys | Scroll up or down for D-pad up or down |
| Cross | Enter or Space | Left click |
| Circle | Escape or Backspace | Right click |
| Triangle | V or F | Middle click |
| Square | Z or R | |
| L1 / R1 | Q / E | Back / Forward buttons |
| Right stick | IJKL | |
| Start / Select | P / Tab | |

The [PC controls patch](patches/ps2recomp-pc-controls-and-mods.patch) contains the full binding list and configuration options.

## What's in the repository

| Path | Contents |
| --- | --- |
| [recomp/](recomp/) | CMake build files, recompiler configuration, and Windows runtime integration for loading overlays, presenting frames, and tracing execution. |
| [decomp/](decomp/README.md) | Recovered C routines from the main executable and overlays, plus tools and instructions for checking byte-for-byte matches. |
| [tools/](tools/) | Scripts to extract the game's AFS archive, decompress assets, inspect executable symbols, and prepare overlays for recompilation. |
| [patches/](patches/) | Changes to PS2Recomp for this port, including PC input, rendering, and thread scheduling. |
| [analysis/](analysis/) | Symbol and function lists, executable section data, and findings from archive and compression analysis. |
| [NOTES.md](NOTES.md) | Technical notes on the disc layout, overlay format, recompilation process, and early boot tests. |
