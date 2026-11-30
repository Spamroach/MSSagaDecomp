#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Swaps which of an enemy MS's two weapon nodes (0x64/0x65) is shown, via material alpha. */
void SEF_WeaponChangeEnemyMS(u8 unit, u16 second)
{
    u8 color[4];
    s32 hideNode;
    s32 showNode;

    if (!second) {
        hideNode = 0x65;
        showNode = 0x64;
    } else {
        hideNode = 0x64;
        showNode = 0x65;
    }
    color[3] = 0xFF;
    B3D_ModelSetMaterialColorInFrame((s32)color, 8, SES_GetModelID(unit), hideNode);
    color[0] = 0xFF;
    color[1] = 0;
    color[2] = 0;
    color[3] = 0;
    B3D_ModelSetMaterialColorInFrame((s32)color, 0xF, SES_GetModelID(unit), showNode);
}
