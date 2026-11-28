#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbnState { u16 step; s8 bone; s8 readId; } LdbnState;
extern void func_001293F0(Task *task);
extern Task *D_00286068;
extern s32 boneModelHandle;
/* code */
/* Registers the bone model loader task and resets its state. */
s32 LDBN_TaskStart(u16 priority)
{
    Task *task = SYS_RgstTask(func_001293F0, 4, priority);

    D_00286068 = task;
    ((LdbnState *)task->state)->step = 0;
    boneModelHandle = 0;
    return 1;
}
