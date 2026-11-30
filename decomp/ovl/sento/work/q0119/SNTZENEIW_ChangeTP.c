#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntZeneiWinChara { u8 state; char name[14]; u8 unkF; u8 charaNo; u8 pad11; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 unk22; s16 unk24; s16 unk26; s16 unk28; s16 unk2A; s16 unk2C; s16 unk2E; s16 unk30; s16 unk32; s16 unk34; s16 unk36; s16 unk38; s16 unk3A; s16 unk3C; s8 charaStatus[4]; s8 msStatus[6]; u8 unk48; u8 pad49[3]; f32 x; f32 y; } SntZeneiWinChara;
typedef struct SntZeneiWinKoei { char name[14]; s8 charaNo; u8 padF; s16 prim; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 nowCharge; s16 maxCharge; s8 charaStatus[4]; s8 msStatus[6]; f32 x; f32 y; } SntZeneiWinKoei;
typedef struct SntZeneiWinWork { u8 state; s8 unk1; u8 pad2[2]; s32 suspend; s16 kotaiId; s16 num; s16 unkC; s16 unkE; s16 unk10; u8 pad12[2]; SntZeneiWinChara chara[3]; SntZeneiWinKoei koei; s32 unk140; } SntZeneiWinWork;
extern s32 func_00589538(s32 diff);
/* code */
/* Starts counting member id's displayed TP toward tp: frame count, per-frame step and remainder. */
void SNTZENEIW_ChangeTP(s32 id, s16 tp)
{
    SntZeneiWinChara *chara = &((SntZeneiWinWork *)D_00602874->state)->chara[id];
    s32 diff = tp - chara->nowTp;
    s32 dist;

    if (diff == 0) {
        return;
    }
    dist = (diff < 0) ? -diff : diff;
    chara->unk2E = chara->unk36 = func_00589538(diff);
    chara->unk30 = dist % chara->unk36;
    chara->unk32 = dist / chara->unk36;
    chara->unk38 = (diff >= 0) ? 1 : -1;
    chara->unk3C = tp;
    chara->unk34 = 0;
}
