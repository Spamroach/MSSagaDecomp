#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
typedef struct SlFieldPos { u8 pad0[0x2594]; f32 playerPos[3]; f32 playerRot[3]; } SlFieldPos;
#define SL_FIELD_POS ((SlFieldPos *)0x01FFD000)
extern FmapPlayerWork *FMAP_PlayerWorkGet(void);
extern u8 *func_00540E00(void *data, s32 index);
extern void func_005415D0(u8 *data);
extern void func_00541CB8(void *pack);
extern B3dV3d D_0058EF00;
extern B3dV3d D_0058EF10;
extern B3dV3d D_0058EF20;
extern B3dV3d D_0058EF40;
extern B3dV3d D_0058EF50;
extern s8 D_00630F64;
/* code */
/* Sets up the field map: scenes, map cameras and the map/marker models from the map data file. */
void GM_SetFGMap(u8 *data)
{
    B3dV3d mapScale = { 1635.0f, 1.0f, 1435.0f };
    B3dV3d markerScale = { 1700.0f, 1.0f, 1435.0f };
    B3dV3d fcgScale = { 1624.3180f, 1.0f, 1402.7232f };
    B3dV3d otherScale = { 1537.3500f, 1.0f, 1361.2400f };
    B3dCameraParam *camera;
    B3dModel *model;
    B3dV3d *pos;
    FmapPlayerWork *player;
    s32 handle;
    s32 i;

    data += 4;
    if (strcmp((char *)data, "FCG") == 0) {
        D_00630F64 = 0;
    } else {
        D_00630F64 = 1;
    }
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 4);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 6);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 5);
    data += 4;
    for (i = 0; i < 3; i++) {
        handle = i + 0x13;
        B3D_CreateCamera(handle);
        camera = B3D_GetCamera(handle);
        camera->world = 4;
        camera->texture = -1;
        pos = &camera->matrix->pos;
        pos->x = 0.0f;
        pos->y = 80.0f;
        pos->z = 0.0f;
        camera->nearPlane = 1.0f;
        camera->farPlane = 2000.0f;
        camera->viewWindow.x = 1.0f;
        camera->viewWindow.y = 1.0f;
        camera->viewOffset.x = 0.0f;
        camera->viewOffset.y = 0.00699f;
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF20, 0.25f, 0);
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF40, 0.5f, 0);
    }
    ((B3dCameraParam *)B3D_GetCamera(0x15))->world = 6;
    ((B3dCameraParam *)B3D_GetCamera(0x14))->world = 5;
    B3D_CreateCamera(0x16);
    camera = B3D_GetCamera(0x16);
    camera->flags |= 2;
    camera->world = -1;
    camera->texture = -1;
    camera->farPlane = 2000.0f;
    camera->nearPlane = 1.0f;
    camera->viewWindow.x = 1.0f;
    camera->viewWindow.y = 1.0f;
    camera->viewOffset.x = 0.0f;
    camera->viewOffset.y = 0.00699f;
    if (D_00630F64 == 0) {
        func_005415D0(data);
    } else {
        func_00541CB8(data);
    }
    player = FMAP_PlayerWorkGet();

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 0), -1, 0x52);
    model = B3D_GetModel(0x52);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = player->pos[0];
    pos->y = 0.0f;
    pos->z = player->pos[2];

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 1), -1, 0x53);
    model = B3D_GetModel(0x53);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = SL_FIELD_POS->playerPos[0];
    pos->y = 0.0f;
    pos->z = SL_FIELD_POS->playerPos[2];

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 2), -1, 0x54);
    model = B3D_GetModel(0x54);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = SL_FIELD_POS->playerPos[0];
    pos->y = 0.0f;
    pos->z = SL_FIELD_POS->playerPos[2];

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 5), -1, 0x4A);
    model = B3D_GetModel(0x4A);
    pos = &model->matrix->pos;
    model->unk8 = 6;
    pos->x = 3590.0f;
    pos->y = 4.0f;
    pos->z = 2240.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &mapScale, 0);
    for (i = 1; i < 4; i++) {
        handle = i + 0x4A;
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 5)), -1, handle);
        model = B3D_GetModel(handle);
        pos = &model->matrix->pos;
        model->unk8 = 6;
        pos->x = 3590.0f;
        pos->y = 4.1f;
        pos->z = 2240.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &mapScale, 0);
    }
    for (i = 0; i < 2; i++) {
        handle = i + 0x4E;
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 9)), -1, handle);
        model = B3D_GetModel(handle);
        pos = &model->matrix->pos;
        model->unk8 = 5;
        pos->x = 3610.0f;
        pos->y = 2.0f;
        pos->z = 5000.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &markerScale, 0);
    }

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 0xB), -1, 0x50);
    model = B3D_GetModel(0x50);
    pos = &model->matrix->pos;
    model->unk8 = 4;
    pos->x = 3590.0f;
    pos->y = 4.0f;
    pos->z = 2290.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &mapScale, 0);

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 0xC), -1, 0x51);
    model = B3D_GetModel(0x51);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    if (D_00630F64 == 0) {
        pos->x = 3590.0f;
        pos->z = 2290.0f;
        pos->y = 0.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &fcgScale, 0);
    } else {
        pos->x = 3536.0f;
        pos->z = 2240.0f;
        pos->y = 0.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &otherScale, 0);
    }
}
