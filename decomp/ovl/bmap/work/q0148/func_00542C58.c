#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigFGMapWork { u8 state; s8 isOtherMap; s8 unk2; u8 unk3; s32 texture; s32 unk8; } BigFGMapWork;
extern FmapPlayerWork *FMAP_PlayerWorkGet(void);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
extern void func_00540CF8(s32 id, u8 layer, s16 x, s16 y, s16 width, s16 height);
extern void func_005419B0(s8 hide, s8 dim, B3dV3d *scale);
extern void func_00542100(s8 hide, s8 dim, B3dV3d *scale);
extern s8 D_00630F64;
/* code */
/* Task of the small field map window: sets up the camera, the player/ship markers and the map models, then keeps them on the player. */
void func_00542C58(Task *task)
{
    B3dV3d scale = { 2.0f, 1.0f, 2.0f };
    f32 rot[4][4];
    BigFGMapWork *work;
    B3dCameraParam *camera;
    FmapPlayerWork *player;
    B3dModel *model;
    B3dV3d *pos;
    B3dV3d *row;
    f32 angle;
    f32 px;
    f32 x;
    f32 shipX;
    f32 shipZ;
    s32 kind;

    work = (BigFGMapWork *)task->state;
    switch (work->state) {
    case 0:
        work->texture = B3D_MakeSubRaster(0x147, 0x127, 0xA1, 0x81, 0xAF);
        player = FMAP_PlayerWorkGet();
        px = player->pos[0];
        if (px <= 0.0f) {
            x = px + 8400.0f;
        } else if (px >= 8400.0f) {
            x = px - 8400.0f;
        } else {
            x = px;
        }
        if (D_00630F64 == 0) {
            func_005419B0(0, 1, &scale);
        } else {
            func_00542100(0, 1, &scale);
        }
        model = B3D_GetModel(0x52);
        if (!(GLB_DATA->unkB8F & 0x80)) {
            model->unkE |= 1;
        }
        pos = &model->matrix->pos;
        pos->x = x;
        pos->z = player->pos[2];
        sceVu0UnitMatrix(rot);
        if (player->rot[1] > 0.0f) {
            angle = player->rot[1] - 3.14;
        } else {
            angle = player->rot[1] + 3.14;
        }
        sceVu0RotMatrixY(rot, rot, angle);
        row = &model->matrix->right;
        row->x = rot[0][0];
        row->y = rot[0][1];
        row->z = rot[0][2];
        row = &model->matrix->up;
        row->x = rot[1][0];
        row->y = rot[1][1];
        row->z = rot[1][2];
        row = &model->matrix->at;
        row->x = rot[2][0];
        row->y = rot[2][1];
        row->z = rot[2][2];
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);

        model = NULL;
        kind = GLB_DATA->unkB8F & 0x7F;
        if (kind == 1) {
            model = B3D_GetModel(0x54);
        } else if (kind == 2) {
            model = B3D_GetModel(0x53);
        }
        if (model != NULL) {
            if (!(GLB_DATA->unkB8F & 0x80)) {
                px = SL_FIELD_POS->playerPos[0];
                if (px <= 0.0f) {
                    shipX = px + 8400.0f;
                } else if (px >= 8400.0f) {
                    shipX = px - 8400.0f;
                } else {
                    shipX = px;
                }
                shipZ = SL_FIELD_POS->playerPos[2];
                if (SL_FIELD_POS->playerRot[1] > 0.0f) {
                    angle = SL_FIELD_POS->playerRot[1] - 3.14;
                } else {
                    angle = SL_FIELD_POS->playerRot[1] + 3.14;
                }
            } else {
                shipZ = player->pos[2];
                shipX = x;
            }
            model->unkE |= 1;
            pos = &model->matrix->pos;
            pos->x = shipX;
            pos->z = shipZ;
            sceVu0UnitMatrix(rot);
            sceVu0RotMatrixY(rot, rot, angle);
            row = &model->matrix->right;
            row->x = rot[0][0];
            row->y = rot[0][1];
            row->z = rot[0][2];
            row = &model->matrix->up;
            row->x = rot[1][0];
            row->y = rot[1][1];
            row->z = rot[1][2];
            row = &model->matrix->at;
            row->x = rot[2][0];
            row->y = rot[2][1];
            row->z = rot[2][2];
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
        }
        camera = B3D_GetCamera(0x13);
        camera->texture = work->texture;
        camera->flags |= 3;
        pos = &camera->matrix->pos;
        if (!(GLB_DATA->unkB8F & 0x80)) {
            pos->x = x;
            pos->y = 100.0f;
            pos->z = player->pos[2];
        } else {
            pos->x = shipX;
            pos->y = 100.0f;
            pos->z = shipZ;
        }
        camera->viewWindow.x = 2.28426f;
        camera->viewWindow.y = 1.95569f;
        func_00540CF8(0x6B9, 0x13, 0x147, 0x127, 0xA1, 0x81);
        model = B3D_GetModel(0x51);
        model->unkE |= 1;
        B3D_ModelSetNodeBlend(0x51, -1, 3);
        B3D_ModelSetMaterialAlpha(0x40, 0x51, -1);
        work->state = 1;
        break;
    case 1:
        player = FMAP_PlayerWorkGet();
        px = player->pos[0];
        if (px <= 0.0f) {
            x = px + 8400.0f;
        } else if (px >= 8400.0f) {
            x = px - 8400.0f;
        } else {
            x = px;
        }
        /* The single-pass loop is what the original build shows: the save-data base stays in a register after it. */
        do {
            if (!(GLB_DATA->unkB8F & 0x80)) {
                pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;
                pos->x = x;
                pos->y = 100.0f;
                pos->z = player->pos[2];
                model = B3D_GetModel(0x52);
                pos = &model->matrix->pos;
                pos->x = x;
                pos->z = player->pos[2];
                sceVu0UnitMatrix(rot);
                if (player->rot[1] > 0.0f) {
                    angle = player->rot[1] - 3.14;
                } else {
                    angle = player->rot[1] + 3.14;
                }
                sceVu0RotMatrixY(rot, rot, angle);
                row = &model->matrix->right;
                row->x = rot[0][0];
                row->y = rot[0][1];
                row->z = rot[0][2];
                row = &model->matrix->up;
                row->x = rot[1][0];
                row->y = rot[1][1];
                row->z = rot[1][2];
                row = &model->matrix->at;
                row->x = rot[2][0];
                row->y = rot[2][1];
                row->z = rot[2][2];
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
                return;
            }
            shipX = x;
        } while (0);
        shipZ = player->pos[2];
        pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;
        pos->x = shipX;
        pos->y = 100.0f;
        pos->z = shipZ;
        kind = GLB_DATA->unkB8F & 0x7F;
        if (kind == 1) {
            model = B3D_GetModel(0x54);
        } else if (kind == 2) {
            model = B3D_GetModel(0x53);
        }
        pos = &model->matrix->pos;
        pos->x = shipX;
        pos->z = shipZ;
        sceVu0UnitMatrix(rot);
        if (SL_FIELD_POS->playerRot[1] > 0.0f) {
            angle = SL_FIELD_POS->playerRot[1] - 3.14;
        } else {
            angle = SL_FIELD_POS->playerRot[1] + 3.14;
        }
        sceVu0RotMatrixY(rot, rot, angle);
        row = &model->matrix->right;
        row->x = rot[0][0];
        row->y = rot[0][1];
        row->z = rot[0][2];
        row = &model->matrix->up;
        row->x = rot[1][0];
        row->y = rot[1][1];
        row->z = rot[1][2];
        row = &model->matrix->at;
        row->x = rot[2][0];
        row->y = rot[2][1];
        row->z = rot[2][2];
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
        break;
    case 2:
        break;
    }
}
