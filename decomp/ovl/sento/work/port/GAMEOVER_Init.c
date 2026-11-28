#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *win_pTask;
/* code */
/* Clears the info window task pointer. */
void GAMEOVER_Init(void)
{
    win_pTask = NULL;
}
