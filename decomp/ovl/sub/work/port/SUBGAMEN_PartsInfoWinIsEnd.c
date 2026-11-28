#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C44A0;
/* code */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_PartsInfoWinIsEnd(void)
{
    return D_006C44A0 == NULL;
}
