#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void SUBGAMEN_KakuninWinClose(void);
/* code */
/* Closes the yes/no message window. */
void YESNOMESW_Close(void)
{
    SUBGAMEN_KakuninWinClose();
}
