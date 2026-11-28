#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern s32 SUBGAMEN_KakuninWinIsEnd(void);
/* code */
/* Returns 1 when the auto-play confirmation window has closed. */
s32 AUTOSOBI_WinIsEnd(void)
{
    return SUBGAMEN_KakuninWinIsEnd();
}
