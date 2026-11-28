#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3AB8;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_CharaPanelInit(void)
{
    D_006C3AB8 = NULL;
}
