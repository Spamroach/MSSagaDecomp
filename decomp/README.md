# MS Saga: A New Dawn - matching decompilation

Goal: C source for the game's own code that the original compiler turns back into the original bytes.
Later the same source is meant to build natively for PC (instead of the static recompilation in `../recomp`).

- Target: `../disc_extracted/SLUS_212.70` (USA, sha1 `b23d39e5520047ca2a14c43d8f8ce36f1394764b`).
- Toolchain: **ee-gcc 2.95.3 SN BUILD 1.36 (SN Systems ProDG), `-O2 -G0`, assembled by SN's `Ps2EeAs`
  1.9.25** (`../external/decomp/compilers/ee-gcc2.95.3-136/`; both run natively on Windows). Identified by
  matching real functions byte for byte: older SN builds (2.95.2-273a/274, 2.95.3-107/114) place `$ra`
  differently, and the GNU `as.exe` next to cc1 leaves out the COP1 hazard nop the original has after every
  `mtc1` that feeds an FPU instruction (`Ps2EeAs` inserts it, as the original build did).
- Scope: the game's own code. The main executable's game code is `0x100000-0x12EEB8` (`src/game.c`,
  700 functions). The rest of the executable is library code (crt, SN DLL system, Sony SDK, RenderWare 3.6,
  CRI ADX/Sofdec) and stays assembly. The overlay modules (title, bmap/fmap/tmap, sento, sub, emov, staff)
  are game code too and come next.

## Layout
- `mssaga.yaml` - splat config. `config/symbol_addrs.txt` - known names (from the overlays' import tables).
- `asm/nonmatchings/game/NAME.s` - splat's asm of every function not decompiled yet (read these).
- `src/game.c` - the game code in original order: C functions plus `INCLUDE_ASM(...)` for the rest.
- `include/common.h` - types (`s8..u64`, `f32`, `u128`), `INCLUDE_ASM`. `include/game_decls.h` - shared
  declarations (types, prototypes, data) of the decompiled code; maintained by `tools/merge.py`.
- `work/` - staging files for functions being decompiled (one file per function).

## Tools (run from `decomp/`)
- `py -3 tools/check.py` - builds `src/game.c` and proves the whole game segment equals the original
  (relocations applied as the linker would). Prints `OK: n/706 functions decompiled and matching`.
- `py -3 tools/check.py --stage work/.../NAME.c [--diff]` - checks one staging file on its own:
  `NAME: MATCH` or `DIFF`. With `--diff`: left column = this build, right = the original, realigned after
  inserted/missing instructions; `!!` differs, `+` only in this build, `-` only in the original.
  Data the function owns (string literals, jump tables, float constants) is placed where the original code
  points and must match there too.
- Without `--diff`, a `DIFF` line also says how many instruction words differ in place (and both sizes when
  they differ): use that number as the score in scripted searches. `--stage X.c --dump` additionally keeps
  gcc's RTL dumps in `build/dump/<pid>/` (`.lreg`: reference counts and live lengths per pseudo; `.greg`:
  allocation order and the hard register each pseudo got; `.sched`/`.sched2`/`.loop` for ordering).
- `py -3 tools/permute.py [--module M] path/NAME.c [--time 600] [-j 8]` - runs decomp-permuter on a staging
  file that is close but not matching: it randomly rewrites the function (statement order, temporaries, types,
  expression shapes), compiles every variant with the real toolchain and keeps those whose disassembly is
  closer to the original. Improved variants land in `build/permuter/<module>_<NAME>/output-<score>-<n>/`
  (`diff.txt` shows what changed). The score counts changed instructions heavily and changed registers
  lightly; 0 means identical. Port the idea of the best variant into the staging file by hand and confirm
  with `check.py --stage`. Useful when a handful of instructions differ; start it early and let it run
  while you reason about the diff yourself. One permuter per function at a time.
