#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbaState { u8 active; u8 request; s8 readId; } LdbaState;
extern Task *D_0028606C;
/* code */
/* Requests a battle animation load; ignored while a different request is pending. */
s32 LDBA_SetBtlAnm(u8 request)
{
    LdbaState *state = (LdbaState *)D_0028606C->state;

    if (state->active == 0) {
        state->request = request;
        state->active = 1;
    } else if (state->request != request && state->request == 0 && request == 1) {
        state->request = request;
    }
    return 1;
}
