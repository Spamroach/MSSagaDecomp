#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbnState { u16 step; s8 bone; s8 readId; } LdbnState;
extern Task *D_00286068;
/* code */
/* Requests loading of a bone model and starts the loader. */
s32 LDBN_SetBone(s8 bone)
{
    LdbnState *state = (LdbnState *)D_00286068->state;

    state->step = 1;
    state->bone = bone;
    return 1;
}
