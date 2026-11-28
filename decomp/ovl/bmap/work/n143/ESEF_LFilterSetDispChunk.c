#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterData { B3dRGBA colors[4]; s32 unk10; s32 unk14; B3dRGBA top; B3dRGBA bottom; u8 mode; u8 blend; s16 next; } EsefLFilterData;
typedef struct EsefLFilterWork { EsefLFilterData data; B3d2DQuadPrim **prims; s16 index; u16 flags; s16 mode; s16 unk2E; } EsefLFilterWork;
extern Task *D_0059ADD0[7];
extern s32 ESEF_LFilterSetDisp(s32 id, s32 show);
/* code */
/* Shows or hides every active light filter. */
s32 ESEF_LFilterSetDispChunk(s32 show)
{
    s32 id;

    for (id = 0; id < 7; id++) {
        if (D_0059ADD0[id] != NULL) {
            ESEF_LFilterSetDisp(id, show);
        }
    }
    return 1;
}
