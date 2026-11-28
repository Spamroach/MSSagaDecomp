#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C5240;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_SelectTownWinInit(void)
{
    D_006C5240 = NULL;
}
