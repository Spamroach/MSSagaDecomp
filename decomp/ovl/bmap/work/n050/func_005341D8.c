#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_00626BB0[8];
extern s16 D_00626BC0[8];
extern s16 D_00626BD0[8];
/* code */
/* Clears the table of pending read cancels. */
void func_005341D8(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        D_00626BB0[i] = -1;
        D_00626BC0[i] = -1;
    }
}
