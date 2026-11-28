#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00553A28(void);
/* code */
/* Returns the first free event function slot (0 if all are used). */
s32 func_00553A28(void)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (gEvtFuncInfo[i].state == 0) {
            return i;
        }
    }
    return 0;
}
