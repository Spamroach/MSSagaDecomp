#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_00543514;
extern s32 D_00543518;
/* code */
/* Returns the result of the name input once its task is gone, 0 while it runs. */
s32 INPUTCHARANAME_IsEnd(void)
{
    if (D_00543514 != NULL) {
        return 0;
    }
    return D_00543518;
}
