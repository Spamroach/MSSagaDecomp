#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 func_001111E8(s32 vol);
extern s32 DISC_GetVol(s32 handle);
extern s32 DISC_GetVolumeTbl(s16 id);
extern s32 SND_GetVolumeTbl(s16 se);
/* code */
/* Returns the volume (0..127) of a sound: the live stream volume or the table volume. */
s32 SNDDRV_GetVolume(u16 id)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        handle = func_00110FC0(id);
        if (handle >= 0) {
            return func_001111E8(DISC_GetVol(handle));
        }
        return func_001111E8(DISC_GetVolumeTbl(handle));
    }
    return SND_GetVolumeTbl(id - 0xFC);
}
