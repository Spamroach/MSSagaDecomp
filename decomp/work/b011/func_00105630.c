#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefBlurDrawWork {
    u8 pad0[8];
    void *raster;
    s16 rasterWidth;
    s16 rasterHeight;
    s16 width;
    s16 height;
    s32 unk14;
    f32 alpha;
    u8 pad1C[8];
    f32 shake;
    u8 pad28[4];
    f32 scale;
    u8 pad30[4];
    s32 unk34;
    s32 unk38;
    f32 scaleLeft;
    f32 scaleRight;
    f32 scaleTop;
    f32 scaleBottom;
    f32 rotation;
    u8 pad50[4];
    s16 centerX;
    s16 centerY;
    f32 swingRadius;
    u8 pad5C[4];
    f32 swingAngle;
    u8 color[4];
    s32 keepAlpha;
    s16 shakeX;
    s16 shakeY;
} SwefBlurDrawWork;
typedef struct RwIm2DVertexSky {
    u8 pad0[0x10];
    f32 u;
    f32 v;
    u8 pad18[8];
    f32 r;
    f32 g;
    f32 b;
    f32 a;
    u8 pad30[0x10];
} RwIm2DVertexSky;
typedef struct RwGlobalsDevice {
    u8 pad0[0x20];
    s32 (*fpRenderStateSet)(s32 state, void *value);
    s32 (*fpRenderStateGet)(s32 state, void *value);
    u8 pad28[0xC];
    s32 (*fpIm2DRenderIndexedPrimitive)(s32 primType, void *vertices, s32 numVertices, u16 *indices, s32 numIndices);
} RwGlobalsDevice;
extern RwGlobalsDevice ourGlobals;
extern RwIm2DVertexSky D_003CA7B0[4];
extern u16 D_002858A8[];
extern f32 sinf(f32 x);
extern f32 cosf(f32 x);
extern void sceVu0UnitMatrix(f32 m[4][4]);
extern void sceVu0RotMatrixZ(f32 m0[4][4], f32 m1[4][4], f32 rz);
extern void sceVu0ApplyMatrix(f32 v0[4], f32 m[4][4], f32 v1[4]);
/* code */
/* Draws the blurred screen copy as a rotated, scaled, tinted quad (blur task draw callback). */
void func_00105630(void)
{
    SwefBlurDrawWork *work;
    f32 corner[4][4];
    u8 color[4];
    f32 matrix[4][4];
    f32 out[4];
    s32 saved[8];
    f32 shakeU;
    f32 shakeV;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 centerU;
    f32 centerV;
    s32 value;
    u32 rasterW;
    u32 rasterH;
    f32 swingU;
    f32 swingV;
    RwIm2DVertexSky *vertex;
    s32 i;
    s32 k;

    work = (SwefBlurDrawWork *)D_0028589C->state;
    if (work->alpha < 0.005f) {
        return;
    }
    if (work->keepAlpha != 0) {
        for (i = 0; i < 3; i++) {
            color[i] = work->color[i];
        }
        value = work->color[3] * work->alpha;
        if (value > 255) {
            value = 255;
        }
        color[3] = value;
    } else {
        for (i = 0; i < 4; i++) {
            value = work->color[i] * work->alpha;
            if (value > 255) {
                value = 255;
            }
            color[i] = value;
        }
    }
    for (i = 0; i < 4; i++) {
        vertex = &D_003CA7B0[i];
        do { /* colour set block (macro-style); its loop notes keep the counter decrement after the stores */
            vertex->r = color[0];
            vertex->g = color[1];
            vertex->b = color[2];
            vertex->a = color[3];
        } while (0);
    }
    shakeU = shakeV = 0.0f;
    if (work->shake != 0.0f) {
        shakeU = work->shakeX * work->shake * 0.01f;
        shakeV = work->shakeY * work->shake * 0.01f;
    }
    rasterW = work->rasterWidth;
    rasterH = work->rasterHeight;
    left = 0.5f / rasterW + work->scale * work->scaleLeft;
    top = 0.5f / rasterH + work->scale * work->scaleTop;
    right = (work->width + 0.5f) / rasterW - work->scale * work->scaleRight;
    bottom = (work->height + 0.5f) / rasterH - work->scale * work->scaleBottom;
    left += shakeU;
    right += shakeU;
    top += shakeV;
    bottom += shakeV;
    centerU = (work->centerX + 0.5f) / rasterW;
    centerV = (work->centerY + 0.5f) / rasterH;
    left -= centerU;
    right -= centerU;
    top -= centerV;
    bottom -= centerV;
    corner[0][0] = left;
    corner[0][1] = top;
    corner[0][2] = 1.0f;
    corner[0][3] = 1.0f;
    corner[1][0] = left;
    corner[1][1] = bottom;
    corner[1][2] = 1.0f;
    corner[1][3] = 1.0f;
    corner[2][0] = right;
    corner[2][1] = bottom;
    corner[2][2] = 1.0f;
    corner[2][3] = 1.0f;
    corner[3][0] = right;
    corner[3][1] = top;
    corner[3][2] = 1.0f;
    corner[3][3] = 1.0f;
    if (work->swingRadius != 0.0f) {
        swingU = sinf(work->swingAngle) * work->swingRadius;
        swingV = cosf(work->swingAngle) * work->swingRadius;
        centerU += swingU;
        centerV += swingV;
    }
    sceVu0UnitMatrix(matrix);
    sceVu0RotMatrixZ(matrix, matrix, work->rotation * 6.283184f);
    for (k = 0; k < 4; k++) {
        vertex = &D_003CA7B0[k];
        sceVu0ApplyMatrix(out, matrix, corner[k]);
        vertex->u = out[0] + centerU;
        vertex->v = out[1] + centerV;
    }
    ourGlobals.fpRenderStateGet(9, &saved[0]);
    ourGlobals.fpRenderStateSet(9, (void *)2);
    ourGlobals.fpRenderStateGet(14, &saved[1]);
    ourGlobals.fpRenderStateSet(14, (void *)0);
    ourGlobals.fpRenderStateGet(6, &saved[2]);
    ourGlobals.fpRenderStateSet(6, (void *)0);
    ourGlobals.fpRenderStateGet(8, &saved[3]);
    ourGlobals.fpRenderStateSet(8, (void *)0);
    ourGlobals.fpRenderStateGet(1, &saved[4]);
    ourGlobals.fpRenderStateSet(1, work->raster);
    ourGlobals.fpRenderStateGet(12, &saved[5]);
    ourGlobals.fpRenderStateSet(12, (void *)1);
    ourGlobals.fpRenderStateGet(10, &saved[6]);
    ourGlobals.fpRenderStateSet(10, (void *)work->unk34);
    ourGlobals.fpRenderStateGet(11, &saved[7]);
    ourGlobals.fpRenderStateSet(11, (void *)work->unk38);
    ourGlobals.fpIm2DRenderIndexedPrimitive(3, D_003CA7B0, 4, D_002858A8, 6);
    ourGlobals.fpRenderStateSet(2, (void *)work->unk14);
    ourGlobals.fpRenderStateSet(9, (void *)saved[0]);
    ourGlobals.fpRenderStateSet(14, (void *)saved[1]);
    ourGlobals.fpRenderStateSet(6, (void *)saved[2]);
    ourGlobals.fpRenderStateSet(8, (void *)saved[3]);
    ourGlobals.fpRenderStateSet(1, (void *)saved[4]);
    ourGlobals.fpRenderStateSet(12, (void *)saved[5]);
    ourGlobals.fpRenderStateSet(10, (void *)saved[6]);
    ourGlobals.fpRenderStateSet(11, (void *)saved[7]);
}
