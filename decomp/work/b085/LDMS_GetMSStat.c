#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsTaskState { s16 mode[3]; u16 unk6[3]; u8 unkC[3]; u8 unkF[3]; } LdmsTaskState;
extern Task *D_00287BCC;
/* code */
/* Returns the MS status byte of loader slot `no` (1-based). */
u8 LDMS_GetMSStat(u8 no)
{
    LdmsTaskState *state = (LdmsTaskState *)D_00287BCC->state;

    return state->unkC[no - 1];
}
