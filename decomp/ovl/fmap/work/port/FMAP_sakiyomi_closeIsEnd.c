#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern s32 FMAP_glb_task_saki_info;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 FMAP_sakiyomi_closeIsEnd(void)
{
    return FMAP_glb_task_saki_info == 0;
}
