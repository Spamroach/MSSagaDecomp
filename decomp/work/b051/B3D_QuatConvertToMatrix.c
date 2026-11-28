/* NONMATCHING: scheduling (80 instructions differ, 296 vs 292 bytes). The original keeps the matrix
 * stores (flags, pos zeros) in program order with the stack temporaries (rV/rW/square/cross) and stores
 * the quaternion struct first; this build hoists the matrix stores to the top and copies $a0 to $v1.
 * Moving the flags/pos statements anywhere in the body produces identical output. */
#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1; B3dV3d at; u32 pad2; B3dV3d pos; u32 pad3; } B3dMatrix;
typedef struct B3dQuat { B3dV3d imag; f32 real; } B3dQuat;
extern B3dMatrix *RwMatrixOptimize(B3dMatrix *matrix, const void *tolerance);
/* code */
/* The do { } while (0) blocks are RenderWare MACRO_START/MACRO_STOP macro bodies (they act as scheduling barriers). */
/* Converts a quaternion into a rotation matrix (RtQuatConvertToMatrix), then optimizes its flags. */
void B3D_QuatConvertToMatrix(B3dMatrix *matrix, f32 x, f32 y, f32 z, f32 w)
{
    B3dQuat quat;

    quat.real = w;
    do {
        quat.imag.x = x;
        quat.imag.y = y;
        quat.imag.z = z;
    } while (0);
    do {
        f32 scale;
        B3dV3d scaled;
        B3dV3d scaledW;
        B3dV3d square;
        B3dV3d cross;

        scale = 2.0f / (quat.real * quat.real
                        + (quat.imag.x * quat.imag.x + quat.imag.y * quat.imag.y + quat.imag.z * quat.imag.z));
        do {
            scaled.x = quat.imag.x * scale;
            scaled.y = quat.imag.y * scale;
            scaled.z = quat.imag.z * scale;
        } while (0);
        do {
            scaledW.x = scaled.x * quat.real;
            scaledW.y = scaled.y * quat.real;
            scaledW.z = scaled.z * quat.real;
        } while (0);
        square.x = quat.imag.x * scaled.x;
        square.y = quat.imag.y * scaled.y;
        square.z = quat.imag.z * scaled.z;
        cross.x = quat.imag.y * scaled.z;
        cross.y = quat.imag.z * scaled.x;
        cross.z = quat.imag.x * scaled.y;
        matrix->right.x = 1.0f - (square.y + square.z);
        matrix->right.y = cross.z + scaledW.z;
        matrix->right.z = cross.y - scaledW.y;
        matrix->up.x = cross.z - scaledW.z;
        matrix->up.y = 1.0f - (square.z + square.x);
        matrix->up.z = cross.x + scaledW.x;
        matrix->at.x = cross.y + scaledW.y;
        matrix->at.y = cross.x - scaledW.x;
        matrix->at.z = 1.0f - (square.x + square.y);
        matrix->pos.x = 0.0f;
        matrix->pos.y = 0.0f;
        matrix->pos.z = 0.0f;
        matrix->flags = 3;
    } while (0);
    RwMatrixOptimize(matrix, NULL);
}
