#include "common.h"

/* decls */

/* code */
/* Construct the homogeneous point-light or directional-light shadow matrix.
 * Build and verify with SDK 2.9-ee-991111-01 as for sceVu0ViewScreenMatrix. */
void sceVu0DropShadowMatrix(f32 matrix[4][4], f32 *light, s32 mode, f32 x, f32 y, f32 z)
{
    if (mode != 0) {
        f32 lx = light[0];
        f32 ly = light[1];
        f32 lz = light[2];
        f32 dot = x * lx + y * ly + z * lz;
        f32 depth = 1.0f - dot;

        matrix[0][0] = x * lx + depth;
        matrix[1][0] = y * lx;
        matrix[2][0] = z * lx;
        matrix[3][0] = -lx;
        matrix[0][1] = x * ly;
        matrix[1][1] = y * ly + depth;
        matrix[2][1] = z * ly;
        matrix[3][1] = -ly;
        matrix[0][2] = x * lz;
        matrix[1][2] = y * lz;
        matrix[2][2] = z * lz + depth;
        matrix[3][2] = -lz;
        matrix[0][3] = x;
        matrix[1][3] = y;
        matrix[2][3] = z;
        matrix[3][3] = depth - 1.0f;
    } else {
        f32 lx = light[0];
        f32 ly = light[1];
        f32 lz = light[2];
        f32 dot = x * lx + y * ly + z * lz;
        f32 factor = -1.0f / dot;

        matrix[0][0] = factor * (x * lx - dot);
        matrix[1][0] = factor * (y * lx);
        matrix[2][0] = factor * (z * lx);
        matrix[3][0] = factor * -lx;
        matrix[0][1] = factor * (x * ly);
        matrix[1][1] = factor * (y * ly - dot);
        matrix[2][1] = factor * (z * ly);
        matrix[3][1] = factor * -ly;
        matrix[0][2] = factor * (x * lz);
        matrix[1][2] = factor * (y * lz);
        matrix[2][2] = factor * (z * lz - dot);
        matrix[3][2] = factor * -lz;
        matrix[0][3] = 0.0f;
        matrix[1][3] = 0.0f;
        matrix[2][3] = 0.0f;
        matrix[3][3] = factor * -dot;
    }
}
