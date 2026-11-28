#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3AB0;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_PilotInfoWinInit(void)
{
    D_006C3AB0 = NULL;
}
