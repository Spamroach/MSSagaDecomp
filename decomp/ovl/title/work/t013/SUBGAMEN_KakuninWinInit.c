#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_0052ED80;
/* code */
/* Clears the confirmation window's task pointer. */
void SUBGAMEN_KakuninWinInit(void)
{
    D_0052ED80 = NULL;
}
