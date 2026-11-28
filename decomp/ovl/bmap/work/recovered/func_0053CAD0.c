#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
void func_0053CAD0(void)
{
    s16 handle = *(s16 *)(FMAP_glb_task_info->state + 0xF2);
    if (handle != -1) MEFFECT_EffectGetWork(handle)->unk1 = 0xff;
}
