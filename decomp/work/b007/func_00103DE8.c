#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct GridPuzzleWork {
    u8 pad0[0x34];
    s16 unk34;
    u8 pad36[2];
    void *unk38;
    s16 unk3C;
    s16 state;
    s16 unk40;
    u8 pad42[4];
    s16 sound;
    u8 pad48[2];
    s16 soundStarted;
    u8 pad4C[8];
    B3dRGBA color;
    f32 blend;
    s16 posX[2];
    s16 posY[2];
    s16 moveX[2];
    s16 moveY[2];
    s16 unk6C[2];
    s16 unk70[48];
    u8 padD0[0x120];
    s16 step;
    s16 unk1F2;
    s16 active;
    s16 unk1F6;
} GridPuzzleWork;
typedef struct B3d2DLinePrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA color[2]; u8 pad20[0x18]; f32 x[2]; f32 y[2]; f32 z[2]; } B3d2DLinePrim;
extern B3dRGBA D_003B3480;
/* code */
/* Sets up the cursor sprite 0x6C1+index and its three trail line primitives for one player. */
s32 func_00103DE8(GridPuzzleWork *work, s32 index)
{
    B3d2DDrawPrim *prim;
    B3d2DLinePrim *line;
    s32 alpha;
    s32 i;
    s32 j;
    B3d2DLinePrim *vtx; /* the prim shifted by 4 bytes per vertex: vtx->color[0] is line->color[j] */
    s32 base;

    prim = B3D_Get2DDrawPrim(index + 0x6C1);
    prim->unkC = 0x17;
    prim->unk8 = 0x801;
    prim->unkE = 0x84;
    prim->unkF = 3;
    prim->unkD = 3;
    prim->unk28 = -1;
    prim->color = D_003B3480;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 65535.0f;
    prim->unk30 = prim->unk2E = 0x10;
    prim->unk34 = prim->unk32 = 8;
    prim->unk38 = 1.0f;
    B3D_Link2DDrawPrim(index + 0x6C1);
    if (((s8 *)work->unk38)[3] == 0) {
        prim->unk48 = 32768.0f;
    }
    alpha = 0xFF;
    base = index * 3 + 0x6C3;
    for (i = 0; i < 3; i++) {
        line = (B3d2DLinePrim *)B3D_Get2DDrawPrim(base + i);
        line->unkC = 0x17;
        line->unk8 = 0x8805;
        line->unkF = prim->unkF;
        line->unkE = prim->unkE - 1;
        line->unkD = 1;
        for (j = 0; j < 2; j++) {
            vtx = (B3d2DLinePrim *)((u8 *)line + j * 4);
            vtx->color[0].r = 0xFF;
            vtx->color[0].g = 0xFF;
            vtx->color[0].b = 0xFF;
            vtx->color[0].a = alpha;
            if (((s8 *)work->unk38)[3] == 0) {
                line->color[j].a = alpha / 2;
            }
            line->z[j] = 65535.0f;
            if (j == 0) {
                alpha -= 0x55;
                if (alpha < 0) {
                    alpha = 0;
                }
            }
        }
        B3D_Link2DDrawPrim(base + i);
    }
    return 1;
}
