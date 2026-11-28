#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 DISC_SetPan(s32 handle, s32 arg1, s32 pan);
/* code */
/* Sets the pan of streamed sound id (streamed SEs are always centred). */
s32 SNDDRV_Panpot(u16 id, s32 arg1, s32 pan)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0) {
        handle = func_00110FC0(id);
        if (handle < 0) {
            return -1;
        }
        return DISC_SetPan(handle, arg1, pan);
    }
    if (family == 1) {
        handle = func_00110FC0(id);
        if (handle < 0) {
            return -1;
        }
        return DISC_SetPan(handle, arg1, 0);
    }
    return -1;
}
