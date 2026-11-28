#include "common.h"
#include "game_decls.h"
/* decls */
extern s8 D_003C9B40[][9];
extern s8 D_003C9B80[][9];
extern s8 D_003C9CA0;
extern s8 D_003C9CA1;
/* code */
/* Returns 1 if any of the four walls around grid cell (x, y) is open (-1). */
s32 func_001022D0(s32 x, s32 y)
{
    if (x <= D_003C9CA0 - 1 && D_003C9B40[y][x] == -1) {
        return 1;
    }
    if (y <= D_003C9CA1 - 1 && D_003C9B80[y][x] == -1) {
        return 1;
    }
    if (x > 0 && D_003C9B40[y][x - 1] == -1) {
        return 1;
    }
    if (y > 0 && D_003C9B80[y - 1][x] == -1) {
        return 1;
    }
    return 0;
}
