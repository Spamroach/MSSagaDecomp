#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct RwGlobalsDevice { u8 pad0[0x18]; f32 zBufferNear; f32 zBufferFar; s32 (*fpRenderStateSet)(s32 state, void *value); s32 (*fpRenderStateGet)(s32 state, void *value); void *fpIm2DRenderLine; void *fpIm2DRenderTriangle; s32 (*fpIm2DRenderPrimitive)(s32 primType, void *vertices, s32 numVertices); s32 (*fpIm2DRenderIndexedPrimitive)(s32 primType, void *vertices, s32 numVertices, u16 *indices, s32 numIndices); } RwGlobalsDevice;
typedef struct B3dBlendMode { s32 src; s32 dest; } B3dBlendMode;
typedef struct PolyFt4Pos {
    f32 x;
    f32 y;
    f32 z;
} PolyFt4Pos;
typedef struct PolyFt4Work {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    s8 cameraIndex;
    u8 blendMode;
    u8 padE[2];
    f32 depth;
    u8 pad14[4];
    u8 color[4][4];
    PolyFt4Pos pos[4];
    u16 u[4];
    u16 v[4];
    u8 pad68[0x30];
    s16 rasterId;
} PolyFt4Work;
typedef struct PolyFt4Vertex {
    f32 x;
    f32 y;
    f32 z;
    f32 camZ;
    f32 u;
    f32 v;
    f32 recipZ;
    u8 pad1C[4];
    f32 r;
    f32 g;
    f32 b;
    f32 a;
    u8 pad30[0x10];
} PolyFt4Vertex;
typedef struct PolyFt4Prim {
    f32 u[4];
    f32 v[4];
    PolyFt4Vertex verts[4];
} PolyFt4Prim;
typedef struct PolyFt4Raster {
    u8 pad0[4];
    u16 width;
    u16 height;
    void *texture;
    u8 padC[8];
} PolyFt4Raster;
typedef struct PolyFt4CameraObject {
    u8 pad0[0x60];
    void *frameBuffer;
} PolyFt4CameraObject;
typedef struct PolyFt4Camera {
    PolyFt4CameraObject *camera;
    u8 pad4[0x7C];
} PolyFt4Camera;
extern const B3dBlendMode D_003B3ED8[];
extern void *RwRasterGetOffset(void *raster, s16 *xOffset, s16 *yOffset);
/* code */
/* Draws a flat-textured 2D quad, culling it to a triangle when one corner is off screen. */
void func_0011DE80(PolyFt4Work *work)
{
    PolyFt4Prim prim; /* uv scratch and the four Im2D vertices */
    s32 visible[4];
    u16 indices[5][4] = {
        { 1, 3, 2, 0 },
        { 0, 3, 2, 1 },
        { 0, 3, 1, 2 },
        { 0, 2, 1, 3 },
        { 0, 3, 1, 2 },
    };
    s16 offsetX;
    s16 offsetY;
    PolyFt4Camera *camera;
    PolyFt4Raster *raster;
    f32 camZ;
    f32 recipZ;
    f32 maxXY;
    f32 minXY;
    f32 nearZ;
    f32 farZ;
    s16 rasterId;
    s32 numVisible;
    s32 i;
    PolyFt4Vertex *vtx;

    if (work->flags & 2) {
        camZ = work->depth;
        recipZ = 1.0f / camZ;
    } else {
        recipZ = camZ = 1.0f;
    }
    camera = (PolyFt4Camera *)&D_004430DC[work->cameraIndex];
    rasterId = work->rasterId;
    if (rasterId != -1) {
        if (rasterId >= D_00443100 || rasterId < 0) {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", rasterId);
            return;
        }
        raster = (PolyFt4Raster *)&D_004430D0[rasterId];
        if (raster->texture != NULL) {
            func_0011C5D8((s32)raster->texture);
            for (i = 0; i < 4U; i++) {
                prim.u[i] = (f32)work->u[i] / (f32)raster->width;
                prim.v[i] = (f32)work->v[i] / (f32)raster->height;
                vtx = &prim.verts[i];
                vtx->u = prim.u[i];
                vtx->v = prim.v[i];
            }
        } else {
            func_00121FE8("POLYFT4::raster handle error %d\n", rasterId);
        }
    } else {
        ourGlobals.fpRenderStateSet(1, NULL);
    }

    if (work->flags & 8) {
        func_0011C630(3);
    } else {
        func_0011C630(1);
    }
    if (work->flags & 0x100) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[work->blendMode].src);
    func_0011C790(D_003B3ED8[work->blendMode].dest);
    func_0011C7E8((work->flags >> 11) & 1);
    if (work->flags & 4) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (work->flags & 0x200) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (work->flags & 0x400) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    func_0011C6E0(1);
    ourGlobals.fpRenderStateSet(14, NULL);

    for (i = 0; i < 4U; i++) {
        vtx = &prim.verts[i];
        do { /* RenderWare-style vertex colour macro (MACRO_START/MACRO_STOP) */
            vtx->r = work->color[i][0];
            vtx->g = work->color[i][1];
            vtx->b = work->color[i][2];
            vtx->a = work->color[i][3];
        } while (0);
    }
    if (work->flags & 0x80) {
        RwRasterGetOffset(camera->camera->frameBuffer, &offsetX, &offsetY);
        for (i = 0; i < 4U; i++) {
            work->pos[i].x -= offsetX;
            work->pos[i].y -= offsetY;
        }
    }
    for (i = 0; i < 4; i++) {
        vtx = &prim.verts[i];
        vtx->x = work->pos[i].x;
        vtx->y = work->pos[i].y;
        vtx->z = work->pos[i].z;
        vtx->camZ = camZ;
        vtx->recipZ = recipZ;
    }

    maxXY = 2200.0f;
    minXY = -1700.0f;
    nearZ = ourGlobals.zBufferNear;
    farZ = ourGlobals.zBufferFar;
    numVisible = 0;
    for (i = 0; i < 4U; i++) {
        if (work->pos[i].x <= maxXY && minXY <= work->pos[i].x
            && work->pos[i].y <= maxXY && minXY <= work->pos[i].y
            && work->pos[i].z <= nearZ && farZ <= work->pos[i].z) {
            visible[i] = 1;
            numVisible++;
        } else {
            visible[i] = 0;
        }
    }

    if (numVisible == 4) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[4], 4);
    } else if (visible[0] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[0], numVisible);
    } else if (visible[1] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[1], numVisible);
    } else if (visible[2] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[2], numVisible);
    } else if (visible[3] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, prim.verts, 4, indices[3], numVisible);
    }
}
