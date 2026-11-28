#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern double acos(double x);
/* code */
/* Signed angle on the XZ plane from vector a to vector b (radians). */
f32 func_00527DE8(B3dV3d *a, B3dV3d *b)
{
    f32 angle;

    angle = acos((f32)((a->x * b->x + a->z * b->z)
                       / (sqrt(a->x * a->x + a->z * a->z) * sqrt(b->x * b->x + b->z * b->z))));
    if (a->z * b->x + -a->x * b->z < 0.0) {
        return -angle;
    }
    return angle;
}
