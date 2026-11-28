#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Sets mode bits in the field map task's state. */
void FMAP_TaskModeSet(s16 mode)
{
    if (FMAP_glb_task_info != NULL) {
        FMAP_glb_task_info->state[1] |= mode;
    }
}
