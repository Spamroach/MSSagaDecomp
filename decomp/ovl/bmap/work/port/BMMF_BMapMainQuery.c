#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *CMMV_taskcmain;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 BMMF_BMapMainQuery(void)
{
    return CMMV_taskcmain != NULL;
}
