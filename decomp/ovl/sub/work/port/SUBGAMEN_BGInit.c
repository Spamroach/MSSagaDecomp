#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C53EC;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_BGInit(void)
{
    D_006C53EC = NULL;
}
