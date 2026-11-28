#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRwTexture {
    u8 pad[0x50];
    u32 filterAddressing;
} B3dRwTexture;
typedef struct RwGlobalsDevice { u8 pad0[0x18]; f32 zBufferNear; f32 zBufferFar; s32 (*fpRenderStateSet)(s32 state, void *value); s32 (*fpRenderStateGet)(s32 state, void *value); void *fpIm2DRenderLine; void *fpIm2DRenderTriangle; s32 (*fpIm2DRenderPrimitive)(s32 primType, void *vertices, s32 numVertices); s32 (*fpIm2DRenderIndexedPrimitive)(s32 primType, void *vertices, s32 numVertices, u16 *indices, s32 numIndices); } RwGlobalsDevice;
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
typedef struct B3dRwCameraFb { u8 pad0[0x60]; void *frameBuffer; } B3dRwCameraFb;
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; u16 width; u16 height; void *raster; void *subRaster; B3dRwTexture *texture; } B3dTexture;
typedef struct B3dIm2DVertex {
    f32 x, y, z;
    f32 camZ;
    f32 u, v;
    f32 recipZ;
    f32 pad1C;
    f32 r, g, b, a;
    u8 pad30[0x10];
} B3dIm2DVertex;
typedef struct B3dBlendMode { s32 src; s32 dest; } B3dBlendMode;
typedef struct B3dBillboard {
    u8 pad0[8];
    u16 flags;
    s16 unkA;
    s8 camera;
    u8 blendMode;
    u8 padE[2];
    f32 depth;
    u8 pad14[4];
    u8 r, g, b, a;
    f32 x, y, z;
    s16 texture;
    u16 texX, texY;
    u16 width, height;
    s16 originX, originY;
    u8 pad36[2];
    f32 scale;
    f32 angle;
} B3dBillboard;
extern B3dV3d D_003B3EB8;
extern const B3dBlendMode D_003B3ED8[];
extern B3dV3d *RwV3dTransformPoints(B3dV3d *pointsOut, const B3dV3d *pointsIn, s32 numPoints, const B3dMatrix *matrix);
extern void *RwRasterGetOffset(void *raster, s16 *xOffset, s16 *yOffset);
#define BB_DEPTHSCALED  0x0002
#define BB_WRAPMODE     0x0004
#define BB_ADDRESSMODE  0x0008
#define BB_FLIPX        0x0010
#define BB_FLIPY        0x0020
#define BB_DEPTH_SIZE   0x0040
#define BB_SCREENOFFSET 0x0080
#define BB_FILTER       0x0100
#define BB_NOZTEST      0x0200
#define BB_NOZWRITE     0x0400
/* RwIm2DVertexSetIntRGBA-style setter (MACRO_START/MACRO_STOP block). */
#define B3D_IM2D_SET_RGBA(vtx, red, green, blue, alpha) \
    do { (vtx)->r = (red); (vtx)->g = (green); (vtx)->b = (blue); (vtx)->a = (alpha); } while (0)
/* RwV3dAdd-style macro (MACRO_START/MACRO_STOP block). */
#define B3D_V3D_ADD(o, a, b) \
    do { (o)->x = (a)->x + (b)->x; (o)->y = (a)->y + (b)->y; (o)->z = (a)->z + (b)->z; } while (0)
