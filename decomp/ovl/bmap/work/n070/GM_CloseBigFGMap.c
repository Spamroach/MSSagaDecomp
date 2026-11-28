#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigFGMapWork { u8 state; s8 isOtherMap; s8 unk2; u8 unk3; s32 texture; s32 unk8; } BigFGMapWork;
extern void func_005415A0(void);
extern void func_005419B0(s8 hide, s8 dim, B3dV3d *scale);
extern Task *D_00630F50;
extern s8 D_00630F64;
/* code */
/* Closes the big field map window: frees its texture, hides its cameras and models and ends the task. */
void GM_CloseBigFGMap(void)
{
    B3dV3d scale = { 0.1f, 1.0f, 0.1f };
    B3dCameraParam *camera;
    B3dModel *model;
    s32 i;

    B3D_DelTexture(((BigFGMapWork *)D_00630F50->state)->texture);
    camera = B3D_GetCamera(0x13);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x15);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x14);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x16);
    camera->flags &= ~1;
    if (D_00630F64 == 0) {
        func_005419B0(1, 0, &scale);
    }
    model = B3D_GetModel(0x52);
    model->unkE = (u16)model->unkE & ~1;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
    model = B3D_GetModel(0x53);
    model->unkE = (u16)model->unkE & ~1;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
    model = B3D_GetModel(0x54);
    model->unkE = (u16)model->unkE & ~1;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
    B3D_UnLink2DDrawPrim(0x6B9);
    for (i = 0; i < 4; i++) {
        model = B3D_GetModel(i + 0x4A);
        model->unkE = (u16)model->unkE & ~1;
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x4E);
        model->unkE = (u16)model->unkE & ~1;
    }
    model = B3D_GetModel(0x50);
    model->unkE = (u16)model->unkE & ~1;
    func_005415A0();
    SYS_DelTask(D_00630F50);
    D_00630F50 = NULL;
}
