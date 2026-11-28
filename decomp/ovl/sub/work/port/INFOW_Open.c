#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern void func_0068DB80(void);
extern Task *D_006C3EC8;
extern void func_0068DBF8(Task *task);
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
/* code */
/* Opens the info window with message msgNo (or just changes the message when it is already open). */
void INFOW_Open(s32 msgNo, s32 *args)
{
    InfowWork *work;
    Task *task;

    if (D_006C3EC8 != NULL) {
        work = (InfowWork *)D_006C3EC8->state;
        INFOW_ChangeMessage(msgNo, args);
        work->state = 1;
    } else {
        task = SYS_RgstTask(func_0068DBF8, 0x20, 0xFE);
        work = (InfowWork *)task->state;
        D_006C3EC8 = task;
        work->state = 0;
        work->suspend = 0;
        work->fade = 0;
        work->slide = 4;
        work->msgNo = -1;
        work->camera = 3;
        INFOW_ChangeMessage(msgNo, args);
        func_0068DB80();
    }
}
