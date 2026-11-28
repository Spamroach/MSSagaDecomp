#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00527128(u8 *effects, s32 num);
/* code */
/* Returns the AI category of a charge skill (by its type byte), sets *weaponList to the weapon list it uses (0 melee, 1 ranged, -1 none), optionally the effect category. */
s32 func_00526FB8(s32 chargeNo, s32 *effectKind, s32 *weaponList)
{
    s32 kind;

    *weaponList = -1;
    switch (GLB_DATA->unk12024[chargeNo].unk1A) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 7:
        *weaponList = 0;
        kind = 0;
        break;
    case 1:
    case 3:
    case 8:
        kind = 1;
        *weaponList = 1;
        break;
    case 6:
        switch (chargeNo) {
        case 0x2C:
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x36:
        case 0x37:
        case 0x4E:
        case 0x51:
        case 0x63:
            kind = 3;
            *weaponList = 1;
            break;
        default:
            *weaponList = 0;
            kind = 2;
            break;
        }
        break;
    case 14:
        kind = 4;
        goto get_effect;
    case 13:
        kind = 6;
        goto get_effect;
    case 15:
        kind = 5;
        goto get_effect;
    case 12:
        kind = 7;
        goto get_effect;
    case 9:
        kind = 8;
        goto set_weapon;
    case 11:
        kind = 9;
        goto set_weapon;
    case 10:
        kind = 0xA;
    set_weapon:
        switch (chargeNo) {
        case 0x0F:
        case 0x5B:
            *weaponList = 0;
            break;
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
            *weaponList = 1;
            break;
        }
    get_effect:
        /* charge skills with an effect list also report its category */
        if (effectKind != NULL) {
            *effectKind = func_00527128(GLB_DATA->unk12024[chargeNo].unk1C, 3);
        }
        break;
    default:
        kind = -1;
        break;
    }
    return kind;
}
