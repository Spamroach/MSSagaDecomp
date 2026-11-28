#include "common.h"
#include "game_decls.h"
#include "emov_decls.h"
/* decls */
typedef struct SlLoadWork { s32 state; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; } SlLoadWork;
extern Task *D_00537AC4;
/* code */
/* Returns the status of the game-data load task. */
s32 SL_GetSaveKakuninStat(void)
{
    return ((SlLoadWork *)D_00537AC4->state)->stat;
}
