#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s8 D_0058EF90[57][2];
extern f32 D_0058F008[14][2];
extern f32 D_0058F078[27][4];
/* code */
/* Creates the field map grid models from the map data file: tiles with their border pieces, then the markers. */
void func_005415D0(u8 *data)
{
    B3dChunkHeader *clump;
    B3dModel *model;
    B3dV3d *pos;
    s32 i;
    s32 border;

    border = 0;
    for (i = 0; i < 57; i++) {
        clump = (B3dChunkHeader *)func_00540E00(data, (u8)(i + 0xE));
        B3D_SetModel(clump, -1, i + 0x80);
        model = B3D_GetModel(i + 0x80);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058EF90[i][0] * 600 + 300;
        pos->y = 0.0f;
        pos->z = D_0058EF90[i][1] * 600 + 300;
        if (D_0058EF90[i][0] == 0) {
            B3D_SetModel(clump, -1, border + 0xB9);
            model = B3D_GetModel(border + 0xB9);
            border++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = 8700.0f;
            pos->y = 0.0f;
            pos->z = D_0058EF90[i][1] * 600 + 300;
        }
        if (D_0058EF90[i][1] == 0) {
            B3D_SetModel(clump, -1, border + 0xB9);
            model = B3D_GetModel(border + 0xB9);
            border++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = D_0058EF90[i][0] * 600 + 300;
            pos->y = 0.0f;
            pos->z = 5100.0f;
        }
    }
    clump = (B3dChunkHeader *)func_00540E00(data, 3);
    for (i = 0; i < 14; i++) {
        B3D_SetModel(clump, -1, i + 0x55);
        model = B3D_GetModel(i + 0x55);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F008[i][0];
        pos->y = 0.0f;
        pos->z = D_0058F008[i][1];
    }
    clump = (B3dChunkHeader *)func_00540E00(data, 4);
    border = 0;
    for (i = 0; i < 27; i++) {
        B3D_SetModel(clump, -1, i + 0x63);
        model = B3D_GetModel(i + 0x63);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F078[i][0];
        pos->y = 0.0f;
        pos->z = D_0058F078[i][1];
        if (D_0058F078[i][2] != -1.0f) {
            B3D_SetModel(clump, -1, border + 0x7E);
            model = B3D_GetModel(border + 0x7E);
            border++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = D_0058F078[i][2];
            pos->y = 0.0f;
            pos->z = D_0058F078[i][3];
        }
    }
}
