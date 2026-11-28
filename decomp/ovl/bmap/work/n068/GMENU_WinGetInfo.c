#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuWinWork { u8 state; u8 ecapMode; u8 fade; u8 suspend; u8 unk4; s8 kind; u8 updated; u8 unk7; s16 dispLines; s16 itemCount; s16 unkC; s16 top; s16 unk10; s16 cursor; s32 result; s32 camera; } GmenuWinWork;
extern Task *D_00630EA8;
typedef struct GmenuWinInfo { s32 result; s32 itemNo; s32 locked; } GmenuWinInfo;
extern u16 D_00630EB0[40];
/* code */
/* Reports the window's result, the item under the cursor and whether that item is locked now. */
void GMENU_WinGetInfo(GmenuWinInfo *info)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;

    info->result = work->result;
    info->itemNo = D_00630EB0[work->top + work->cursor];
    if ((u32)(EvtGetHensu(6) - 0xBA) < 3 && info->itemNo != 0x38E && info->itemNo != 0xFFFF) {
        info->locked = -1;
    } else {
        info->locked = 0;
    }
}
