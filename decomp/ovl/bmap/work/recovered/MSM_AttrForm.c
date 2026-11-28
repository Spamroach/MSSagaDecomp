#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
s32 MSM_AttrForm(Task *task, s32 mask)
{
    return (((s32 *)task->state)[12] & mask) != 0;
}
