#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
/* code */
/* Element type (sign-extension mode) of a packed field descriptor. */
u16 func_00517650(u32 desc)
{
    return (desc & 0x3000) >> 12;
}
