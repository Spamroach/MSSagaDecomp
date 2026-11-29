#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 1 when an opening camera applies: mode 0 checks the enemy in a slot, mode 1 any enemy (or a boss-class unit in the slot). */
s32 func_00570F58(s8 mode, s8 slot)
{
    s32 i;
    u16 id; /* unit number, then mobile-suit number */

    if (mode == 0 && (u8)(slot - 6) < 5) {
        id = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2;
        switch (GLB_DATA->unk1BAE8[id].unk3A[0]) {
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
        }
    }
    if (mode == 1) {
        if ((u8)(slot - 6) < 5) {
            id = GLB_DATA->unk12F60[slot - 6].unk0;
            if (GLB_DATA->unk12FB0[id].unk0 >= 8) {
                return 1;
            }
        }
        for (i = 0; i < 5; i++) {
            if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF) {
                id = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2;
                switch (GLB_DATA->unk1BAE8[id].unk3A[0]) {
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
                }
            }
        }
    }
    return 0;
}
