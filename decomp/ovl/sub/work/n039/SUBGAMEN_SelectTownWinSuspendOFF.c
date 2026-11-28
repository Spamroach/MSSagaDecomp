#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectTownWinWork { u8 state; u8 loadState; s8 fade; s8 closing; s32 cursorAnim; WinPadWork pad; s32 result; s32 readId; s32 texture; s32 camera; } SelectTownWinWork;
extern Task *D_006C5240;
/* code */
/* Resumes the town select window and clears its result. */
void SUBGAMEN_SelectTownWinSuspendOFF(void)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;

    work->result = -1;
    work->closing = 0;
}
