#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
extern f32 D_0044313C;
extern f32 D_0044314C;
extern void *RpAtomicGetWorldBoundingSphere(void *atomic);
extern s32 RwCameraFrustumTestSphere(void *camera, void *sphere);
/* code */
/* Atomic callback: links a visible depth-sorted atomic into the depth bucket for its view distance. */
void *func_0011F800(void *atomic, void *data)
{
    s8 camera = *(s8 *)data;
    B3dCamera *slot = &((B3dCamera *)D_004430DC)[camera];
    B3dV3d screen;
    B3dV3d view;
    s32 bucket;

    if ((func_0011FEF0(atomic) & 5) == 4
        && RwCameraFrustumTestSphere(slot->camera, RpAtomicGetWorldBoundingSphere(atomic))) {
        B3dAlignedMatrix *ltm = RwFrameGetLTM((B3dRwFrame *)((B3dRwObject *)atomic)->parent);
        func_0011C288(&screen, &view, &ltm->m.pos, 1, camera);
        bucket = D_0044313C * (view.z - D_0044314C) * (view.z - D_0044314C) * (f32)D_0044311C;
        bucket = D_0044311C - bucket;
        if (bucket >= D_0044311C) {
            bucket = D_0044311C - 1;
        } else if (bucket < 0) {
            bucket = 0;
        }
        func_0011FF58(atomic, (s32)D_004430EC[bucket].unk0);
        D_004430EC[bucket].unk0 = atomic;
    }
    return atomic;
}
