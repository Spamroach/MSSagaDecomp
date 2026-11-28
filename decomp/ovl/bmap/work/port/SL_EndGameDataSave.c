#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632448;
/* code */
/* Deletes the save screen task and restarts the play-time counter. */
void SL_EndGameDataSave(void)
{
    SYS_DelTask(D_00632448);
    D_00632448 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}
