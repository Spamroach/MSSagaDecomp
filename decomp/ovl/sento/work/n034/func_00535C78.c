#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005DEFB8[11];
extern u8 SES_GetModelUser(s32 modelID);
/* code */
/* Moves the shadow model of the battle slot that uses model `modelID` under that model's node 3 (x/z only). */
void func_00535C78(s32 modelID)
{
    B3dModel *shadow;
    B3dAlignedMatrix ltm;

    shadow = B3D_GetModel(D_005DEFB8[SES_GetModelUser(modelID)]);
    if (shadow->unkE & 1) {
        B3D_ModelGetLTM(modelID, 3, &ltm);
        shadow->matrix->pos.x = ltm.m.pos.x;
        shadow->matrix->pos.z = ltm.m.pos.z;
        B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
    }
}
