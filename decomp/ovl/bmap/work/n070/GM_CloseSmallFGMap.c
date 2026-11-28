#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigFGMapWork { u8 state; s8 isOtherMap; s8 unk2; u8 unk3; s32 texture; s32 unk8; } BigFGMapWork;
extern void func_005419B0(s8 hide, s8 dim, B3dV3d *scale);
extern void func_00542100(s8 hide, s8 dim, B3dV3d *scale);
extern Task *D_00630F54;
extern s8 D_00630F64;
/* code */
/* Closes the small field map window: frees its texture, hides its camera and models and ends the task. */
void GM_CloseSmallFGMap(void)
{
    B3dV3d scale = { 0.5f, 1.0f, 0.5f };
    B3dModel *model;

    B3D_DelTexture(((BigFGMapWork *)D_00630F54->state)->texture);
    ((B3dCameraParam *)B3D_GetCamera(0x13))->flags &= ~1;
    if (D_00630F64 == 0) {
        func_005419B0(1, 1, &scale);
    } else {
        func_00542100(1, 1, &scale);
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
    model = B3D_GetModel(0x51);
    model->unkE = (u16)model->unkE & ~1;
    SYS_DelTask(D_00630F54);
    D_00630F54 = NULL;
}
