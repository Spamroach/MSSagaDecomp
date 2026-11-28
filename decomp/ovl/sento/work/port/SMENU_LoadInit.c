#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005C80DC;
/* code */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_005C80DC = NULL;
}
