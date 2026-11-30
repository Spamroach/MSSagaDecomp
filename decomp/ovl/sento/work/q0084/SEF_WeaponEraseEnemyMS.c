#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Hides the currently shown weapon node of an enemy MS by clearing its material alpha. */
void SEF_WeaponEraseEnemyMS(u8 unit, u16 second)
{
    u8 color[4];
    s32 node;

    node = !second ? 0x65 : 0x64;
    color[3] = 0;
    B3D_ModelSetMaterialColorInFrame((s32)color, 8, SES_GetModelID(unit), node);
}
