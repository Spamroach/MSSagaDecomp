#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *FMAP_glb_task_info;
/* code */
s32 FMAP_TaskTrg(void)
{
    if (FMAP_glb_task_info == NULL) return 0;
    return ((s32 *)FMAP_glb_task_info->state)[4];
}
