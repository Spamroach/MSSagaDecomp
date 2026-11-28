#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EvtFuncInfo { s32 unk0; u8 state; u8 pad5[3]; } EvtFuncInfo;
extern EvtFuncInfo gEvtFuncInfo[18];
/* code */
/* Returns 1 if any event function slot is still running (state 1). */
s32 func_00106D38(void)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (gEvtFuncInfo[i].state == 1) {
            return 1;
        }
    }
    return 0;
}
