#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unit; u8 active; u8 pad3; s16 fade; u8 pad6[2]; s32 padData; s32 camera; s32 padMask; u32 lastVsync; } Sub6A2358Work;
extern void func_00579B38(Task *task);
extern void SNTANALYSEW_Open(s32 unit, s32 padMask);
/* code */
/* Starts the analyse camera on a unit and opens the analyse window task (or reopens the existing one). */
void SNTANALYSEW_Open(s32 unit, s32 padMask)
{
    Sub6A2358Work *work;

    SEC_StartEnshutsuCamera(0xF, 0, unit, 0, 0);
    if (D_00601750 != NULL) {
        work = (Sub6A2358Work *)D_00601750->state;
        work->state = 1;
        work->padData = -1;
        SES_SetModelStatusPosition(unit);
    } else {
        D_00601750 = SYS_RgstTask(func_00579B38, 0x18, 0xFE);
        work = (Sub6A2358Work *)D_00601750->state;
        work->unit = unit;
        work->state = 0;
        work->padData = -1;
        work->padMask = padMask;
        work->camera = 3;
        work->fade = 0;
        work->active = 1;
    }
}
