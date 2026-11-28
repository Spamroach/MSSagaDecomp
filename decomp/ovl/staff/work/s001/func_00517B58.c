#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
extern s32 D_00519C10[];
/* code */
/* Builds texture texHandle from fading picture number index and sets up (transparent) sprite primId showing it. */
void func_00517B58(s32 index, s32 texHandle, s32 primId)
{
    s32 fifo;
    B3d2DDrawPrim *prim;

    fifo = FIFO_GetHandle(DISC_GetFifoId(D_00519C10[index]));
    FIFO_LockMemory(fifo);
    B3D_SetImageTexture(FIFO_GetAddress(fifo), 1, 0, -1, texHandle);
    FIFO_UnLockMemory(fifo);
    FIFO_OpenMemory(fifo);
    prim = B3D_Get2DDrawPrim(primId);
    prim->unk8 = 0xF81;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 5;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0;
    prim->unk28 = texHandle;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x100;
    prim->unk30 = 0x100;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 256.0f;
    prim->y = 128.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(primId);
}
