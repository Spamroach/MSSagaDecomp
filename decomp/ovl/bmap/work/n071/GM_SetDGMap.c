#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapDgMarker { f32 unk0; f32 unk4; f32 unk8; f32 unkC; f32 unk10; f32 unk14; } BmapDgMarker;
typedef struct BmapDgGrid { f32 x0; f32 z0; s16 countX; s16 countZ; } BmapDgGrid;
extern s16 func_005473E0(s16 mapId);
extern s8 D_0058EEF8;
extern B3dV3d D_0058EF00;
extern B3dV3d D_0058EF10;
extern B3dV3d D_0058EF20;
extern B3dV3d D_0058EF40;
extern B3dV3d D_0058EF50;
extern s32 D_0058F328[][36];
extern BmapDgGrid D_00591378[];
extern B3dV3d D_0059FF98;
extern BmapDgMarker D_00630F68[36];
extern s32 D_006312C8;
extern s32 D_006312CC;
/* code */
/* Sets up the dungeon map from a "DGM" chunk: scene spaces, map cameras 0x13-0x16, marker table and the map/grid models. */
void GM_SetDGMap(f32 *src, s32 mapId)
{
    B3dV3d planeScale = { 1585.0f, 1.0f, 1460.0f };
    B3dV3d lineXScale = { 0.5f, 1.0f, 5.0f };
    B3dV3d lineZScale = { 5.0f, 1.0f, 0.5f };
    B3dV3d frameScale = { 1750.0f, 1.0f, 1435.0f };
    B3dV3d baseScale = D_0059FF98;
    u8 *data;
    B3dCameraParam *camera;
    B3dModel *model;
    B3dV3d *pos;
    s32 mapIndex;
    s32 i;

    D_006312C8 = mapId;
    D_006312CC = *(s16 *)0x01FFF874;
    mapIndex = func_005473E0(mapId);
    src++; /* skip the "DGM" chunk tag */
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 4);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 6);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 5);

    B3D_CreateCamera(0x13);
    camera = B3D_GetCamera(0x13);
    camera->animHn = camera->texture = -1;
    camera->world = 4;
    pos = &camera->matrix->pos;
    pos->x = 0.0f;
    pos->z = 0.0f;
    pos->y = 80.0f;
    camera->nearPlane = 1.0f;
    camera->farPlane = 2000.0f;
    camera->viewWindow.x = 1.0f;
    camera->viewWindow.y = 1.0f;
    camera->viewOffset.x = 0.0f;
    camera->viewOffset.y = 0.0f;
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF20, 0.25f, 0);
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF40, 0.5f, 0);

    for (i = 0; i < 2; i++) {
        B3D_CreateCamera(i + 0x14);
        camera = B3D_GetCamera(i + 0x14);
        camera->world = 5;
        camera->texture = -1;
        pos = &camera->matrix->pos;
        pos->x = 3600.0f;
        pos->y = 80.0f;
        pos->z = 2207.0f;
        camera->nearPlane = 1.0f;
        camera->farPlane = 2000.0f;
        camera->viewWindow.x = 53.6486f;
        camera->viewWindow.y = 43.5493f;
        camera->viewOffset.x = 0.0f;
        camera->viewOffset.y = 0.0f;
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF20, 0.25f, 0);
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF40, 0.5f, 0);
    }
    ((B3dCameraParam *)B3D_GetCamera(0x15))->world = 6;

    B3D_CreateCamera(0x16);
    camera = B3D_GetCamera(0x16);
    camera->flags |= 2;
    camera->world = -1;
    camera->texture = -1;
    camera->nearPlane = 1.0f;
    camera->farPlane = 2000.0f;
    camera->viewWindow.x = 1.0f;
    camera->viewWindow.y = 1.0f;
    camera->viewOffset.x = 0.0f;
    camera->viewOffset.y = 0.0f;

    for (i = 0; i < 36 && D_0058F328[mapIndex][i] != -1; i++) {
        D_00630F68[i].unk0 = *src++;
        D_00630F68[i].unk4 = *src++;
        D_00630F68[i].unk8 = *src++;
        D_00630F68[i].unkC = *src++;
        D_00630F68[i].unk10 = *src++;
        D_00630F68[i].unk14 = *src++;
    }
    data = (u8 *)src;

    for (i = 0; i < 36 && D_0058F328[mapIndex][i] != -1; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 20)), -1, i + 0xAC);
        model = B3D_GetModel(i + 0xAC);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    for (i = 0; i < 5; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 15)), -1, i + 0xA7);
        model = B3D_GetModel(i + 0xA7);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 0), -1, 0x9C);
    B3D_GetModel(0x9C)->unk8 = 4;
    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 1), -1, 0x9D);
    B3D_GetModel(0x9D)->unk8 = 4;

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 2), -1, 0x4A);
    model = B3D_GetModel(0x4A);
    model->unk8 = 6;
    pos = &model->matrix->pos;
    pos->x = 3603.0f;
    pos->y = 5.0f;
    pos->z = 2202.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    for (i = 1; i < 4; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 2)), -1, i + 0x4A);
        model = B3D_GetModel(i + 0x4A);
        model->unk8 = 6;
        pos = &model->matrix->pos;
        pos->x = 3603.0f;
        pos->y = 6.0f;
        pos->z = 2190.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    }
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 6)), -1, i + 0x4E);
        model = B3D_GetModel(i + 0x4E);
        model->unk8 = 5;
        pos = &model->matrix->pos;
        pos->x = 3610.0f;
        pos->y = 0.0f;
        pos->z = 5000.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &frameScale, 0);
    }

    data = func_00540E00(src, 8);
    for (i = 0; i < D_00591378[mapIndex].countX; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x50);
        model = B3D_GetModel(i + 0x50);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_00591378[mapIndex].x0 + (f32)(i * 200);
        pos->y = 0.0f;
        pos->z = 0.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineXScale, 0);
    }
    data = func_00540E00(src, 9);
    for (i = 0; i < D_00591378[mapIndex].countZ; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x7D);
        model = B3D_GetModel(i + 0x7D);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = D_00591378[mapIndex].z0 + (f32)(i * 200);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineZScale, 0);
    }

    B3D_SetModel((B3dChunkHeader *)func_00540E00(src, 10), -1, 0x9B);
    model = B3D_GetModel(0x9B);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &baseScale, 0);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(src, (u8)(i + 11)), -1, i + 0x9E);
        B3D_GetModel(i + 0x9E)->unk8 = 4;
    }
    data = func_00540E00(src, 14);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA5);
        B3D_GetModel(i + 0xA5)->unk8 = 4;
    }
    data = func_00540E00(src, 13);
    for (i = 0; i < 3; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA0);
        B3D_GetModel(i + 0xA0)->unk8 = 4;
    }
    D_0058EEF8 = 1;
}
