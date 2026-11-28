#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Registers sound `code`, pauses its stream and starts it; returns 1 when everything succeeded. */
s32 func_0051EB10(s32 code)
{
    u16 id;

    id = code;
    if (SNDDRV_RegistSndData_SYS(id) < 0) {
        return 0;
    }
    if (SNDDRVN_StreamPause(id, 1) < 0) {
        return 0;
    }
    if (SNDDRV_StartSound(id) < 0) {
        return 0;
    }
    return 1;
}
