#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
/* code */
/* Applies a camera's fog: if its fog flag (0x40) is set, enables fog with the camera's RGBA colour, else disables it. */
void func_0011C948(s32 camera)
{
    B3dCamera *cam = &((B3dCamera *)D_004430DC)[camera];

    if (cam->unk20 & 0x40) {
        ourGlobals.fpRenderStateSet(14, (void *)1);
        ourGlobals.fpRenderStateSet(15, (void *)((cam->fogA << 24) | (cam->fogR << 16) | (cam->fogG << 8) | cam->fogB));
        ourGlobals.fpRenderStateSet(16, (void *)1);
    } else {
        ourGlobals.fpRenderStateSet(14, (void *)0);
    }
}
