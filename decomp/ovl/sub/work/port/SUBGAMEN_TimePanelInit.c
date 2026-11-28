#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C6628;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_TimePanelInit(void)
{
    D_006C6628 = NULL;
}
