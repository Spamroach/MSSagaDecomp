#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *CMMV_taskcmain;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 FMMF_FMapMainQuery(void)
{
    return CMMV_taskcmain != NULL;
}
