#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 1 if the enemy unit's machine (unit numbers 6 and up) is of a special kind; kinds 0x126/0x128 count only when kind == 0. */
s32 func_00553460(u8 unit, u8 kind)
{
    if (unit < 6) {
        return 0;
    }
    switch (GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2].unk3A[0]) {
    case 0x125:
    case 0x127:
    case 0x129:
    case 0x12A:
    case 0x12B:
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x13B:
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
    case 0x142:
    case 0x14D:
    case 0x14E:
    case 0x14F:
    case 0x150:
    case 0x151:
    case 0x152:
    case 0x153:
    case 0x154:
    case 0x155:
    case 0x158:
    case 0x159:
    case 0x15A:
    case 0x15B:
    case 0x15C:
    case 0x15D:
    case 0x15E:
        return 1;
    case 0x126:
    case 0x128:
        return kind == 0;
    default:
        return 0;
    }
}
