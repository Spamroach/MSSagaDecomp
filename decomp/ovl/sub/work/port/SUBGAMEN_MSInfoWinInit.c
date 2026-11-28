#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C43E8;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_MSInfoWinInit(void)
{
    D_006C43E8 = NULL;
}
