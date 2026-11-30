#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntAllwListWork { u8 state; u8 zeneiNum; u8 koeiNum; u8 pad3; s32 suspend; s16 unk8; s16 unkA; u8 padC[4]; s32 result; s32 unk14; u8 pad18[4]; } SntAllwListWork;
extern Task *D_00601700;
extern void func_00578D28(Task *task);
/* code */
/* Opens the all-enemy list window (or restarts it if it already runs). */
void func_005784D0(void)
{
    SntAllwListWork *work;

    if (D_00601700 != NULL) {
        work = (SntAllwListWork *)D_00601700->state;
        work->state = 1;
        work->result = -1;
        return;
    }
    D_00601700 = SYS_RgstTask(func_00578D28, sizeof(SntAllwListWork), 0xFE);
    work = (SntAllwListWork *)D_00601700->state;
    work->state = 0;
    work->zeneiNum = WINCMN_GetZeneiNum();
    work->koeiNum = WINCMN_GetKoeiNum();
    work->result = -1;
    work->unk8 = 4;
    work->suspend = 0;
    work->unkA = 0;
    work->unk14 = 3;
}
