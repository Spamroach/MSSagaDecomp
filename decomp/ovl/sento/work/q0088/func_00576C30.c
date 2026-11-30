#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Marks handle (0x73 and up) as used in the D_005F9EC0 bitmap. */
void func_00576C30(s16 handle)
{
    s16 bit = handle - 0x73;

    D_005F9EC0[bit / 32] |= 1 << (s16)(bit % 32);
}
