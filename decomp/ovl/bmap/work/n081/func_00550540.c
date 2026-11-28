#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct SubBgWork { u8 state; u8 pad1; s16 index; s32 camera; s32 readId; } SubBgWork;
extern Task *D_00633234;
extern s32 D_00594D00[43];
/* code */
/* Sub screen loader task: loads the window textures, then the face textures of every party member. */
void func_00550540(Task *task)
{
    SubBgWork *work = (SubBgWork *)task->state;
    s32 handle;
    void *file;
    s32 i;
    s32 slot;
    u8 chara;

    switch (work->state) {
    case 0:
        work->readId = _DISC_RegistReadFile(0x1C1, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(0x1C1));
            FIFO_LockMemory(handle);
            file = FIFO_GetAddress(handle);
            for (i = 0; i < 43; i++) {
                win_texHList[D_00594D00[i]] = B3D_SetImageTexture(func_69F730(file, i), 1, 0, -1, win_texHTop + D_00594D00[i]);
            }
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 2;
            work->index = 0;
        }
        break;
    case 2:
        slot = work->index;
        if (slot == 6) {
            SYS_DelTask(task);
            D_00633234 = NULL;
        } else if (GLB_DATA->unkB90[slot].unk0 != 0xFF && win_texHList[slot] == -1) {
            chara = GLB_DATA->unkB90[slot].unk0;
            face_charaNo[slot] = chara;
            work->camera = chara + 0x1EA;
            work->readId = _DISC_RegistReadFile(work->camera, 4, 0xFFFFFFFF);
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
            handle = FIFO_GetHandle(DISC_GetFifoId(work->camera));
            FIFO_LockMemory(handle);
            file = FIFO_GetAddress(handle);
            win_texHList[work->index - 1] = B3D_SetImageTexture(func_69F730(file, 0), 1, 0, -1, win_texHTop + (work->index - 1));
            win_texHList[work->index + 5] = B3D_SetImageTexture(func_69F730(file, 1), 1, 0, -1, win_texHTop + 5 + work->index);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            if (work->index == 6) {
                SYS_DelTask(task);
                D_00633234 = NULL;
            } else {
                work->state = 2;
            }
        }
        break;
    }
}
