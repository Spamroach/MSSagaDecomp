#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbnState { u16 step; s8 bone; s8 readId; } LdbnState;
extern s32 boneModelHandle;
extern s32 _DISC_RegistReadFile(u16 fileId, s32 mode, u32 addr);
extern s32 DISC_ReadEndChk(s32 readId);
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 FIFO_GetHandle(s32 fifoId);
extern void *FIFO_GetAddress(s32 handle);
extern void FIFO_UnLockMemory(s32 handle);
extern void FIFO_OpenMemory(s32 handle);
extern s32 B3D_SetModel(void *data, s32 texDicHandle, s32 handle);
/* code */
/* Bone model loader task: reads file 0x3D7, then registers it as a B3D model if requested. */
void func_001293F0(Task *task)
{
    LdbnState *state = (LdbnState *)task->state;
    u16 step = state->step;

    switch (step) {
    case 0:
        break;
    case 1:
        state->readId = _DISC_RegistReadFile(0x3D7, 4, 0xFFFFFFFF);
        if (state->readId >= 0) {
            state->step = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(state->readId) == 1) {
            if (state->bone == 1) {
                B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(0x3D7))), -1, boneModelHandle);
            }
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x3D7)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x3D7)));
            state->bone = step;
            state->step = 0;
        }
        break;
    }
}
