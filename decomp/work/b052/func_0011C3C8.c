#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1; B3dV3d at; u32 pad2; B3dV3d pos; u32 pad3; } B3dMatrix;
extern B3dMatrix *RwMatrixRotateOneMinusCosineSine(B3dMatrix *matrix, const B3dV3d *unitAxis, f32 oneMinusCosine, f32 sine, s32 combineOp);
/* code */
/* Sets a matrix to a rotation of angle degrees about a unit axis (angle wrapped to [-180, 180], sin/cos by series). */
void func_0011C3C8(B3dMatrix *matrix, const B3dV3d *axis, f32 angle)
{
    s32 whole;
    f32 rad;
    f32 rad2;
    f32 cosine;
    f32 sine;

    if (angle >= 360.0f || angle < 0.0f) {
        whole = angle;
        angle += (f32)(whole % 360 - whole);
    }
    if (angle > 180.0f) {
        angle -= 360.0f;
    } else if (angle < -180.0f) {
        angle += 360.0f;
    }
    rad = angle * 3.1415927f / 180.0f;
    /* cos and sin by Taylor series (each computed in its own block, as the original source did) */
    do {
        rad2 = rad * rad;
        cosine = 1.0f - (rad2 * 0.5f - rad2 * (rad2 * (rad2 * (rad2 * (rad2 * (rad2 * (rad2 * -1.13596476e-11f + 2.08757234e-09f) + -2.75573143e-07f) + 2.48015876e-05f) + -0.00138888892f) + 0.0416666679f)));
    } while (0);
    do {
        rad2 = rad * rad;
        sine = rad + rad2 * rad * (rad2 * (rad2 * (rad2 * (rad2 * (rad2 * 1.58969102e-10f + -2.50507597e-08f) + 2.75573143e-06f) + -0.000198412701f) + 0.00833333377f) + -0.166666672f);
    } while (0);
    RwMatrixRotateOneMinusCosineSine(matrix, axis, 1.0f - cosine, sine, 0);
}
