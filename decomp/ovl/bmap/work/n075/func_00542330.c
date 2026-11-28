#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigFGMapWork { u8 state; s8 isOtherMap; s8 unk2; u8 unk3; s32 texture; s32 unk8; } BigFGMapWork;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
typedef struct SlPlayerPosSave { u8 pad0[0x2594]; f32 playerPos[3]; f32 playerRot[3]; } SlPlayerPosSave;
#define SL_PLAYER_POS ((SlPlayerPosSave *)0x01FFD000)
extern FmapPlayerWork *FMAP_PlayerWorkGet(void);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
extern void func_00540CF8(s32 id, u8 layer, s16 x, s16 y, s16 width, s16 height);
extern void func_00541390(s32 arg0);
extern void func_005415A0(void);
extern void func_005419B0(s8 hide, s8 dim, B3dV3d *scale);
extern void func_00543518(BigFGMapWork *work);
extern s8 D_00630F64;
extern u16 D_003C98C0;
/* code */
/* Task of the big field map window: sets up cameras, player/ship markers and map models, then runs the open/scroll/close states. */
void func_00542330(Task *task)
{
    B3dV3d scale = { 10.0f, 1.0f, 10.0f };
    f32 rot[4][4];
    BigFGMapWork *work;
    B3dCameraParam *camera;
    FmapPlayerWork *player;
    B3dModel *model;
    B3dV3d *pos;
    f32 angle;
    f32 x;
    f32 z;
    s32 i;
    s32 handle;
    s32 kind;

    work = (BigFGMapWork *)task->state;
    switch (work->state) {
    case 0:
        work->texture = B3D_MakeSubRaster(5, 5, 0x1F6, 0x1B6, 0xAF);
        for (i = 0; i < 3; i++) {
            camera = B3D_GetCamera(i + 0x13);
            camera->texture = work->texture;
            camera->flags |= 3;
            pos = &camera->matrix->pos;
            pos->x = 3600.0f;
            pos->y = 80.0f;
            pos->z = 2207.0f;
            camera->viewWindow.x = 53.6486f;
            camera->viewWindow.y = 43.5493f;
        }
        ((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos.y = 71.0f;
        if (D_00630F64 == 0) {
            func_005419B0(0, 0, &scale);
            player = FMAP_PlayerWorkGet();
            model = B3D_GetModel(0x52);
            if (!(GLB_DATA->unkB8F & 0x80)) {
                model->unkE |= 1;
            }
            pos = &model->matrix->pos;
            pos->x = player->pos[0];
            if (pos->x <= -600.0f) {
                pos->x += 8400.0f;
            } else if (pos->x >= 7800.0f) {
                pos->x -= 8400.0f;
            }
            if (pos->x <= -300.0f) {
                pos->x = -300.0f;
            } else if (pos->x >= 7500.0f) {
                pos->x = 7500.0f;
            }
            pos->z = player->pos[2];
            if (pos->z <= -550.0f) {
                pos->z = -550.0f;
            } else if (pos->z >= 4700.0f) {
                pos->z = 4700.0f;
            }
            sceVu0UnitMatrix(rot);
            if (player->rot[1] > 0.0f) {
                angle = player->rot[1] - 3.14;
            } else {
                angle = player->rot[1] + 3.14;
            }
            sceVu0RotMatrixY(rot, rot, angle);
            pos = &model->matrix->right;
            pos->x = rot[0][0];
            pos->y = rot[0][1];
            pos->z = rot[0][2];
            pos = &model->matrix->up;
            pos->x = rot[1][0];
            pos->y = rot[1][1];
            pos->z = rot[1][2];
            pos = &model->matrix->at;
            pos->x = rot[2][0];
            pos->y = rot[2][1];
            pos->z = rot[2][2];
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
                    x = SL_PLAYER_POS->playerPos[0];
                    z = SL_PLAYER_POS->playerPos[2];
                } else {
                    x = player->pos[0];
                    z = player->pos[2];
                }
                model->unkE |= 1;
                pos = &model->matrix->pos;
                pos->x = x;
                if (x <= -600.0f) {
                    pos->x = x + 8400.0f;
                } else if (x >= 7800.0f) {
                    pos->x = x - 8400.0f;
                }
                if (pos->x <= -300.0f) {
                    pos->x = -300.0f;
                } else if (pos->x >= 7500.0f) {
                    pos->x = 7500.0f;
                }
                pos->z = z;
                if (z <= -550.0f) {
                    pos->z = -550.0f;
                } else if (z >= 4700.0f) {
                    pos->z = 4700.0f;
                }
                sceVu0UnitMatrix(rot);
                if (SL_PLAYER_POS->playerRot[1] > 0.0f) {
                    angle = SL_PLAYER_POS->playerRot[1] - 3.14;
                } else {
                    angle = SL_PLAYER_POS->playerRot[1] + 3.14;
                }
                sceVu0RotMatrixY(rot, rot, angle);
                pos = &model->matrix->right;
                pos->x = rot[0][0];
                pos->y = rot[0][1];
                pos->z = rot[0][2];
                pos = &model->matrix->up;
                pos->x = rot[1][0];
                pos->y = rot[1][1];
                pos->z = rot[1][2];
                pos = &model->matrix->at;
                pos->x = rot[2][0];
                pos->y = rot[2][1];
                pos->z = rot[2][2];
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
            }
        }
        func_00540CF8(0x6B9, 0x13, 0, 0, 0x200, 0x1C0);
        model = B3D_GetModel(0x4A);
        model->unkE |= 1;
        if (D_00630F64 == 0) {
            model = B3D_GetModel(0x4B);
            model->unkE |= 1;
            kind = GLB_DATA->unkB8F & 0x7F;
            if (kind == 1) {
                model = B3D_GetModel(0x4D);
                model->unkE |= 1;
            } else if (kind == 2) {
                model = B3D_GetModel(0x4C);
                model->unkE |= 1;
            }
            model = B3D_GetModel(0x50);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(0x50, -1, 3);
            B3D_ModelSetMaterialAlpha(0x20, 0x50, -1);
        } else {
            model = B3D_GetModel(0x4B);
            model->unkE |= 1;
        }
        for (i = 0; i < 2; i++) {
            handle = i + 0x4E;
            model = B3D_GetModel(handle);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(handle, -1, 3);
            B3D_ModelSetMaterialAlpha(0xFA, handle, -1);
        }
        func_00541390(1);
        work->unk2 = 1;
        work->state = 1;
        break;
    case 1:
        if (work->isOtherMap == 1) {
            func_00543518(work);
        }
        if (func_00541558() == 1) {
            func_005415A0();
            work->state = 2;
        }
        break;
    case 2:
        if (work->isOtherMap == 1) {
            func_00543518(work);
        }
        if (work->unk2 == 2) {
            work->state = 3;
        }
        break;
    case 3:
        if (D_003C98C0 & 0x20) {
            func_00541390(0);
            work->state = 4;
        }
        pos = &B3D_GetModel(0x4E)->matrix->pos;
        pos->z -= 10.0f;
        if (pos->z <= -1400.0f) {
            pos->z = 5000.0f;
        }
        pos = &B3D_GetModel(0x4F)->matrix->pos;
        pos->z -= 4.0f;
        if (pos->z <= -1400.0f) {
            pos->z = 5000.0f;
        }
        if (work->isOtherMap == 1) {
            func_00543518(work);
        }
        break;
    case 4:
        if (work->isOtherMap == 1) {
            func_00543518(work);
        }
        if (func_00541558() == 1) {
            work->unk2 = 4;
            work->state = 5;
        }
        break;
    case 5:
        break;
    }
}