- `py -3 tools/m2c.py NAME` - m2c first draft of a function (uses `include/game_decls.h` as context).
- `py -3 tools/merge.py work/.../NAME.c` (or `--all`) - moves matching staging files into `src/game.c` and
  their new declarations into `include/game_decls.h`, then re-checks the whole segment (reverts on failure).
- After re-running splat: `py -3 tools/postsplit.py` (converts splat's asm into the dialect `Ps2EeAs`
  accepts: macros expanded, no `.size`/`.end`, branches as `.word`; the copies live in `build/sn/`).
- `py -3 tools/trymerge.py work/bNNN/A.c work/bNNN/B.c ...` - tries the merge of these staging files on a
  private copy of `src/game.c` and `include/game_decls.h` and prints what merged and what was skipped (with
  the reason). Nothing shared is changed, so it is safe to run at any time.
- Scratch files (experiments, permutation scripts) go in `work/<batch>/scratch/`, never in a shared place.

## Staging file format
```c
#include "common.h"
#include "game_decls.h"
/* decls */
/* only declarations that are NOT already in include/game_decls.h */
extern s32 SYS_GetVsyncCnt(void);
extern s32 D_003C9B08;
/* code */
/* One-line description of what the function does. */
void GAME_PlayTimeCountStart(void)
{
    ...
}
```
Rules:
- One function per file, named after the function (`work/<batch>/<NAME>.c`). Use the function's existing
  name (splat's `func_XXXXXXXX` or the real name from `config/symbol_addrs.txt`).
- Everything the function needs that is not in `include/game_decls.h` goes between `/* decls */` and
  `/* code */`. Do not edit `include/game_decls.h`, `src/game.c` or the tools; if an existing declaration
  is wrong, say so in your report instead.
- Unknown globals keep splat's names (`D_003C9B08`, `func_0010F178`); declare them with the type the code
  implies. Unknown struct fields are `unkXX` (hex offset), e.g. `s32 unk4;`, with `u8 pad[N]` for gaps.
  Give new struct types specific names (subsystem + role, e.g. `SwefWork`), never generic ones (`Work`).
- Prefer plain, readable C that a person would have written; use real names for locals and add a short
  comment per function. No inline asm, no `register` hacks unless nothing else matches.
- Functions in this unit may call each other; just declare the callee (`extern`), never define it twice.

## Matching tips for this compiler
- Declarations already in `include/game_decls.h` must not be repeated with a different type (the compile
  fails with "conflicting types"); if one is wrong for your function, report it instead.
- Long store sequences often need the original statement order or chained assignments; trying the
  permutations with a small script in `work/<batch>/scratch/` is a good use of time.
- `addiu $x, $zero, -1` vs `lui/ori 0xFFFF,0xFFFF`: the latter is an unsigned 32-bit constant
  (`0xFFFFFFFF` passed as `u32`).
- Register/scheduling differences usually come from statement order, chained assignments
  (`a = b = f();`), temporaries, or signedness/width of types (`u8` vs `s8`, `s16` loads are `lh`).
- `beql`/`bnel` (branch-likely) is normal gcc output for loops/ifs at -O2.
- `daddu $a, $b, $zero` is a register move; `sq`/`lq` save/restore 128-bit s-registers in the prologue.
- 64-bit `ld`/`sd` on data means a `s64`/`u64` (or a struct copy); `lq`/`sq` on data means `u128` or a
  16-byte struct copy.

## How a staging file is checked and merged
- `check.py --stage` compiles the file *in its merged form*: declarations that `include/game_decls.h`
  already has (same name) are dropped from the file; a declaration the file gives differently replaces the
  shared one in a private copy of the header (declarations are then ordered by dependency). So a staging
  file may repeat or refine shared declarations. Compiler messages name `build/stage_tmp/<pid>/...`.
- The exception: for a function that `src/game.c` already defines, its definition is the authority. A
  different `extern` prototype of it in a staging file is ignored (the real one is used), so write calls
  against the real prototype (see `include/game_decls.h`).
- `merge.py` (and `trymerge.py`) first tries each file with the shared declarations. If it only matches
  with its own version of a shared declaration (typically a struct where it knows more fields), that
  version replaces the shared one, but only if every function merged before still compiles and matches.
  So: refine shared structs by turning `pad`/`unk` fields into real ones and keep the existing field
  names and types that merged code uses; a struct that renames fields other functions use is rejected.
- Short loops: the R5900 short-loop padding of the original assembler is reproduced by
  `tools/shortloop.py` (run on gcc's output before `Ps2EeAs`), so loops need no special treatment.
- Types: `long` is 64 bits and `long long` is 128 bits with this compiler; `s64`/`u64` are `long`.

## Overlay modules (`--module NAME`)
The `title` and `emov` checks build the game routines with the SN compiler and their libgcc objects
with EE-GCC 2.9-991111 and its GNU assembler (`-O2 -G0`). Both overlays use the same startup code.
The title overlay also includes single- and double-precision software floating point and a 64-bit multiply.
The floating-point wrappers compile the [EE toolchain's fp-bit.c](https://github.com/SSXModding/ps2-ee-toolchain/blob/b595ded606227e93b8c4a447446c1d2ac093827d/ee/gcc/config/fp-bit.c)
with the settings from its `config/mips/t-r5900`. The checker verifies each linked object and the alignment
padding against the relocated overlay.
For a fresh checkout, unpack the [Windows compiler archive](https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111.tar.gz)
under `../external/decomp/compilers/ee-gcc2.9-991111/` (SHA-256
`9ebbb042eb1e5d33d772293c5e9286a54dbec29865a3d7fbb398c97436f33583`).

The bmap, fmap and tmap VU0 objects share `sdk/vu0.inc` and use the 991111-01 compiler revision. The later scheduling of floating-point divisions and their hazard nops affects the two matrix routines. Extract `ee-gcc2.9-991111-01-dtls13010.tar.gz` from the decomp.me compiler archive under `../external/decomp/compilers/ee-gcc2.9-991111-01-dtls13010/` (SHA-256 `3ab52a7ea962100f2a7df3e04d3e7a758aad669eb365251682e769b755d9d586`). On Windows, create the SDK compiler's Python environment once from `decomp/`:

```powershell
py -3.12 -m venv ../external/decomp/sdk-python
& ../external/decomp/sdk-python/Scripts/python.exe -m pip install qiling==1.4.6 unicorn==2.1.4
```

The checker preprocesses and assembles with the Windows EE tools above and runs the archived Linux compiler proper with Qiling. The regular `py -3 tools/check.py --module bmap` command checks the entire linked overlay, including the VU0 object.

Most of the game is in overlay modules (SN DLLs loaded at run time): `title`, `staff`, `emov`, `sub`,
`sento` (battle), `bmap`, `fmap`, `tmap`. Each one is its own small project under `ovl/NAME/`, and every
tool takes `--module NAME` (or the environment variable `MSSAGA_MODULE=NAME`); see `tools/module.py`.

| | main executable | overlay NAME |
|---|---|---|
| original image | `../disc_extracted/SLUS_212.70` | `../extracted/overlays/NAME@<base>.bin` (relocated at its load address) |
| source unit | `src/game.c` | `ovl/NAME/src/NAME.c` |
| shared header | `include/game_decls.h` | `ovl/NAME/include/NAME_decls.h` (includes `game_decls.h`) |
| splat asm | `asm/nonmatchings/game/` | `ovl/NAME/asm/nonmatchings/NAME/` |
| symbols | `config/` | `ovl/NAME/config/` (the module's exported names), then `config/` |
| staging files | `work/<batch>/` | `ovl/NAME/work/<batch>/` |
| batch lists | - | `ovl/NAME/batches/<batch>.txt` |

- Examples: `py -3 tools/check.py --module title`, `py -3 tools/m2c.py --module title NAME`,
  `py -3 tools/check.py --module title --stage ovl/title/work/t003/NAME.c --diff`,
  `py -3 tools/trymerge.py --module title ovl/title/work/t003/*.c`.
- A staging file of an overlay starts with three includes:
  `#include "common.h"`, `#include "game_decls.h"`, `#include "NAME_decls.h"`.
- `include/game_decls.h` (the main executable's types, globals and prototypes, e.g. `Task`, `B3d*`, `FSF_*`,
  `SYS_*`) is read-only for overlays: use those declarations as they are. A declaration in an overlay staging
  file with a name that `game_decls.h` already has is ignored. If one does not fit, cast at the use.
- Functions and data of the main executable that have no declaration yet (`func_0010xxxx`, `D_003xxxxx`,
  library functions such as `memcpy`, `sprintf`, RenderWare `Rw*`/`Rp*`, `sce*`) are declared in the staging
  file like any other new name.
- A module's code ends with libgcc's soft-float routines (`__do_global_dtors`, `__pack_d`, `dpadd`, ...):
  library code, not decompiled. `jal func_0` (address 0) is a call to an unresolved import in dead code:
  declare `extern s32 func_0();` and call it.
- Set up a new module with `py -3 tools/ovl_setup.py NAME` (runs splat and `postsplit.py`).

## More matching tips (from the staff/title pilot)
- Call results: `return callee();` against a plain call followed by `return`, and a callee declared `void`
  against one returning `s32`, change register allocation in the caller. If the first value computed after
  a call lands in `$v1` instead of `$v0`, the callee is probably `void`. Check the callee's real definition
  (its staging file in a neighbouring batch, or the merged unit), not just your own `extern`.
- Parameter types matter to callers: `u16`/`s16`/`u8` parameters add masks or sign extensions at the call.
- Two adjacent constant stores that come out swapped: swap the two source statements, or chain them
  (`a = b = 0;`). For long store runs (2D prim setup) a small permutation script is the fastest way.
- `ldl/ldr` + `sdl/sdr` (or `lwl/lwr` + `swl/swr`) pairs are a struct assignment of a byte-aligned struct,
  or a local array/struct with an initializer (`s32 tbl[4] = {...};`, the initializer is the function's own
  rodata). m2c prints them as `M2C_ERROR(unknown instruction ...)`.
- The save-data block at a fixed address (e.g. `0x01FDD000`) is one big struct: gcc splits offsets of
  0x8000 and more into `(base + 0x8000 * n) + low part`, so several "bases" in the asm are one pointer.
- `x / 255` on an int is a real `div` with 0xFF in a register; stray `addiu reg, $zero, 0xFF` are CSE leftovers.
- A function that looks like its neighbours (`WIN_NormalDraw`, `WIN_ScrollDraw`, ...) usually shares a
  generic sibling: look through `batches/*.txt` for the name prefix and read the sibling's staging file.
- While a function's size still differs from the original, the `--diff` lines for references to its own
  strings/jump tables show nonsense immediates (the data cannot be placed yet). They fix themselves once
  the code lines up. A `.rodata+0x.. placed at ... differs` line with MATCH on the code means a string
  literal's bytes differ (often a `\n` that a shell heredoc turned into a real newline).
- Shift-JIS string literals: write bytes that are not plain ASCII as octal escapes, with the decoded text
  in a comment. Write source files with a file-writing tool, never through a shell heredoc.
- `check.py --stage` prints `OK`/`MISMATCH` as its last line and exits 0/1; a run takes about a second, so
  scripted searches over statement orders are practical (use a separate scratch file per worker).
- For hard register-allocation puzzles, run the compiler by hand with `-dl -dg` and read the `.lreg`/`.greg`
  dumps (reference counts, live ranges, allocation order).
- `tools/m2c.py` now handles `switch` functions (it reads the jump table from the image), and the overlay
  asm shows the main executable's real names (`B3D_Get2DDrawPrim`, `SYS_RgstTask`, ...).
