#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x124]; } SesModelEntry;
extern SesModelEntry D_005DF058[11];
extern s32 D_005DEFB8[11];
extern B3dV3d D_005950C0[11];
extern B3dV3d D_00595098;
/* code */
/* Places every battle model (and its shadow model) for status display: modes 6-10 put the chosen slot
 * at the status position and move the others out of view, any other mode puts all at their stand positions. */
void SES_SetModelStatusPosition(u8 mode)
{
    s32 i;
    B3dModel *model;
    B3dModel *shadow;
    B3dV3d *modelPos;
    B3dV3d *shadowPos;
    B3dV3d target;

    if ((u32)(mode - 6) < 5) {
        for (i = 0; i < 11; i++) {
            if (D_005DF058[i].modelID != 0xFFFFFFFF) {
                model = B3D_GetModel(D_005DF058[i].modelID);
                shadow = B3D_GetModel(D_005DEFB8[i]);
                modelPos = &model->matrix->pos;
                shadowPos = &shadow->matrix->pos;
                if (i != mode) {
                    modelPos->y -= 500.0f;
                    shadowPos->y -= 500.0f;
                } else {
                    modelPos->x = shadowPos->x = D_005950C0[8].x;
                    modelPos->y = shadowPos->y = D_005950C0[8].y;
                    modelPos->z = shadowPos->z = D_005950C0[8].z;
                }
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
            }
        }
    } else {
        for (i = 0; i < 11; i++) {
            if (D_005DF058[i].modelID != 0xFFFFFFFF) {
                model = B3D_GetModel(D_005DF058[i].modelID);
                shadow = B3D_GetModel(D_005DEFB8[i]);
                modelPos = &model->matrix->pos;
                shadowPos = &shadow->matrix->pos;
                modelPos->x = shadowPos->x = D_005950C0[i].x;
                modelPos->y = shadowPos->y = D_005950C0[i].y;
                modelPos->z = shadowPos->z = D_005950C0[i].z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
                target.x = D_005950C0[i].x;
                target.y = D_005950C0[i].y;
                target.z = 0.0f;
                B3D_SetMatrixLookAt((B3dMatrix *)model->matrix, &target, &D_00595098);
            }
        }
    }
}
