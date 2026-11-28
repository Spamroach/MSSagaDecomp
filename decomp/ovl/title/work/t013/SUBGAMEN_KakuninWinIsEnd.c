#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_0052ED80;
/* code */
/* Returns 1 when the confirmation window's task is gone. */
s32 SUBGAMEN_KakuninWinIsEnd(void)
{
    return D_0052ED80 == NULL;
}
