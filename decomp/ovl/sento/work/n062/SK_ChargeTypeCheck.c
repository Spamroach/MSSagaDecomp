#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesWazaInfo { u8 pad0[0x1A]; u8 kind; u8 pad1B[8]; } SesWazaInfo;
#define SES_WAZA_INFO ((SesWazaInfo *)0x1FEF024)
extern u8 D_0059DE20[];
/* code */
/* Tells whether a skill used with a weapon belongs to one of the charge classes selected by the bits of kind. */
s32 SK_ChargeTypeCheck(u16 skill, u16 weapon, u8 kind)
{
    SesWazaInfo *waza;
    GlbRecBFA8 *part;
    u8 wazaKind;
    s32 partKind;

    if (skill >= 0x31) {
        skill = D_0059DE20[skill - 0x31];
    }
    waza = &SES_WAZA_INFO[skill];
    if (weapon != 0xFFFF && weapon != 0x7FFF) {
        part = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[weapon & 0x7FFF].unk20];
    }
    if (kind & 1) {
        wazaKind = waza->kind;
        if (wazaKind == 0 || wazaKind == 2 || wazaKind == 4 || wazaKind == 5 || wazaKind == 7) {
            return 1;
        }
        if (wazaKind == 6) {
            if (skill == 0x2B) {
                return 1;
            }
            if (weapon == 0xFFFF || weapon == 0x7FFF) {
                return 0;
            }
            if ((part->unk14 & 0x1F) >= 9 && (part->unk14 & 0x1F) < 15) {
                return 1;
            }
        }
    }
    if (kind & 2) {
        wazaKind = waza->kind;
        if (wazaKind == 1 || wazaKind == 3) {
            return 1;
        }
        if (wazaKind == 6 && skill != 0x2B) {
            return 1;
        }
    }
    if (kind & 4) {
        if (weapon == 0xFFFF) {
            return 0;
        }
        partKind = part->unk14 & 0x1F;
        if ((partKind >= 5 && partKind < 9) || partKind == 0xF) {
            return 1;
        }
    }
    if (kind & 8) {
        if (weapon == 0xFFFF) {
            return 0;
        }
        if ((part->unk14 & 0x1F) < 5) {
            return 1;
        }
    }
    return 0;
}
