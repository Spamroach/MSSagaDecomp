#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_00543F40;
/* code */
/* Clears the name input task pointer. */
void INPUTNAME_Init(void)
{
    D_00543F40 = NULL;
}
