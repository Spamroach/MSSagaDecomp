#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectItemWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; WinPadWork pad; s32 itemCount; s32 result; s32 camera; s32 flags; } SelectItemWinWork;
extern Task *D_006C6448;
/* code */
/* Asks the item select window to rebuild its list after a sort. */
void SUBGAMEN_SelectItemWinRefreshForSort(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->flags |= 1;
}
