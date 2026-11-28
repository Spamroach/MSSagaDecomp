#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; u16 width; u16 height; void *raster; void *subRaster; B3dRwTexture *texture; } B3dTexture;
typedef struct B3dRwTexture {
    u8 pad[0x50];
    u32 filterAddressing;
} B3dRwTexture;
typedef struct RwGlobalsDevice { u8 pad0[0x18]; f32 zBufferNear; f32 zBufferFar; s32 (*fpRenderStateSet)(s32 state, void *value); s32 (*fpRenderStateGet)(s32 state, void *value); void *fpIm2DRenderLine; void *fpIm2DRenderTriangle; s32 (*fpIm2DRenderPrimitive)(s32 primType, void *vertices, s32 numVertices); s32 (*fpIm2DRenderIndexedPrimitive)(s32 primType, void *vertices, s32 numVertices, u16 *indices, s32 numIndices); } RwGlobalsDevice;
typedef struct B3dBlendMode { s32 src; s32 dest; } B3dBlendMode;
/* Sky RwIm2DVertex (0x40 bytes). */
typedef struct B3dIm2DVertex {
    f32 x, y, z;
    f32 camZ;
    f32 u, v;
    f32 recipZ;
    f32 pad1C;
    f32 r, g, b, a;
    u8 pad30[0x10];
} B3dIm2DVertex;
typedef struct B3dBbCamera { u8 pad0[0x60]; void *frameBuffer; } B3dBbCamera;
typedef struct B3dBbCameraParam { B3dBbCamera *camera; u8 pad4[0xC]; s8 id; u8 pad11[0x6F]; } B3dBbCameraParam;
/* Billboard draw primitive (flags: 0x2 project, 0x40 perspective scale, 0x80 raster offset, ...). */
typedef struct B3dBillboardPrim {
    u8 pad0[8];
    u16 flags;
    s16 id;
    s8 camera;
    u8 blend;
    u8 padE[0xA];
    u8 r, g, b, a;
    s16 texture;
    u16 u, v, w, h;
    s16 originX, originY;
    u16 count;
    f32 scale;
    f32 angle;
    f32 *x;
    f32 *y;
    f32 *z;
} B3dBillboardPrim;
extern const B3dBlendMode D_003B3ED8[];
extern B3dV3d D_003B3E98;
extern B3dV3d *RwV3dTransformPoints(B3dV3d *pointsOut, const B3dV3d *pointsIn, s32 numPoints, const B3dMatrix *matrix);
extern void *RwRasterGetOffset(void *raster, s16 *xOffset, s16 *yOffset);
/* RenderWare's vertex/vector setter macros (MACRO_START/MACRO_STOP blocks). */
#define MACRO_START do
#define MACRO_STOP while (0)
#define RwIm2DVertexSetRealRGBA(vert, red, green, blue, alpha) \
    MACRO_START { (vert)->r = (red); (vert)->g = (green); (vert)->b = (blue); (vert)->a = (alpha); } MACRO_STOP
#define RwV3dAdd(o, a, b) \
    MACRO_START { (o)->x = (a)->x + (b)->x; (o)->y = (a)->y + (b)->y; (o)->z = (a)->z + (b)->z; } MACRO_STOP
