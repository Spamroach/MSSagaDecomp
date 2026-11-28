#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsTaskState { s16 mode[3]; u16 unk6[3]; u8 unkC[3]; u8 unkF[3]; } LdmsTaskState;
extern Task *D_00287BCC;
extern void func_0012BED0(Task *task);
/* code */
/* Registers the LDMS task and resets its three loader slots. */
s32 LDMS_TaskStart(u16 priority)
{
    Task *task;
    LdmsTaskState *state;
    s32 i;

    task = SYS_RgstTask(func_0012BED0, 0x16, priority);
    state = (LdmsTaskState *)task->state;
    D_00287BCC = task;
    for (i = 0; i < 3; i++) {
        state->mode[i] = 0;
        state->unk6[i] = 0xFFFF;
        state->unkC[i] = 0;
        state->unkF[i] = 2;
    }
    return 1;
}
