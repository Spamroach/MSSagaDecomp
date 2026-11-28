#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsDispCamera { B3dRwObject *camera; u8 pad4[0xD]; s8 world; u8 pad12[2]; B3dMatrix *matrix; u8 pad18[8]; u16 flags; u8 pad22[0x12]; f32 nearPlane; f32 farPlane; f32 viewX; f32 viewY; f32 offsetX; f32 offsetY; u8 pad4C[4]; s32 unk50; f32 fogPlane; f32 unk58; } MsDispCamera;
#define RwV3dCrossProduct(o, a, b) MACRO_START { (o)->x = (a)->y * (b)->z - (a)->z * (b)->y; (o)->y = (a)->z * (b)->x - (a)->x * (b)->z; (o)->z = (a)->x * (b)->y - (a)->y * (b)->x; } MACRO_STOP
extern B3dV3d *RwV3dTransformVector(B3dV3d *out, const B3dV3d *in, const B3dMatrix *matrix);
extern B3dV3d *RwV3dTransformPoint(B3dV3d *out, const B3dV3d *in, const B3dMatrix *matrix);
extern B3dQuat D_005A5188;
extern B3dV3d D_005A5198;
extern B3dV3d D_005A51F8;
extern B3dV3d D_005A5208;
extern s32 D_006573EC;
/* code */
/* Puts the MS model (handle 3) in front of the viewer camera: fixed orientation and position in camera space, then a slight turn. */
void func_00573508(void)
{
    B3dModel *model = B3D_GetModel(3);
    MsDispCamera *cam = B3D_GetCamera(D_006573EC);
    B3dAlignedMatrix *ltm;

    if (model->matrix != NULL) {
        ltm = RwFrameGetLTM((B3dRwFrame *)cam->camera->parent);
        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_005A5188.imag.x, D_005A5188.imag.y, D_005A5188.imag.z, D_005A5188.real);
        model->matrix->pos = D_005A5198;
        RwV3dTransformVector(&model->matrix->up, &model->matrix->up, (B3dMatrix *)ltm);
        RwV3dTransformVector(&model->matrix->at, &model->matrix->at, (B3dMatrix *)ltm);
        RwV3dCrossProduct(&model->matrix->right, &model->matrix->up, &model->matrix->at);
        RwV3dTransformPoint(&model->matrix->pos, &model->matrix->pos, (B3dMatrix *)ltm);
        RwMatrixUpdate((B3dMatrix *)model->matrix);
        RwMatrixOrthoNormalize((B3dMatrix *)model->matrix, (B3dMatrix *)model->matrix);
        B3D_RotateObject(model->matrix, &D_005A5208, &D_005A51F8, -0.022222223f, 0);
    }
}
