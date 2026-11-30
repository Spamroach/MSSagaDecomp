#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unit; u8 active; u8 pad3; s16 fade; u8 pad6[2]; s32 padData; s32 camera; s32 padMask; u32 lastVsync; } Sub6A2358Work;
extern void SNTANALYSEW_Updata(s32 unit);
/* code */
/* Switches the analyse window to another unit. */
void SNTANALYSEW_Updata(s32 unit)
{
    ((Sub6A2358Work *)D_00601750->state)->unit = unit;
    SES_SetModelStatusPosition(unit);
}
