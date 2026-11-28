#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigDGMapWork { u8 state; s8 jotai; u8 pad2[2]; s32 unk4; s32 unk8; s32 texture; u8 pad10[0x14]; s16 mapNo; s16 floor; s16 unk28; u8 pad2A; u8 unk2B; } BigDGMapWork;
typedef struct BmapDgGrid { f32 x0; f32 z0; s16 countX; s16 countZ; } BmapDgGrid;
extern void func_005415A0(void);
extern s8 D_0058EEF8;
extern s32 D_0058F328[][36];
extern BmapDgGrid D_00591378[];
extern Task *D_00630F50;
/* code */
/* Closes the big dungeon map window: frees its texture, hides its cameras and models and ends the task. */
void GM_CloseBigDGMap(void)
{
    BigDGMapWork *work;
    B3dCameraParam *camera;
    B3dModel *model;
    s32 i;

    if (D_0058EEF8 == 0) {
        return;
    }
    i = 0;
    work = (BigDGMapWork *)D_00630F50->state;
    B3D_DelTexture(work->texture);
    camera = B3D_GetCamera(0x13);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x15);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x14);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x16);
    camera->flags &= ~1;
    for (; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
        model = B3D_GetModel(i + 0xAC);
        model->unkE = (u16)model->unkE & ~1;
        sceVu0UnitMatrix((void *)model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    model = B3D_GetModel(0x9C);
    model->unkE = (u16)model->unkE & ~1;
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x9E);
        model->unkE = (u16)model->unkE & ~1;
        sceVu0UnitMatrix((void *)model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0xA5);
        model->unkE = (u16)model->unkE & ~1;
        sceVu0UnitMatrix((void *)model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    for (i = 0; i < 3; i++) {
        model = B3D_GetModel(i + 0xA0);
        model->unkE = (u16)model->unkE & ~1;
        sceVu0UnitMatrix((void *)model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    model = B3D_GetModel(0x9D);
    model->unkE = (u16)model->unkE & ~1;
    sceVu0UnitMatrix((void *)model->matrix);
    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    B3D_UnLink2DDrawPrim(0x6B9);
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x4A);
        model->unkE = (u16)model->unkE & ~1;
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x4E);
        model->unkE = (u16)model->unkE & ~1;
    }
    for (i = 0; i < (D_00591378 + work->floor)->countX; i++) {
        model = B3D_GetModel(i + 0x50);
        model->unkE = (u16)model->unkE & ~1;
    }
    for (i = 0; i < (D_00591378 + work->floor)->countZ; i++) {
        model = B3D_GetModel(i + 0x7D);
        model->unkE = (u16)model->unkE & ~1;
    }
    func_005415A0();
    SYS_DelTask(D_00630F50);
    D_00630F50 = NULL;
}
