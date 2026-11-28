#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct SmallDGMapWork { u8 state; u8 unk1; s16 mapNo; s16 floor; u8 pad6[2]; s32 texture; } SmallDGMapWork;
extern s8 D_0058EEF8;
extern s32 D_0058F328[][36];
extern Task *D_00630F54;
extern Task *D_00630F5C;
/* code */
/* Closes the small dungeon map window: frees its texture, hides its camera and models and ends its tasks. */
void GM_CloseSmallDGMap(void)
{
    SmallDGMapWork *work;
    B3dModel *model;
    s32 i;

    if (D_0058EEF8 == 0) {
        return;
    }
    work = (SmallDGMapWork *)D_00630F54->state;
    B3D_DelTexture(work->texture);
    ((B3dCameraParam *)B3D_GetCamera(0x13))->flags &= 0xFFFE;
    for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
        model = B3D_GetModel(i + 0xAC);
        model->unkE = (u16)model->unkE & 0xFFFE;
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    model = B3D_GetModel(0x9C);
    model->unkE = (u16)model->unkE & 0xFFFE;
    sceVu0UnitMatrix((f32 (*)[4])model->matrix);
    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x9E);
        model->unkE = (u16)model->unkE & 0xFFFE;
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0xA5);
        model->unkE = (u16)model->unkE & 0xFFFE;
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    for (i = 0; i < 3; i++) {
        model = B3D_GetModel(i + 0xA0);
        model->unkE = (u16)model->unkE & 0xFFFE;
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    model = B3D_GetModel(0x9D);
    model->unkE = (u16)model->unkE & 0xFFFE;
    sceVu0UnitMatrix((f32 (*)[4])model->matrix);
    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    B3D_UnLink2DDrawPrim(0x6B9);
    model = B3D_GetModel(0x9B);
    model->unkE = (u16)model->unkE & 0xFFFE;
    SYS_DelTask(D_00630F54);
    D_00630F54 = NULL;
    if (D_00630F5C != NULL) {
        SYS_DelTask(D_00630F5C);
        D_00630F5C = NULL;
    }
}
