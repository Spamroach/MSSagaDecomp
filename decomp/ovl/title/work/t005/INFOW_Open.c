#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern Task *D_00543920;
extern void func_00519770(Task *task);
extern void func_005196F8(void);
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
/* code */
/* Opens the info window with message msgNo (or just changes the message when it is already open). */
void INFOW_Open(s32 msgNo, s32 *args)
{
    InfowWork *work;
    Task *task;

    if (D_00543920 != NULL) {
        work = (InfowWork *)D_00543920->state;
        INFOW_ChangeMessage(msgNo, args);
        work->state = 1;
    } else {
        task = SYS_RgstTask(func_00519770, 0x20, 0xFE);
        work = (InfowWork *)task->state;
        D_00543920 = task;
        work->state = 0;
        work->suspend = 0;
        work->fade = 0;
        work->slide = 4;
        work->msgNo = -1;
        work->camera = 3;
        INFOW_ChangeMessage(msgNo, args);
        func_005196F8();
    }
}
