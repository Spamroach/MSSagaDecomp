#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Marks handle (0x49 and up) as used in the D_005F9EF0 bitmap. */
void func_00576D80(s16 handle)
{
    s16 bit = handle - 0x49;

    D_005F9EF0[bit / 32] |= 1 << (s16)(bit % 32);
}
