#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 DISC_GetStreamStat(s32 handle);
extern s32 SND_RegistEndChk(s32 handle);
/* code */
/* Checks whether loading of a registered sound has finished (1 done, 0 busy, -1 error). */
s32 SNDDRV_RegistEndChk(u16 id)
{
    s32 handle;
    s32 family;
    s32 stat;

    handle = func_00110FC0(id);
    if (handle < 0) {
        return -1;
    }
    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        stat = DISC_GetStreamStat(handle);
        if (stat == 2) {
            return 1;
        }
        if (stat == 8) {
            return -1;
        }
        return 0;
    } else if (family == 2) {
        return SND_RegistEndChk(handle);
    }
    return -1;
}
