#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
typedef struct SemOpeningWork { u8 step; u8 end; u16 timer; } SemOpeningWork;
extern Task *D_005ED160;
/* code */
/* Child task: plays the battle opening cut-in and reports its end when the opening camera is done. */
void func_00571B90(Task *task)
{
    SemOpeningWork *work = (SemOpeningWork *)task->state;
    s32 result;

    switch (work->step) {
    case 0:
        SES_OpeningEnshutsuDataMake();
        SES_PlayStart();
        SEC_StartOpeningCamera();
        work->step = 1;
        break;
    case 1:
        result = SEC_JikkoIsEndCamera();
        if (result == 1) {
            ((SemEnshutsuWork *)D_005ED160->state)->playStat = 6;
            work->end = result;
            work->step = 2;
        }
        work->timer++;
        break;
    }
}
