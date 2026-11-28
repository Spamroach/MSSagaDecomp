#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_005450C8;
/* code */
/* Deletes the save screen task and restarts the play-time counter. */
void SL_EndGameDataSave(void)
{
    SYS_DelTask(D_005450C8);
    D_005450C8 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}
