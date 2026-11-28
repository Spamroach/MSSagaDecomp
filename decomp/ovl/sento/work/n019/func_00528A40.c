#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u8 pad20[4]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef union BlgCmd { struct { u16 no; s8 priority; u8 target; u8 effect; u8 pad5; s8 weaponList; s8 weaponIdx; } f; s32 w[2]; } BlgCmd;
typedef struct BlgTechList { s32 count; BlgCmd entry[8]; } BlgTechList;
typedef struct BlgChargeList { s32 count; BlgCmd entry[14]; BlgWeaponList weapons[14]; } BlgChargeList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u8 pad24[4]; s16 usableCharge; u8 pad2A[2]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestWeapons; s8 bestTechs; s8 bestCharges; s8 maxCharge2; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
typedef struct BlgLogicPtn { s16 logic; u8 pad2[6]; } BlgLogicPtn;
extern BlgManager *BLGV_man;
extern u8 BLGV_save[0xC0];
extern BlgLogicPtn *BLGA_logptn_idx[];
extern s32 (*BLGA_logic_idx[])(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d);
extern void BLGF_LogicReviseClearFlag(void);
extern void BLGF_InsSortS32(s32 *keys, s32 *values, s32 count, s32 order);
extern s32 SK_GetCancelEnemy(void);
extern s32 SK_GetChargeEnemy(void);
extern s32 BLGF_LogicGetUsableCharge(BlgEnemy *e);
extern s32 BLGF_LogicCharge(BlgEnemy *e, BlgDecision *d);
extern s32 BLGF_QueryHistoryCharge(BlgEnemy *e, s32 partNo, s32 mode);
extern void BLGF_LogicOrgBoneChargeWeapon(BlgEnemy *e, BlgDecision *d);
/* code */
/* Decides every enemy's action for the turn: enemies act in speed order (kind-7 enemies last), each runs
 * its charge logic and then its logic pattern; the save block's per-enemy flag bits are updated. */
void func_00528A40(void)
{
    BlgManager *man = BLGV_man;
    s32 speed[8];
    s32 order[8];
    s8 last[8];
    BlgEnemy *e;
    BlgDecision *d;
    BlgLogicPtn *ptn;
    s32 ptnNo;
    s32 n;
    s32 i;
    s32 idx;
    s8 nLast;

    i = 0;
    nLast = 0;
    BLGF_LogicReviseClearFlag();
    e = BLGV_man->unk158;
    n = 0;
    for (i = 0; i < man->unk3; i++, e++) {
        if (e->unk46 == 7) {
            last[nLast++] = i;
        } else {
            speed[n] = e->hayasa;
            order[n] = i;
            n++;
        }
    }
    i = 0;
    BLGF_InsSortS32(speed, order, man->unk3 - nLast, 0);
    for (i = 0; i < nLast; i++) {
        order[man->unk3 - nLast + i] = last[i];
    }

    for (i = 0; i < man->unk3; i++) {
        idx = order[i];
        d = &BLGV_man->unk8650[idx];
        e = &BLGV_man->unk158[idx];
        d->target = 14;
        d->kodo = 5;
        d->kind = 0;
        d->waza = 0xFFFF;
        d->unk4 = 0xFFFF;
        d->unk7 = 9;
        if ((e->charaJyotai & 0x2000) || (e->msJyotai & 0x8000000)) {
            BLGV_save[0xB4] |= 1 << e->id;
            continue;
        }
        if (!(e->charaJyotai & 0xC000) && !(e->msJyotai & 0x20000000) && ((BLGV_save[0xB6] >> e->id) & 1)) {
            BLGV_save[0xB4] |= 1 << e->id;
        }
        if ((BLGV_save[0xB5] >> e->id) & 1) {
            BLGV_save[0xB4] |= 1 << e->id;
        }
        if ((SK_GetCancelEnemy() >> e->id) & 1) {
            BLGV_save[0xB4] |= 1 << e->id;
        }
        if ((SK_GetChargeEnemy() >> e->id) & 1) {
            BLGV_save[0xB4] |= 1 << e->id;
        }
        e->usableCharge = BLGF_LogicGetUsableCharge(e);
        if (e->usableCharge < 0) {
            if (BLGF_LogicCharge(e, d) == 1) {
                goto decided;
            }
            e->usableCharge = e->nowCharge;
        }
        switch (e->unk45) {
        case 0:
            ptnNo = 0;
            break;
        case 1:
            ptnNo = 1;
            break;
        case 2:
            ptnNo = 2;
            break;
        case 3:
            ptnNo = 3;
            break;
        case 4:
            ptnNo = 4;
            break;
        }
        for (ptn = BLGA_logptn_idx[ptnNo]; ptn->logic != -1; ptn++) {
            if (BLGA_logic_idx[ptn->logic](e, ptn, d) == 1) {
                break;
            }
        }
        if (d->kind == 3) {
            BLGF_QueryHistoryCharge(e, d->waza, 1);
            BLGF_LogicOrgBoneChargeWeapon(e, d);
        }
    decided:
        if ((e->charaJyotai & 0xC000) || (e->msJyotai & 0x20000000)) {
            BLGV_save[0xB6] |= 1 << e->id;
        } else {
            BLGV_save[0xB6] &= ~(1 << e->id);
        }
        BLGV_save[0xB4] &= ~(1 << e->id);
    }
}
