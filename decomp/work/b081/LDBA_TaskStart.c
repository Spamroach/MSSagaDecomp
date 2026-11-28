#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbaState { u8 active; u8 request; s8 readId; } LdbaState;
extern void func_00129700(Task *task);
extern Task *D_0028606C;
/* code */
/* Registers the battle animation loader task and resets its state. */
s32 LDBA_TaskStart(u16 priority)
{
    Task *task = SYS_RgstTask(func_00129700, 3, priority);
    LdbaState *state;

    D_0028606C = task;
    state = (LdbaState *)task->state;
    state->readId = -1;
    state->request = 0;
    state->active = 0;
    return 1;
}
