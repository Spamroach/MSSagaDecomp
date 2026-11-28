#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dQuadPrim {
    u8 pad0[8];
    u16 flags;
    s16 id;
    s8 camera;
    u8 blendMode;
    u8 padE[0xA];
    u8 color[4][4];
    s16 texture;
    u16 u[4];
    u16 v[4];
    u16 count;
    f32 *x;
    f32 *y;
    f32 *z;
} B3dQuadPrim;
typedef struct B3dQuadVerts {
    f32 u[4];
    f32 v[4];
    B3dIm2DVertex verts[4];
} B3dQuadVerts;
/* code */
/* Draws a run of screen-space textured quads (billboards), culling vertices outside the screen/depth range. */
void func_0011E570(B3dQuadPrim *bb)
{
    B3dQuadVerts quad;
    B3dV3d world[4];
    B3dV3d view[4];
    B3dV3d screen[4];
    f32 recipZ[4];
    s32 visible[4];
    u16 indices[5][4] = { { 1, 3, 2, 0 }, { 0, 3, 2, 1 }, { 0, 3, 1, 2 }, { 0, 2, 1, 3 }, { 0, 3, 1, 2 } };
    s16 offX;
    s16 offY;
    B3dBbCameraParam *cam;
    B3dIm2DVertex *vert;
    B3dV3d *point;
    B3dTexture *tex;
    f32 screenMax;
    f32 screenMin;
    f32 zNear;
    f32 zFar;
    f32 *xs;
    f32 *ys;
    f32 *zs;
    s16 texture;
    u32 i;
    u32 j;
    s32 n;
    s32 numVisible;

    texture = bb->texture;
    cam = (B3dBbCameraParam *)&D_004430DC[bb->camera];
    if (texture != -1) {
        if (texture >= D_00443100 || texture < 0) {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", texture);
            return;
        }
        tex = &((B3dTexture *)D_004430D0)[texture];
        if (tex->raster != NULL) {
            func_0011C5D8((s32)tex->raster);
            for (i = 0; i < 4; i++) {
                quad.u[i] = (f32)bb->u[i] / (f32)tex->width;
                quad.v[i] = (f32)bb->v[i] / (f32)tex->height;
            }
        } else {
            func_00121FE8("DrawBillBoard::raster handle error %d\n", bb->id);
        }
    } else {
        ourGlobals.fpRenderStateSet(1, NULL);
    }

    if (bb->flags & 8) {
        func_0011C630(3);
    } else {
        func_0011C630(1);
    }
    if (bb->flags & 0x100) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[bb->blendMode].src);
    func_0011C790(D_003B3ED8[bb->blendMode].dest);
    func_0011C7E8((bb->flags >> 11) & 1);
    if (bb->flags & 4) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (bb->flags & 0x200) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (bb->flags & 0x400) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    func_0011C6E0(1);
    ourGlobals.fpRenderStateSet(14, NULL);

    /* The colour loop shares its counter with the billboard loop below. */
    for (n = 0; n < sizeof(quad.verts) / sizeof(quad.verts[0]); n++) {
        vert = &quad.verts[n];
        RwIm2DVertexSetRealRGBA(vert, bb->color[n][0], bb->color[n][1], bb->color[n][2], bb->color[n][3]);
    }

    zNear = ourGlobals.zBufferNear;
    zFar = ourGlobals.zBufferFar;
    xs = bb->x;
    ys = bb->y;
    zs = bb->z;
    RwRasterGetOffset(cam->camera->frameBuffer, &offX, &offY);
    screenMax = 2200.0f;
    screenMin = -1700.0f;

    for (n = 0; n < bb->count; n++) {
        if (bb->flags & 2) {
            /* world[] is indexed by its own counter; i only counts the four corners. */
            for (i = 0, j = 0; i < 4; i++, j++) {
                point = &world[j];
                point->x = *xs++;
                point->y = *ys++;
                point->z = *zs++;
            }
            func_0011C288(screen, view, world, 4, bb->camera);
            for (i = 0; i < 4; i++) {
                recipZ[i] = 1.0f / view[i].z;
            }
        } else {
            for (i = 0; i < 4; i++) {
                point = &screen[i];
                point->x = *xs++;
                point->y = *ys++;
                point->z = *zs++;
                recipZ[i] = 1.0f;
                view[i].z = 1.0f;
            }
        }
        if (bb->flags & 0x80) {
            for (i = 0; i < 4; i++) {
                screen[i].x -= offX;
                screen[i].y -= offY;
            }
        }
        if (bb->texture != -1) {
            for (i = 0; i < 4; i++) {
                vert = &quad.verts[i];
                vert->u = quad.u[i];
                vert->v = quad.v[i];
            }
        }
        for (i = 0; i < 4; i++) {
            vert = &quad.verts[i];
            vert->x = screen[i].x;
            vert->y = screen[i].y;
            vert->z = screen[i].z;
            vert->camZ = view[i].z;
            vert->recipZ = recipZ[i];
        }
        numVisible = 0;
        for (i = 0; i < 4; i++) {
            if (screen[i].x <= screenMax && screen[i].x >= screenMin && screen[i].y <= screenMax &&
                screen[i].y >= screenMin && screen[i].z <= zNear && screen[i].z >= zFar) {
                visible[i] = 1;
                numVisible++;
            } else {
                visible[i] = 0;
            }
        }
        if (numVisible == 4) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[4], 4);
        } else if (visible[0] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[0], numVisible);
        } else if (visible[1] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[1], numVisible);
        } else if (visible[2] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[2], numVisible);
        } else if (visible[3] == 0) {
            ourGlobals.fpIm2DRenderIndexedPrimitive(4, quad.verts, 4, indices[3], numVisible);
        }
    }
}
