#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_005902FC;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PachiQuery(void)
{
    return D_005902FC != NULL;
}
