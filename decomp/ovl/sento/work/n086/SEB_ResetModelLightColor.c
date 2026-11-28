#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SebBgLightDef { B3dRGBA lightColor; f32 pos[3]; f32 quat[4]; B3dRGBA fillColor; } SebBgLightDef;
extern s16 D_005ED020;
extern SebBgLightDef D_0059E2F8[];
/* code */
/* Restores the battle models' light (light 2) to the current background's fill color. */
void SEB_ResetModelLightColor(void)
{
    B3dLightSlot *light;

    light = B3D_GetLight(2);
    light->unk18 = D_0059E2F8[D_005ED020].fillColor.r;
    light->unk19 = D_0059E2F8[D_005ED020].fillColor.g;
    light->unk1A = D_0059E2F8[D_005ED020].fillColor.b;
    light->unk1B = D_0059E2F8[D_005ED020].fillColor.a;
}
