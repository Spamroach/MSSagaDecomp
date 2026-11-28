#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00601B60;
/* code */
/* Clears the info window task pointer. */
void SNTKOEIW_Init(void)
{
    D_00601B60 = NULL;
}
