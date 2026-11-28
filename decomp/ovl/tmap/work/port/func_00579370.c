#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Returns bit number bitPos (MSB first) of a byte stream. */
s32 func_00579370(u8 *data, s32 bitPos)
{
    return (data[bitPos / 8] >> (7 - bitPos % 8)) & 1;
}
