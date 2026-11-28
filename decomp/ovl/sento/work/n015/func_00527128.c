#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Scans a list of effect codes (0xFF = empty) and returns the category of the first valid one, -1 if none. */
s32 func_00527128(u8 *effects, s32 num)
{
    s32 kind;
    s32 i;

    kind = -1;
    for (i = 0; i < num; i++) {
        if (effects[i] == 0xFF) {
            continue;
        }
        switch (effects[i]) {
        case 0x15:
        case 0x16:
        case 0x29:
            kind = 0;
            break;
        case 0x17:
        case 0x2A:
            kind = 1;
            break;
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x2B:
            kind = 2;
            break;
        case 0x1B:
        case 0x1C:
        case 0x2C:
            kind = 3;
            break;
        case 0x23:
            kind = 9;
            break;
        case 0x1D:
            kind = 7;
            break;
        case 0x1E:
            kind = 8;
            break;
        case 0x1F:
            kind = 6;
            break;
        case 0x2D:
            kind = 4;
            break;
        case 0x2E:
            kind = 5;
            break;
        case 0x0C:
        case 0x20:
        case 0x24:
            kind = 0xA;
            break;
        case 0x0D:
        case 0x0E:
        case 0x0F:
        case 0x10:
        case 0x21:
        case 0x25:
            kind = 0xB;
            break;
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x22:
        case 0x26:
            kind = 0xC;
            break;
        case 0x00:
        case 0x01:
        case 0x06:
        case 0x07:
            kind = 0xF;
            break;
        case 0x02:
        case 0x03:
        case 0x08:
        case 0x09:
            kind = 0x10;
            break;
        case 0x04:
        case 0x05:
        case 0x0A:
        case 0x0B:
            kind = 0x11;
            break;
        case 0x28:
            kind = 0xD;
            break;
        case 0x2F:
        case 0x3C:
            kind = 0x12;
            break;
        case 0x33:
            kind = 0x13;
            break;
        case 0x32:
            kind = 0x14;
            break;
        case 0x30:
        case 0x36:
        case 0x39:
            kind = 0x15;
            break;
        case 0x31:
        case 0x37:
        case 0x3B:
            kind = 0x16;
            break;
        case 0x38:
            kind = 0x17;
            break;
        case 0x3A:
            kind = 0x18;
            break;
        case 0x34:
            kind = 0x19;
            break;
        case 0x35:
            kind = 0x1A;
            break;
        default:
            kind = 0xFF;
            break;
        }
        if (kind >= 0) {
            break;
        }
    }
    return kind;
}
