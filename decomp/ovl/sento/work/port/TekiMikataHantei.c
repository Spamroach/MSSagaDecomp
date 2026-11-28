#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct NaibuCharaRec { u8 msNo; u8 pad1; s16 tp; s16 hp; u8 pad6[2]; s32 unk8; } NaibuCharaRec;
typedef struct NaibuTekiTpRec { s16 maxTp; s16 pad2[0x37]; } NaibuTekiTpRec;
typedef struct NaibuTekiHpRec { s32 maxHp; u8 pad4[0x60]; } NaibuTekiHpRec;
typedef struct NaibuMsTpRec { s32 unk0; s16 maxTp; u8 pad6[0x72]; } NaibuMsTpRec;
typedef struct NaibuTekiRec { u16 id; s16 tp; s32 hp; u8 pad8[8]; } NaibuTekiRec;
typedef struct NaibuTekiKindRec { u16 unk0; u16 hpNo; u16 tpNo; u16 pad6[7]; } NaibuTekiKindRec;
typedef struct NaibuMsHpRec { u8 pad0[2]; s16 maxHp; s32 unk4; u8 pad8[0x74]; } NaibuMsHpRec;
typedef struct NaibuGameData { u8 pad0[0x7B2]; s8 itemKosu[0x3D7]; u8 mikata[6]; u8 padB8F; NaibuCharaRec chara[8]; u8 padBF0[0xCA0]; NaibuMsTpRec msTp[11]; u8 pad1DB8[4]; NaibuMsHpRec msHp[11]; u8 pad2310[0x10C50]; NaibuTekiRec teki[5]; NaibuTekiKindRec tekiKind[270]; u8 pad144C8[0x10]; NaibuTekiTpRec tekiTp[270]; u8 pad1BAF8[4]; NaibuTekiHpRec tekiHp[270]; } NaibuGameData;
#define NAIBU_DATA ((NaibuGameData *)0x01FDD000)
/* code */
/* Classifies a unit number: 1 = party member (0-5), 2 = enemy (6-10), -1 = empty slot or out of range. */
s32 TekiMikataHantei(u8 id)
{
    u8 teki;

    if (id < 6) {
        return (NAIBU_DATA->mikata[id] != 0xFF) ? 1 : -1;
    }
    teki = id - 6;
    if (teki >= 5) {
        return -1;
    }
    return (NAIBU_DATA->teki[teki].id != 0xFFFF) ? 2 : -1;
}
