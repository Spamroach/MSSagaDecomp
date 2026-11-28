#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s16 D_005ED020;
extern B3dRGBA D_0059E218[];
/* code */
/* Restores the background's ambient light (light 0) to the current background's default colour. */
void SEB_ResetBgLightColor(void)
{
    B3dLightSlot *light;

    light = B3D_GetLight(0);
    light->unk18 = D_0059E218[D_005ED020].r;
    light->unk19 = D_0059E218[D_005ED020].g;
    light->unk1A = D_0059E218[D_005ED020].b;
    light->unk1B = D_0059E218[D_005ED020].a;
}
