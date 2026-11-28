#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RpClumpForAllAtomics(void *clump, void *(*callback)(void *atomic, void *data), void *data);
extern void *func_0011F800(void *atomic, void *data);
/* code */
/* Clump callback: runs the depth-sort atomic callback over every atomic of the clump. */
void *func_0011F7C8(void *clump, void *data)
{
    RpClumpForAllAtomics(clump, func_0011F800, data);
    return clump;
}
