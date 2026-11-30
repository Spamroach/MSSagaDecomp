#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_005771C0(s16 handle);
/* code */
/* Releases a handle (first handle 0x632) in the D_005F9EE0 bitmap. */
void func_005771C0(s16 handle)
{
    s16 index = handle - 0x632;

    D_005F9EE0[index / 32] &= ~(1 << (s16)(index % 32));
}
