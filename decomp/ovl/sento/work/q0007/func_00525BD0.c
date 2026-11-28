#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct TekiData { GlbRec12F60 *teki; GlbRec144C8 *kind; GlbRec1BAE8 *ms; } TekiData;
extern u8 BLGV_save[0xC0];
extern void func_005266F8(BlgEnemy *e, s32 tekiNo);
extern void func_005269D8(BlgEnemy *e, s32 tekiNo);
/* code */
/* Fills the battle logic's enemy table with the parameters of every active enemy (HP, TP, status flags, attack powers, weapon lists). */
void func_00525BD0(void)
{
    TekiData data;
    s8 list[0x20];
    BlgManager *man;
    BlgEnemy *e;
    s32 n;
    s32 i;
    s32 j;
    s32 count;
    s32 id;
    GlbRec1BAE8 *ms;
    s32 no; /* weapon part number, then pilot technique number */
    s32 val; /* scratch value: weapon type, then the flag stored to unk45 */
    s32 kakutoNum;
    s32 kakutoSum;
    s32 shagekiNum;
    s32 shagekiSum;
    u8 tp;
    s32 kind;
    s32 tekiNo;
    s32 msNo;
    s32 r;
    u16 *save;

    man = BLGV_man;
    man->turn = Sento_GetSentoTurn() + 1;
    if (man->turn == 1 && man->unk8C == 0) {
        memset(BLGV_save, 0, 0xC0);
    }
    for (i = 0, n = 0; i < 5; i++) {
        id = i + 6;
        if (RpgNaibu_GetTekiData(id, (void **)&data) < 0) {
            continue;
        }
        kind = GLB_DATA->unk12F60[i].unk0;
        if (kind == 0xFFFF) {
            continue;
        }
        r = Naibu_MsJyotaiChk(id, 6);
        if (r == 1) {
            man->unk8A |= r << i;
            continue;
        }
        msNo = GLB_DATA->unk12FB0[kind].unk2;
        e = &BLGV_man->unk158[n];
        e->msNo = msNo;
        e->unkA = GLB_DATA->unk1BAE8[msNo].unk3A[0];
        e->nowHp = Naibu_GetNowHp(id);
        e->maxHp = Naibu_GetMaxHp(id);
        e->nowCharge = SentoNaibu_GetNowCharge(id);
        e->maxCharge = SentoNaibu_GetMaxCharge(id);
        if (e->maxHp != 0) {
            e->hpRate = e->nowHp * 100 / e->maxHp;
        }
        e->id = i;
        e->no = n;
        tekiNo = GLB_DATA->unk12FB0[kind].unk4;
        e->tekiNo = tekiNo;
        e->nowTp = e->maxTp = Naibu_GetMaxTp(id);
        count = Naibu_GetCharJyotaiIjyo(id, list);
        for (j = 0; j < count; j++) {
            if (list[j] == 0) {
                e->charaJyotai |= 0x8000;
            } else if (list[j] == 1) {
                e->charaJyotai |= 0x4000;
            } else if (list[j] == 2) {
                e->charaJyotai |= 0x2000;
            } else if (list[j] == 4 || list[j] == 5) {
                e->charaJyotai |= 0x1000;
            } else if (list[j] == 3) {
                e->charaJyotai |= 0x80;
            } else if (list[j] == 6) {
                e->charaJyotai |= 0x40;
            } else if (list[j] == 7) {
                e->charaJyotai |= 0x20;
            } else if (list[j] == 8) {
                e->charaJyotai |= 0x10;
            }
        }
        count = Naibu_GetMsJyotaiIjyo(id, list);
        for (j = 0; j < count; j++) {
            if (list[j] == 0) {
                e->msJyotai |= 0x80000000;
            } else if (list[j] == 1) {
                e->msJyotai |= 0x40000000;
            } else if (list[j] == 2) {
                e->msJyotai |= 0x20000000;
            } else if (list[j] == 3) {
                e->msJyotai |= 0x10000000;
            } else if (list[j] == 4) {
                e->msJyotai |= 0x8000000;
            } else if (list[j] == 5) {
                e->msJyotai |= 0x4000000;
            } else if (list[j] == 7 || list[j] == 9) {
                e->msJyotai |= 0x800000;
            } else if (list[j] == 8 || list[j] == 10) {
                e->msJyotai |= 0x400000;
            } else if (list[j] == 11 || list[j] == 13) {
                e->msJyotai |= 0x200000;
            } else if (list[j] == 12 || list[j] == 14) {
                e->msJyotai |= 0x100000;
            } else if (list[j] == 15 || list[j] == 17) {
                e->msJyotai |= 0x80000;
            } else if (list[j] == 16 || list[j] == 18) {
                e->msJyotai |= 0x40000;
            }
        }
        ms = data.ms;
        if (ms->unk5C & 0x3) {
            e->msJyotai |= 0x40000000;
        }
        if (ms->unk5C & 0xC) {
            e->msJyotai |= 0x10000000;
        }
        if (ms->unk5C & 0x30) {
            e->msJyotai |= 0x4000000;
        }
        if (ms->unk5C & 0xC0) {
            e->charaJyotai |= 0x10;
        }
        e->kakutoKogeki = 0;
        e->shagekiKogeki = 0;
        shagekiNum = 0;
        shagekiSum = 0;
        kakutoNum = 0;
        kakutoSum = 0;
        for (j = 0; j < 6; j++) {
            no = data.ms->unk22[j].part;
            if (no == 0xFFFF) {
                continue;
            }
            if (!(GLB_DATA->unk22FC[no].unk1F & 1)) {
                continue;
            }
            val = BLGF_QueryWeapon(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[no].unk20].unkF);
            if (val < 0) {
                continue;
            }
            if (val == 0) {
                kakutoNum++;
                kakutoSum += SentoNaibu_GetKakutoKogeki(id, no);
            } else {
                shagekiNum++;
                shagekiSum += SentoNaibu_GetShagekiKogeki(id, no);
            }
        }
        if (kakutoNum != 0) {
            e->kakutoKogeki = kakutoSum / kakutoNum;
        }
        if (shagekiNum != 0) {
            e->shagekiKogeki = shagekiSum / shagekiNum;
        }
        e->soko = Naibu_GetMsSoko(id);
        e->chiryoku = Naibu_GetCharChiryoku(id);
        e->seishin = Naibu_GetCharSeishin(id);
        e->hayasa = SentoNaibu_GetHayasa(id);
        for (j = 0; j < 28; j++) {
            no = data.kind->unk1C[j];
            if (no == 0xFFFF) {
                continue;
            }
            if (no < 0x12) {
                continue;
            }
            if (no >= 0x16 && no != 0x34) {
                continue;
            }
            tp = GLB_DATA->unk116D8[no].unk18;
            if (e->nowTp >= tp && e->maxTechTp < tp) {
                e->maxTechTp = tp;
            }
        }
        if (man->turn == 1 && man->unk8C == 0) {
            save = D_0060A380[e->id];
            for (j = 0; j < 14; j++) {
                save[j] = (save[j] & 1) | (GLB_DATA->unk144C8[e->tekiNo].unk54[j] << 1);
            }
        }
        e->unk44 = GLB_DATA->unk12FB0[kind].unk11;
        e->unk45 = GLB_DATA->unk12FB0[kind].unk10;
        e->unk46 = GLB_DATA->unk12FB0[kind].unk12;
        e->unk47 = GLB_DATA->unk12FB0[kind].unk13;
        if (e->charaJyotai & 0x4000) {
            e->unk44 = 0;
            val = 1; /* through the scratch variable: a literal 1 here gets hoisted out of the enemy loop */
            e->unk45 = val;
        }
        e->maxWeaponCharge = 0;
        func_005263D0(e, msNo);
        func_005266F8(e, tekiNo);
        func_005269D8(e, tekiNo);
        n++;
    }
    BLGV_man->unk3 = n;
}
