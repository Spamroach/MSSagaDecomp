#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_00626BB0[8];
extern s16 D_00626BC0[8];
extern s16 D_00626BD0[8];
/* code */
/* Advances the pending read cancels: issues cancels that the disc accepted, and drops the ones that have finished. */
void func_00534228(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if (D_00626BB0[i] != -1 && DISC_ReadCancel(D_00626BB0[i]) != -2) {
            D_00626BC0[i] = D_00626BB0[i];
            D_00626BB0[i] = -1;
        }
        if (D_00626BC0[i] != -1) {
            if ((s16)DISC_CancelChk(D_00626BC0[i]) != 0) {
                D_00626BC0[i] = -1;
            }
        }
    }
}
