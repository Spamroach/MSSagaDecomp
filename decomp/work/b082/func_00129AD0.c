#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbLoadWork { u8 step; u8 request; s8 readId; } LdbLoadWork;
extern u8 D_00286078;
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 FIFO_GetHandle(s32 fifoId);
extern void FIFO_UnLockMemory(s32 handle);
extern void FIFO_OpenMemory(s32 handle);
extern s32 _DISC_RegistReadFile(u16 fileId, s32 mode, u32 addr);
extern s32 DISC_ReadEndChk(s32 readId);
extern s32 DISC_ReadCancel(s32 readId);
extern s32 DISC_CancelChk(s32 readId);
/* code */
/* Battle-effect load task: reads file 0x412C, keeps or frees it per the request, handles cancel. */
void func_00129AD0(Task *task)
{
    LdbLoadWork *work = (LdbLoadWork *)task->state;

    switch (work->step) {
    case 0: /* idle */
        break;
    case 1:
        work->readId = _DISC_RegistReadFile(0x412C, 4, 0xFFFFFFFF);
        if (work->readId >= 0) {
            work->step = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->readId) == 1) {
            if (work->request == 1) {
                D_00286078 = 1;
            } else {
                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x412C)));
            }
            work->step = 0;
            work->request = 3;
        } else if (work->request == 2) {
            if (DISC_ReadCancel(work->readId) == 1) {
                work->step = 3;
            }
        }
        break;
    case 3:
        if (DISC_CancelChk(work->readId) == 1) {
            work->request = 3;
            work->step = 0;
        }
        break;
    }
}
