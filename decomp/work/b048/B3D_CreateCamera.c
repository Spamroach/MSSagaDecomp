#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
extern B3dCamera *D_00285E78;
extern u32 D_003B3F00[];
extern void *RpClumpStreamRead(void *stream);
extern void *RpClumpForAllCameras(B3dClump *clump, void *(*callback)(void *camera, void *data), void *data);
extern B3dHAnimHierarchy *RpHAnimHierarchyAttach(B3dHAnimHierarchy *hierarchy);
extern void *RwFrameOrthoNormalize(void *frame);
/* RenderWare RwMatrixSetIdentityMacro (MACRO_START/MACRO_STOP = do { } while (0)); re-evaluates its argument. */
/* code */
/* Creates a camera in the given (or first free, if negative) slot from the built-in camera clump and links it into the camera list. */
s32 B3D_CreateCamera(s32 handle)
{
    B3dRwMemory memory;
    B3dRwObject *camera;
    void *stream;
    s32 i;
    B3dCamera *cam = NULL;

    if (handle >= D_0044310C) {
        func_00121FE8("B3D_CreateCamera::handle error...\n");
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_0044310C; i++) {
            cam = &((B3dCamera *)D_004430DC)[i];
            if (cam->camera == NULL) {
                handle = i;
                break;
            }
        }
    } else {
        cam = &((B3dCamera *)D_004430DC)[handle];
    }
    if (cam == NULL || cam->camera != NULL) {
        func_00121FE8("B3D_CreateCamera::handle used error %d \n", handle);
        return -1;
    }
    memory.start = D_003B3F00;
    memory.length = D_003B3F00[1] + 0xC;
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_CreateCamera::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x10, NULL, NULL)) {
        cam->clump = RpClumpStreamRead(stream);
    }
    RwStreamClose(stream, &memory);
    if (cam->clump == NULL) {
        func_00121FE8("B3D_CreateCamera::RpClumpStreamRead error %d \n", handle);
        return -1;
    }
    RpClumpForAllCameras(cam->clump, func_00120900, &camera);
    cam->camera = camera;
    cam->hierarchy = func_0011BF18(cam->clump);
    if (cam->hierarchy != NULL) {
        cam->hierarchy->flags |= 0x3000;
        RpHAnimHierarchyAttach(cam->hierarchy);
    }
    cam->matrix = &cam->clump->frame->modelling;
    B3D_MATRIX_SET_IDENTITY(&cam->camera->parent->modelling);
    B3D_MATRIX_SET_IDENTITY(&cam->clump->frame->modelling);
    RwFrameOrthoNormalize(cam->clump->frame);
    RwFrameOrthoNormalize(cam->camera->parent);
    cam->unk11 = -1;
    cam->unk12 = -1;
    cam->unk22 = -1;
    cam->unk18 = 0;
    cam->unk1C = 0;
    cam->unk20 = 0;
    cam->unk4C = 0;
    cam->unk4F = 0xFF;
    cam->unk38 = 255.0f;
    cam->unk4D = 0;
    cam->unk4E = 0;
    cam->unk34 = 1.0f;
    cam->unk3C = 1.0f;
    cam->unk44 = 0.0f;
    cam->unk40 = 1.0f;
    cam->unk54 = 5.0f;
    cam->unk48 = 0.0f;
    cam->unk58 = 0.0f;
    if (handle == 0) {
        ((B3dCamera *)D_004430DC)[0].next = D_00285E78;
        D_00285E78 = &((B3dCamera *)D_004430DC)[0];
    } else {
        for (i = handle - 1; i >= 0; i--) {
            if (((B3dCamera *)D_004430DC)[i].camera != NULL) {
                ((B3dCamera *)D_004430DC)[handle].next = ((B3dCamera *)D_004430DC)[i].next;
                ((B3dCamera *)D_004430DC)[i].next = &((B3dCamera *)D_004430DC)[handle];
                break;
            }
        }
        if (i < 0) {
            ((B3dCamera *)D_004430DC)[handle].next = D_00285E78;
            D_00285E78 = &((B3dCamera *)D_004430DC)[handle];
        }
    }
    return handle;
}
