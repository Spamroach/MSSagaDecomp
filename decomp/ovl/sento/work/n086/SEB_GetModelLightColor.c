#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SebLightColor { u64 r : 8; u64 g : 8; u64 b : 8; u64 a : 8; } SebLightColor;
/* code */
/* Returns the current color of the battle models' light (light 2). */
SebLightColor SEB_GetModelLightColor(void)
{
    B3dLightSlot *light;
    SebLightColor color;

    light = B3D_GetLight(2);
    color.r = light->unk18;
    color.g = light->unk19;
    color.b = light->unk1A;
    color.a = light->unk1B;
    return color;
}
