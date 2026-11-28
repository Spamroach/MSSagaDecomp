#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Builds a rotation matrix from a quaternion given as (w, x, y, z). */
void func_0051F218(f32 m[4][4], f32 q[4])
{
    f32 w;
    f32 x;
    f32 y;
    f32 z;

    w = q[0];
    x = q[1];
    y = q[2];
    z = q[3];
    m[0][0] = w * w + x * x - y * y - z * z;
    m[1][0] = 2.0f * (x * y + w * z);
    m[2][0] = 2.0f * (x * z - w * y);
    m[3][0] = 0.0f;
    m[0][1] = 2.0f * (x * y - w * z);
    m[1][1] = w * w - x * x + y * y - z * z;
    m[2][1] = 2.0f * (y * z + w * x);
    m[3][1] = 0.0f;
    m[0][2] = 2.0f * (x * z + w * y);
    m[1][2] = 2.0f * (y * z - w * x);
    m[2][2] = w * w - x * x - y * y + z * z;
    m[3][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}