/* code */
/* Draws a textured billboard quad at each of the primitive's positions. */
void func_0011D3E0(B3dBillboardPrim *prim)
{
    f32 uu[4];
    f32 vv[4];
    u8 matrix[0x40];
    B3dIm2DVertex verts[4];
    B3dV3d in;
    B3dV3d view;
    B3dV3d pos;
    B3dV3d corner[4];
    B3dV3d quad[4];
    s32 visible[4];
    u16 indices[5][4] = { { 1, 3, 2, 0 }, { 0, 3, 2, 1 }, { 0, 3, 1, 2 }, { 0, 2, 1, 3 }, { 0, 3, 1, 2 } };
    s16 offX, offY;
    B3dBbCameraParam *cam;
    B3dTexture *tex;
    s16 texId;
    s32 i, j, n;
    f32 zNear, zFar;
    f32 maxXY, minXY;
    f32 recipZ;
    f32 scale;

    cam = (B3dBbCameraParam *)&D_004430DC[prim->camera];
    texId = prim->texture;
    if (texId != -1) {
        if (texId >= D_00443100 || texId < 0) {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", texId);
            return;
        }
        tex = &((B3dTexture *)D_004430D0)[texId];
        if (tex->raster != NULL) {
            func_0011C5D8((s32)tex->raster);
        } else {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", prim->id);
            return;
        }
    } else {
        ourGlobals.fpRenderStateSet(1, NULL);
        tex = NULL;
    }
    if (prim->flags & 0x8) {
        func_0011C630(3);
    } else {
        func_0011C630(1);
    }
    if (prim->flags & 0x100) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[prim->blend].src);
    func_0011C790(D_003B3ED8[prim->blend].dest);
    func_0011C7E8((prim->flags >> 11) & 1);
    if (prim->flags & 0x4) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (prim->flags & 0x200) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (prim->flags & 0x400) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    func_0011C6E0(1);
    for (i = 0; i < sizeof(verts) / sizeof(verts[0]); i++) {
        RwIm2DVertexSetRealRGBA(&verts[i], prim->r, prim->g, prim->b, prim->a);
    }
    ourGlobals.fpRenderStateSet(14, NULL);
    corner[0].x = corner[3].x = -prim->originX;
    corner[1].x = corner[2].x = prim->w - prim->originX;
    corner[0].y = corner[1].y = -prim->originY;
    corner[3].y = corner[2].y = prim->h - prim->originY;
    corner[0].z = corner[1].z = corner[2].z = corner[3].z = 0.0f;
    if (prim->angle != 0.0f) {
        /* rotate the corners about the view axis (a MACRO_START/MACRO_STOP block in the original) */
        MACRO_START {
            func_0011C3C8((B3dMatrix *)matrix, &D_003B3E98, prim->angle);
            RwV3dTransformPoints(corner, corner, 4, (B3dMatrix *)matrix);
        } MACRO_STOP;
    }
    zNear = ourGlobals.zBufferNear;
    zFar = ourGlobals.zBufferFar;
    RwRasterGetOffset(cam->camera->frameBuffer, &offX, &offY);
    maxXY = 2200.0f;
    minXY = -1700.0f;
    for (i = 0; i < prim->count; i++) {
        if (prim->flags & 0x2) {
            in.x = prim->x[i];
            in.y = prim->y[i];
            in.z = prim->z[i];
            func_0011C288(&pos, &view, &in, 1, cam->id);
            recipZ = 1.0f / view.z;
        } else {
            pos.x = prim->x[i];
            pos.y = prim->y[i];
            pos.z = prim->z[i];
            view.z = recipZ = 1.0f;
        }
        if (prim->flags & 0x80) {
            pos.x -= offX;
            pos.y -= offY;
        }
        scale = prim->scale;
        if ((prim->flags & 0x2) && (prim->flags & 0x40) && view.z != 0.0f) {
            scale /= view.z;
        }
        if (tex != NULL) {
            if ((prim->flags & 0x10) || scale > 2.0f || prim->angle != 0.0f) {
                uu[0] = uu[3] = prim->u / (f32)tex->width;
                uu[1] = uu[2] = ((f32)(prim->u + prim->w) - 0.1f) / tex->width;
            } else if (prim->flags & 0x100) {
                uu[0] = uu[3] = prim->u / (f32)tex->width;
                uu[1] = uu[2] = (f32)(prim->u + prim->w) / tex->width;
            } else {
                uu[0] = uu[3] = prim->u / (f32)tex->width;
                uu[1] = uu[2] = ((f32)(prim->u + prim->w) + 0.1f) / tex->width;
            }
            if ((prim->flags & 0x20) || scale > 2.0f || prim->angle != 0.0f) {
                vv[0] = vv[1] = prim->v / (f32)tex->height;
                vv[2] = vv[3] = ((f32)(prim->v + prim->h) - 0.1f) / tex->height;
            } else if (prim->flags & 0x100) {
                vv[0] = vv[1] = prim->v / (f32)tex->height;
                vv[2] = vv[3] = (f32)(prim->v + prim->h) / tex->height;
            } else {
                vv[0] = vv[1] = prim->v / (f32)tex->height;
                vv[2] = vv[3] = ((f32)(prim->v + prim->h) + 0.1f) / tex->height;
            }
            for (j = 0; j < 4; j++) {
                (&verts[j])->u = uu[j];
                (&verts[j])->v = vv[j];
            }
        }
        if (scale != 1.0f) {
            for (j = 0; j < sizeof(quad) / sizeof(quad[0]); j++) {
                quad[j].x = corner[j].x * scale;
                quad[j].y = corner[j].y * scale;
            }
        }
        for (j = 0; j < sizeof(quad) / sizeof(quad[0]); j++) {
            RwV3dAdd(&quad[j], &quad[j], &pos);
        }
        for (j = 0; j < sizeof(quad) / sizeof(quad[0]); j++) {
            (&verts[j])->x = quad[j].x;
            (&verts[j])->y = quad[j].y;
            (&verts[j])->z = quad[j].z;
            (&verts[j])->camZ = view.z;
            (&verts[j])->recipZ = recipZ;
        }
        n = 0;
        for (j = 0; j < sizeof(quad) / sizeof(quad[0]); j++) {
            if (quad[j].x <= maxXY && quad[j].x >= minXY && quad[j].y <= maxXY && quad[j].y >= minXY
                && quad[j].z <= zNear && quad[j].z >= zFar) {
                visible[j] = 1;
                n++;
            } else {
                visible[j] = 0;
            }
        }
        if (n == 4) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[4], 4);
        } else if (visible[0] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[0], n);
        } else if (visible[1] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[1], n);
        } else if (visible[2] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[2], n);
        } else if (visible[3] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[3], n);
        }
    }
}
