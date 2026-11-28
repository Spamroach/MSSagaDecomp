#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00527128(u8 *effects, s32 num);
/* code */
/* Returns the AI category of a technique (by its type byte in the technique table); optionally the category of its effects. */
s32 func_00526E78(s32 techNo, s32 *effectKind)
{
    s32 kind;

    switch (GLB_DATA->unk116D8[techNo].unk1A) {
    case 0:
        kind = 0;
        break;
    case 1:
    case 16:
    case 17:
        kind = 1;
        break;
    case 2:
        kind = 3;
        goto get_effect;
    case 3:
        kind = 2;
        goto get_effect;
    case 5:
        kind = 4;
        goto get_effect;
    case 4:
        kind = 6;
        goto get_effect;
    case 6:
        kind = 5;
        goto get_effect;
    case 11:
        kind = 8;
        goto get_effect;
    case 12:
        kind = 7;
        goto get_effect;
    case 7:
    case 8:
        switch (techNo) {
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x34:
        case 0x40:
            kind = 0xB;
            break;
        case 0x16:
        case 0x17:
        case 0x41:
            kind = 0xC;
            break;
        case 0x26:
        case 0x27:
        case 0x43:
        case 0x44:
        case 0x45:
            kind = 0xD;
            break;
        default:
            kind = 0xA;
            goto get_effect;
        }
        break;
    case 9:
    case 10:
        kind = 9;
        goto get_effect;
    case 13:
        kind = 0xE;
    get_effect:
        /* techniques with an effect list also report its category */
        if (effectKind != NULL) {
            *effectKind = func_00527128(GLB_DATA->unk116D8[techNo].unk1C, 3);
        }
        break;
    case 14:
        kind = 0xF;
        break;
    default:
        kind = -1;
        break;
    }
    return kind;
}
