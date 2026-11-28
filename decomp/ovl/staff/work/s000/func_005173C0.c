#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
extern s32 D_00519C10[];
/* code */
/* Loads the staff-roll logo texture and sets up its 2D primitive. */
void func_005173C0(void)
{
    s32 handle;
    B3d2DDrawPrim *prim;

    handle = FIFO_GetHandle(DISC_GetFifoId(D_00519C10[0]));
    FIFO_LockMemory(handle);
    B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA8);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);
    prim = B3D_Get2DDrawPrim(0x5E8);
    prim->unk8 = 0xF81;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 5;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0;
    prim->unk28 = 0xA8;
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
    B3D_Link2DDrawPrim(0x5E8);
}
