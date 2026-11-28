#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C44A0;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_PartsInfoWinInit(void)
{
    D_006C44A0 = NULL;
}
