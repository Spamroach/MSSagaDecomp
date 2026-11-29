#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
typedef struct SemTurnKodoWork { u8 loading; u8 dataNum; } SemTurnKodoWork;
typedef struct SemTurnPlayWork { u8 step; u8 end; u8 index; u8 dataNum; u8 unk4; u8 loaded; } SemTurnPlayWork;
extern Task *D_005ED160;
extern SemTurnKodoWork D_005ED170;
/* code */
/* Child task: plays the cut-ins of the actions of the turn one after another, loading the files of the next one meanwhile. */
void func_00571DB0(Task *task)
{
    SemTurnPlayWork *work = (SemTurnPlayWork *)task->state;
    s32 result;
    SemEnshutsuWork *parent;

    switch (work->step) {
    case 0:
        work->dataNum = D_005ED170.dataNum;
        work->index = 0;
        if (D_005ED170.loading == 1) {
            work->step = 1;
            break;
        }
        SES_PlayStartBattle(0);
        work->step = 3;
        break;
    case 1:
    case 2:
        if (SES_EnshutsuSaiseDataLoadEndCheck() == 1) {
            SES_EnshutsuSaiseDataLoadTaskEnd();
            SES_PlayStartBattle(work->index);
            work->step = 3;
        }
        break;
    case 3:
        work->loaded = 0;
        if (work->index + 1 < work->dataNum) {
            result = SES_EnshutsuDataAnalysis(work->index + 1);
            if (result == 1) {
                SES_EnshutsuSaiseDataLoadTaskStart(0);
                work->loaded = result;
            }
        }
        work->step = 4;
    case 4:
        if (SES_TaskStatGet() == 3) {
            SES_PlayStop();
            work->index++;
            if (work->index >= work->dataNum) {
                work->step = 6;
                break;
            }
            parent = (SemEnshutsuWork *)D_005ED160->state;
            parent->playStat = 4;
            work->step = 5;
        }
        break;
    case 5:
        parent = (SemEnshutsuWork *)D_005ED160->state;
        if (parent->playStat == 2) {
            if (work->loaded == 1) {
                work->step = 2;
                break;
            }
            SES_PlayStartBattle(work->index);
            work->step = 3;
        }
        break;
    case 6:
        parent = (SemEnshutsuWork *)D_005ED160->state;
        parent->playStat = 6;
        work->end = 1;
        work->step = 7;
        break;
    }
}
