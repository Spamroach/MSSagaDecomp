#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void FADE_Reset(void);
/* code */
/* Removes the fade task and its resources. */
void GAMEOVER_End(void)
{
    FADE_Reset();
}
