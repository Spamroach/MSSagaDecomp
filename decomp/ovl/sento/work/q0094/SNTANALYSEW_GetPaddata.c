#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unit; u8 active; u8 pad3; s16 fade; u8 pad6[2]; s32 padData; s32 camera; s32 padMask; u32 lastVsync; } Sub6A2358Work;
extern s32 SNTANALYSEW_GetPaddata(void);
/* code */
/* Returns the button result of the analyse window (-1 while it is open). */
s32 SNTANALYSEW_GetPaddata(void)
{
    return ((Sub6A2358Work *)D_00601750->state)->padData;
}
