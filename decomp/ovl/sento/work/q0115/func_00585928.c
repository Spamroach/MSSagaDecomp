#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntstwWork { u8 state; s8 msNum; s16 alpha; s16 fade; s8 msStatus[3][6]; s32 mode; s32 camera; } SntstwWork;
extern void func_00585730(void);
extern void func_00585A38(SntstwWork *work);
extern void func_00585B50(void);
/* code */
/* Status window task: sets up the icons, fades in/out and removes itself when closed. */
void func_00585928(Task *task)
{
    SntstwWork *work = (SntstwWork *)task->state;
    s32 i;

    if (work->state == 0) {
        func_00585730();
        for (i = 0; i < work->msNum; i++) {
            SNTSTW_UpdateStatus(i);
        }
        work->state = 1;
    }
    if (work->mode == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else if (work->fade < 4) {
        work->fade++;
    }
    if (work->state < 2) {
        work->alpha = 8;
    } else if (work->state == 2) {
        work->alpha = 0;
        work->state = 3;
    }
    if (work->state == 3) {
        func_00585B50();
        SYS_DelTask(task);
    } else {
        func_00585A38(work);
    }
}
