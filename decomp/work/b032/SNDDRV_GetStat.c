#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 DISC_GetStreamStat(s32 handle);
extern s32 SND_GetStat(s32 handle);
/* code */
/* Returns the play state of a sound (stream states are mapped to the driver's 0/1/2/4/5 codes). */
s32 SNDDRV_GetStat(u16 id)
{
    s32 handle;
    s32 family;

    handle = func_00110FC0(id);
    if (handle < 0) {
        return 0;
    }
    family = SNDDRVN_GetPlayFml(id);
    if (family == 0 || family == 1) {
        switch (DISC_GetStreamStat(handle)) {
        case 0:
            return 0;
        case 2:
        case 3:
            return 1;
        case 4:
        case 5:
            return 2;
        case 7:
            return 4;
        case 1:
        case 6:
        case 8:
            return 5;
        }
    } else if (family == 2) {
        return SND_GetStat(handle);
    }
    return 5;
}
