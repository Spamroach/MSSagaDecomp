#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_00651B9C;
extern s32 D_00651BA0;
extern s32 D_00651BA8[3];
extern s32 D_00651BB4;
extern s32 D_00651BB8;
extern s32 func_00570318(s32 no);
extern s32 TownNaibu_MsKyokaCostLevel(s16 no, s8 kind, s32 *cost);
/* code */
/* Recomputes the upgrade costs of unit no and makes the upgrade menu redraw. */
s32 KyokaMenu_Reflesh(s32 no)
{
    TownNaibu_MsKyokaCostLevel(no, D_00651BB8, D_00651BA8);
    D_00651BB4 = 24;
    if (func_00570318(no) >= D_00651BB4) {
        D_00651BB4 = -1;
    }
    D_00651BA0 = 3;
    D_00651B9C = 3;
    return 0;
}
