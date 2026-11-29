#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
typedef struct SemCharaChangeWork { u8 state; u8 id; u8 koeiNo; } SemCharaChangeWork;
typedef struct SemChildWork { u8 step; u8 end; } SemChildWork;
extern Task *D_005ED160;
extern SemCharaChangeWork D_005ED168;
extern void SES_KotaiEnshutsuDataCnv(u8 unitA, u8 unitB);
extern void SEC_SetChangeCamera(void);
/* code */
/* Child task: plays the command selection cut-in and, on request, the unit swap cut-in in between. */
void func_00571C38(Task *task)
{
    SemChildWork *work = (SemChildWork *)task->state;

    switch (work->step) {
    case 0:
        SES_CommandEnshutsuDataMake();
        SES_PlayStart();
        D_005ED168.state = 0;
        D_005ED168.id = 0xFF;
        D_005ED168.koeiNo = 0xFF;
        work->step = 1;
        break;
    case 1:
        {
            SemEnshutsuWork *main = (SemEnshutsuWork *)D_005ED160->state;

            if (main->playStat == 5) {
                SES_PlayStop();
                main->playStat = 6;
                work->end = 1;
                work->step = 4;
            } else if (D_005ED168.state == 1) {
                SES_KotaiEnshutsuDataCnv(D_005ED168.id, D_005ED168.koeiNo);
                SES_KotaiDataLoadTaskStart(0);
                work->step = 2;
            }
        }
        break;
    case 2:
        if (SES_KotaiDataLoadEndCheck() == 1) {
            SES_KotaiDataLoadTaskEnd();
            SES_PlayStart();
            SEC_SetChangeCamera();
            D_005ED168.state = 2;
            work->step = 3;
        }
        break;
    case 3:
        if (SES_TaskStatGet() == 3) {
            D_005ED168.state = 3;
            SES_CommandEnshutsuDataMake();
            SES_PlayStart();
            SEC_SetCommandCamera();
            work->step = 1;
        }
        break;
    }
}
