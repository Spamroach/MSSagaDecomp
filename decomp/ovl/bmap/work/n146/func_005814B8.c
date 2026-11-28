#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapRingMarker { B3dV3d pos; f32 radius; u8 pad10[8]; B3dRGBA innerColor; B3dRGBA outerColor; u8 pad20; u8 alphaMode; u8 pad22[2]; B3d2DQuadPrim **quads; s16 index; u16 flags; u8 pad2C[2]; s16 step; } BmapRingMarker;
extern void func_00582240(BmapRingMarker *ring, s32 seg, s32 *center, s32 corner);
/* code */
/* When the ring centre is far off-screen, pulls the centre corners of segment seg-1 (and of the last
   segment) onto the screen edge along the segment's two edges, then updates the segments' corners. */
void func_005814B8(BmapRingMarker *ring, s32 seg, s32 *center, s32 *offset)
{
    B3d2DQuadPrim **quad = &ring->quads[seg];
    s32 x;
    s32 y;
    s32 absX;
    s32 absY;
    f32 edge;
    f32 cut3;

    if (seg == 0) {
        return;
    }
    x = center[0];
    y = center[1];
    absX = (x < 0) ? -x : x;
    absY = (y < 0) ? -y : y;
    if (absX >= absY) {
        /* off the left/right side: clip against a vertical screen edge */
        if (center[0] < -512 || center[0] > 1024) {
            f32 cut2;

            if (center[0] > 1024) {
                edge = 1024.0f;
                if (quad[-1]->x[2] > 1024.0f) {
                    edge = quad[-1]->x[2];
                }
                if (quad[-1]->x[3] > 1024.0f) {
                    edge = quad[-1]->x[3];
                }
            } else {
                edge = -512.0f;
                if (quad[-1]->x[2] < -512.0f) {
                    edge = quad[-1]->x[2];
                }
                if (quad[-1]->x[3] < -512.0f) {
                    edge = quad[-1]->x[3];
                }
            }
            /* offset is still the direction of corner 2 of segment seg-1 */
            cut2 = (edge - center[0]) * offset[1] / offset[0] + center[1];
            offset[0] = quad[-1]->x[3] - center[0];
            offset[1] = quad[-1]->y[3] - center[1];
            cut3 = (edge - center[0]) * offset[1] / offset[0] + center[1];
            quad[-1]->x[0] = edge;
            quad[-1]->y[0] = cut3;
            quad[-1]->x[1] = edge;
            quad[-1]->y[1] = cut2;
            if (seg == 31) {
                offset[0] = quad[0]->x[2] - center[0];
                offset[1] = quad[0]->y[2] - center[1];
                cut2 = (edge - center[0]) * offset[1] / offset[0] + center[1];
                offset[0] = quad[0]->x[3] - center[0];
                offset[1] = quad[0]->y[3] - center[1];
                cut3 = (edge - center[0]) * offset[1] / offset[0] + center[1];
                quad[0]->x[0] = edge;
                quad[0]->y[0] = cut3;
                quad[0]->x[1] = edge;
                quad[0]->y[1] = cut2;
            }
        }
    } else {
        /* off the top/bottom: clip against a horizontal screen edge */
        if (center[1] < -448 || center[1] > 896) {
            f32 cut2;

            if (center[1] > 896) {
                edge = 896.0f;
                if (quad[-1]->y[2] > 896.0f) {
                    edge = quad[-1]->y[2];
                }
                if (quad[-1]->y[3] > 896.0f) {
                    edge = quad[-1]->y[3];
                }
            } else {
                edge = -448.0f;
                if (quad[-1]->y[2] < -448.0f) {
                    edge = quad[-1]->y[2];
                }
                if (quad[-1]->y[3] < -448.0f) {
                    edge = quad[-1]->y[3];
                }
            }
            cut2 = (edge - center[1]) * offset[0] / offset[1] + center[0];
            offset[0] = quad[-1]->x[3] - center[0];
            offset[1] = quad[-1]->y[3] - center[1];
            cut3 = (edge - center[1]) * offset[0] / offset[1] + center[0];
            quad[-1]->y[0] = edge;
            quad[-1]->x[0] = cut3;
            quad[-1]->y[1] = edge;
            quad[-1]->x[1] = cut2;
            if (seg == 31) {
                offset[0] = ring->quads[0]->x[3] - center[0];
                offset[1] = ring->quads[0]->y[3] - center[1];
                cut2 = (edge - center[1]) * offset[0] / offset[1] + center[0];
                offset[0] = quad[0]->x[3] - center[0];
                offset[1] = quad[0]->y[3] - center[1];
                cut3 = (edge - center[1]) * offset[0] / offset[1] + center[0];
                quad[0]->y[0] = edge;
                quad[0]->x[0] = cut3;
                quad[0]->y[1] = edge;
                quad[0]->x[1] = cut2;
            }
        }
    }
    func_00582240(ring, seg - 1, center, 2);
    func_00582240(ring, seg - 1, center, 3);
    if (seg == 31) {
        func_00582240(ring, 31, center, 2);
        func_00582240(ring, 31, center, 3);
    }
}
