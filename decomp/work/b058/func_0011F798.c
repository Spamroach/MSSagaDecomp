#include "common.h"
#include "game_decls.h"
/* decls */
extern void *func_0011F920(void *entry, s8 camera, s32 mode);
/* code */
/* RpClumpForAllAtomics callback: applies the s8 camera value pointed to by data to one atomic. */
void *func_0011F798(void *atomic, void *data)
{
    func_0011F920(atomic, *(s8 *)data, 0);
    return atomic;
}
