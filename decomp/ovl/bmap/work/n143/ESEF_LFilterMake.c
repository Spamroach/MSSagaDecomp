#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterData { B3dRGBA colors[4]; s32 unk10; s32 unk14; B3dRGBA top; B3dRGBA bottom; u8 mode; u8 blend; s16 next; } EsefLFilterData;
typedef struct EsefLFilterWork { EsefLFilterData data; B3d2DQuadPrim **prims; s16 index; u16 flags; s16 mode; s16 unk2E; } EsefLFilterWork;
extern Task *D_0059ADD0[7];
extern void func_00580FB0(Task *task);
extern B3d2DQuadPrim *D_00658A40[7][32];
/* code */
/* Starts a light filter task in the first free slot with a copy of data; returns the slot or -1. */
s32 ESEF_LFilterMake(EsefLFilterData *data)
{
    Task *task;
    EsefLFilterWork *work;
    s32 id;

    if (data == NULL) {
        return -1;
    }
    for (id = 0; id < 7 && D_0059ADD0[id] != NULL; id++) {
    }
    if (id == 7) {
        return -1;
    }
    task = SYS_RgstTask(func_00580FB0, sizeof(EsefLFilterWork), 1);
    memset(task->state, 0, sizeof(EsefLFilterWork));
    D_0059ADD0[id] = task;
    work = (EsefLFilterWork *)task->state;
    work->data = *data;
    work->prims = D_00658A40[id];
    work->index = id;
    work->mode = data->mode;
    work->unk2E = 0;
    return id;
}
