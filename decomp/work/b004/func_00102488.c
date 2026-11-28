#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Steps a grid position (x, y) one cell in direction dir (1:+x, 2:+y, 3:-x, 4:-y). */
void func_00102488(s32 *x, s32 *y, s32 dir)
{
    switch (dir) {
    case 1:
        *x += 1;
        break;
    case 2:
        *y += 1;
        break;
    case 3:
        *x -= 1;
        break;
    case 4:
        *y -= 1;
        break;
    }
}
