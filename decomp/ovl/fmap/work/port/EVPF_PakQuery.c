#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *D_00589ED0;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PakQuery(void)
{
    return D_00589ED0 != NULL;
}
