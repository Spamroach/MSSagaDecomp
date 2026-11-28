#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RpWorldRemoveClump(void *world, void *clump);
/* code */
/* World clump callback: removes the clump from the given world. */
void *func_0011FB30(void *clump, void *world)
{
    RpWorldRemoveClump(world, clump);
    return clump;
}
