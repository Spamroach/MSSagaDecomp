#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsDispCamera { B3dRwObject *camera; u8 pad4[0xD]; s8 world; u8 pad12[2]; B3dMatrix *matrix; u8 pad18[8]; u16 flags; u8 pad22[0x12]; f32 nearPlane; f32 farPlane; f32 viewX; f32 viewY; f32 offsetX; f32 offsetY; u8 pad4C[4]; s32 unk50; f32 fogPlane; f32 unk58; } MsDispCamera;
typedef struct MsDispCameraSave { s8 world; u8 pad1[3]; f32 nearPlane; f32 farPlane; f32 viewX; f32 viewY; f32 offsetX; f32 offsetY; u16 flags; u8 pad1E[2]; s32 unk50; f32 fogPlane; f32 unk58; } MsDispCameraSave;
extern s32 D_0059ABA4;
extern s32 D_006573B8;
extern MsDispCameraSave D_006573C0;
extern s32 D_006573EC;
/* code */
/* Closes the MS viewer: restores the camera, deletes its scene and lights, unlinks the panels, ends the model task. */
s32 MSDispWindow_Close(void)
{
    MsDispCamera *cam;
    u32 i;

    D_006573B8 = 1;
    cam = B3D_GetCamera(D_006573EC);
    cam->world = D_006573C0.world;
    cam->nearPlane = D_006573C0.nearPlane;
    cam->farPlane = D_006573C0.farPlane;
    cam->viewX = D_006573C0.viewX;
    cam->viewY = D_006573C0.viewY;
    cam->offsetX = D_006573C0.offsetX;
    cam->offsetY = D_006573C0.offsetY;
    cam->flags = D_006573C0.flags;
    cam->unk50 = D_006573C0.unk50;
    cam->fogPlane = D_006573C0.fogPlane;
    cam->unk58 = D_006573C0.unk58;
    B3D_DelScene(7);
    B3D_DelLight(6);
    B3D_DelLight(7);
    B3D_DelLight(8);
    for (i = 0; i < 75; i++) {
        B3D_UnLink2DDrawPrim(D_0059ABA4 + i);
    }
    return 0;
}
