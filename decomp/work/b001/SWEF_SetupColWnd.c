#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRGBA { u8 r; u8 g; u8 b; u8 a; } B3dRGBA;
typedef struct B3d2DDrawPrim {
    struct B3d2DDrawPrim *next;
    u8 pad4[4];
    u16 unk8;
    u8 padA[2];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 pad10[4];
    u8 unk14;
    u8 pad15[3];
    B3dRGBA color;
    u8 pad1C[0xC];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u16 unk2E;
    u16 unk30;
    s16 unk32;
    s16 unk34;
    u8 pad36[2];
    f32 unk38;
    s32 unk3C;
    f32 x;
    f32 y;
    f32 unk48;
    u8 pad4C[0x50];
} B3d2DDrawPrim;
extern B3d2DDrawPrim *B3D_Get2DDrawPrim(s32 id);
extern s32 B3D_Link2DDrawPrim(s32 id);
/* code */
/* NONMATCHING: identical to the original except the two hazard nops the original assembler put between
 * each `mtc1 $sN,$fM` and the dependent `cvt.s.w $fM,$fM` (int->float of x and y). This toolchain's
 * gas 2.9-ee does not insert them (cop1 moves treated as interlocked for r5900), so the function is 8
 * bytes short and the beqz offset differs. The whole original game segment has this nop in all 302
 * mtc1->dependent-FPU-use pairs, so it is a toolchain/flag issue, not a source difference. */
/* Sets up 2D draw primitive "id" as a flat colored window and links it into the draw list. */
s32 SWEF_SetupColWnd(s32 id, s32 unkC, u16 width, u16 height, B3dRGBA color, s16 x, s16 y, u8 unkE)
{
    B3d2DDrawPrim *prim;

    prim = B3D_Get2DDrawPrim(id);
    if (prim == NULL) {
        return 0;
    }
    prim->unkC = unkC;
    prim->unk8 = 0x889;
    prim->unkD = 1;
    prim->unkF = 3;
    prim->unk28 = -1;
    prim->color = color;
    prim->unkE = unkE;
    prim->unk2E = width;
    prim->unk30 = height;
    prim->unk38 = 1.0f;
    prim->x = x;
    prim->y = y;
    prim->unk48 = 65535.0f;
    prim->unk2C = prim->unk3C = prim->unk32 = prim->unk34 = prim->unk2A = 0;
    B3D_Link2DDrawPrim(id);
    return 1;
}
