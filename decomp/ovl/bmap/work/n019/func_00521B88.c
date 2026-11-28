#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapHitVertex { f32 x; f32 z; } FmapHitVertex;
typedef struct FmapHitFace { u8 type; u8 kind; u16 zokusei; s16 xMin; s16 zMin; s16 xMax; s16 zMax; f32 vtx[7]; f32 plane[4]; } FmapHitFace;
/* The same face seen with its vertex floats as x/z pairs. */
typedef struct FmapHitTri { u8 pad0[0xC]; FmapHitVertex vtx[3]; u8 pad24[4]; f32 plane[4]; } FmapHitTri;
/* code */
/* Returns 1 when the x/z of pos lies inside the face's triangle (on the inner side of all three edges). */
s32 func_00521B88(f32 *pos, FmapHitFace *face)
{
    FmapHitTri *tri = (FmapHitTri *)face;
    f32 x = pos[0];
    f32 z = pos[2];
    s16 i;
    s16 next;

    next = 1;
    for (i = 0; i < 3; i++) {
        if (-(tri->vtx[next].z - tri->vtx[i].z) * (x - tri->vtx[i].x)
            + (tri->vtx[next].x - tri->vtx[i].x) * (z - tri->vtx[i].z) > 0.0) {
            return 0;
        }
        if (++next >= 3) {
            next = 0;
        }
    }
    return 1;
}
