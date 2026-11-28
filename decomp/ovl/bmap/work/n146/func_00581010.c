#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapRingMarker { B3dV3d pos; f32 radius; u8 pad10[8]; B3dRGBA innerColor; B3dRGBA outerColor; u8 pad20; u8 alphaMode; u8 pad22[2]; B3d2DQuadPrim **quads; s16 index; u16 flags; u8 pad2C[2]; s16 step; } BmapRingMarker;
extern B3dV3d *RwV3dTransformVector(B3dV3d *out, const B3dV3d *in, const B3dMatrix *matrix);
extern s32 func_00582450(B3dV3d *pos, s32 *screen);
extern s32 func_005825E0(B3d2DQuadPrim **out, s32 id, u8 mode, u16 w, u16 h, B3dRGBA *colors, s16 x, s16 y, u8 blend);
extern void func_005814B8(BmapRingMarker *ring, s32 seg, s32 *center, s32 *offset);
/* code */
/* Draws a camera-facing ring of 32 2D quad segments around a 3D position (creates the quads on the first call). */
s32 func_00581010(BmapRingMarker *ring)
{
    B3dRGBA colors[4];
    s32 center[4];
    s32 edge[4];
    B3dV3d up;
    B3dV3d top;
    s32 offset[2];
    B3dCamera *camera;
    B3dMatrix16 *matrix;
    B3dRwFrame *frame;
    B3d2DQuadPrim **quad;
    s32 hidden;
    s32 radius;
    s32 i;
    f32 angle;
    f32 scale;
    f32 step;

    switch (ring->step) {
    case 0:
        colors[0] = colors[1] = ring->innerColor;
        colors[2] = colors[3] = ring->outerColor;
        for (i = 0; i < 32; i++) {
            func_005825E0(&ring->quads[i], (ring->index << 5) + i + 0x5E5, 3, 1, 1, colors, 0, 0, 0);
            if (ring->alphaMode == 1) {
                ring->quads[i]->unkD = 3;
            }
        }
        ring->step++;
    case 1:
        if (ring->radius != 0.0f) {
            hidden = 0;
            if (func_00582450(&ring->pos, center) == 0) {
                hidden = 1;
            }
            camera = B3D_GetCamera(3);
            if (camera != NULL && camera->camera != NULL) {
                /* project the ring's top point: offset by the radius along the camera-facing up axis */
                up.x = 0.0f;
                up.y = ring->radius;
                up.z = 0.0f;
                matrix = RwMatrixCreate();
                frame = (B3dRwFrame *)camera->camera->parent;
                /* the do/while (0) blocks are RenderWare's vector macros (RwV3dNegate, RwV3dCrossProduct) */
                do {
                    matrix->m.at.x = -RwFrameGetLTM(frame)->m.at.x;
                    matrix->m.at.y = -RwFrameGetLTM(frame)->m.at.y;
                    matrix->m.at.z = -RwFrameGetLTM(frame)->m.at.z;
                } while (0);
                do {
                    matrix->m.right.x = matrix->m.up.y * matrix->m.at.z - matrix->m.up.z * matrix->m.at.y;
                    matrix->m.right.y = matrix->m.up.z * matrix->m.at.x - matrix->m.up.x * matrix->m.at.z;
                    matrix->m.right.z = matrix->m.up.x * matrix->m.at.y - matrix->m.up.y * matrix->m.at.x;
                } while (0);
                RwV3dNormalize(&matrix->m.right, &matrix->m.right);
                do {
                    matrix->m.up.x = matrix->m.at.y * matrix->m.right.z - matrix->m.at.z * matrix->m.right.y;
                    matrix->m.up.y = matrix->m.at.z * matrix->m.right.x - matrix->m.at.x * matrix->m.right.z;
                    matrix->m.up.z = matrix->m.at.x * matrix->m.right.y - matrix->m.at.y * matrix->m.right.x;
                } while (0);
                RwV3dNormalize(&matrix->m.up, &matrix->m.up);
                step = 0.1963495f; /* pi / 16 */
                RwMatrixOrthoNormalize(&matrix->m, &matrix->m);
                RwV3dTransformVector(&top, &up, &matrix->m);
                top.x += ring->pos.x;
                top.y += ring->pos.y;
                top.z += ring->pos.z;
                RwMatrixDestroy(matrix);
                if (func_00582450(&top, edge) == 0) {
                    hidden = 1;
                }
                radius = edge[1] - center[1];
                if (radius <= -1) {
                    radius = center[1] - edge[1];
                }
                if (hidden == 0 && (ring->flags & 0x8000)) {
                    hidden = 1;
                }
                for (i = 0; i < 32; i++) {
                    quad = &ring->quads[i];
                    if (hidden != 0) {
                        (*quad)->unk8 &= ~1;
                        continue;
                    }
                    angle = step * (f32)i;
                    scale = (f32)radius;
                    (*quad)->unk8 |= 1;
                    offset[0] = sinf(angle) * scale;
                    offset[1] = cosf(angle) * scale;
                    (*quad)->x[0] = (*quad)->x[1] = (f32)center[0];
                    (*quad)->y[0] = (*quad)->y[1] = (f32)center[1];
                    (*quad)->x[3] = (f32)(center[0] + offset[0]);
                    (*quad)->y[3] = (f32)(center[1] + offset[1]);
                    /* share the edge point with the previous segment; the last one closes the ring */
                    if (i != 0) {
                        quad[-1]->x[2] = (*quad)->x[3];
                        quad[-1]->y[2] = (*quad)->y[3];
                    }
                    if (i == 31) {
                        (*quad)->x[2] = ring->quads[0]->x[3];
                        (*quad)->y[2] = ring->quads[0]->y[3];
                    }
                    func_005814B8(ring, i, center, offset);
                }
            }
        }
        break;
    }
    return 1;
}
