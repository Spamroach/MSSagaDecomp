#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_00594E38[];
/* code */
/* Picks the battle effect type for technique `tech` from its item kind (weapon class, own/enemy side, self-targeted). */
u16 func_0053D9F8(u8 unit, u16 tech, u16 sub)
{
    GlbRecBFA8 *item;
    u16 type;

    item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[tech & 0x7FFF].unk20];
    switch (item->unkF) {
    case 5:
        type = 0x28;
        break;
    case 6:
        type = 0x29;
        break;
    case 7:
        type = 0x2A;
        break;
    case 8:
        type = 0x2B;
        break;
    case 9:
        type = 0x44;
        break;
    case 10:
        type = 0x45;
        break;
    case 11:
        type = 0x2C;
        break;
    case 12:
        type = 0x2D;
        break;
    case 13:
        type = 0x2E;
        break;
    case 14:
        type = 0x2F;
        break;
    case 15:
        type = 0x30;
        break;
    case 16:
        type = 0x31;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 31:
    case 32:
    case 33:
    case 34:
        if (tech != sub) {
            if (tech & 0x8000) {
                if (item->unkF == 17) {
                    type = 0x34;
                } else if (item->unkF == 18) {
                    type = 0x35;
                } else if (item->unkF == 19) {
                    type = 0x38;
                } else if (item->unkF == 20) {
                    type = 0x39;
                } else if (item->unkF == 31) {
                    type = 0x34;
                } else if (item->unkF == 32) {
                    type = 0x35;
                } else if (item->unkF == 33) {
                    type = 0x38;
                } else if (item->unkF == 34) {
                    type = 0x39;
                }
            } else {
                if (item->unkF == 17) {
                    type = 0x32;
                } else if (item->unkF == 18) {
                    type = 0x33;
                } else if (item->unkF == 19) {
                    type = 0x36;
                } else if (item->unkF == 20) {
                    type = 0x37;
                } else if (item->unkF == 31) {
                    type = 0x32;
                } else if (item->unkF == 32) {
                    type = 0x33;
                } else if (item->unkF == 33) {
                    type = 0x36;
                } else if (item->unkF == 34) {
                    type = 0x37;
                }
            }
        } else {
            if (item->unkF == 17) {
                type = 0x3A;
            } else if (item->unkF == 18) {
                type = 0x3B;
            } else if (item->unkF == 19) {
                type = 0x3C;
            } else if (item->unkF == 20) {
                type = 0x3D;
            } else if (item->unkF == 31) {
                type = 0x3A;
            } else if (item->unkF == 32) {
                type = 0x3B;
            } else if (item->unkF == 33) {
                type = 0x3C;
            } else if (item->unkF == 34) {
                type = 0x3D;
            }
        }
        break;
    case 21:
        if (D_00594E38[(tech & 0x7FFF) - 0x19C] != 7) {
            type = 0x3E;
        } else {
            type = 0x40;
        }
        break;
    case 22:
        if (D_00594E38[(tech & 0x7FFF) - 0x19C] != 7) {
            type = 0x3F;
        } else {
            type = 0x41;
        }
        break;
    case 23:
        type = 0x40;
        break;
    case 24:
        type = 0x41;
        break;
    case 25:
        type = 0x42;
        break;
    case 26:
        type = 0x43;
        break;
    }
    return type;
}
