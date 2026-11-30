#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unit; u8 active; u8 pad3; s16 fade; u8 pad6[2]; s32 padData; s32 camera; s32 padMask; u32 lastVsync; } Sub6A2358Work;
extern void SNTANALYSEW_Open(s32 unit, s32 padMask);
extern void SNTANALYSE_Start(s32 unit);
/* code */
/* Opens the analyse window for a unit (closed with the Circle/Cross buttons) without the active flag. */
void SNTANALYSE_Start(s32 unit)
{
    SNTANALYSEW_Open(unit, 0x60);
    ((Sub6A2358Work *)D_00601750->state)->active = 0;
}
