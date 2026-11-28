#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s16 D_005ED020;
/* code */
/* Selects the battle background whose light colours SEB_DrawBg uses. */
void SEB_InitBg(s16 bgNo)
{
    D_005ED020 = bgNo;
}
