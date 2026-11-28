#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00602868;
/* code */
/* Clears the info window task pointer. */
void SNTEND_Init(void)
{
    D_00602868 = NULL;
}
