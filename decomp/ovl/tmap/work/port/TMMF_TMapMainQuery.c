#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *CMMV_taskcmain;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 TMMF_TMapMainQuery(void)
{
    return CMMV_taskcmain != NULL;
}
