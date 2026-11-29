#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef union BlgCmd { struct { u16 no; s8 priority; u8 target; u8 effect; u8 pad5; s8 weaponList; s8 weaponIdx; } f; s32 w[2]; } BlgCmd;
typedef struct BlgTechList { s32 count; BlgCmd entry[8]; } BlgTechList;
typedef struct BlgChargeList { s32 count; BlgCmd entry[14]; BlgWeaponList weapons[14]; } BlgChargeList;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
typedef struct BlgLogicPtn { s16 logic; s16 unk2; s16 hpRate; s16 percent; } BlgLogicPtn;
extern BlgManager *BLGV_man;
extern s32 BLGF_PercentTest(s32 range, s32 percent);
extern s8 D_0058FD30[][2];
/* code */
/* Decides an enemy's charge action: uses its charge technique when it has one, otherwise charges or waits by chance; always returns 1. */
s32 BLGF_LogicCharge(BlgEnemy *e, BlgDecision *d)
{
    if (e->nowCharge < e->maxCharge - 2) {
        if (e->techs[13].count != 0) {
            if (e->maxWeaponCharge >= 3) {
                d->kind = 2;
                d->target = e->no + 6;
                d->waza = e->techs[13].entry[0].f.no;
                d->kodo = 3;
                d->unk7 = 3;
                if (e->techs[13].entry[0].f.target >= 2) {
                    d->target = 12;
                }
                return 1;
            }
        } else if (BLGF_PercentTest(100, D_0058FD30[e->unk45][0]) != 1) {
            goto wait;
        }
    }
    d->kind = 5;
    d->unk7 = 2;
    goto done;
wait:
    d->unk7 = 1;
    d->kind = 6;
done:
    d->target = 14;
    d->waza = 0xFFFF;
    d->kodo = 4;
    return 1;
}
