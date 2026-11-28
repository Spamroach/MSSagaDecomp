#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Deletes the winning data load task. */
void SES_WinningDataLoadTaskEnd(void)
{
    SYS_DelTask(D_005950B8);
}
