#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_SetMsJyotaiIjyo(u8 no, s8 jyotai);
extern s32 Naibu_GetMaxHp(u8 id);
extern s32 TekiMikataHantei(u8 id);
typedef struct NaibuTekiHpRec { s32 maxHp; u8 pad4[0x60]; } NaibuTekiHpRec;
typedef struct NaibuMsTpRec { s32 unk0; s16 maxTp; u8 pad6[0x72]; } NaibuMsTpRec;
typedef struct NaibuTekiRec { u16 id; s16 tp; s32 hp; u8 pad8[8]; } NaibuTekiRec;
typedef struct NaibuTekiKindRec { u16 unk0; u16 hpNo; u16 tpNo; u16 pad6[7]; } NaibuTekiKindRec;
typedef struct NaibuMsHpRec { u8 pad0[2]; s16 maxHp; s32 unk4; u8 pad8[0x74]; } NaibuMsHpRec;
typedef struct NaibuCharaRec { u8 msNo; u8 pad1; s16 tp; s16 hp; u8 pad6[2]; s32 unk8; } NaibuCharaRec;
typedef struct NaibuTekiTpRec { s16 maxTp; s16 pad2[0x37]; } NaibuTekiTpRec;
typedef struct NaibuGameData { u8 pad0[0x7B2]; s8 itemKosu[0x3D7]; u8 mikata[6]; u8 padB8F; NaibuCharaRec chara[8]; u8 padBF0[0xCA0]; NaibuMsTpRec msTp[11]; u8 pad1DB8[4]; NaibuMsHpRec msHp[11]; u8 pad2310[0x10C50]; NaibuTekiRec teki[5]; NaibuTekiKindRec tekiKind[270]; u8 pad144C8[0x10]; NaibuTekiTpRec tekiTp[270]; u8 pad1BAF8[4]; NaibuTekiHpRec tekiHp[270]; } NaibuGameData;
#define NAIBU_DATA ((NaibuGameData *)0x01FDD000)
/* code */
/* Adds a (signed) amount to a unit's HP, clamped to 0..max; at 0 the unit gets status 6 (destroyed). Returns the new HP. */
s32 Naibu_HpZogen(u8 id, s32 amount)
{
    s32 maxHp = Naibu_GetMaxHp(id);
    s32 side = TekiMikataHantei(id);
    s32 hp;
    s32 idx;

    if (side == 1) {
        idx = NAIBU_DATA->mikata[id];

        hp = NAIBU_DATA->chara[idx].hp;
        hp += amount;
        if (hp > maxHp) {
            hp = maxHp;
        } else if (hp <= 0) {
            hp = 0;
            Naibu_SetMsJyotaiIjyo(id, 6);
        }
        NAIBU_DATA->chara[idx].hp = hp;
    } else if (side == 2) {
        idx = id - 6;

        hp = NAIBU_DATA->teki[idx].hp;
        hp += amount;
        if (hp > maxHp) {
            hp = maxHp;
        } else if (hp <= 0) {
            hp = 0;
            Naibu_SetMsJyotaiIjyo(id, 6);
        }
        NAIBU_DATA->teki[idx].hp = hp;
    } else {
        return -1;
    }
    return hp;
}
