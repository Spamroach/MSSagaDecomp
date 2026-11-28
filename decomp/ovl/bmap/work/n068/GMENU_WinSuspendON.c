#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuWinWork { u8 state; u8 ecapMode; u8 fade; u8 suspend; u8 unk4; s8 kind; u8 updated; u8 unk7; s16 dispLines; s16 itemCount; s16 unkC; s16 top; s16 unk10; s16 cursor; s32 result; s32 camera; } GmenuWinWork;
extern Task *D_00630EA8;
/* code */
/* Suspends the E-CAP exchange window: a running window goes to the suspended state. */
void GMENU_WinSuspendON(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;

    if (work->state != 0) {
        work->state = 2;
    }
    work->suspend = 1;
}
