#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern f32 DISC_GetPlayTime(s32 handle);
/* code */
/* Returns the play position of streamed sound id in frames (30/s), or -1. */
f32 SNDDRV_GetPlayTime(u16 id)
{
    s32 family;
    s32 handle;
    f32 time;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        handle = func_00110FC0(id);
        if (handle >= 0) {
            time = DISC_GetPlayTime(handle);
            if (time >= 0.0f) {
                return (time / 100.0f) * 30.0f;
            }
        }
    }
    return -1.0f;
}
