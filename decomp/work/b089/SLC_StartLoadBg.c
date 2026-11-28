/* NONMATCHING: logic and instruction count match except for one block. In the original, the
 * symbol high parts (%hi of D_004EFB1C, D_004EFB10, D_00287BD0) and bgNo*4 are computed inside the
 * `D_004EFB1A != -1` body and in a separate stub block on the `== -1` path (gcse edge insertion);
 * this build hoists them above the `D_004EFB1A != -1` branch instead, which shifts the s-register
 * assignment (bgNo/build land in s3/s4 instead of s4/s5) throughout. 46 differing lines. */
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
extern SlcBgFile D_00287BD0[];
/* code */
/* Starts loading background `bgNo` (optionally building its scene); unloads/cancels the previous one first. */
void SLC_StartLoadBg(s16 bgNo, u8 build)
{
    Task *task;
    SlcBgLoadState *state;
    s32 result;
    s32 handle;
    void *data;

    if (bgNo != D_004EFB1A) {
        if (D_004EFB1A != -1) {
            if (D_004EFB1C == 1) {
                B3D_DelScene(0);
                B3D_DelTextureDictionary(0x42);
                D_004EFB1C = 0;
            }
            if (D_004EFB10 != 0) {
                state = (SlcBgLoadState *)D_004EFB10->state;
                if (state->readId != -1) {
                    DISC_ReadCancel(state->readId);
                }
                SYS_DelTask(D_004EFB10);
                D_004EFB10 = 0;
            }
        } else {
            /* nothing loaded yet (this dead store shapes the original's code layout) */
            task = 0;
        }
    } else {
        if (D_004EFB1C == 1) {
            D_004EFB14 = 1;
            return;
        }
        if (D_004EFB10 != 0) {
            /* the original writes into the task itself here, not into its state */
            ((SlcBgLoadState *)D_004EFB10)->build = build;
            return;
        }
        result = FIFO_CheckID(DISC_GetFifoId(D_00287BD0[bgNo].fileId), 0);
        if (result == 1) {
            if (build == result) {
                handle = FIFO_GetHandle(DISC_GetFifoId(D_00287BD0[bgNo].fileId));
                FIFO_LockMemory(handle);
                data = FIFO_GetAddress(handle);
                B3D_SetTextureDictionary(func_0012E6E8(data, 1), 0x42);
                B3D_SetScene(func_0012E6E8(data, 0), 0x42, 0);
                FIFO_UnLockMemory(handle);
                D_004EFB1C = build;
            }
            D_004EFB14 = result;
            return;
        }
    }

    task = SYS_RgstTask(func_0012E568, 8, 0xFF);
    state = (SlcBgLoadState *)task->state;
    D_004EFB10 = task;
    state->readId = -1;
    state->build = build;
    state->step = 0;
    state->file = D_00287BD0[bgNo];
    D_004EFB14 = 0;
    D_004EFB18 = bgNo;
    D_004EFB1C = 0;
}
