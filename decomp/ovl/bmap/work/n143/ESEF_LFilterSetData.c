#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefLFilterData { B3dRGBA colors[4]; s32 unk10; s32 unk14; B3dRGBA top; B3dRGBA bottom; u8 mode; u8 blend; s16 next; } EsefLFilterData;
typedef struct EsefLFilterWork { EsefLFilterData data; B3d2DQuadPrim **prims; s16 index; u16 flags; s16 mode; s16 unk2E; } EsefLFilterWork;
extern Task *D_0059ADD0[7];
/* code */
/* Applies new light filter settings to filter slot id: flat (mode 0), 8-band vertical gradient (mode 1) or one quad with four corner colours. */
s32 ESEF_LFilterSetData(EsefLFilterData *data, s32 id)
{
    Task *task;
    B3d2DQuadPrim *prim;
    EsefLFilterWork *work;
    B3dRGBA quad[4];
    B3dRGBA band;
    f32 t;
    s32 row;
    s32 col;
    s32 i;
    s32 n;

    task = D_0059ADD0[id];
    if (task == NULL) {
        return 0;
    }
    work = (EsefLFilterWork *)task->state;
    work->data = *data;
    if (data->mode == 0) {
        for (i = 0; i < 32; i++) {
            prim = work->prims[i];
            prim->colors[0] = prim->colors[1] = data->top;
            prim->colors[2] = prim->colors[3] = data->bottom;
            if (data->blend == 0) {
                work->prims[i]->unkD = 1;
            } else if (data->blend == 1) {
                work->prims[i]->unkD = 3;
            }
        }
    } else if (data->mode == 1) {
        for (row = 0; row < 8; row++) {
            t = row * 0.125f;
            for (i = 0; i < 4; i++) {
                ((u8 *)&band)[i] = ((u8 *)&work->data.top)[i] * (1.0f - t) + ((u8 *)&work->data.bottom)[i] * t;
            }
            quad[0] = quad[1] = band;
            t = (row + 1) * 0.125f;
            for (i = 0; i < 4; i++) {
                ((u8 *)&band)[i] = ((u8 *)&work->data.top)[i] * (1.0f - t) + ((u8 *)&work->data.bottom)[i] * t;
            }
            quad[2] = quad[3] = band;
            for (col = 0; col < 4; col++) {
                n = row * 4 + col;
                for (i = 0; i < 4; i++) {
                    work->prims[n]->colors[i] = quad[i];
                }
                if (data->blend == 0) {
                    work->prims[n]->unkD = 1;
                } else if (data->blend == 1) {
                    work->prims[n]->unkD = 3;
                }
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            work->prims[0]->colors[i] = data->colors[i];
        }
        if (data->blend == 0) {
            work->prims[0]->unkD = 1;
        } else if (data->blend == 1) {
            work->prims[0]->unkD = 3;
        }
    }
    if (work->mode != data->mode) {
        work->mode = data->mode;
    }
    return 1;
}
