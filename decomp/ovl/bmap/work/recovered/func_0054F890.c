#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
/* Load the menu texture archive and process the six party portrait slots. */
void func_0054F890(Task *task)
{
    MenuTextureLoad *work = (MenuTextureLoad *)task->state;
    s32 handle;
    void *file;
    s32 i;
    s32 slot;
    u8 chara;

    switch (work->state) {
    case 0:
        work->readId = _DISC_RegistReadFile(0x2A2, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            work->readId = -1;
            handle = FIFO_GetHandle(DISC_GetFifoId(0x2A2));
            if (work->mode == 0) {
                FIFO_OpenMemory(handle);
            } else {
                handle = FIFO_GetHandle(DISC_GetFifoId(0x2A2));
                FIFO_LockMemory(handle);
                file = FIFO_GetAddress(handle);
                for (i = 0; i < 57; i++) {
                    win_texHList[D_00594C18[i]] = B3D_SetImageTexture(func_69F730(file, i), 1, 0, -1, win_texHTop + D_00594C18[i]);
                }
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            work->state = 2;
            work->index = 0;
        }
        break;
    case 2:
        slot = work->index;
        if (slot == 6) {
            SYS_DelTask(task);
            D_00594CFC = NULL;
        } else if (GLB_DATA->unkB90[slot].unk0 != 0xFF && win_texHList[slot] == -1) {
            chara = GLB_DATA->unkB90[slot].unk0;
            work->fileId = chara + 0x1EA;
            work->readId = _DISC_RegistReadFile(work->fileId, 4, 0xFFFFFFFF);
            if (work->readId != -1) {
                work->state = 3;
                work->index++;
            }
        } else {
            work->index++;
        }
        break;
    case 3:
        if (DISC_ReadEndChk(work->readId) == 1) {
            work->readId = -1;
            handle = FIFO_GetHandle(DISC_GetFifoId(work->fileId));
            if (work->mode == 0) {
                FIFO_OpenMemory(handle);
            } else {
                FIFO_LockMemory(handle);
                file = FIFO_GetAddress(handle);
                face_charaNo[work->index - 1] = GLB_DATA->unkB90[work->index - 1].unk0;
                win_texHList[work->index - 1] = B3D_SetImageTexture(func_69F730(file, 0), 1, 0, -1, win_texHTop + (work->index - 1));
                win_texHList[work->index + 5] = B3D_SetImageTexture(func_69F730(file, 1), 1, 0, -1, win_texHTop + 5 + work->index);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            if (work->index == 6) {
                SYS_DelTask(task);
                D_00594CFC = NULL;
            } else {
                work->state = 2;
            }
        }
        break;
    }
}
