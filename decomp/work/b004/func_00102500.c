#include "common.h"
#include "game_decls.h"
/* decls */
extern s8 D_003C9B40[][9];
extern s8 D_003C9B80[][9];
/* code */
/* Sets the wall byte on side dir (1..4) of grid cell (x, y). */
void func_00102500(s32 x, s32 y, s32 dir, s32 value)
{
    switch (dir) {
    case 1:
        D_003C9B40[y][x] = value;
        break;
    case 2:
        D_003C9B80[y][x] = value;
        break;
    case 3:
        D_003C9B40[y][x - 1] = value;
        break;
    case 4:
        D_003C9B80[y - 1][x] = value;
        break;
    }
}
