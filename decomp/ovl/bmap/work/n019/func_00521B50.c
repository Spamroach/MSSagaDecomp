#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapHitFace { u8 type; u8 kind; u16 zokusei; s16 xMin; s16 zMin; s16 xMax; s16 zMax; f32 vtx[7]; f32 plane[4]; } FmapHitFace;
/* code */
/* Returns the height of the face's plane (plane: a*x + b*y + c*z + d = 0) at the x/z of pos. */
f32 func_00521B50(f32 *pos, FmapHitFace *face)
{
    return (-face->plane[0] * pos[0] - face->plane[2] * pos[2] - face->plane[3]) / face->plane[1];
}
