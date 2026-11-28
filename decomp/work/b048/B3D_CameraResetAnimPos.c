#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
/* code */
/* Resets the camera's frame matrix to identity and updates the clump's frame. */
s32 B3D_CameraResetAnimPos(s32 handle)
{
    B3dCamera *cam;
    B3dMatrix *m;

    if (handle >= D_0044310C || handle < 0 || (cam = &((B3dCamera *)D_004430DC)[handle])->camera == NULL) {
        func_00121FE8("B3D_DelCamera::handle error...\n");
        return 0;
    }
    m = &cam->camera->parent->modelling;
    if (m != NULL) {
        m->right.x = m->up.y = m->at.z = 1.0f;
        m->right.y = m->right.z = m->up.x = 0.0f;
        m->up.z = m->at.x = m->at.y = 0.0f;
        m->pos.x = m->pos.y = m->pos.z = 0.0f;
        m->flags |= 0x20003;
        RwFrameUpdateObjects((B3dRwFrame *)cam->clump->frame);
    }
    return 1;
}
