#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005ED158;
/* code */
/* Returns nonzero once the battle data load task has finished. */
s32 SEM_CheckEndLoadSentoData(void)
{
    return D_005ED158;
}
