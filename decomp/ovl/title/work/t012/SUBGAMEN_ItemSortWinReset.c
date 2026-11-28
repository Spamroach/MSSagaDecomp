#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ItemSortWinWork { u8 state; s8 fade; s8 cursorAnim; u8 pad3; WinPadWork pad; s32 closing; s32 result; s32 camera; } ItemSortWinWork;
extern Task *D_005439D8;
extern void func_0051CFE8(void);
/* code */
/* Deletes the item sort window task (releasing its drawing resources if it got as far as creating them). */
void SUBGAMEN_ItemSortWinReset(void)
{
    if (D_005439D8 != NULL) {
        if (((ItemSortWinWork *)D_005439D8->state)->state != 0) {
            func_0051CFE8();
        }
        SYS_DelTask(D_005439D8);
        D_005439D8 = NULL;
    }
}
