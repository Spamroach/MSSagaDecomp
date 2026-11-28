#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1; B3dV3d at; u32 pad2; B3dV3d pos; u32 pad3; } B3dMatrix;
extern B3dMatrix *RwMatrixUpdate(B3dMatrix *matrix);
/* code */
/* Marks a matrix as changed (RwMatrixUpdate wrapper). */
s32 B3D_MatrixUpdate(B3dMatrix *matrix)
{
    RwMatrixUpdate(matrix);
    return 1;
}
