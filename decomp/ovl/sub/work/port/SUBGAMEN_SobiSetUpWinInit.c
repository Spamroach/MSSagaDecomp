#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C53E0;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_SobiSetUpWinInit(void)
{
    D_006C53E0 = NULL;
}
