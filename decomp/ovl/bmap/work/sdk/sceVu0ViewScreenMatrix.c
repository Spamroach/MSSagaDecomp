#include "common.h"

/* decls */
extern void sceVu0UnitMatrix(f32 matrix[4][4]);
extern void sceVu0MulMatrix(f32 out[4][4], f32 left[4][4], f32 right[4][4]);

/* code */
/* The 991111-01 SDK compiler emits the paired nops before each division.
 * Reproduce from decomp/ with that compiler on PATH:
 *   ee-gcc -O2 -G0 -Iinclude -c ovl/bmap/work/sdk/sceVu0ViewScreenMatrix.c -o build/view.o
 *   python tools/check.py --module bmap --stage-object build/view.o
 * Construct the perspective and screen transforms, then compose them. */
void sceVu0ViewScreenMatrix(f32 out[4][4], f32 distance, f32 scaleX, f32 scaleY, f32 centerX,
                            f32 centerY, f32 zMin, f32 zMax, f32 nearPlane, f32 farPlane)
{
    f32 screen[4][4] __attribute__((aligned(16)));
    f32 depthOffset = (-zMax * nearPlane + zMin * farPlane) / (-nearPlane + farPlane);
    f32 depthScale = farPlane * nearPlane * (-zMin + zMax) / (-nearPlane + farPlane);

    sceVu0UnitMatrix(out);
    out[0][0] = distance;
    out[1][1] = distance;
    *(u32 *)&out[2][2] = 0;
    *(u32 *)&out[3][3] = 0;
    out[3][2] = 1.0f;
    out[2][3] = 1.0f;
    sceVu0UnitMatrix(screen);
    screen[0][0] = scaleX;
    screen[1][1] = scaleY;
    screen[2][2] = depthScale;
    screen[3][0] = centerX;
    screen[3][1] = centerY;
    screen[3][2] = depthOffset;
    sceVu0MulMatrix(out, screen, out);
}
