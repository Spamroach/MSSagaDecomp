#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern B3dRGBA SEB_GetModelLightColor(void);
/* code */
/* Returns the current color of the battle models' light (light 2). */
B3dRGBA SEB_GetModelLightColor(void)
{
    B3dLightSlot *light;

    light = B3D_GetLight(2);
    return *(B3dRGBA *)&light->unk18;
}
