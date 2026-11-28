#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1; B3dV3d at; u32 pad2; B3dV3d pos; u32 pad3; } B3dMatrix;
extern B3dMatrix *RwMatrixScale(B3dMatrix *matrix, const B3dV3d *scale, s32 combineOp);
/* code */
/* Scales a matrix, replacing (preConcat == 0) or pre-concatenating the scale. */
s32 B3D_ScaleObject(B3dMatrix *matrix, const B3dV3d *scale, s32 preConcat)
{
    if (preConcat == 0) {
        RwMatrixScale(matrix, scale, 1);
    } else {
        RwMatrixScale(matrix, scale, 2);
    }
    return 1;
}
