#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Deletes the battle effect playback (enshutsu saise) data load task. */
void SES_EnshutsuSaiseDataLoadTaskEnd(void)
{
    SYS_DelTask(D_005950B8);
}
