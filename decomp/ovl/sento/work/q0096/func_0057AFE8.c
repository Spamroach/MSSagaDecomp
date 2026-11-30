#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GameoverLetter { u8 unk0; u8 pad1; s16 unk2; u8 pad4[6]; } GameoverLetter;
typedef struct GameoverWork { u8 step; u8 unk1; s16 unk2; GameoverLetter letter[8]; s32 camera; s32 readId; s32 texture; } GameoverWork;
extern void func_0057AF20(void);
extern s32 func_0057B180(GameoverWork *work);
extern void func_0057B818(void);
/* code */
/* Game-over task: loads the game-over texture, opens the window, waits for a button, fades out and ends. */
void func_0057AFE8(Task *task)
{
    GameoverWork *work = (GameoverWork *)task->state;
    s32 handle;

    switch (work->step) {
    case 0:
        work->readId = _DISC_RegistReadFile(0x2A3, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->step = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(0x2A3));
            FIFO_LockMemory(handle);
            work->texture = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, win_texHTop + 0x4F);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->step = 2;
        }
        break;
    case 2:
        func_0057AF20();
        work->unk1 = 6;
        work->step = 3;
        break;
    case 3:
        if (func_0057B180(work) == 1) {
            work->step = 4;
        }
        break;
    case 4:
        if (sys_padTrig[0] & 0x60) {
            FADEOUT_Start(6);
            work->step = 5;
        }
        break;
    case 5:
        if (FADEOUT_IsEnd() != 0) {
            work->step = 6;
        }
        break;
    case 6:
        func_0057B818();
        SYS_DelTask(task);
        win_pTask = NULL;
        break;
    }
}
