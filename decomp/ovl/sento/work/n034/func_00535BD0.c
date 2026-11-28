#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005DEFB8[11];
extern s32 SES_GetModelID(u8 slot);
/* code */
/* Moves every visible shadow model under its battle model's root node (x/z of the node's world position). */
void func_00535BD0(void)
{
    s32 i;
    B3dModel *shadow;
    B3dAlignedMatrix ltm;
    B3dAlignedMatrix spare; /* unused; the original frame reserves a second matrix */

    for (i = 0; i < 11; i++) {
        shadow = B3D_GetModel(D_005DEFB8[i]);
        if (shadow->unkE & 1) {
            B3D_ModelGetLTM(SES_GetModelID(i), 3, &ltm);
            shadow->matrix->pos.x = ltm.m.pos.x;
            shadow->matrix->pos.z = ltm.m.pos.z;
            B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
        }
    }
}
