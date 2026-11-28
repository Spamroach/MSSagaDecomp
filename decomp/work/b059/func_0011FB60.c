#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RpWorldRemoveLight(void *world, void *light);
/* code */
/* World light callback: removes the light from the given world. */
void *func_0011FB60(void *light, void *world)
{
    RpWorldRemoveLight(world, light);
    return light;
}
