#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Deletes the unit (kotai) data load task. */
void SES_KotaiDataLoadTaskEnd(void)
{
    SYS_DelTask(D_005950B8);
}
