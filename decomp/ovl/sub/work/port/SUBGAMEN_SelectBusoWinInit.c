#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C50D0;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_SelectBusoWinInit(void)
{
    D_006C50D0 = NULL;
}
