#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C6448;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_SelectItemWinInit(void)
{
    D_006C6448 = NULL;
}
