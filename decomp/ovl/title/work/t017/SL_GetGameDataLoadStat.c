#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlLoadWork { s32 state; u8 pad4[8]; s32 stat; s32 padOn; s32 unk14; s32 unk18; } SlLoadWork;
extern Task *D_005450C8;
/* code */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataLoadStat(void)
{
    return ((SlLoadWork *)D_005450C8->state)->stat;
}
