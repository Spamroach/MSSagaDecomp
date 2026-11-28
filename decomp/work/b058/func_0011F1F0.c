/* Matching notes: the world-copy loop goes through an integer address (worldAddr) so that the
 * pointer is not a pointer-typed pseudo; with a B3dV3d * gcc 2.95 eliminates the counter j and the
 * loop no longer matches. The segment loop reuses the colour-loop counter i with a signed compare. */
#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct RwGlobalsDevice { u8 pad0[0x18]; f32 zBufferNear; f32 zBufferFar; s32 (*fpRenderStateSet)(s32 state, void *value); s32 (*fpRenderStateGet)(s32 state, void *value); void *fpIm2DRenderLine; void *fpIm2DRenderTriangle; s32 (*fpIm2DRenderPrimitive)(s32 primType, void *vertices, s32 numVertices); s32 (*fpIm2DRenderIndexedPrimitive)(s32 primType, void *vertices, s32 numVertices, u16 *indices, s32 numIndices); } RwGlobalsDevice;
typedef struct B3dCamera { B3dRwObject *camera; B3dClump *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 fogR; u8 fogG; u8 fogB; u8 fogA; s32 grabTexture; u8 pad64[0x1C]; } B3dCamera;
typedef struct B3dRwCameraFb { u8 pad0[0x60]; void *frameBuffer; } B3dRwCameraFb;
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
/* RenderWare-style MACRO_START/MACRO_STOP (do { } while (0)) colour setter for an Im2D vertex. */
#define B3dIm2DVertexSetIntRGBA(vert, red, green, blue, alpha)     do { (vert)->r = (red); (vert)->g = (green); (vert)->b = (blue); (vert)->a = (alpha); } while (0)
extern const B3dBlendMode D_003B3ED8[];
extern void *RwRasterGetOffset(void *raster, s16 *xOffset, s16 *yOffset);

typedef struct B3dLine3d {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    s8 camera;
    u8 blendMode;
    u8 padE[0xA];
    u8 color[2][4];
    f32 *x;
    f32 *y;
    f32 *z;
    u16 count;
} B3dLine3d;
/* code */
/* Draws a 3D polyline: each segment is projected through the camera, clipped and rendered as a coloured Im2D line. */
void func_0011F1F0(B3dLine3d *line)
{
    B3dIm2DVertex verts[2];
    B3dV3d world[2];
    B3dV3d view[2];
    B3dV3d screen[2];
    f32 recipZ[2];
    s16 offX, offY;
    B3dCamera *cam;
    B3dIm2DVertex *vtx;
    B3dV3d *pt;
    f32 *px, *py, *pz;
    f32 nearZ, farZ;
    f32 maxXY, minXY;
    u32 i;
    u32 j;
    u32 worldAddr;

    cam = &((B3dCamera *)D_004430DC)[line->camera];
    ourGlobals.fpRenderStateSet(1, NULL);

    for (i = 0; i < 2; i++) {
        vtx = &verts[i];
        B3dIm2DVertexSetIntRGBA(vtx, line->color[i][0], line->color[i][1], line->color[i][2], line->color[i][3]);
    }

    if (line->flags & 0x100) {
        func_0011C8F0(2);
    } else {
        func_0011C8F0(1);
    }
    func_0011C738(D_003B3ED8[line->blendMode].src);
    func_0011C790(D_003B3ED8[line->blendMode].dest);
    func_0011C7E8((line->flags >> 11) & 1);
    if (line->flags & 4) {
        func_0011C688(2);
    } else {
        func_0011C688(1);
    }
    if (line->flags & 0x200) {
        func_0011C898(0);
    } else {
        func_0011C898(1);
    }
    if (line->flags & 0x400) {
        func_0011C840(0);
    } else {
        func_0011C840(1);
    }
    maxXY = 2200.0f;
    minXY = -1700.0f;
    func_0011C6E0(1);
    ourGlobals.fpRenderStateSet(0xE, NULL);

    nearZ = ourGlobals.zBufferNear;
    farZ = ourGlobals.zBufferFar;
    px = line->x;
    py = line->y;
    pz = line->z;
    RwRasterGetOffset(((B3dRwCameraFb *)cam->camera)->frameBuffer, &offX, &offY);

    for (i = 0; (s32)i < line->count; i++) {
        if (line->flags & 2) {
            worldAddr = (u32)world;
            for (j = 0; j < 2; j++) {
                pt = (B3dV3d *)worldAddr + j;
                pt->x = *px++;
                pt->y = *py++;
                pt->z = *pz++;
            }
            func_0011C288(screen, view, (B3dV3d *)worldAddr, 2, line->camera);
            for (j = 0; j < 2; j++) {
                recipZ[j] = 1.0f / view[j].z;
            }
        } else {
            for (j = 0; j < 2; j++) {
                pt = &screen[j];
                pt->x = *px++;
                pt->y = *py++;
                pt->z = *pz++;
                recipZ[j] = 1.0f;
                view[j].z = 1.0f;
            }
        }

        if (line->flags & 0x80) {
            for (j = 0; j < 2; j++) {
                screen[j].x -= offX;
                screen[j].y -= offY;
            }
        }

        for (j = 0; j < 2; j++) {
            vtx = &verts[j];
            vtx->x = screen[j].x;
            vtx->y = screen[j].y;
            vtx->z = screen[j].z;
            vtx->camZ = view[j].z;
            vtx->recipZ = recipZ[j];
        }

        if (screen[0].x <= maxXY && screen[0].x >= minXY
            && screen[0].y <= maxXY && screen[0].y >= minXY
            && screen[0].z <= nearZ && farZ <= screen[0].z
            && screen[1].x <= maxXY && screen[1].x >= minXY
            && screen[1].y <= maxXY && screen[1].y >= minXY
            && screen[1].z <= nearZ && farZ <= screen[1].z) {
            ourGlobals.fpIm2DRenderPrimitive(1, verts, 2);
        }
    }
}
