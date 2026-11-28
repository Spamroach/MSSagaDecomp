#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Sets the colour of the background's ambient light (light 0). */
void SEB_SetBgLightColor(u8 r, u8 g, u8 b, u8 a)
{
    B3dLightSlot *light;

    light = B3D_GetLight(0);
    light->unk18 = r;
    light->unk19 = g;
    light->unk1A = b;
    light->unk1B = a;
}
