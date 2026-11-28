#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u8 pad20[4]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgManager { u8 pad0[2]; u8 unk2; u8 unk3; u8 pad4[0x88]; u8 unk8C; u8 pad8D[0x17]; BlgMember unkA4[3]; u8 pad158[0x8520]; } BlgManager;
typedef struct MikataData { GlbRecB90 *chara; GlbRec1880 *charRec; GlbRec1DA8 *msRec; } MikataData;
extern BlgManager *BLGV_man;
extern s32 RpgNaibu_GetMikataData(u8 id, void **out);
extern s32 SentoNaibu_GetNowCharge(u8 id);
extern s32 SentoNaibu_GetMaxCharge(u8 id);
extern s32 SentoNaibu_GetKakutoKogeki(u8 id, u16 bukiNo);
extern s32 SentoNaibu_GetShagekiKogeki(u8 id, u16 bukiNo);
extern s32 SentoNaibu_GetHayasa(u8 id);
extern s32 BLGF_QueryWeapon(s32 type);
/* code */
/* Fills the battle logic's member table with the parameters of every active party member (HP, TP, status flags, average attack powers). */
void func_00525598(void)
{
    MikataData data;
    s8 list[0x20];
    BlgMember *m;
    s32 n;
    s32 i;
    s32 j;
    s32 count;
    u16 chara;
    s32 no;
    GlbRec1DA8 *ms;
    s32 type;
    s32 kakutoNum;
    s32 kakutoSum;
    s32 shagekiNum;
    s32 shagekiSum;
    u8 tp;

    n = 0;
    for (i = 0; i < 3; i++) {
        if (RpgNaibu_GetMikataData(i, (void **)&data) < 0) {
            continue;
        }
        if (GLB_DATA->unkB89[i] == 0xFF) {
            continue;
        }
        if (Naibu_MsJyotaiChk(i, 6) == 1) {
            continue;
        }
        m = &BLGV_man->unkA4[n];
        m->id = i;
        m->no = n;
        chara = data.chara->unk0;
        m->charNo = chara;
        m->nowTp = Naibu_GetNowTp(i);
        m->maxTp = Naibu_GetMaxTp(i);
        m->charNo2 = chara;
        m->nowHp = Naibu_GetNowHp(i);
        m->maxHp = Naibu_GetMaxHp(i);
        m->nowCharge = SentoNaibu_GetNowCharge(i);
        m->maxCharge = SentoNaibu_GetMaxCharge(i);
        if (m->maxHp != 0) {
            m->hpRate = m->nowHp * 100 / m->maxHp;
        }
        count = Naibu_GetCharJyotaiIjyo(i, list);
        for (j = 0; j < count; j++) {
            if (list[j] == 0) {
                m->charaJyotai |= 0x8000;
            } else if (list[j] == 1) {
                m->charaJyotai |= 0x4000;
            } else if (list[j] == 2) {
                m->charaJyotai |= 0x2000;
            } else if (list[j] == 4 || list[j] == 5) {
                m->charaJyotai |= 0x1000;
            } else if (list[j] == 3) {
                m->charaJyotai |= 0x80;
            } else if (list[j] == 6) {
                m->charaJyotai |= 0x40;
            } else if (list[j] == 7) {
                m->charaJyotai |= 0x20;
            } else if (list[j] == 8) {
                m->charaJyotai |= 0x10;
            }
        }
        count = Naibu_GetMsJyotaiIjyo(i, list);
        for (j = 0; j < count; j++) {
            if (list[j] == 0) {
                m->msJyotai |= 0x80000000;
            } else if (list[j] == 1) {
                m->msJyotai |= 0x40000000;
            } else if (list[j] == 2) {
                m->msJyotai |= 0x20000000;
            } else if (list[j] == 3) {
                m->msJyotai |= 0x10000000;
            } else if (list[j] == 4) {
                m->msJyotai |= 0x8000000;
            } else if (list[j] == 5) {
                m->msJyotai |= 0x4000000;
            } else if (list[j] == 7 || list[j] == 9) {
                m->msJyotai |= 0x800000;
            } else if (list[j] == 8 || list[j] == 10) {
                m->msJyotai |= 0x400000;
            } else if (list[j] == 11 || list[j] == 13) {
                m->msJyotai |= 0x200000;
            } else if (list[j] == 12 || list[j] == 14) {
                m->msJyotai |= 0x100000;
            } else if (list[j] == 15 || list[j] == 17) {
                m->msJyotai |= 0x80000;
            } else if (list[j] == 16 || list[j] == 18) {
                m->msJyotai |= 0x40000;
            }
        }
        ms = data.msRec;
        if (ms->unk74 & 0x3) {
            m->msJyotai |= 0x40000000;
        }
        if (ms->unk74 & 0xC) {
            m->msJyotai |= 0x10000000;
        }
        if (ms->unk74 & 0x30) {
            m->msJyotai |= 0x4000000;
        }
        if (ms->unk74 & 0xC0) {
            m->charaJyotai |= 0x10;
        }
        m->kakutoKogeki = 0;
        m->shagekiKogeki = 0;
        shagekiNum = 0;
        shagekiSum = 0;
        kakutoNum = 0;
        kakutoSum = 0;
        for (j = 0; j < 6; j++) {
            no = data.msRec->unk22[j].part;
            if (no == 0xFFFF) {
                continue;
            }
            if (!(GLB_DATA->unk22FC[no].unk1F & 1)) {
                continue;
            }
            type = BLGF_QueryWeapon(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[no].unk20].unkF);
            if (type < 0) {
                continue;
            }
            if (type == 0) {
                kakutoNum++;
                kakutoSum += SentoNaibu_GetKakutoKogeki(i, no);
            } else {
                shagekiNum++;
                shagekiSum += SentoNaibu_GetShagekiKogeki(i, no);
            }
        }
        if (kakutoNum != 0) {
            m->kakutoKogeki = kakutoSum / kakutoNum;
        }
        if (shagekiNum != 0) {
            m->shagekiKogeki = shagekiSum / shagekiNum;
        }
        m->soko = Naibu_GetMsSoko(i);
        m->chiryoku = Naibu_GetCharChiryoku(i);
        m->seishin = Naibu_GetCharSeishin(i);
        m->hayasa = SentoNaibu_GetHayasa(i);
        for (j = 0; j < 28; j++) {
            no = data.charRec->unk20[j];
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
            if (m->nowTp >= tp && m->maxTechTp < tp) {
                m->maxTechTp = tp;
            }
        }
        n++;
    }
    BLGV_man->unk2 = n;
}
