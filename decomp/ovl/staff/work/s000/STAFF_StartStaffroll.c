#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffRollWork { s32 step; s32 unk4; s32 frame; s32 unkC; s32 unk10; s16 fade; s16 unk16; s8 unk18; s8 unk19; } StaffRollWork;
extern s32 D_00519D80;
extern Task *D_00519D84;
extern Task *D_00519D88;
extern void func_00516C00(Task *task);
/* code */
/* Registers the staff-roll task and clears its work area. */
void STAFF_StartStaffroll(void)
{
    Task *task;
    StaffRollWork *work;

    task = SYS_RgstTask(func_00516C00, sizeof(StaffRollWork), 0xFF);
    work = (StaffRollWork *)task->state;
    D_00519D80 = (s32)task;
    work->step = 0;
    work->unk4 = -1;
    work->frame = 0;
    work->unkC = 0;
    work->unk10 = 0;
    work->fade = 0;
    work->unk16 = 0;
    work->unk18 = 0;
    work->unk19 = 0;
    D_00519D84 = 0;
    D_00519D88 = 0;
}
