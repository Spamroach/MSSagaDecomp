#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 1 once the unit (kotai) data load task has finished. */
s32 SES_KotaiDataLoadEndCheck(void)
{
    return ((SesLoadWork *)D_005950B8->state)->done != 0;
}
