#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Number of bits each element of a packed field descriptor occupies in the bit stream. */
u16 func_00579280(u32 desc)
{
    return ((desc >> 26) & 0x1F) + 1;
}
