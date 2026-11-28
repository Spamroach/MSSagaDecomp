#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00601750;
typedef struct SlLoadWork { s32 state; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; } SlLoadWork;
/* code */
/* Returns the status of the game-data load task. */
s32 SNTANALYSEW_GetPaddata(void)
{
    return ((SlLoadWork *)D_00601750->state)->stat;
}
