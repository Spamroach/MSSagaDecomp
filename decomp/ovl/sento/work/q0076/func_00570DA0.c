#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the opening-camera table index of a mobile suit from its model number (-1 when it has none). */
s32 func_00570DA0(u16 msNo)
{
    s32 index = -1;

    switch (GLB_DATA->unk1BAE8[msNo].unk3A[0]) {
    case 0x12C:
    case 0x12D:
    case 0x12E:
        index = 0;
        break;
    case 0x14E:
    case 0x14F:
        index = 1;
        break;
    case 0x14D:
        index = 2;
        break;
    case 0x158:
        index = 4;
        break;
    case 0x15B:
    case 0x15C:
        index = 3;
        break;
    case 0x150:
    case 0x151:
        index = 5;
        break;
    case 0x154:
    case 0x155:
        index = 6;
        break;
    case 0x152:
    case 0x153:
        index = 7;
        break;
    case 0x15D:
        index = 8;
        break;
    case 0x15E:
        index = 9;
        break;
    case 0x13B:
    case 0x13C:
        index = 10;
        break;
    case 0x13F:
    case 0x140:
        index = 12;
        break;
    case 0x141:
    case 0x142:
        index = 11;
        break;
    case 0x159:
    case 0x15A:
        index = 13;
        break;
    case 0x13D:
    case 0x13E:
        index = 14;
        break;
    case 0x129:
    case 0x12A:
    case 0x12B:
        index = 15;
        break;
    case 0x125:
    case 0x126:
    case 0x127:
    case 0x128:
        index = 16;
        break;
    }
    return index;
}
