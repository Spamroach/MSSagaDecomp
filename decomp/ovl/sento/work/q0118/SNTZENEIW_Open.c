#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntZeneiWinChara { u8 state; char name[14]; u8 unkF; u8 charaNo; u8 pad11; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 unk22; s16 unk24; s16 unk26; s16 unk28; s16 unk2A; s16 unk2C; s16 unk2E; s16 unk30; s16 unk32; s16 unk34; s16 unk36; u8 pad38[6]; s8 charaStatus[4]; s8 msStatus[6]; u8 unk48; u8 pad49[3]; f32 x; f32 y; } SntZeneiWinChara;
typedef struct SntZeneiWinKoei { char name[14]; s8 charaNo; u8 padF; s16 prim; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 nowCharge; s16 maxCharge; s8 charaStatus[4]; s8 msStatus[6]; f32 x; f32 y; } SntZeneiWinKoei;
typedef struct SntZeneiWinWork { u8 state; s8 unk1; u8 pad2[2]; s32 suspend; s16 kotaiId; s16 num; s16 unkC; s16 unkE; s16 unk10; u8 pad12[2]; SntZeneiWinChara chara[3]; SntZeneiWinKoei koei; s32 unk140; } SntZeneiWinWork;
extern void func_00587ED0(Task *task);
extern void WINCMN_GetCharaName(u8 charaNo, char *dst);
extern void WINCMN_GetCharaStatus(u8 charaNo, s8 *list);
extern void WINCMN_GetMSStatus(u8 msNo, s8 *list);
/* code */
/* Opens the vanguard (zenei) status window: registers its task and fills one panel per vanguard member. */
void SNTZENEIW_Open(void)
{
    SntZeneiWinWork *work;
    SntZeneiWinChara *chara;
    Task *task;
    s32 msParam[8];
    s32 i;

    if (D_00602874 != NULL) {
        work = (SntZeneiWinWork *)D_00602874->state;
        work->state = 1;
        return;
    }
    task = SYS_RgstTask(func_00587ED0, sizeof(SntZeneiWinWork), 0xFD);
    work = (SntZeneiWinWork *)task->state;
    D_00602874 = task;
    work->state = 0;
    work->num = WINCMN_GetZeneiNum();
    work->unk10 = 4;
    work->unk1 = -1;
    work->kotaiId = -1;
    work->unk140 = 3;
    work->suspend = 0;
    work->unkE = 0;
    for (i = work->num - 1; i >= 0; i--) {
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0, msParam, 0);
        chara = &work->chara[i];
        chara->y = 336.0f;
        chara->charaNo = i;
        chara->x = 5 + i * 0xA6;
        chara->state = 0;
        chara->unkF = 0;
        chara->unk14 = 0;
        chara->nowHp = msParam[0];
        chara->maxHp = msParam[1];
        chara->nowTp = Naibu_GetNowTp(i);
        chara->maxTp = Naibu_GetMaxTp(i);
        chara->nowCharge = SentoNaibu_GetNowCharge(i);
        chara->maxCharge = SentoNaibu_GetMaxCharge(i);
        chara->unk2A = 0;
        chara->unk36 = 0;
        chara->unk48 = 0;
        chara->unk28 = 0;
        chara->unk26 = 0;
        chara->unk24 = 0;
        chara->unk22 = 0;
        chara->unk34 = 0;
        chara->unk32 = 0;
        chara->unk30 = 0;
        chara->unk2E = 0;
        chara->prim = 0x417 + i * 0x35;
        WINCMN_GetCharaStatus(i, chara->charaStatus);
        WINCMN_GetCharaName(i, chara->name);
        WINCMN_GetMSStatus(i, chara->msStatus);
    }
    work->koei.prim = 0x4B6;
}
