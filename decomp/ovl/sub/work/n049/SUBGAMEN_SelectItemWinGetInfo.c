#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectItemWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; WinPadWork pad; s32 itemCount; s32 result; s32 camera; s32 flags; } SelectItemWinWork;
extern Task *D_006C6448;
extern u16 D_006C54E8[];
extern u8 D_006C5C98[];
/* code */
/* Returns the item select window's result, the item under the cursor (0xFFFF when none is left) and the cursor's column. */
void SUBGAMEN_SelectItemWinGetInfo(s32 *info)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;
    s32 index;
    u16 *item;

    info[0] = work->result;
    index = work->pad.unk6 + work->pad.cursor;
    item = &D_006C54E8[index];
    if (*item != 0xFFFF && D_006C5C98[index] == 0) {
        info[1] = 0xFFFF;
    } else {
        info[1] = *item;
    }
    info[2] = (u16)work->pad.cursor & 1;
}
