#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectBusoWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; s16 x; s16 y; s32 loading; WinPadWork pad; s32 result; s32 camera; } SelectBusoWinWork;
extern Task *D_0064F8A8;
/* code */
/* Resumes the weapon select window: clears the result and goes back to the input state. */
void GMENU_WinSuspendOFF(void)
{
    SelectBusoWinWork *work = (SelectBusoWinWork *)D_0064F8A8->state;

    work->state = 1;
    work->closing = 0;
    work->result = -1;
}
