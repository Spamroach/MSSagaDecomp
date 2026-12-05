# MS Saga for Windows

Open `build/Release/MSSagaLauncher.exe`, select the extracted US disc folder containing `SLUS_212.70` and `AFSLIST0.AFS`, then choose **Launch game**. The launcher detects the repository's `disc_extracted` folder automatically. Press Enter at the title prompt. Use Up and Down (or W and S) to highlight Load Game or New Game, then Enter, Space or X to confirm. New Game opens the character-name editor with Tristan selected as the default name. Load Game currently opens a status screen. Escape on the title closes the window.

## New Game

Use the arrow keys to highlight a character and Enter to write it at the name cursor. The hero name allows twelve characters. Use **[** and **]** to move the name cursor, **Backspace** to delete, and **Tab** to cycle uppercase, lowercase and symbols. Escape cancels to the title.

Press **F2**, or select **Enter** in the right-hand column, to finish. Select **Yes** to start the disc opening movie with stereo audio. Select **No** to keep editing. During playback, Enter or Escape skips the movie. Finishing or skipping the movie enters the G System 01 starting room with the confirmed pilot name and the starter GM. Move with **WASD** or the **arrow keys**, hold **Shift** to run, use **Q / E** to turn the chase camera, and press **Esc** to return to the title.

This build jumps directly to free movement in the starting room. The intervening scripted prologue and battle, doors to other rooms, NPC interactions, and persistent saves still require integration.

## Build and verify

Install Visual Studio with Desktop development with C++, a Windows SDK, and the Visual Studio CMake tools. The first configure downloads the pinned SDL3 and FFmpeg x64 development packages and checks their SHA-256 hashes. The preview needs a working Vulkan graphics driver.

From the repository root in PowerShell, run

```powershell
.\native\build.ps1
.\native\build\Release\MSSagaPC.exe --data .\disc_extracted --smoke
```

A successful smoke run presents the title prompt, exercises name editing and confirmation, decodes the opening video and audio through the end, checks arrival on the starting floor, moves the GM, rejects an off-mesh step, and checks both title choices. Add `--fonts` to run the earlier font viewer or its one-frame smoke test. In the viewer, Left and Right change pages and Tab switches fonts. For a portable build, keep the executables, staged DLLs, licenses and mods directory together under Release.

## Loose asset mods

Use **Open mods folder** in the launcher. The title loads the ten-image retail MRG from entry 25752. Override it with a decoded `mods/afs/25752.bin` that preserves the image order and sprite layouts. For the optional font viewer, place a decoded replacement at `mods/afs/00012.bin` for font_g16 or `mods/afs/00013.bin` for font_g22, then relaunch. Each asset lookup checks the five-digit AFS index first and falls back to the disc archive. The preview shows the active source for each font. To disable an override, move the file out of that folder. The runtime accepts `--mods <folder>` for testing another set.

To obtain an editable starting asset, run this from the repository root and copy the resulting font_g16.bin into the override location under its numeric name.

```powershell
py -3 tools/afs_extract.py disc_extracted/AFSLIST0.AFS native/build/font-sample --index 12 --decompress
```

## Port status

The Windows target uses MSVC x64, Win32 for the launcher and SDL3 for the render loop and keyboard events. The native asset reader implements the SD0 slide decoder from the recovered game code and converts the indexed font pages to RGBA textures. The target builds independently of the PS2 compiler and the static-recompilation project.

The title target compiles the interactive switch arms, sprite setup and blink routine from the merged title overlay in `decomp/ovl/title/src/title.c`. The Windows adapter supplies input, fade timing and Vulkan texture draws, including the 4:3 display transform. It starts directly at the title prompt and returns there at the attract-movie boundary. New Game compiles the recovered input branch of func_0051E168, reads the retail keyboard tables, background, portrait and font, and streams opening entry 25753 directly from the AFS. A raw Sofdec override can be placed at `mods/afs/25753.bin`. The New Game script e000101scr transfers to map 0x1D1 at marker 0x1292. The bmap area table resolves that destination to dungeon 18, area 3. The native field loader reads dn18a03a (AFS 18412), including its RenderWare world, texture dictionary, ground triangles, spawn placement and idle/walk/run animations. It assembles the GM from the retail modular parts and shared skeleton. Movement uses the recovered FMAP_getHoukouKeyVector, triangle containment and plane-height routines. The Windows field renderer rasterizes textured geometry and depth on the CPU, then presents the frame through SDL/Vulkan.
