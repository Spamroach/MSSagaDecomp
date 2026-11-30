#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntKoeiWinChara { u8 state; u8 selected; u8 charaNo; s8 chargeDiff; char name[14]; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; u8 pad1A[2]; f32 x; f32 y; } SntKoeiWinChara;
typedef struct SntKoeiWinWork { u8 state; u8 pad1; s16 num; s16 unk4; u8 pad6[2]; SntKoeiWinChara chara[3]; s32 suspend; s32 unk78; } SntKoeiWinWork;
/* code */
/* Starts closing the rear-guard window and all of its member panels. */
void SNTKOEIW_Close(void)
{
    SntKoeiWinWork *work = (SntKoeiWinWork *)D_00601B60->state;
    s32 i;

    work->state = 2;
    for (i = 0; i < work->num; i++) {
        work->chara[i].state = 2;
    }
}
