#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
typedef struct B3dParticle { B3dClump *clump; struct B3dParticle *next; s16 unk8; s16 unkA; s8 unkC; u8 padD[3]; B3dHAnimHierarchy *hierarchy[3]; s16 unk1C; s16 unk1E; u8 pad20[0x10]; } B3dParticle;
typedef struct B3dAnimInterpolator { void *currentAnim; u8 pad4[0x1C]; s32 unk20; } B3dAnimInterpolator;
extern B3dModel *D_00285E74;
extern B3dCamera *D_00285E78;
extern B3dParticle *D_00285E84;
extern s32 RtAnimAnimationDestroy(B3dAnimation *anim);
/* code */
/* Destroys the animation in a slot after detaching it from every hierarchy still playing it. */
s32 B3D_DelAnimation(s32 handle)
{
    B3dAnimation **slot;
    B3dModel *model;
    B3dParticle *particle;
    B3dCamera *camera;
    B3dAnimInterpolator *interp;
    u32 i;

    if (handle >= D_004430F8 || handle < 0) {
        func_00121FE8("B3D_DelAnimation::handle error %d\n", handle);
        return -1;
    }
    slot = (B3dAnimation **)&D_004430C8[handle];
    if (*slot != NULL) {
        for (model = D_00285E74; model != NULL; model = model->next) {
            for (i = 0; i < 3; i++) {
                interp = model->hierarchy[i]->interpolator;
                if (interp->currentAnim == *slot) {
                    interp->currentAnim = NULL;
                }
            }
        }
        for (particle = D_00285E84; particle != NULL; particle = particle->next) {
            for (i = 0; i < 3; i++) {
                interp = particle->hierarchy[i]->interpolator;
                if (interp->currentAnim == *slot) {
                    interp->currentAnim = NULL;
                }
            }
        }
        for (camera = D_00285E78; camera != NULL; camera = camera->next) {
            interp = camera->hierarchy->interpolator;
            if (interp->currentAnim == *slot) {
                interp->currentAnim = NULL;
            }
        }
        if (!RtAnimAnimationDestroy(*slot)) {
            func_00121FE8("B3D_DelAnimation::RtAnimAnimationDestroy error %d\n", handle);
            return -1;
        }
        *slot = NULL;
    }
    return 1;
}
