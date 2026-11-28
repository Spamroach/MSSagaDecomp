#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s8 D_0058F228[12][2];
extern f32 D_0058F240[2][2];
extern f32 D_0058F250[27][2];
/* code */
/* Creates the large field map's models from the map's model pack and places them on the grid. */
void func_00541CB8(void *pack)
{
    s32 i;
    s32 edge;
    s32 handle;
    u8 *data;
    B3dModel *model;
    B3dV3d *pos;

    edge = 0;
    for (i = 0; i < 12; i++) {
        handle = i + 0x80;
        data = func_00540E00(pack, (u8)(i + 14));
        B3D_SetModel((B3dChunkHeader *)data, -1, handle);
        model = B3D_GetModel(handle);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F228[i][0] * 600 + 300;
        pos->y = 0;
        pos->z = D_0058F228[i][1] * 600 + 300;
        if (D_0058F228[i][0] == 0) {
            B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
            model = B3D_GetModel(edge + 0x94);
            edge++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = 2700.0f;
            pos->y = 0;
            pos->z = D_0058F228[i][1] * 600 + 300;
        }
    }

    data = func_00540E00(pack, 14);
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 300.0f;
    pos->y = 0;
    pos->z = 2100.0f;
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 2700.0f;
    pos->y = 0;
    pos->z = 2100.0f;

    data = func_00540E00(pack, 25);
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = -300.0f;
    pos->y = 0;
    pos->z = 1500.0f;
    data = func_00540E00(pack, 25);
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 2100.0f;
    pos->y = 0;
    pos->z = -300.0f;

    data = func_00540E00(pack, 4);
    for (i = 0; i < 27; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x63);
        model = B3D_GetModel(i + 0x63);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F250[i][0];
        pos->y = 0;
        pos->z = D_0058F250[i][1];
    }

    data = func_00540E00(pack, 13);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x55);
        model = B3D_GetModel(i + 0x55);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F240[i][0];
        pos->y = 0;
        pos->z = D_0058F240[i][1];
    }
}
