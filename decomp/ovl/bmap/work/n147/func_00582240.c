#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterData { B3dRGBA colors[4]; s32 unk10; s32 unk14; B3dRGBA top; B3dRGBA bottom; u8 mode; u8 blend; s16 next; } EsefLFilterData;
typedef struct EsefLFilterWork { EsefLFilterData data; B3d2DQuadPrim **prims; s16 index; u16 flags; s16 mode; s16 unk2E; } EsefLFilterWork;
extern f32 sqrtf(f32 x);
/* code */
/* Sets the color of a light filter quad's edge vertex from top to bottom color by its distance ratio to a point. */
void func_00582240(EsefLFilterWork *work, s32 index, s32 *point, s32 corner)
{
    B3d2DQuadPrim **prim;
    f32 full;
    f32 part;
    f32 ratio;
    f32 top;
    f32 bottom;
    f32 value;
    f32 dx;
    f32 dy;
    s32 other;
    s32 i;

    prim = &work->prims[index];
    other = corner == 2;
    dx = (f32)point[0] - (*prim)->x[corner];
    dy = (f32)point[1] - (*prim)->y[corner];
    full = sqrtf(dx * dx + dy * dy);
    dx = (f32)point[0] - (*prim)->x[other];
    dy = (f32)point[1] - (*prim)->y[other];
    part = sqrtf(dx * dx + dy * dy);
    if (part == 0.0f || full == 0.0f) {
        (*prim)->colors[other] = work->data.top;
        return;
    }
    ratio = part / full;
    for (i = 0; i < 4; i++) {
        top = ((u8 *)&work->data.top)[i];
        bottom = ((u8 *)&work->data.bottom)[i];
        value = top * (1.0 - ratio) + bottom * ratio;
        ((u8 *)&(*prim)->colors[other])[i] = value;
    }
}
