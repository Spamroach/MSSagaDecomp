#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *D_00585BBC;
/* code */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_00585BBC = NULL;
}
