#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void SUBGAMEN_KakuninWinReset(void);
/* code */
/* Resets the auto-play confirmation window. */
void AUTOSOBI_WinReset(void)
{
    SUBGAMEN_KakuninWinReset();
}
