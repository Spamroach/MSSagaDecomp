#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 DISC_IsReadyPlayStart(s32 slot);
/* code */
/* Returns whether the stream started for sound id is ready to play (-1 if it is not a stream). */
s32 SNDDRV_IsReadyPlayStart(u16 id)
{
    s32 handle;

    if ((u32)SNDDRVN_GetPlayFml(id) >= 2) {
        return -1;
    }
    handle = func_00110FC0(id);
    if (handle < 0) {
        return -1;
    }
    return DISC_IsReadyPlayStart(handle);
}
