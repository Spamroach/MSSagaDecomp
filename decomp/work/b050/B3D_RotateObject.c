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
extern B3dRwMatrix *RwMatrixRotate(B3dRwMatrix *matrix, B3dV3d *axis, f32 angle, s32 combineOp);
/* RenderWare's RwV3dNegate macro (a do/while(0) block, which affects register allocation). */
#define B3D_V3D_NEGATE(out, in) do { (out)->x = -(in)->x; (out)->y = -(in)->y; (out)->z = -(in)->z; } while (0)
/* code */
/* Rotates a matrix about an axis through a pivot point (angle in turns); always returns 1. */
s32 B3D_RotateObject(B3dRwMatrix *matrix, B3dV3d *pivot, B3dV3d *axis, f32 turns, s32 post)
{
    f32 degrees;
    B3dV3d back;
    s32 combineOp;

    degrees = turns * 360.0f;
    B3D_V3D_NEGATE(&back, pivot);
    combineOp = (post == 0) ? 1 : 2;
    RwMatrixTranslate(matrix, &back, combineOp);
    RwMatrixRotate(matrix, axis, degrees, combineOp);
    RwMatrixTranslate(matrix, pivot, combineOp);
    return 1;
}
