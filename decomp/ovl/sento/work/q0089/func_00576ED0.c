#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00576ED0(s16 handle);
/* code */
/* Marks a texture dictionary handle (first handle 0x114) as used in the effect texture bitmap. */
void func_00576ED0(s16 handle)
{
    s16 index = handle - 0x114;

    D_005F9ED0[index / 32] |= 1 << (s16)(index % 32);
}
