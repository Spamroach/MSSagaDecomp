#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s32 unk4[14]; } FmapIventInfo;
/* code */
/* Copies the field map's pending event info into *info; returns whether an event is pending. */
s32 FMAP_IventChk(FmapIventInfo *info)
{
    FmapIventInfo *ivent = (FmapIventInfo *)(FMAP_glb_task_info->state + 0x18);

    *info = *ivent;
    return ivent->active != 0;
}
