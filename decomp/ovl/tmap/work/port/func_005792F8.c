#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Clears (0) or sets (1) one bit of an MSB-first bit stream. */
void func_005792F8(u8 *buf, s32 bitPos, s32 value)
{
    s32 bit;
    s32 byteIdx;

    bit = bitPos / 8;
    byteIdx = bit;
    bit = bitPos - byteIdx * 8;
    switch (value) {
    case 0:
        buf[byteIdx] &= ~(0x80 >> bit);
        break;
    case 1:
        buf[byteIdx] |= 0x80 >> bit;
        break;
    }
}
