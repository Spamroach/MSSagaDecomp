#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 DISC_StreamFadeOut(s32 slot, s32 arg1, s32 arg2, s32 arg3);
extern s32 SND_FadeOut(s32 frames);
/* code */
/* Fades out sound id: streams via DISC, SPU sounds via SND. */
s32 SNDDRV_FadeOut(u16 id, s32 frames)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        handle = func_00110FC0(id);
        if (handle < 0) {
            return -1;
        }
        return DISC_StreamFadeOut(handle, frames, -0x12C, 1);
    }
    if (family == 2) {
        return SND_FadeOut(frames);
    }
    return -1;
}
