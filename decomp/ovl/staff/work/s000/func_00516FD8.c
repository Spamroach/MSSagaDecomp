#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct B3d2DTexQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 texture; } B3d2DTexQuadPrim;
extern s32 D_00519B80[];
/* code */
/* Loads the three staff-roll background textures and sets up their textured quads. */
void func_00516FD8(void)
{
    s32 handle;
    B3d2DTexQuadPrim *prim;

    handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[0]));
    FIFO_LockMemory(handle);
    B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA5);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);
    prim = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E5);
    prim->unk8 = 0x4E89;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 10;
    prim->unkF = 3;
    prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0xFF;
    prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0xFF;
    prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0xFF;
    prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0xFF;
    prim->texture = 0xA5;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = 0x100;
    prim->v[0] = prim->v[1] = 0;
    prim->v[2] = prim->v[3] = 0x100;
    prim->x[0] = prim->x[3] = 0.0f;
    prim->x[1] = prim->x[2] = 256.0f;
    prim->y[0] = prim->y[1] = 512.0f;
    prim->y[2] = prim->y[3] = 768.0f;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    B3D_Link2DDrawPrim(0x5E5);

    handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[1]));
    FIFO_LockMemory(handle);
    B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA6);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);
    prim = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E6);
    prim->unk8 = 0x4E89;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 10;
    prim->unkF = 3;
    prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0xFF;
    prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0xFF;
    prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0xFF;
    prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0xFF;
    prim->texture = 0xA6;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = 0x100;
    prim->v[0] = prim->v[1] = 0;
    prim->v[2] = prim->v[3] = 0x100;
    prim->x[0] = prim->x[3] = 0.0f;
    prim->x[1] = prim->x[2] = 256.0f;
    prim->y[0] = prim->y[1] = 768.0f;
    prim->y[2] = prim->y[3] = 1024.0f;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    B3D_Link2DDrawPrim(0x5E6);

    handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[2]));
    FIFO_LockMemory(handle);
    B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA7);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);
    prim = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E7);
    prim->unk8 = 0x4E89;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 10;
    prim->unkF = 3;
    prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0xFF;
    prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0xFF;
    prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0xFF;
    prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0xFF;
    prim->texture = 0xA7;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = 0x100;
    prim->v[0] = prim->v[1] = 0;
    prim->v[2] = prim->v[3] = 0x100;
    prim->x[0] = prim->x[3] = 0.0f;
    prim->x[1] = prim->x[2] = 256.0f;
    prim->y[0] = prim->y[1] = 1024.0f;
    prim->y[2] = prim->y[3] = 1280.0f;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    B3D_Link2DDrawPrim(0x5E7);
}
