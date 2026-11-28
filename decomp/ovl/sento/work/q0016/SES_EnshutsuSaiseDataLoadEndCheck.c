#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 1 once the battle effect playback (enshutsu saise) data load task has finished. */
s32 SES_EnshutsuSaiseDataLoadEndCheck(void)
{
    return ((SesLoadWork *)D_005950B8->state)->done != 0;
}
