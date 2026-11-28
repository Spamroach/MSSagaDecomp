#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void SUBGAMEN_KakuninWinReset(void);
/* code */
/* Removes the yes/no message window at once. */
void YESNOMESW_Reset(void)
{
    SUBGAMEN_KakuninWinReset();
}
