#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapGradientPanel { B3dV3d pos; f32 width; f32 height; f32 angle; B3dRGBA topColor; B3dRGBA bottomColor; u8 pad20; u8 alphaMode; u8 pad22[2]; B3d2DQuadPrim **quads; s16 index; u16 flags; u8 pad2C[2]; s16 step; } BmapGradientPanel;
extern void *RwV3dTransformVector(B3dV3d *out, const B3dV3d *in, const B3dMatrix16 *matrix);
extern s32 func_00582450(B3dV3d *pos, s32 *screen);
extern s32 func_005825E0(B3d2DQuadPrim **out, s32 id, u8 mode, u16 w, u16 h, B3dRGBA *colors, s16 x, s16 y, u8 blend);
/* code */
/* The do { } while (0) blocks are RenderWare MACRO_START/MACRO_STOP macro bodies (RwV3dNegate, RwV3dCrossProduct). */
/* Draws a camera-facing, rotated panel of 8x4 2D quads with a vertical top-to-bottom color gradient (creates the quads on the first call). */
s32 func_00581A70(BmapGradientPanel *panel)
{
    B3dRGBA colors[4];
    B3dRGBA mix;
    s32 center[4];
    s32 side[4];
    s32 bottom[4];
    B3dV3d offset;
    B3dV3d point;
    B3dCamera *camera;
    B3dMatrix16 *matrix;
    B3dRwFrame *frame;
    B3d2DQuadPrim **quad;
    s32 hidden;
    s32 row;
    s32 col;
    s32 c;
    s32 dist;
    f32 t;
    f32 cellW;
    f32 cellH;
    f32 angle;
    f32 cosA;
    f32 sinA;
    f32 u;
    f32 v;
    f32 dx;
    f32 dy;

    switch (panel->step) {
    case 0:
        for (row = 0; row < 8; row++) {
            t = (f32)row * 0.125f;
            for (c = 0; c < 4; c++) {
                ((u8 *)&mix)[c] = ((u8 *)&panel->topColor)[c] * (1.0f - t) + ((u8 *)&panel->bottomColor)[c] * t;
            }
            colors[0] = colors[1] = mix;
            t = (f32)(row + 1) * 0.125f;
            for (c = 0; c < 4; c++) {
                ((u8 *)&mix)[c] = ((u8 *)&panel->topColor)[c] * (1.0f - t) + ((u8 *)&panel->bottomColor)[c] * t;
            }
            colors[2] = colors[3] = mix;
            for (col = 0; col < 4; col++) {
                func_005825E0(&panel->quads[row * 4 + col], (panel->index << 5) + (row * 4 + col) + 0x5E5, 3, 16, 16, colors, 0, 0, 0);
                if (panel->alphaMode == 1) {
                    panel->quads[row * 4 + col]->unkD = 3;
                }
            }
        }
        panel->step++;
    case 1:
        if (panel->width == 0.0f) {
            break;
        }
        hidden = 0;
        if (func_00582450(&panel->pos, center) == 0) {
            hidden = 1;
        }
        camera = B3D_GetCamera(3);
        if (camera == NULL || camera->camera == NULL) {
            break;
        }
        matrix = RwMatrixCreate();
        frame = (B3dRwFrame *)camera->camera->parent;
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
        RwMatrixOrthoNormalize(&matrix->m, &matrix->m);

        offset.z = 0.0f;
        offset.x = panel->width;
        offset.y = 0.0f;
        RwV3dTransformVector(&point, &offset, matrix);
        point.x += panel->pos.x;
        point.y += panel->pos.y;
        point.z += panel->pos.z;
        if (func_00582450(&point, side) == 0) {
            hidden = 1;
        }
        offset.z = 0.0f;
        offset.x = 0.0f;
        offset.y = -panel->height;
        RwV3dTransformVector(&point, &offset, matrix);
        point.x += panel->pos.x;
        point.y += panel->pos.y;
        point.z += panel->pos.z;
        if (func_00582450(&point, bottom) == 0) {
            hidden = 1;
        }
        RwMatrixDestroy(matrix);

        dist = side[0] - center[0];
        if (dist >= 0) {
            cellW = (f32)dist * 0.25f;
        } else {
            cellW = (f32)(center[0] - side[0]) * 0.25f;
        }
        dist = bottom[1] - center[1];
        if (dist >= 0) {
            cellH = (f32)dist * 0.125f;
        } else {
            cellH = (f32)(center[1] - bottom[1]) * 0.125f;
        }
        if (cellW > 1024.0f) {
            cellW = 1024.0f;
        }
        angle = panel->angle;
        cosA = cosf(angle);
        sinA = sinf(angle);
        if (hidden == 0 && (panel->flags & 0x8000)) {
            hidden = 1;
        }
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 4; col++) {
                quad = &panel->quads[row * 4 + col];
                if (hidden != 0) {
                    (*quad)->unk8 &= ~1;
                    continue;
                }
                u = (f32)(col - 1) * cellW;
                v = (f32)(row + 1) * cellH;
                (*quad)->unk8 |= 1;
                dx = u * cosA + v * sinA;
                dy = u * -sinA + v * cosA;
                (*quad)->x[2] = (f32)center[0] + dx;
                (*quad)->y[2] = (f32)center[1] + dy;
                if (row == 0) {
                    v = cellH * (f32)row;
                    dx = u * cosA + v * sinA;
                    dy = u * -sinA + v * cosA;
                    (*quad)->x[1] = (f32)center[0] + dx;
                    (*quad)->y[1] = (f32)center[1] + dy;
                } else {
                    (*quad)->x[1] = quad[-4]->x[2];
                    (*quad)->y[1] = quad[-4]->y[2];
                }
                if (col == 0) {
                    u = cellW * -2.0f;
                    v = (f32)(row + 1) * cellH;
                    dx = u * cosA + v * sinA;
                    dy = u * -sinA + v * cosA;
                    (*quad)->x[3] = (f32)center[0] + dx;
                    (*quad)->y[3] = (f32)center[1] + dy;
                } else {
                    (*quad)->x[3] = quad[-1]->x[2];
                    (*quad)->y[3] = quad[-1]->y[2];
                }
                if (col == 0) {
                    u = cellW * -2.0f;
                    v = (f32)row * cellH;
                    dx = u * cosA + v * sinA;
                    dy = u * -sinA + v * cosA;
                    (*quad)->x[0] = (f32)center[0] + dx;
                    (*quad)->y[0] = (f32)center[1] + dy;
                } else {
                    (*quad)->x[0] = quad[-1]->x[1];
                    (*quad)->y[0] = quad[-1]->y[1];
                }
            }
        }
        break;
    }
    return 1;
}
