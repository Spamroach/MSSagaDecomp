#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00601700;
extern void SNTANALYSEW_Init(void);
/* code */
/* Clears the all-enemy list window task and initialises the analysis window. */
void SNTALLW_Init(void)
{
    D_00601700 = NULL;
    SNTANALYSEW_Init();
}
