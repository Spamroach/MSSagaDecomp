#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_00591C44;
extern s32 D_00651B44;
extern s32 D_00651B48;
extern s32 D_00651B5C;
extern s32 D_00651B60;
/* code */
/* Carries out the confirmed trade in the item list: adds (buy) or removes (sell) the chosen amount. */
s32 ItemList_Jiko(void)
{
    if (D_00591C44 == 3) {
        if (D_00651B44 == 0) {
            D_00651B60 += D_00651B48;
        } else {
            D_00651B60 -= D_00651B48;
        }
        D_00651B5C = 0;
        return 0;
    }
    return -1;
}
