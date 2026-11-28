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
extern Task *D_00285894;
extern Task *D_00285898;
/* code */
/* Returns nonzero while a fade is in progress (fade task alive or fade window not fully opaque). */
s32 SWEF_FadeSync(void)
{
    B3d2DDrawPrim *prim;

    if (D_00285894 != NULL) {
        return 1;
    }
    if (D_00285898 == NULL) {
        return 0;
    }
    prim = B3D_Get2DDrawPrim(0x6B5);
    if (prim != NULL && prim->color.a != 0xFF) {
        return 1;
    }
    return 0;
}
