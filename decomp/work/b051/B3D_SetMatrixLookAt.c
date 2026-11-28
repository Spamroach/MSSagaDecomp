#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1; B3dV3d at; u32 pad2; B3dV3d pos; u32 pad3; } B3dMatrix;
extern f32 RwV3dNormalize(B3dV3d *out, const B3dV3d *in);
extern B3dMatrix *RwMatrixOrthoNormalize(B3dMatrix *out, const B3dMatrix *in);
/* code */
/* The do { } while (0) blocks are RenderWare MACRO_START/MACRO_STOP macro bodies (they act as scheduling barriers). */
/* Points a matrix from its position at a target, using the given up vector (or the flipped current up). */
void B3D_SetMatrixLookAt(B3dMatrix *matrix, const B3dV3d *target, const B3dV3d *up)
{
    B3dV3d flippedUp;

    do {
        matrix->at.x = target->x - matrix->pos.x;
        matrix->at.y = target->y - matrix->pos.y;
        matrix->at.z = target->z - matrix->pos.z;
    } while (0);
    RwV3dNormalize(&matrix->at, &matrix->at);
    if (up == NULL) {
        do {
            flippedUp.x = matrix->up.x * -1.0;
            flippedUp.y = matrix->up.y * -1.0;
            flippedUp.z = matrix->up.z * -1.0;
        } while (0);
        up = &flippedUp;
    }
    do {
        matrix->right.x = matrix->at.y * up->z - matrix->at.z * up->y;
        matrix->right.y = matrix->at.z * up->x - matrix->at.x * up->z;
        matrix->right.z = matrix->at.x * up->y - matrix->at.y * up->x;
    } while (0);
    RwV3dNormalize(&matrix->right, &matrix->right);
    do {
        matrix->up.x = matrix->at.y * matrix->right.z - matrix->at.z * matrix->right.y;
        matrix->up.y = matrix->at.z * matrix->right.x - matrix->at.x * matrix->right.z;
        matrix->up.z = matrix->at.x * matrix->right.y - matrix->at.y * matrix->right.x;
    } while (0);
    RwV3dNormalize(&matrix->up, &matrix->up);
    RwMatrixOrthoNormalize(matrix, matrix);
}
