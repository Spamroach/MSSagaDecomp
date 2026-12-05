#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns the handle of the current map's model object whose id is tex, or -1. */
s32 FMAP_MlHandleSerch(s16 tex)
{
    s32 list;
    FmapModelObj *obj;

    if (tex == -1) {
        return -1;
    }
    list = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList;
    for (; func_00534038(list) == 0; list = func_00534040(list)) {
        obj = func_00533FF8(list);
        if (obj->id == tex) {
            return obj->handle;
        }
    }
    return -1;
}
