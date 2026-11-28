#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the current colour of the background's ambient light (light 0). */
B3dRGBA SEB_GetBgLightColor(void)
{
    B3dLightSlot *light;

    light = B3D_GetLight(0);
    return *(B3dRGBA *)&light->unk18;
}
