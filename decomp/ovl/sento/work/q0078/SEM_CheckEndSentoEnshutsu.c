#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005ED16B;
/* code */
/* Returns 1 once the battle cut-in control task has finished ending. */
s32 SEM_CheckEndSentoEnshutsu(void)
{
    return D_005ED16B == 2;
}
