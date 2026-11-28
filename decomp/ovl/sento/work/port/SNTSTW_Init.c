#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *sntstw_pTask;
/* code */
/* Clears the info window task pointer. */
void SNTSTW_Init(void)
{
    sntstw_pTask = NULL;
}
