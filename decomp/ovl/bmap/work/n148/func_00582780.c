#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapTexQuadPrim { u8 pad0[8]; u16 unk8; s16 id; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 q[4]; s16 unk98; } BmapTexQuadPrim;
extern s32 func_00582780(B3d2DQuadPrim **prim);
/* code */
/* Unlinks the 2D quad *prim (if any); returns 1 when it was unlinked. */
s32 func_00582780(B3d2DQuadPrim **prim)
{
    if (*prim == NULL) {
        return 0;
    }
    return B3D_UnLink2DDrawPrim(((BmapTexQuadPrim *)*prim)->id) == 1;
}
