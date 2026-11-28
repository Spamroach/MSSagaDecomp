#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct GlbItemNumData { u8 pad0[0x7B2]; u8 num[983]; } GlbItemNumData;
typedef struct ItemNumWinWork { u8 state; s8 fade; u8 closing; u8 pad3; u16 num; u8 pad6[2]; s32 camera; } ItemNumWinWork;
extern Task *D_0064FA00;
/* code */
/* Changes the item whose owned count the "Owned" window shows (0xFFFF: no number). */
void ITEMNUMW_WinUpdate(u16 itemNo)
{
    ItemNumWinWork *work = (ItemNumWinWork *)D_0064FA00->state;

    if (itemNo != 0xFFFF) {
        work->num = (s8)((GlbItemNumData *)0x01FDD000)->num[itemNo];
    } else {
        work->num = itemNo;
    }
}
