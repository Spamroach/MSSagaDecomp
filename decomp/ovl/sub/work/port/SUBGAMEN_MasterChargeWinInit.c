#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C41D8;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_MasterChargeWinInit(void)
{
    D_006C41D8 = NULL;
}
