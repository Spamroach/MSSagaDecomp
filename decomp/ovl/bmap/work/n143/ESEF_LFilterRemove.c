#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterData { B3dRGBA colors[4]; s32 unk10; s32 unk14; B3dRGBA top; B3dRGBA bottom; u8 mode; u8 blend; s16 next; } EsefLFilterData;
typedef struct EsefLFilterWork { EsefLFilterData data; B3d2DQuadPrim **prims; s16 index; u16 flags; s16 mode; s16 unk2E; } EsefLFilterWork;
extern Task *D_0059ADD0[7];
extern s32 func_00582780(B3d2DQuadPrim **prim);
/* code */
/* Deletes every light filter task and unlinks its draw primitives. */
void ESEF_LFilterRemove(void)
{
    EsefLFilterWork *work;
    s32 id;
    s32 count;
    s32 i;

    for (id = 0; id < 7; id++) {
        if (D_0059ADD0[id] != NULL) {
            work = (EsefLFilterWork *)D_0059ADD0[id]->state;
            count = (work->data.mode == 2) ? 1 : 32;
            for (i = 0; i < count; i++) {
                func_00582780(&work->prims[i]);
            }
            SYS_DelTask(D_0059ADD0[id]);
            D_0059ADD0[id] = NULL;
        }
    }
}
