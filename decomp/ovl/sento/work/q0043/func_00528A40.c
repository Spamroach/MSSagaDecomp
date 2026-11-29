#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
extern BlgLogicPtn *BLGA_logptn_idx[];
extern s32 (*BLGA_logic_idx[])(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d);
extern s32 BLGF_LogicGetUsableCharge(BlgEnemy *e);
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
