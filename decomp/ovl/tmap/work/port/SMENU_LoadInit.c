#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_00591A5C;
/* code */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_00591A5C = NULL;
}
