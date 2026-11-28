#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00594CFC;
/* code */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_00594CFC = NULL;
}
