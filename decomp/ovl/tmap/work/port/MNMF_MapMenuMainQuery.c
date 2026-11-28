#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_0058FA80;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 MNMF_MapMenuMainQuery(void)
{
    return D_0058FA80 != NULL;
}
