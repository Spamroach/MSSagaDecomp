#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u32 D_005F9F10;
/* code */
/* Sets the flag bit for id (ids start at 0x65E) in the flag word. */
void func_00573B48(s32 id)
{
    D_005F9F10 |= 1 << (id - 0x65E);
}
