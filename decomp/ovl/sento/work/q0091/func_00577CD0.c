#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefAttachParam { u16 node; u8 pad2[2]; B3dV3d pos; B3dQuat quat; } SefAttachParam;
typedef struct SefCallback { u8 used; u8 slot; u16 node; u8 pad4[4]; SefAttachParam *param; s32 handle; s32 modelID; } SefCallback;
extern SefCallback D_005ED248[30];
extern B3dV3d D_005A49D8;
extern B3dV3d D_005A49E8;
extern B3dV3d D_005A49F8;
extern B3dRwMatrix *RwMatrixMultiply(B3dRwMatrix *dst, B3dRwMatrix *a, B3dRwMatrix *b);
/* code */
/* Model callback: keeps an effect model or particle attached to a node of the given unit model. */
void func_00577CD0(s32 modelID, u8 slot)
{
    B3dAlignedMatrix ltm;
    B3dMatrix local;
    SefCallback *callback;
    SefAttachParam *param;
    B3dModel *model;
    B3dParticle *particle;
    B3dMatrix *matrix;
    B3dV3d *pos;
    s32 node;
    s32 i;

    callback = D_005ED248;
    for (i = 0; i < 30; i++, callback++) {
        if (callback->modelID == modelID && callback->slot == slot) {
            if (callback->used == 1) {
                model = B3D_GetModel(callback->handle);
                param = callback->param;
                node = param->node;
                B3D_QuatConvertToMatrix(&local, param->quat.imag.x, param->quat.imag.y, param->quat.imag.z,
                                        param->quat.real);
                B3D_ModelGetLTM(callback->modelID, node, &ltm);
                pos = &local.pos;
                pos->x = param->pos.x;
                pos->y = param->pos.y;
                pos->z = param->pos.z;
                RwMatrixMultiply(model->matrix, (B3dRwMatrix *)&local, &ltm.m);
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            } else if (callback->used == 3) {
                particle = B3D_GetParticle(callback->handle);
                matrix = &particle->clump->frame->modelling;
                matrix->right = D_005A49D8;
                matrix->up = D_005A49E8;
                matrix->at = D_005A49F8;
                param = callback->param;
                node = param->node;
                B3D_QuatConvertToMatrix(&local, param->quat.imag.x, param->quat.imag.y, param->quat.imag.z,
                                        param->quat.real);
                B3D_ModelGetLTM(callback->modelID, node, &ltm);
                pos = &local.pos;
                pos->x = param->pos.x;
                pos->y = param->pos.y;
                pos->z = param->pos.z;
                RwMatrixMultiply((B3dRwMatrix *)matrix, (B3dRwMatrix *)&local, &ltm.m);
                RwFrameUpdateObjects((B3dRwFrame *)particle->clump->frame);
            }
            return;
        }
    }
}
