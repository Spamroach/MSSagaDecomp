#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct KaiLvWinWork { u8 state; u8 garageNo; s8 fade; u8 pad3; s32 closing; s32 camera; } KaiLvWinWork;
extern Task *D_0064FAB0;
extern void func_00568000(Task *task);
/* code */
/* Opens the "Mod Lvl Max" window for a garage slot (or puts an already open one back into its shown state). */
void TMENU_KaiLvWinOpen(s32 garageNo)
{
    KaiLvWinWork *work;

    if (D_0064FAB0 != NULL) {
        work = (KaiLvWinWork *)D_0064FAB0->state;
        work->state = 2;
        return;
    }
    D_0064FAB0 = SYS_RgstTask(func_00568000, 0xC, 0xFE);
    if (D_0064FAB0 == NULL) {
        PS2_SysError2("TMENU_KAILVWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (KaiLvWinWork *)D_0064FAB0->state;
    work->garageNo = garageNo;
    work->fade = 4;
    work->closing = work->state = 0;
    work->camera = 0;
}
