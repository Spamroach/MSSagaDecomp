#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unit; u8 active; u8 pad3; s16 fade; u8 pad6[2]; s32 padData; s32 camera; s32 padMask; u32 lastVsync; } Sub6A2358Work;
extern void SNTANALYSEW_Close(void);
/* code */
/* Starts closing the analyse window and clears the info message. */
void SNTANALYSEW_Close(void)
{
    Sub6A2358Work *work;

    if (D_00601750 != NULL) {
        work = (Sub6A2358Work *)D_00601750->state;
        work->state = 2;
        work->active = 0;
        INFOW_ChangeMessage(-1, NULL);
    }
}
