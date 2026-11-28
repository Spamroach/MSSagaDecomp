#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectBusoWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; s16 x; s16 y; s32 loading; WinPadWork pad; s32 result; s32 camera; } SelectBusoWinWork;
extern Task *D_006C50D0;
extern u16 D_006C44A8[];
/* code */
/* Returns the window's result (info[0]) and the item number under the cursor (info[1]). */
void SUBGAMEN_SelectBusoWinGetInfo(s32 *info)
{
    SelectBusoWinWork *work = (SelectBusoWinWork *)D_006C50D0->state;

    info[0] = work->result;
    info[1] = D_006C44A8[work->pad.unk6 + work->pad.cursor];
}
