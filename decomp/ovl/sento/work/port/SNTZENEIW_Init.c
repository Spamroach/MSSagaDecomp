#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00602874;
/* code */
/* Clears the info window task pointer. */
void SNTZENEIW_Init(void)
{
    D_00602874 = NULL;
}
