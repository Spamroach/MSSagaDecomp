#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632448;
/* code */
/* Deletes the game-data load task and allows soft reset again. */
void SL_EndGameDataLoad(void)
{
    SYS_DelTask(D_00632448);
    D_00632448 = NULL;
    SYS_SetValResetKyokaFlag(1);
}
