#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntAllwListWork { u8 state; u8 zeneiNum; u8 koeiNum; u8 pad3; s32 suspend; s16 unk8; s16 unkA; u8 padC[4]; s32 result; s32 unk14; u8 pad18[4]; } SntAllwListWork;
extern Task *D_00601700;
/* code */
/* Resumes the all-enemy list window and clears its result. */
void SNTALLW_SuspendOFF(void)
{
    SntAllwListWork *work = (SntAllwListWork *)D_00601700->state;

    work->result = -1;
    work->suspend = 0;
}
