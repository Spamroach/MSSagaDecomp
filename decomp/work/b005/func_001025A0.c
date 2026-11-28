#include "common.h"
#include "game_decls.h"
/* decls */
extern s8 D_003C9B40[][9];
extern s8 D_003C9B80[][9];
extern s8 D_003C9CA0;
extern s8 D_003C9CA1;
/* code */
/* Returns the wall/edge byte next to grid cell (x, y) in direction dir (1-4), -2 off the grid, -3 bad dir. */
s32 func_001025A0(s32 x, s32 y, s32 dir)
{
    switch (dir) {
    case 1:
        if (x <= D_003C9CA0 - 1) {
            return D_003C9B40[y][x];
        } else {
            return -2;
        }
    case 2:
        if (y <= D_003C9CA1 - 1) {
            return D_003C9B80[y][x];
        } else {
            return -2;
        }
    case 3:
        if (x > 0) {
            return D_003C9B40[y][x - 1];
        } else {
            return -2;
        }
    case 4:
        if (y > 0) {
            return D_003C9B80[y - 1][x];
        } else {
            return -2;
        }
    }
    return -3;
}
