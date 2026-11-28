#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsTaskState { s16 mode[3]; u16 unk6[3]; u8 unkC[3]; u8 unkF[3]; } LdmsTaskState;
extern Task *D_00287BCC;
/* code */
/* Requests all three loader slots of the LDMS task to close. */
s32 LDMS_TaskClose(void)
{
    LdmsTaskState *state = (LdmsTaskState *)D_00287BCC->state;

    state->mode[2] = 2;
    state->mode[1] = 2;
    state->mode[0] = 2;
    return 1;
}
