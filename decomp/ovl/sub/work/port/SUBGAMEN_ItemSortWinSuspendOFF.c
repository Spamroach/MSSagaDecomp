#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ItemSortWinWork { u8 state; s8 fade; s8 cursorAnim; u8 pad3; WinPadWork pad; s32 closing; s32 result; s32 camera; } ItemSortWinWork;
extern Task *D_006C3F78;
/* code */
/* Resumes the item sort window and clears its result. */
void SUBGAMEN_ItemSortWinSuspendOFF(void)
{
    ItemSortWinWork *work = (ItemSortWinWork *)D_006C3F78->state;

    work->state = 1;
    work->closing = 0;
    work->result = -1;
}
