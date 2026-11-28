#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 win_pTask;
/* code */
/* Returns 1 once the staff-roll task is gone. */
s32 GAMEOVER_IsEnd(void)
{
    return win_pTask == 0;
}
