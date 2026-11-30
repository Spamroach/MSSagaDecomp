#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntZeneiWinChara { u8 state; char name[14]; u8 unkF; u8 charaNo; u8 pad11; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 unk22; s16 unk24; s16 unk26; s16 unk28; s16 unk2A; s16 unk2C; s16 unk2E; s16 unk30; s16 unk32; s16 unk34; s16 unk36; u8 pad38[6]; s8 charaStatus[4]; s8 msStatus[6]; u8 unk48; u8 pad49[3]; f32 x; f32 y; } SntZeneiWinChara;
typedef struct SntZeneiWinKoei { char name[14]; s8 charaNo; u8 padF; s16 prim; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 nowCharge; s16 maxCharge; s8 charaStatus[4]; s8 msStatus[6]; f32 x; f32 y; } SntZeneiWinKoei;
typedef struct SntZeneiWinWork { u8 state; s8 unk1; u8 pad2[2]; s32 suspend; s16 kotaiId; s16 num; s16 unkC; s16 unkE; s16 unk10; u8 pad12[2]; SntZeneiWinChara chara[3]; SntZeneiWinKoei koei; s32 unk140; } SntZeneiWinWork;
extern void SNTSTW_HideStatus(s32 id);
extern void WINCMN_GetCharaName(u8 charaNo, char *dst);
extern void WINCMN_GetCharaStatus(u8 charaNo, s8 *list);
extern void WINCMN_GetMSStatus(u8 msNo, s8 *list);
/* code */
/* Starts swapping vanguard member id with rear-guard member koeiNo: fills the incoming member panel. */
void SNTZENEIW_Kotai(s32 id, s32 koeiNo)
{
    SntZeneiWinWork *work;
    SntZeneiWinChara *chara;
    SntZeneiWinKoei *koei;
    B3d2DDrawPrim *prim;
    u8 no = koeiNo;
    s32 face;

    SNTSTW_HideStatus(id);
    work = (SntZeneiWinWork *)D_00602874->state;
    work->kotaiId = id;
    work->unkC = 0;
    chara = &work->chara[id];
    chara->state = 2;
    koei = &work->koei;
    koei->charaNo = koeiNo;
    koei->nowHp = Naibu_GetNowHp(no);
    koei->maxHp = Naibu_GetMaxHp(no);
    koei->nowTp = Naibu_GetNowTp(no);
    koei->maxTp = Naibu_GetMaxTp(no);
    koei->nowCharge = SentoNaibu_GetNowCharge(no);
    koei->maxCharge = SentoNaibu_GetMaxCharge(no);
    WINCMN_GetCharaStatus(no, work->koei.charaStatus);
    WINCMN_GetCharaName(no, koei->name);
    WINCMN_GetMSStatus(no, work->koei.msStatus);
    prim = B3D_Get2DDrawPrim(koei->prim + 0xC);
    if (koei->nowHp != 0) {
        face = GLB_DATA->unkB89[koeiNo];
    } else {
        face = GLB_DATA->unkB89[koeiNo] + 6;
    }
    prim->unk28 = win_texHList[face];
    koei->x = chara->x;
    koei->y = 418.0f;
}
