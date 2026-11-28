#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006A6610;
/* code */
/* Returns 1 while the sub-screen main task exists. */
s32 SBMF_SubMainQuery(void)
{
    return D_006A6610 != NULL;
}
