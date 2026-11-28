#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterData { B3dRGBA colors[4]; s32 unk10; s32 unk14; B3dRGBA top; B3dRGBA bottom; u8 mode; u8 blend; s16 next; } EsefLFilterData;
typedef struct EsefLFilterWork { EsefLFilterData data; B3d2DQuadPrim **prims; s16 index; u16 flags; s16 mode; s16 unk2E; } EsefLFilterWork;
extern s32 func_005825E0(B3d2DQuadPrim **out, s32 id, u8 mode, u16 w, u16 h, B3dRGBA *colors, s16 x, s16 y, u8 blend);
/* code */
/* Light filter step: creates the full-screen quad on the first call, then shows or hides it by the work's flags. */
s32 func_00582508(EsefLFilterWork *work)
{
    switch (work->unk2E) {
    case 0:
        func_005825E0(work->prims, (work->index << 5) + 0x5E5, 3, 0x200, 0x1C0, work->data.colors, 0, 0, 1);
        if (work->data.blend == 1) {
            work->prims[0]->unkD = 3;
        }
        work->unk2E++;
    case 1:
        if (work->flags & 0x8000) {
            work->prims[0]->unk8 &= ~1;
        } else {
            work->prims[0]->unk8 |= 1;
        }
        break;
    }
    return 1;
}
