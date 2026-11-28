#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SlcCameraLoadWork { s8 step; s8 readId; s8 mode; } SlcCameraLoadWork;
extern s32 _DISC_RegistReadFile(u16 fileId, s32 mode, u32 addr);
extern s32 DISC_ReadEndChk(s32 readId);
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 FIFO_GetHandle(s32 fifoId);
extern void FIFO_LockMemory(s32 handle);
extern s32 FIFO_UnLockMemory(s32 handle);
extern void FIFO_OpenMemory(s32 handle);
extern void *FIFO_GetAddress(s32 handle);
extern s32 B3D_SetAnimation(void *data, s32 id);
extern Task *D_004EFB20;
extern s32 D_004EFB24;
extern s32 D_004EFB28;
extern s32 D_004EFB2C;
/* code */
/* Camera loader task: reads the camera file, optionally registers it as animation 2, then finishes. */
void func_0012EB00(Task *task)
{
    SlcCameraLoadWork *work = (SlcCameraLoadWork *)task->state;
    s32 handle;

    switch (work->step) {
    case 0:
        work->readId = _DISC_RegistReadFile(D_004EFB24, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->step = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            if (work->mode == 0) {
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_004EFB24)));
            } else {
                handle = FIFO_GetHandle(DISC_GetFifoId(D_004EFB24));
                FIFO_LockMemory(handle);
                D_004EFB2C = B3D_SetAnimation(FIFO_GetAddress(handle), 2);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            work->readId = -1;
            SYS_DelTask(task);
            D_004EFB20 = NULL;
            D_004EFB28 = 1;
        }
        break;
    }
}
