#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void SUBGAMEN_KakuninWinClose(void);
/* code */
/* Closes the auto-equip choice window. */
void AUTOSOBI_WinClose(void)
{
    SUBGAMEN_KakuninWinClose();
}
