#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3F78;
/* code */
/* Clears the info window task pointer. */
void SUBGAMEN_ItemSortWinInit(void)
{
    D_006C3F78 = NULL;
}
