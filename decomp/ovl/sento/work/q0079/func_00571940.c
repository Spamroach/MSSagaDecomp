#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
typedef struct SemChildWork { u8 step; u8 end; } SemChildWork;
typedef struct SemOpeningWork { u8 step; u8 end; u16 timer; } SemOpeningWork;
typedef struct SemTurnPlayWork { u8 step; u8 end; u8 index; u8 dataNum; u8 unk4; u8 loaded; } SemTurnPlayWork;
typedef union SemChildState { SemChildWork base; SemOpeningWork opening; SemTurnPlayWork turn; } SemChildState;
extern Task *D_005ED160;
extern Task *D_005ED164;
extern u8 D_005ED16B;
extern void func_00571B90(Task *task);
extern void func_00571C38(Task *task);
extern void func_00571DB0(Task *task);
extern void func_00571F68(Task *task);
/* code */
/* Battle cut-in control task: starts the child task of the requested cut-in kind and waits for it to end. */
void func_00571940(Task *task)
{
    SemEnshutsuWork *work = (SemEnshutsuWork *)task->state;
    SemChildState *child;

    switch (work->step) {
    case 0:
        SEB_DrawBg();
        SES_MainTaskStart();
        work->step = 1;
        break;
    case 1:
        if (D_005ED16B == 1) {
            work->step = 6;
            break;
        }
        if (work->playStat == 1) {
            switch (work->kind) {
            case 1:
                D_005ED164 = SYS_RgstTask(func_00571B90, 4, 2);
                child = (SemChildState *)D_005ED164->state;
                child->opening.step = 0;
                child->opening.end = 0;
                child->opening.timer = 0;
                work->playStat = 3;
                work->step = 2;
                break;
            case 2:
                D_005ED164 = SYS_RgstTask(func_00571C38, 2, 2);
                child = (SemChildState *)D_005ED164->state;
                child->base.step = 0;
                child->base.end = 0;
                work->playStat = 3;
                work->step = 3;
                break;
            case 3:
                D_005ED164 = SYS_RgstTask(func_00571DB0, 6, 2);
                child = (SemChildState *)D_005ED164->state;
                child->turn.step = 0;
                child->turn.end = 0;
                child->turn.index = 0;
                child->turn.dataNum = 0;
                child->turn.unk4 = 0;
                child->turn.loaded = 0;
                work->playStat = 3;
                work->step = 4;
                break;
            case 4:
                D_005ED164 = SYS_RgstTask(func_00571F68, 4, 2);
                child = (SemChildState *)D_005ED164->state;
                child->base.step = 0;
                child->base.end = 0;
                work->playStat = 3;
                work->step = 5;
                break;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        child = (SemChildState *)D_005ED164->state;
        if (child->base.end == 1) {
            SYS_DelTask(D_005ED164);
            D_005ED164 = NULL;
            work->step = 1;
            work->playStat = 0;
            work->kind = 0;
        }
        break;
    case 6:
        SES_MainTaskEnd();
        work->step = 7;
        break;
    case 7:
        if (SES_MainTaskEndCheck() == 1) {
            SEB_EndBg();
            SEC_SetCameraNoScene();
            SYS_DelTask(task);
            D_005ED160 = NULL;
            D_005ED16B = 2;
        }
        break;
    }
}
