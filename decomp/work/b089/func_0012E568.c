#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SlcBgFile { u16 fileId; u16 unk2; } __attribute__((aligned(4))) SlcBgFile;
typedef struct SlcBgLoadState { SlcBgFile file; s8 step; s8 readId; s8 build; } SlcBgLoadState;
typedef struct B3dChunkHeader { u32 type; u32 length; u32 version; } B3dChunkHeader;
typedef struct B3dSceneFile {
    s32 unk0;
    s32 size;
} B3dSceneFile;
extern s32 DISC_GetFifoId(u16 fileNo);
extern s32 DISC_ReadEndChk(s8 readId);
extern s32 DISC_ReadCancel(s8 readId);
extern s8 _DISC_RegistReadFile(u16 fileId, u8 type, u32 arg2);
extern s32 FIFO_CheckID(s32 id, s32 touch);
extern s32 FIFO_GetHandle(s32 fifoId);
extern void *FIFO_GetAddress(s32 handle);
extern s32 FIFO_LockMemory(s32 handle);
extern s32 FIFO_UnLockMemory(s32 handle);
extern s32 FIFO_OpenMemory(u32 handle);
extern s32 B3D_SetTextureDictionary(B3dChunkHeader *data, s32 handle);
extern s32 B3D_DelTextureDictionary(s32 handle);
extern s32 B3D_SetScene(B3dSceneFile *file, s32 texDic, s32 handle);
extern s32 B3D_DelScene(s32 id);
extern void *func_0012E6E8(void *data, u8 index);
extern void func_0012E568(Task *task);
extern Task *D_004EFB10;
extern s32 D_004EFB14;
extern s16 D_004EFB18;
extern s16 D_004EFB1A;
extern s8 D_004EFB1C;
/* code */
/* Background loader task: reads the background file, then optionally builds its textures and scene and frees the buffer. */
void func_0012E568(Task *task)
{
    SlcBgLoadState *state = (SlcBgLoadState *)task->state;
    s32 step = state->step;
    s32 result;
    s32 handle;
    void *data;

    switch (step) {
    case 0:
        state->readId = _DISC_RegistReadFile(state->file.fileId, 4, 0xFFFFFFFF);
        if (state->readId != -1) {
            state->step = 1;
        }
        break;
    case 1:
        result = DISC_ReadEndChk(state->readId);
        if (result == step) {
            if (state->build == 0) {
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(state->file.fileId)));
                D_004EFB1C = 0;
            } else {
                handle = FIFO_GetHandle(DISC_GetFifoId(state->file.fileId));
                FIFO_LockMemory(handle);
                data = FIFO_GetAddress(handle);
                B3D_SetTextureDictionary(func_0012E6E8(data, 1), 0x42);
                B3D_SetScene(func_0012E6E8(data, 0), 0x42, 0);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
                D_004EFB1C = result;
            }
            state->readId = -1;
            SYS_DelTask(task);
            D_004EFB10 = 0;
            D_004EFB1A = D_004EFB18;
            D_004EFB14 = 1;
        }
        break;
    }
}
