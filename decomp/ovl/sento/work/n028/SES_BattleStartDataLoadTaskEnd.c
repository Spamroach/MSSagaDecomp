#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B8;
/* code */
/* Deletes the battle data load task. */
void SES_BattleStartDataLoadTaskEnd(void)
{
    SYS_DelTask(D_005950B8);
}
