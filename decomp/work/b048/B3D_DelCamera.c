#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
extern B3dCamera *D_00285E78;
/* code */
/* Destroys a camera's clump and animation hierarchy and unlinks the slot from the active camera list. */
s32 B3D_DelCamera(s32 handle)
{
    B3dCamera *cam;
    B3dCamera *prev;

    if (handle >= D_0044310C || handle < 0 || (cam = &((B3dCamera *)D_004430DC)[handle])->camera == NULL) {
        func_00121FE8("B3D_DelCamera::handle error...\n");
        return 0;
    }
    if (cam->hierarchy != NULL) {
        RpHAnimHierarchyDetach(cam->hierarchy);
        RpHAnimHierarchyDestroy(cam->hierarchy);
        cam->hierarchy = NULL;
    }
    if (RpClumpDestroy(cam->clump) != 1) {
        func_00121FE8("B3D_DelCamera::RpClumpDestroy error %d \n", handle);
        return -1;
    }
    cam->clump = NULL;
    cam->camera = NULL;
    cam->matrix = NULL;
    if (cam == D_00285E78) {
        D_00285E78 = cam->next;
    } else {
        prev = D_00285E78;
        while (prev != NULL) {
            if (prev->next == cam) {
                prev->next = cam->next;
                break;
            }
            prev = prev->next;
        }
    }
    return 1;
}
