#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern void *func_0057CFF0(void *data, u8 index);
/* code */
/* Loads the save screen's three textures from file fileNo and sets up the background quad and the bar/line prims. */
void func_00579E28(u16 fileNo)
{
    B3dRGBA colors[4] = { { 0xBE, 0xB7, 0xB1, 0xFF }, { 0x79, 0x6A, 0x5C, 0xFF }, { 0xBE, 0xB7, 0xB1, 0xFF }, { 0x79, 0x6A, 0x5C, 0xFF } };
    s32 handle;
    void *data;
    B3d2DDrawPrim *back;
    B3d2DDrawQuad *quad;
    s32 i;

    handle = FIFO_GetHandle(DISC_GetFifoId(fileNo));
    FIFO_LockMemory(handle);
    data = FIFO_GetAddress(handle);
    B3D_SetImageTexture(func_0057CFF0(data, 0), 1, 0, -1, 0x40);
    B3D_SetImageTexture(func_0057CFF0(data, 1), 1, 0, -1, 0x41);
    B3D_SetImageTexture(func_0057CFF0(data, 2), 1, 0, -1, 0x42);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);

    back = B3D_Get2DDrawPrim(0x6CA);
    quad = (B3d2DDrawQuad *)back;
    back->unk8 = 0x4F81;
    back->unkC = 3;
    back->unkD = 1;
    back->unkE = 0;
    back->unkF = 3;
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = colors[i].r;
        quad->colors[i].g = colors[i].g;
        quad->colors[i].b = colors[i].b;
        quad->colors[i].a = colors[i].a;
    }
    quad->u[0] = 0;
    quad->u[1] = 0x200;
    quad->u[2] = 0x200;
    quad->u[3] = 0;
    quad->v[0] = 0;
    quad->v[1] = 0;
    quad->v[2] = 0x1C0;
    quad->v[3] = 0x1C0;
    quad->x[0] = 0.0f;
    quad->x[1] = 512.0f;
    quad->x[2] = 512.0f;
    quad->x[3] = 0.0f;
    quad->y[0] = 0.0f;
    quad->y[1] = 0.0f;
    quad->y[2] = 448.0f;
    quad->y[3] = 448.0f;
    quad->z[0] = 0.0f;
    quad->z[1] = 0.0f;
    quad->z[2] = 0.0f;
    quad->z[3] = 0.0f;
    quad->unk98 = 0x40;
    B3D_Link2DDrawPrim(0x6CA);

    for (i = 0; i < 2; i++) {
        B3d2DDrawPrim *bar = B3D_Get2DDrawPrim(i + 0x6CB);

        bar->unk8 = 0xF81;
        bar->unkC = 3;
        bar->unkD = 1;
        bar->unkE = 1;
        bar->unkF = 3;
        bar->color.r = 5;
        bar->color.g = 5;
        bar->color.b = 5;
        bar->color.a = 0xFF;
        bar->unk28 = -1;
        bar->unk2A = 0;
        bar->unk2C = 0;
        bar->unk2E = 0x200;
        bar->unk30 = 0x45 - i * 0x20;
        bar->unk32 = 0;
        bar->unk34 = 0;
        bar->unk38 = 1.0f;
        bar->unk3C = 0;
        bar->x = 1.0f;
        bar->y = i * 0x19B;
        bar->unk48 = 0.0f;
        B3D_Link2DDrawPrim(i + 0x6CB);
    }

    for (i = 0; i < 2; i++) {
        B3d2DDrawPrim *line = B3D_Get2DDrawPrim(i + 0x6CD);

        line->unk8 = 0xF81;
        line->unkC = 3;
        line->unkD = 1;
        line->unkE = 2;
        line->unkF = 3;
        line->color.r = 0x5F;
        line->color.g = 0x32;
        line->color.b = 0x2B;
        line->color.a = 0xFF;
        line->unk28 = -1;
        line->unk2A = 0;
        line->unk2C = 0;
        line->unk2E = 0x200;
        line->unk30 = 2;
        line->unk32 = 0;
        line->unk34 = 0;
        line->unk38 = 1.0f;
        line->unk3C = 0;
        line->x = 0.0f;
        line->y = 0x3C + i * 0x172;
        line->unk48 = 0.0f;
        B3D_Link2DDrawPrim(i + 0x6CD);
    }
}
