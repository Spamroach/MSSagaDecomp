#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterDef { B3dRGBA colors[4]; u8 blend; u8 pad11[3]; } EsefLFilterDef;
typedef struct EsefLFilterSetting { B3dRGBA colors[4]; s32 active; u8 pad14[0xC]; u8 mode; u8 blend; s16 unk22; } EsefLFilterSetting;
/* code */
/* Installs a light filter definition (four corner colours and blend flag) as the battle light filter. */
void func_0057FF00(EsefLFilterDef *def)
{
    EsefLFilterSetting setting;
    s32 i;

    memset(&setting, 0, sizeof(setting));
    for (i = 0; i < 4; i++) {
        setting.colors[i] = def->colors[i];
    }
    setting.active = 1;
    setting.mode = 2;
    setting.blend = def->blend;
    setting.unk22 = 0;
    SWEF_SetLFilterForBattle((SwefLFilter *)&setting);
}
