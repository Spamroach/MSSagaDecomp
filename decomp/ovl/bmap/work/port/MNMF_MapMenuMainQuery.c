#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00598918;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 MNMF_MapMenuMainQuery(void)
{
    return D_00598918 != NULL;
}
