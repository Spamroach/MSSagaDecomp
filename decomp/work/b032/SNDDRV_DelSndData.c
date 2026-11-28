#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern s32 func_00110FC0(u16 id);
extern s32 func_00111040(u16 id);
extern void DISC_DelSeData(u16 id);
extern void SND_DeleteHDBD(s32 handle);
/* code */
/* Releases the data registered for a sound (streamed SE data or an HD/BD bank). */
s32 SNDDRV_DelSndData(u16 id)
{
    s32 family;
    s32 handle;

    family = SNDDRVN_GetPlayFml(id);
    if (family == 0) {
        return 0;
    } else if (family == 1) {
        DISC_DelSeData(id);
        return 0;
    } else if (family == 2) {
        handle = func_00110FC0(id);
        if (func_00111040(id) > 0) {
            return -1;
        }
        SND_DeleteHDBD(handle);
        return 0;
    }
    return -1;
}
