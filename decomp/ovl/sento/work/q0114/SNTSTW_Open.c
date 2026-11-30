#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntstwWork { u8 state; s8 msNum; s16 alpha; s16 fade; s8 msStatus[3][6]; s32 mode; s32 camera; } SntstwWork;
extern void func_00585928(Task *task);
extern void WINCMN_GetMSStatus(u8 msNo, s8 *list);
/* code */
/* Opens the front-line MS status window (or reopens it when it already exists). */
void SNTSTW_Open(void)
{
    SntstwWork *work;
    s32 i;

    if (sntstw_pTask != NULL) {
        work = (SntstwWork *)sntstw_pTask->state;
        work->state = 1;
        return;
    }
    sntstw_pTask = SYS_RgstTask(func_00585928, sizeof(SntstwWork), 0xFE);
    work = (SntstwWork *)sntstw_pTask->state;
    work->state = 0;
    work->msNum = WINCMN_GetZeneiNum();
    work->fade = 4;
    work->camera = 3;
    work->mode = 0;
    work->alpha = 0;
    for (i = 0; i < work->msNum; i++) {
        WINCMN_GetMSStatus(i, work->msStatus[i]);
    }
}
