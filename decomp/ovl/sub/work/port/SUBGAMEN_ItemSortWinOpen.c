#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3F78;
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ItemSortWinWork { u8 state; s8 fade; s8 cursorAnim; u8 pad3; WinPadWork pad; s32 closing; s32 result; s32 camera; } ItemSortWinWork;
extern void func_0068E248(Task *task);
/* code */
/* Opens the item sort window: re-opens the existing task or registers a new one and resets its work. */
void SUBGAMEN_ItemSortWinOpen(void)
{
    ItemSortWinWork *work;

    if (D_006C3F78 != NULL) {
        work = (ItemSortWinWork *)D_006C3F78->state;
        work->state = 2;
        work->result = -1;
        return;
    }
    D_006C3F78 = SYS_RgstTask(func_0068E248, sizeof(ItemSortWinWork), 0x9E);
    if (D_006C3F78 == NULL) {
        PS2_SysError2("SUBGAMEN_ITEMSORTWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (ItemSortWinWork *)D_006C3F78->state;
    work->state = 0;
    work->closing = 0;
    work->cursorAnim = 0;
    work->pad.unk6 = 0;
    work->pad.unk4 = 0;
    work->pad.cursor = 0;
    work->pad.unk8 = 0;
    work->fade = 4;
    work->result = -1;
    work->pad.unk0 = 9;
    work->pad.unk2 = 9;
    work->camera = 3;
}
