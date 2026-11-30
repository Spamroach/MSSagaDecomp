#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00577020(s16 handle);
/* code */
/* Marks a particle handle as used in the effect particle bitmap. */
void func_00577020(s16 handle)
{
    s16 index = handle;

    D_005F9F00[index / 32] |= 1 << (s16)(index % 32);
}
