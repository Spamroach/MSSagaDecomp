#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Clears handle (0x49 and up) in the D_005F9EF0 bitmap. */
void func_00576DE0(s16 handle)
{
    s16 bit = handle - 0x49;

    D_005F9EF0[bit / 32] &= ~(1 << (s16)(bit % 32));
}
