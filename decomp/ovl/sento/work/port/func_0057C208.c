#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern void func_0057C2E8(InfowWork *work);
extern void INFOW_Reset(void);
extern Task *D_00601B58;
/* code */
/* Info window task: runs the open/close fade and the suspend slide, then draws. */
void func_0057C208(Task *task)
{
    InfowWork *work = (InfowWork *)D_00601B58->state;

    if (work->state == 0) {
        work->state = 1;
    }
    if (work->suspend == 1) {
        if (work->slide > 0) {
            work->slide--;
        }
    } else if (work->slide < 4) {
        work->slide++;
    }
    if (work->state < 2) {
        if (work->fade < 8) {
            work->fade = 8;
        }
    } else if (work->state == 2) {
        if (work->fade > 0) {
            work->fade = 0;
        }
        if (work->fade == 0) {
            work->state = 3;
        }
    }
    if (work->state == 3) {
        INFOW_Reset();
    } else {
        func_0057C2E8(work);
    }
}
