#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C65E4;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_SelectTechWinInit(void)
{
    D_006C65E4 = NULL;
}
