#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *D_00589ED4;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PachiQuery(void)
{
    return D_00589ED4 != NULL;
}
