#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 B3D_DelAnimation(s32 id);
#define SLC_LOAD_TASK ((Task *)D_004EFB20)
#define RND_GODO0_VALUE() (((u32 (*)(void))RND_Godo0)()) /* RND_Godo0 leaves the new seed in $v0 */
/* code */
/* Starts (or keeps) loading the opening camera animation; picks a new random camera when needed. */
void SLC_StartLoadCamera(u8 mode)
{
    SlcCameraLoadWork *work;
    s32 handle;
    s32 count;
    s32 i;
    u8 *tbl;

    if (SLC_LOAD_TASK == NULL) {
        if (mode == 1) {
            if (D_004EFB2C == -1) {
                if (D_004EFB24 != -1 && func_0012EE10() != mode && D_004EFB30 < 10
                    && FIFO_CheckID(DISC_GetFifoId(D_004EFB24), 0) == mode) {
                    handle = FIFO_GetHandle(DISC_GetFifoId(D_004EFB24));
                    FIFO_LockMemory(handle);
                    D_004EFB2C = B3D_SetAnimation(FIFO_GetAddress(handle), 2);
                    FIFO_UnLockMemory(handle);
                    D_004EFB28 = mode;
                    return;
                }
            } else if (func_0012EE10() == mode) {
                B3D_DelAnimation(D_004EFB2C);
            } else if (D_004EFB30 < 10) {
                D_004EFB28 = mode;
                return;
            } else {
                B3D_DelAnimation(D_004EFB2C);
            }
        } else {
            if (D_004EFB2C != -1) {
                if (func_0012EE10() == 1) {
                    B3D_DelAnimation(D_004EFB2C);
                } else if (D_004EFB30 < 10) {
                    D_004EFB28 = 1;
                    return;
                } else {
                    B3D_DelAnimation(D_004EFB2C);
                }
            } else if (D_004EFB24 != -1 && func_0012EE10() != 1 && D_004EFB30 < 10
                       && FIFO_CheckID(DISC_GetFifoId(D_004EFB24), 0) == 1) {
                D_004EFB28 = 1;
                return;
            }
        }
    } else {
        if (func_0012EE10() == 1) {
            work = (SlcCameraLoadWork *)SLC_LOAD_TASK->state;
            if (work->readId != -1) {
                DISC_ReadCancel(work->readId);
            }
            SYS_DelTask(SLC_LOAD_TASK);
            D_004EFB20 = 0;
        } else if (D_004EFB30 < 10) {
            work = (SlcCameraLoadWork *)SLC_LOAD_TASK->state;
            work->mode = mode;
            return;
        } else {
            work = (SlcCameraLoadWork *)SLC_LOAD_TASK->state;
            if (work->readId != -1) {
                DISC_ReadCancel(work->readId);
            }
            SYS_DelTask(SLC_LOAD_TASK);
            D_004EFB20 = 0;
        }
    }

    D_004EFB20 = (s32)SYS_RgstTask(func_0012EB00, 3, 0xFF);
    work = (SlcCameraLoadWork *)SLC_LOAD_TASK->state;
    work->readId = -1;
    work->mode = mode;
    work->step = 0;
    D_004EFB30 = ((RND_GODO0_VALUE() >> 8) * 5) >> 24;
    count = 0;
    i = 0;
    tbl = (u8 *)0x1FDDB89; /* fixed game data +0xB89: six character slots, 0xFF = empty */
    for (; i < 6; i++) {
        if (*(u8 *)(i + (s32)tbl) != 0xFF) { /* integer form and split "i = 0" needed to match */
            count++;
        }
    }
    if (count == 1 && D_004EFB30 == 2) {
        D_004EFB30 = RND_GODO0_VALUE() >> 31;
    }
    D_004EFB24 = D_004EFB30 + 0x2DA;
    func_0012EC30();
    D_004EFB28 = 0;
}
