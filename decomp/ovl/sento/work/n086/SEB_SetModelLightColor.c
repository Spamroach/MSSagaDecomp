#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the color of the battle models' light (light 2). */
void SEB_SetModelLightColor(u8 r, u8 g, u8 b, u8 a)
{
    B3dLightSlot *light;

    light = B3D_GetLight(2);
    light->unk18 = r;
    light->unk19 = g;
    light->unk1A = b;
    light->unk1B = a;
}
