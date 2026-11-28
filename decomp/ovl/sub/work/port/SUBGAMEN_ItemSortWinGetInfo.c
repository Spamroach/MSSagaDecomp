#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ItemSortWinWork { u8 state; s8 fade; s8 cursorAnim; u8 pad3; WinPadWork pad; s32 closing; s32 result; s32 camera; } ItemSortWinWork;
extern Task *D_006C3F78;
/* code */
/* Returns the result of the item sort window and the selected entry (pad.unk6 + pad.cursor). */
void SUBGAMEN_ItemSortWinGetInfo(s32 *info)
{
    ItemSortWinWork *work = (ItemSortWinWork *)D_006C3F78->state;

    info[0] = work->result;
    info[1] = work->pad.unk6 + work->pad.cursor;
}
