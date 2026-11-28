#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_006539C8;
/* code */
/* Deletes the game-data load task and allows soft reset again. */
void SL_EndGameDataLoad(void)
{
    SYS_DelTask(D_006539C8);
    D_006539C8 = NULL;
    SYS_SetValResetKyokaFlag(1);
}
