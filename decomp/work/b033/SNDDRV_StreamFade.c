#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 func_00110F30(u16 id, u16 handle);
extern s32 SNDDRV_RegistSndData_SYS(s32 id);
extern s32 func_00111160(s32 volume);
extern s32 DISC_StreamFadeIn(s32 handle, s32 frames, s32 startVol, s32 endVol);
extern s32 DISC_StreamFadeOut(s32 slot, s32 arg1, s32 arg2, s32 arg3);
/* code */
/* Fades streamed sound id from startVol to endVol (registering a BGM if needed). */
s32 SNDDRV_StreamFade(u16 id, s32 frames, s32 startVol, s32 endVol, s8 stop)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        if (endVol >= startVol) {
            handle = func_00110FC0(id);
            if (handle < 0) {
                if (family != 0) {
                    return -1;
                }
                handle = SNDDRV_RegistSndData_SYS(id);
                if (handle < 0) {
                    return -1;
                }
                func_00110F30(id, handle);
            }
            return DISC_StreamFadeIn(handle, frames, func_00111160(startVol), func_00111160(endVol));
        } else {
            handle = func_00110FC0(id);
            if (handle < 0) {
                return -1;
            }
            return DISC_StreamFadeOut(handle, frames, func_00111160(endVol), stop);
        }
    }
    return -1;
}
