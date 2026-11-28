#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_00543920;
/* code */
/* Clears the info window task pointer. */
void INFOW_Init(void)
{
    D_00543920 = NULL;
}
