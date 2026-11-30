#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntKoeiWinChara { u8 state; u8 selected; u8 charaNo; s8 chargeDiff; char name[14]; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; u8 pad1A[2]; f32 x; f32 y; } SntKoeiWinChara;
typedef struct SntKoeiWinWork { u8 state; u8 pad1; s16 num; s16 unk4; u8 pad6[2]; SntKoeiWinChara chara[3]; s32 suspend; s32 unk78; } SntKoeiWinWork;
extern void func_0057CD10(Task *task);
extern void WINCMN_GetCharaName(u8 charaNo, char *dst);
/* code */
/* Opens the rear-guard (koei) status window: registers its task and fills one panel per rear-guard member. */
void SNTKOEIW_Open(void)
{
    SntKoeiWinWork *work;
    SntKoeiWinChara *chara;
    Task *task;
    s32 i;

    if (D_00601B60 != NULL) {
        work = (SntKoeiWinWork *)D_00601B60->state;
        work->state = 1;
        return;
    }
    task = SYS_RgstTask(func_0057CD10, sizeof(SntKoeiWinWork), 0xFE);
    work = (SntKoeiWinWork *)task->state;
    D_00601B60 = task;
    work->state = 0;
    work->num = WINCMN_GetKoeiNum();
    work->unk4 = 4;
    work->unk78 = 3;
    work->suspend = 0;
    for (i = work->num - 1; i >= 0; i--) {
        chara = &work->chara[i];
        chara->y = 417.0f;
        chara->state = 1;
        chara->selected = 0;
        chara->unk14 = 0;
        chara->x = 0x36 + i * 0x94;
        chara->charaNo = i + 3;
        chara->nowCharge = SentoNaibu_GetNowCharge(i + 3);
        chara->maxCharge = SentoNaibu_GetMaxCharge(i + 3);
        chara->prim = 0x2C8 + i * 3;
        chara->chargeDiff = 0;
        WINCMN_GetCharaName(chara->charaNo, chara->name);
    }
}
