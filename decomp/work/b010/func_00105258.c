#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefBlurRect { s32 x; s32 y; s32 w; s32 h; } SwefBlurRect;
typedef struct SwefBlurCamera { u8 pad0[0x80]; f32 nearPlane; } SwefBlurCamera;
typedef struct SwefBlurVertex { f32 x; f32 y; f32 z; f32 q; f32 u; f32 v; f32 rhw; u8 pad1C[4]; f32 r; f32 g; f32 b; f32 a; u8 pad30[0x10]; } SwefBlurVertex;
extern SwefBlurVertex D_003CA7B0[4];
extern f32 D_004F1068;
/* code */
/* Sets a blur vertex colour to opaque white. */
#define SWEF_BLUR_SET_WHITE(vtx) \
    do { \
        (vtx)->r = 255.0f; \
        (vtx)->g = 255.0f; \
        (vtx)->b = 255.0f; \
        (vtx)->a = 255.0f; \
    } while (0)
/* Builds the four screen-quad vertices the blur effect draws the frame buffer with (UVs from the given texture size). */
void func_00105258(SwefBlurCamera *camera, SwefBlurRect *rect, u32 texWidth, u32 texHeight)
{
    f32 rectW;
    f32 rectH;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    f32 depth;
    f32 rhw0;
    f32 rhw1;
    f32 rhw2;
    f32 rhw3;
    SwefBlurVertex *vtx0;
    SwefBlurVertex *vtx1;
    SwefBlurVertex *vtx2;
    SwefBlurVertex *vtx3;

    rectW = rect->w;
    rectH = rect->h;
    u0 = 0.5f / texWidth;
    v0 = 0.5f / texHeight;
    u1 = (rectW + 0.5f) / texWidth;
    v1 = (rectH + 0.5f) / texHeight;
    depth = D_004F1068;

    /* top left */
    vtx0 = &D_003CA7B0[0];
    vtx0->x = 0.0f;
    vtx0->y = 0.0f;
    vtx0->z = depth;
    vtx0->q = camera->nearPlane;
    rhw0 = 1.0f / camera->nearPlane;
    vtx0->u = u0;
    vtx0->v = v0;
    vtx0->rhw = rhw0;
    SWEF_BLUR_SET_WHITE(vtx0);

    /* bottom left */
    vtx1 = &D_003CA7B0[1];
    vtx1->x = 0.0f;
    vtx1->y = 448.0f;
    vtx1->z = depth;
    vtx1->q = camera->nearPlane;
    rhw1 = 1.0f / camera->nearPlane;
    vtx1->u = u0;
    vtx1->v = v1;
    vtx1->rhw = rhw1;
    SWEF_BLUR_SET_WHITE(vtx1);

    /* bottom right */
    vtx2 = &D_003CA7B0[2];
    vtx2->y = 448.0f;
    vtx2->x = 512.0f;
    vtx2->z = depth;
    vtx2->q = camera->nearPlane;
    rhw2 = 1.0f / camera->nearPlane;
    vtx2->v = v1;
    vtx2->u = u1;
    vtx2->rhw = rhw2;
    SWEF_BLUR_SET_WHITE(vtx2);

    /* top right */
    vtx3 = &D_003CA7B0[3];
    vtx3->x = 512.0f;
    vtx3->z = depth;
    vtx3->y = 0.0f;
    vtx3->q = camera->nearPlane;
    rhw3 = 1.0f / camera->nearPlane;
    vtx3->u = u1;
    vtx3->v = v0;
    vtx3->rhw = rhw3;
    SWEF_BLUR_SET_WHITE(vtx3);
}