/* code */
/* DrawBillBoard: draws a textured, optionally scaled/rotated/flipped screen-space quad with near/far clipping. */
void func_0011CA00(B3dBillboard *bb)
{
    f32 u[4];
    f32 v[4];
    B3dV3d pts[4];
    B3dIm2DVertex verts[4];
    s32 visible[4];
    B3dMatrix rot;
    u16 indices[5][4] = {
        { 1, 3, 2, 0 },
        { 0, 3, 2, 1 },
        { 0, 3, 1, 2 },
        { 0, 2, 1, 3 },
        { 0, 3, 1, 2 },
    };
    s16 offX, offY;
    B3dCamera *cam;
    B3dTexture *tex;
    f32 scale;
    f32 recipZ, camZ;
    s32 handle;
    u32 i;
    s32 count;
    f32 minXY, maxXY;
    f32 zNear, zFar;

    scale = bb->scale;
    cam = &((B3dCamera *)D_004430DC)[bb->camera];
    if ((bb->flags & BB_DEPTHSCALED) && (bb->flags & BB_DEPTH_SIZE) && bb->depth != 0.0f) {
        scale /= bb->depth;
    }
    handle = bb->texture;
    if (bb->flags & BB_DEPTHSCALED) {
        camZ = bb->depth;
        recipZ = 1.0f / camZ;
    } else {
        camZ = recipZ = 1.0f;
    }
    if (handle != -1) {
        if (handle >= D_00443100 || handle < 0) {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", handle);
            return;
        }
        tex = &((B3dTexture *)D_004430D0)[handle];
        if (tex->raster != NULL) {
            func_0011C5D8((s32)tex->raster);
            if (!(bb->flags & BB_FLIPX) && !(scale > 2.0f) && bb->angle == 0.0f && (bb->flags & BB_FILTER)) {
                u[0] = u[3] = (f32)bb->texX / (f32)tex->width;
                u[1] = u[2] = (f32)(bb->texX + bb->width) / (f32)tex->width;
            } else {
                u[0] = u[3] = (f32)bb->texX / (f32)tex->width;
                u[1] = u[2] = ((f32)(bb->texX + bb->width) - 0.1f) / (f32)tex->width;
            }
            if (!(bb->flags & BB_FLIPY) && !(scale > 2.0f) && bb->angle == 0.0f && (bb->flags & BB_FILTER)) {
                v[0] = v[1] = (f32)bb->texY / (f32)tex->height;
                v[2] = v[3] = (f32)(bb->texY + bb->height) / (f32)tex->height;
            } else {
                v[0] = v[1] = (f32)bb->texY / (f32)tex->height;
                v[2] = v[3] = ((f32)(bb->texY + bb->height) + 0.01f) / (f32)tex->height;
            }
            for (i = 0; i < 4; i++) {
                (&verts[i])->u = u[i];
                (&verts[i])->v = v[i];
            }
        } else {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", bb->unkA);
        }
    } else {
        ourGlobals.fpRenderStateSet(1, NULL);
    }

    if (bb->flags & BB_ADDRESSMODE) {
        func_0011C630(3);
    } else {
        func_0011C630(1);
    }
    if (bb->flags & BB_FILTER) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[bb->blendMode].src);
    func_0011C790(D_003B3ED8[bb->blendMode].dest);
    func_0011C7E8((bb->flags >> 11) & 1);
    if (bb->flags & BB_WRAPMODE) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (bb->flags & BB_NOZTEST) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (bb->flags & BB_NOZWRITE) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    func_0011C6E0(1);
    ourGlobals.fpRenderStateSet(0xE, NULL);

    for (i = 0; i < 4; i++) {
        B3D_IM2D_SET_RGBA(&verts[i], bb->r, bb->g, bb->b, bb->a);
    }

    pts[0].x = pts[3].x = -bb->originX;
    pts[1].x = pts[2].x = bb->width - bb->originX;
    pts[0].y = pts[1].y = -bb->originY;
    pts[3].y = pts[2].y = bb->height - bb->originY;
    pts[0].z = pts[1].z = pts[2].z = pts[3].z = 0.0f;
    for (i = 0; i < 4; i++) {
        if (bb->flags & BB_FLIPX) {
            pts[i].x = -pts[i].x;
        }
        if (bb->flags & BB_FLIPY) {
            pts[i].y = -pts[i].y;
        }
    }

    if (bb->flags & BB_SCREENOFFSET) {
        RwRasterGetOffset(((B3dRwCameraFb *)cam->camera)->frameBuffer, &offX, &offY);
        bb->x -= offX;
        bb->y -= offY;
    }
    if (scale != 1.0f) {
        for (i = 0; i < 4; i++) {
            pts[i].x *= scale;
            pts[i].y *= scale;
        }
    }
    if (bb->angle != 0.0f) {
        func_0011C3C8(&rot, &D_003B3EB8, bb->angle);
        RwV3dTransformPoints(pts, pts, 4, &rot);
    }

    for (i = 0; i < 4; i++) {
        B3D_V3D_ADD(&pts[i], &pts[i], (B3dV3d *)&bb->x);
        (&verts[i])->x = pts[i].x;
        (&verts[i])->y = pts[i].y;
        (&verts[i])->z = pts[i].z;
        (&verts[i])->camZ = camZ;
        (&verts[i])->recipZ = recipZ;
    }

    count = 0;
    maxXY = 2200.0f;
    minXY = -1700.0f;
    zNear = ourGlobals.zBufferNear;
    zFar = ourGlobals.zBufferFar;
    for (i = 0; i < 4; i++) {
        if (pts[i].x <= maxXY && minXY <= pts[i].x
            && pts[i].y <= maxXY && minXY <= pts[i].y
            && pts[i].z <= zNear && zFar <= pts[i].z) {
            visible[i] = 1;
            count++;
        } else {
            visible[i] = 0;
        }
    }

    if (count == 4) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[4], 4);
    } else if (visible[0] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[0], count);
    } else if (visible[1] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[1], count);
    } else if (visible[2] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[2], count);
    } else if (visible[3] == 0) {
        ourGlobals.fpIm2DRenderIndexedPrimitive(4, verts, 4, indices[3], count);
    }
}
