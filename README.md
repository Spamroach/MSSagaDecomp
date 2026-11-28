# MS Saga Recomp

The goal is a native Windows PC port of *MS Saga: A New Dawn*, based on the US PlayStation 2 release (SLUS-212.70), with keyboard, mouse, and gamepad support.

The port is in development. The static recompilation work translates the PS2 executable and its loadable game modules (overlays) into code that can run on a PC. Alongside it, the decompilation work recovers readable C source and checks individual routines against the original PS2 machine code. The long-term aim is to build the recovered source natively.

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
