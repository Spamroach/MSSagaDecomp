#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct TitleMainWork { s32 step; u8 pad4[8]; s32 unkC; s32 unk10; u8 pad14[0x10]; u8 mode; u8 unk25; u8 pad26[2]; } TitleMainWork;
extern void func_0052B3F0(Task *task);
extern Task *D_00545EB0;
/* code */
/* Starts the title screen task in the given mode and forbids soft reset while it sets up. */
void TITLE_StartTitle(u8 mode)
{
    Task *task;
    TitleMainWork *work;

    task = SYS_RgstTask(func_0052B3F0, sizeof(TitleMainWork), 0xFF);
    D_00545EB0 = task;
    work = (TitleMainWork *)task->state;
    work->mode = mode;
    work->step = 0;
    work->unkC = 0;
    work->unk10 = 0;
    work->unk25 = 0;
    SYS_SetValResetKyokaFlag(0);
}
