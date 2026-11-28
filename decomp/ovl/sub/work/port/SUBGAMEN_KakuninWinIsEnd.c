#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006A7EE8;
/* code */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_KakuninWinIsEnd(void)
{
    return D_006A7EE8 == NULL;
}
