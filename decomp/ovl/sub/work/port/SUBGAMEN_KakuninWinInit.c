#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006A7EE8;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_KakuninWinInit(void)
{
    D_006A7EE8 = NULL;
}
