#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns nonzero once the winning data load task has finished. */
s32 SES_WinningDataLoadEndCheck(void)
{
    return ((SesLoadWork *)D_005950B8->state)->done != 0;
}
