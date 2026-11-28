#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EvtFuncInfo { s32 unk0; u8 state; u8 pad5[3]; } EvtFuncInfo;
extern EvtFuncInfo gEvtFuncInfo[18];
/* code */
/* Clears finished event function slots (state 2); returns 1 when none is still running. */
s32 func_00106D78(void)
{
    s32 busy = 0;
    EvtFuncInfo *info = gEvtFuncInfo;
    s32 i;

    for (i = 0; i < 18; i++, info++) {
        if (info->state == 1) {
            busy = 1;
        } else if (info->state == 2) {
            info->state = 0;
        }
    }
    return busy ^ 1;
}
