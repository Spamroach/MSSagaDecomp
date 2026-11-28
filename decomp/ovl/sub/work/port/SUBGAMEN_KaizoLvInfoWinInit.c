#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C4028;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_KaizoLvInfoWinInit(void)
{
    D_006C4028 = NULL;
}
