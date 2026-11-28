#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00602870;
/* code */
/* Clears the info window task pointer. */
void SNTTEKIW_Init(void)
{
    D_00602870 = NULL;
}
