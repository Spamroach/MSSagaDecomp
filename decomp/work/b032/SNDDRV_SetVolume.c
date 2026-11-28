#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 func_00111160(u32 vol);
extern s32 DISC_SetVol(s32 handle, s32 vol);
extern s32 SND_SetVolume(s32 handle, u32 vol);
/* code */
/* Sets the volume (0..127) of a sound; stream volumes are converted to the stream's scale. */
s32 SNDDRV_SetVolume(u16 id, u32 vol)
{
    s32 handle;
    s32 family;

    if (vol >= 0x80) {
        return -1;
    }
    handle = func_00110FC0(id);
    if (handle < 0) {
        return -1;
    }
    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        return DISC_SetVol(handle, func_00111160(vol));
    }
    if (family == 2) {
        return SND_SetVolume(handle, vol);
    }
    return -1;
}
