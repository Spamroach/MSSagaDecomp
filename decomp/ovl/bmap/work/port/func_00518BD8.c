#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
/* Returns bit number bitPos (MSB first) of a byte stream. */
s32 func_00518BD8(u8 *data, s32 bitPos)
{
    return (data[bitPos / 8] >> (7 - bitPos % 8)) & 1;
}
