#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3d2DQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x40]; f32 x[4]; f32 y[4]; f32 q[4]; s16 unk98; } B3d2DQuadPrim;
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
    s16 unkD0[48];
    u16 unk130[48];
    u8 pad190[0x60];
    s16 step;
    s16 unk1F2;
    s16 active;
    s16 unk1F6;
} GridPuzzleWork;
extern s8 D_003C9CA0;
extern s8 D_003C9CA2;
extern s8 D_003C9CA3;
#define GRID_MODE(work) (((s8 *)(work)->unk38)[3])
/* code */
/* Sets up and links the slot's grid-cell quad prim (0x6C9 + slot) in the object's color. */
s32 func_00104380(GridPuzzleWork *work, s32 slot)
{
    B3d2DQuadPrim *prim;
    s32 i;

    prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(slot + 0x6C9);
    prim->unkC = 0x17;
    prim->unk8 = 0x4804;
    prim->unkF = 3;
    prim->unkE = 0x81;
    prim->unkD = 1;
    prim->unk98 = -1;
    for (i = 0; i < 4; i++) {
        prim->colors[i] = work->color;
    }
    prim->x[0] = (slot % D_003C9CA0) * D_003C9CA2;
    prim->y[0] = (slot / D_003C9CA0) * D_003C9CA3;
    prim->x[1] = prim->x[0] + D_003C9CA2;
    prim->y[1] = prim->y[0];
    prim->x[2] = prim->x[0] + D_003C9CA2;
    prim->y[2] = prim->y[0] + D_003C9CA3;
    prim->x[3] = prim->x[0];
    prim->y[3] = prim->y[0] + D_003C9CA3;
    prim->q[3] = 65535.0f;
    prim->q[2] = 65535.0f;
    prim->q[1] = 65535.0f;
    prim->q[0] = 65535.0f;
    B3D_Link2DDrawPrim(slot + 0x6C9);
    if (GRID_MODE(work) == 0) {
        prim->unk8 |= 1;
        prim->q[3] = 32768.0f;
        prim->q[2] = 32768.0f;
        prim->q[1] = 32768.0f;
        prim->q[0] = 32768.0f;
    }
    return 1;
}
