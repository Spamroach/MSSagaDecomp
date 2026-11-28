#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffLoadWork { s32 step; s32 readId; s32 fileId; } StaffLoadWork;
extern s32 D_00519C10[];
extern Task *D_00519D88;
extern void func_00517E20(Task *task);
/* code */
/* Starts a task that preloads fading picture number index (unless the table entry is -1). */
void func_00517DA0(s32 index)
{
    s32 *entry = &D_00519C10[index];
    Task *task;
    StaffLoadWork *work;

    if (*entry != -1) {
        task = SYS_RgstTask(func_00517E20, sizeof(StaffLoadWork), 0xFF);
        work = (StaffLoadWork *)task->state;
        D_00519D88 = task;
        work->readId = -1;
        work->step = 0;
        work->fileId = *entry;
    }
}
