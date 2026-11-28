#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectBusoWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; s16 x; s16 y; s32 loading; WinPadWork pad; s32 result; s32 camera; } SelectBusoWinWork;
extern Task *D_006C50D0;
extern s8 D_006C5118;
/* code */
/* Hides the weapon select window and puts its task in the hidden state. */
void SUBGAMEN_SelectBusoWinDispOFF(void)
{
    SelectBusoWinWork *work;

    D_006C5118 = 1;
    work = (SelectBusoWinWork *)D_006C50D0->state;
    work->state = 2;
}
