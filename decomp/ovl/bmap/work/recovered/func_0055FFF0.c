#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_0055FFF0(void);
/* code */
s32 func_0055FFF0(void)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (gEvtFuncInfo[i].state == 0) {
            return i;
        }
    }
    return 0;
}
