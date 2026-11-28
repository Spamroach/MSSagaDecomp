#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1; B3dV3d at; u32 pad2; B3dV3d pos; u32 pad3; } B3dMatrix;
typedef struct B3dMatrix16 { B3dMatrix m; } __attribute__((aligned(16))) B3dMatrix16;
extern B3dMatrix16 *RwMatrixCreate(void);
extern s32 RwMatrixDestroy(B3dMatrix16 *matrix);
extern B3dMatrix *RwMatrixOrthoNormalize(B3dMatrix *out, const B3dMatrix *in);
extern void func_00121FE8(const char *fmt, ...);
extern double atan2(double y, double x);
extern double asin(double x);
extern double cos(double x);
/* code */
/* Extracts X/Y/Z rotation angles (radians) from an orthonormalized copy of a matrix. */
void B3D_MatrixToRadian(const B3dMatrix16 *matrix, f32 *rotX, f32 *rotY, f32 *rotZ)
{
    B3dMatrix16 *tmp;
    B3dV3d *up;

    tmp = RwMatrixCreate();
    if (tmp != NULL) {
        up = &tmp->m.up;
        *tmp = *matrix;
        RwMatrixOrthoNormalize(&tmp->m, &tmp->m);
        *rotX = atan2(up->z, up->y);
        *rotZ = -asin(tmp->m.up.x);
        *rotY = asin(tmp->m.at.x / cos(*rotZ));
        if (tmp->m.right.x <= 0.0f) {
            *rotX = 3.1415927f - *rotX;
        }
        RwMatrixDestroy(tmp);
    } else {
        func_00121FE8("B3D_MatrixToRadian::tmp == NULL\n");
    }
}
