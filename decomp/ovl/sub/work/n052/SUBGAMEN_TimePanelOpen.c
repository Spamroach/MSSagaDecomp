#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct TimePanelWork { u8 state; u8 fade; u8 unk2; u8 pad3; s32 unk4; s32 camera; } TimePanelWork;
extern Task *D_006C6628;
extern void func_006A0410(Task *task);
/* code */
/* Opens the play time panel: starts its task, or reopens the panel when the task already runs. */
void SUBGAMEN_TimePanelOpen(void)
{
    TimePanelWork *work;

    if (D_006C6628 != NULL) {
        work = (TimePanelWork *)D_006C6628->state;
        work->state = 2;
        return;
    }
    D_006C6628 = SYS_RgstTask(func_006A0410, sizeof(TimePanelWork), 0);
    if (D_006C6628 == NULL) {
        PS2_SysError2("SUBGAMEN_TIMEPANLEOPEN::RGST TASK FAILED\n");
    }
    work = (TimePanelWork *)D_006C6628->state;
    work->fade = 4;
    work->state = 0;
    work->unk4 = 0;
    work->unk2 = 0;
    work->camera = 3;
}
