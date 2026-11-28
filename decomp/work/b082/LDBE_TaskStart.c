#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbLoadWork { u8 step; u8 request; s8 readId; } LdbLoadWork;
extern Task *D_00286074;
extern void func_00129AD0(Task *task);
/* code */
/* Registers the battle-effect load task and resets its work. */
s32 LDBE_TaskStart(u16 priority)
{
    Task *task;
    LdbLoadWork *work;

    task = SYS_RgstTask(func_00129AD0, 3, priority);
    work = (LdbLoadWork *)task->state;
    D_00286074 = task;
    work->readId = -1;
    work->request = 0;
    work->step = 0;
    return 1;
}
