#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 DISC_StreamFadeOut(s32 slot, s32 arg1, s32 arg2, s32 arg3);
extern void SND_StopSE(s32 handle);
/* code */
/* Stops a sound: streams fade out over 15 frames, sound effects stop at once. */
s32 SNDDRV_StopSound(u16 id)
{
    s32 handle;
    s32 family;
    s32 ret;

    handle = func_00110FC0(id);
    if (handle < 0) {
        return -1;
    }
    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        ret = DISC_StreamFadeOut(handle, 0xF, -0x12C, 1);
        return (ret < 0) ? -1 : 1;
    } else if (family == 2) {
        SND_StopSE(handle);
        return 0;
    }
    return -1;
}
