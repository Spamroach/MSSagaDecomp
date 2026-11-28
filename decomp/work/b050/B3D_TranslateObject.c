#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d {
    f32 x;
    f32 y;
    f32 z;
} B3dV3d;
typedef struct B3dRwMatrix {
    B3dV3d right;
    u32 flags;
    B3dV3d up;
    u32 pad1;
    B3dV3d at;
    u32 pad2;
    B3dV3d pos;
    u32 pad3;
} B3dRwMatrix;
extern B3dRwMatrix *RwMatrixTranslate(B3dRwMatrix *matrix, B3dV3d *translation, s32 combineOp);
/* code */
/* Translates a matrix (pre-concatenated when post is 0, else post-concatenated); always returns 1. */
s32 B3D_TranslateObject(B3dRwMatrix *matrix, B3dV3d *translation, s32 post)
{
    if (post == 0) {
        RwMatrixTranslate(matrix, translation, 1);
    } else {
        RwMatrixTranslate(matrix, translation, 2);
    }
    return 1;
}
