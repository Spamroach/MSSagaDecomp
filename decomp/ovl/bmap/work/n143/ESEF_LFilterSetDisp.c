#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterData { B3dRGBA colors[4]; s32 unk10; s32 unk14; B3dRGBA top; B3dRGBA bottom; u8 mode; u8 blend; s16 next; } EsefLFilterData;
typedef struct EsefLFilterWork { EsefLFilterData data; B3d2DQuadPrim **prims; s16 index; u16 flags; s16 mode; s16 unk2E; } EsefLFilterWork;
extern Task *D_0059ADD0[7];
/* code */
/* Shows or hides light filter slot id (bit 15 of the flags hides it); returns 0 when the slot is free. */
s32 ESEF_LFilterSetDisp(s32 id, s32 show)
{
    EsefLFilterWork *work;

    if (D_0059ADD0[id] == NULL) {
        return 0;
    }
    work = (EsefLFilterWork *)D_0059ADD0[id]->state;
    if (show) {
        work->flags &= 0x7FFF;
    } else {
        work->flags |= 0x8000;
    }
    return 1;
}
