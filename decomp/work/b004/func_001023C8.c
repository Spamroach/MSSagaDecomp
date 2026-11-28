#include "common.h"
#include "game_decls.h"
/* decls */
extern s8 D_003C9B40[][9];
extern s8 D_003C9B80[][9];
/* code */
/* ORs flags into the wall byte on side dir (1..4) of grid cell (x, y). */
void func_001023C8(s32 x, s32 y, s32 dir, s32 flags)
{
    switch (dir) {
    case 1:
        D_003C9B40[y][x] |= flags;
        break;
    case 2:
        D_003C9B80[y][x] |= flags;
        break;
    case 3:
        D_003C9B40[y][x - 1] |= flags;
        break;
    case 4:
        D_003C9B80[y - 1][x] |= flags;
        break;
    }
}
