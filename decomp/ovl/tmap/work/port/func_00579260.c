#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Element size in bytes of a packed field descriptor (or its raw low 16 bits when wide is set). */
u32 func_00579260(u32 desc, u8 wide)
{
    if (wide != 0) {
        return desc & 0xFFFF;
    }
    return ((desc & 0xC00) >> 10) + 1;
}
