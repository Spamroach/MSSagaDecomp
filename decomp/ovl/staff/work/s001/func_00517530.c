#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffRollWork { s32 step; s32 unk4; s32 frame; s32 unkC; s32 unk10; s16 fade; s16 unk16; s8 unk18; s8 unk19; } StaffRollWork;
typedef struct B3d2DTexQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 texture; } B3d2DTexQuadPrim;
extern s32 D_00519B80[];
extern s32 func_00517CF0(void);
extern void func_00517C80(s32 index);
/* code */
/* Scrolls the three background picture quads up by 2 per frame; a quad that left the screen gets the next picture and re-enters at the bottom. */
void func_00517530(StaffRollWork *work)
{
    B3d2DTexQuadPrim *prim0;
    B3d2DTexQuadPrim *prim1;
    B3d2DTexQuadPrim *prim2;
    s32 handle;

    prim0 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E5);
    prim0->y[0] -= 2.0f;
    prim0->y[1] -= 2.0f;
    prim0->y[2] -= 2.0f;
    prim0->y[3] -= 2.0f;
    if (prim0->y[0] + 256.0f <= 0.0f) {
        prim0->y[0] = prim0->y[1] = -256.0f;
        prim0->y[2] = prim0->y[3] = 0.0f;
    }
    prim1 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E6);
    prim1->y[0] -= 2.0f;
    prim1->y[1] -= 2.0f;
    prim1->y[2] -= 2.0f;
    prim1->y[3] -= 2.0f;
    if (prim1->y[0] + 256.0f <= 0.0f) {
        prim1->y[0] = prim1->y[1] = -256.0f;
        prim1->y[2] = prim1->y[3] = 0.0f;
    }
    prim2 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E7);
    prim2->y[0] -= 2.0f;
    prim2->y[1] -= 2.0f;
    prim2->y[2] -= 2.0f;
    prim2->y[3] -= 2.0f;
    if (prim2->y[0] + 256.0f <= 0.0f) {
        prim2->y[0] = prim2->y[1] = -256.0f;
        prim2->y[2] = prim2->y[3] = 0.0f;
    }
    if (work->unk10 < 0x23) {
        if (prim0->y[0] + 256.0f <= 0.0f && func_00517CF0() == 1) {
            B3D_DelTexture(0xA5);
            handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[work->unk10]));
            FIFO_LockMemory(handle);
            B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA5);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            prim0 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E5);
            prim0->y[0] = prim0->y[1] = 512.0f;
            prim0->y[2] = prim0->y[3] = 768.0f;
            work->unk10++;
            func_00517C80(work->unk10);
        }
        if (prim1->y[0] + 256.0f <= 0.0f && func_00517CF0() == 1) {
            B3D_DelTexture(0xA6);
            handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[work->unk10]));
            FIFO_LockMemory(handle);
            B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA6);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            prim1 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E6);
            prim1->y[0] = prim1->y[1] = 512.0f;
            prim1->y[2] = prim1->y[3] = 768.0f;
            work->unk10++;
            func_00517C80(work->unk10);
        }
        if (prim2->y[0] + 256.0f <= 0.0f && func_00517CF0() == 1) {
            B3D_DelTexture(0xA7);
            handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[work->unk10]));
            FIFO_LockMemory(handle);
            B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA7);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            prim2 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E7);
            prim2->y[0] = prim2->y[1] = 512.0f;
            prim2->y[2] = prim2->y[3] = 768.0f;
            work->unk10++;
            func_00517C80(work->unk10);
        }
    }
}
