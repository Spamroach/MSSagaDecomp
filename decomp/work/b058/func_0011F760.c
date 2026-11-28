#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RpClumpForAllAtomics(void *clump, void *(*callback)(void *atomic, void *data), void *data);
extern void *func_0011F798(void *atomic, void *data);
/* code */
/* Applies func_0011F798 (with the s8 value at data) to every atomic of a clump. */
void *func_0011F760(void *clump, s8 *data)
{
    RpClumpForAllAtomics(clump, func_0011F798, data);
    return clump;
}
