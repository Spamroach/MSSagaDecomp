#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void SNTANALYSE_Start(s32 unit);
/* code */
/* Opens the analyse window for a unit (closed with the Circle/Cross buttons) without the active flag. */
void SNTANALYSE_Start(s32 unit)
{
    SNTANALYSEW_Open(unit, 0x60);
    ((Sub6A2358Work *)D_00601750->state)->active = 0;
}
