#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct SmallDGMapWork { u8 state; u8 unk1; s16 mapNo; s16 floor; s16 marker; s32 texture; } SmallDGMapWork;
typedef struct BmapDgMarker { f32 unk0; f32 unk4; f32 unk8; f32 unkC; f32 unk10; f32 unk14; } BmapDgMarker;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
typedef struct BmapDgObject { s32 mapNo; f32 x; f32 z; } BmapDgObject;
extern FmapPlayerWork *FMAP_PlayerWorkGet(void);
extern s32 FMAP_GetPlayerIriguchiPosition(s16 id, f32 *x, f32 *y, f32 *z);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
extern void func_00540CF8(s32 id, s32 layer, s16 x, s16 y, s16 width, s16 height);
extern void func_00540E20(f32 *rotX, f32 *rotY, f32 *rotZ, f32 w, f32 x, f32 y, f32 z);
extern void func_005480E8(s32 near, s32 mid, s32 far);
extern void func_005481B8(s32 from, s32 to);
extern B3dV3d D_0058EF30;
extern B3dV3d D_0058EF50;
extern B3dV3d D_0058EF60;
extern B3dV3d D_0058EF70;
extern B3dV3d D_0058EF80;
extern s32 D_0058F328[][36];
extern s32 D_00591B38[][14];
extern s32 D_00592580[][14];
extern f32 D_00592FC8[][2];
extern BmapDgObject D_00593140[];
extern B3dV3d D_005A00C8;
extern B3dV3d D_005A00D8;
extern Task *D_00630F5C;
extern BmapDgMarker D_00630F68[36];
extern s32 D_006312CC;
/* code */
/* Task of the small dungeon map window: places the floor, player, entrance and object markers, then follows the player. */
void func_00545EC0(Task *task)
{
    B3dV3d objScale = D_005A00C8;
    B3dV3d scale = D_005A00D8;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    f32 entX;
    f32 entY;
    f32 entZ;
    SmallDGMapWork *work;
    FmapPlayerWork *player;
    B3dModel *model;
    B3dRwMatrix *matrix;
    B3dCameraParam *camera;
    B3dV3d *pos;
    B3dV3d *src;
    f32 angle;
    f32 dir;
    s32 handle;
    s32 i;
    s32 n;

    work = (SmallDGMapWork *)task->state;
    switch (work->state) {
    case 0:
        work->texture = B3D_MakeSubRaster(0x147, 0x127, 0xA1, 0x81, 0xAF);
        player = FMAP_PlayerWorkGet();
        for (i = 0; i < 36; i++) {
            if (D_0058F328[work->floor][i] == work->mapNo) {
                handle = i + 0xAC;
                model = B3D_GetModel(handle);
                model->unkE |= 1;
                B3D_ModelSetNodeZMask(handle, -1, 3);
                B3D_ModelSetNodeBlend(handle, -1, 3);
                B3D_ModelSetMaterialAlpha(0x50, handle, -1);
                B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00630F68[i].unk8, D_00630F68[i].unkC,
                                        D_00630F68[i].unk10, D_00630F68[i].unk14);

                model = B3D_GetModel(0x9C);
                model->unkE |= 1;
                sceVu0UnitMatrix((f32 (*)[4])model->matrix);
                if (player->rot[1] > 0.0f) {
                    angle = player->rot[1] - 3.14;
                } else {
                    angle = player->rot[1] + 3.14;
                }
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, angle);
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                pos = &model->matrix->pos;
                pos->x = player->pos[0];
                pos->y = 0.0f;
                pos->z = player->pos[2];
                func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[i].unk14, D_00630F68[i].unk8, D_00630F68[i].unkC,
                              D_00630F68[i].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);

                model = B3D_GetModel(0x9D);
                model->unkE |= 1;
                if (D_006312CC == 0x305C || D_006312CC == 0x305E) {
                    if (work->mapNo == D_00592580[work->floor][0]) {
                        entY = 0.0f;
                        entX = D_00592FC8[work->floor][0];
                        entZ = D_00592FC8[work->floor][1];
                    } else {
                        entY = 0.0f;
                        entX = D_00592FC8[work->floor][0];
                        entZ = D_00592FC8[work->floor][1];
                    }
                } else {
                    FMAP_GetPlayerIriguchiPosition(D_006312CC, &entX, &entY, &entZ);
                }
                pos = &model->matrix->pos;
                pos->x = entX;
                pos->y = 0.0f;
                pos->z = entZ;
                func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[i].unk14, D_00630F68[i].unk8, D_00630F68[i].unkC,
                              D_00630F68[i].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
                work->marker = i;
                break;
            }
        }

        if (work->mapNo == 0x1E0) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xAD, 0xA7, 0xA9);
            } else if (player->pos[1] <= 49.0423) {
                func_005480E8(0xA7, 0xAD, 0xA9);
            } else {
                func_005480E8(0xA9, 0xAD, 0xA7);
            }
        } else if (work->mapNo == 0x1E1) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xB0, 0xAA, -1);
            } else {
                func_005480E8(0xAA, 0xB0, -1);
            }
        } else if (work->mapNo == 0x1E2) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xB1, 0xAB, -1);
            } else {
                func_005480E8(0xAB, 0xB1, -1);
            }
        } else if (work->mapNo == 0x1E3) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xA7, 0xB2, -1);
            } else {
                func_005480E8(0xB2, 0xA7, -1);
            }
        } else if (work->mapNo == 0x1E4) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xA8, 0xB3, -1);
            } else {
                func_005480E8(0xB3, 0xA8, -1);
            }
        } else if (work->mapNo == 0x1E5) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xA9, 0xB4, -1);
            } else {
                func_005480E8(0xB4, 0xA9, -1);
            }
        } else if (work->mapNo == 0x1E6) {
            if (player->pos[1] <= -15.3945) {
                func_005480E8(0xAE, 0xA8, -1);
            } else {
                func_005480E8(0xA8, 0xAE, -1);
            }
        } else if (work->mapNo == 0x25F) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xAD, 0xA7, 0xA9);
            } else if (player->pos[1] <= 49.0423) {
                func_005480E8(0xA7, 0xAD, 0xA9);
            } else {
                func_005480E8(0xA9, 0xAD, 0xA7);
            }
        } else if (work->mapNo == 0x260) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xB0, 0xAA, -1);
            } else {
                func_005480E8(0xAA, 0xB0, -1);
            }
        } else if (work->mapNo == 0x261) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xB1, 0xAB, -1);
            } else {
                func_005480E8(0xAB, 0xB1, -1);
            }
        } else if (work->mapNo == 0x262) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xA7, 0xB2, -1);
            } else {
                func_005480E8(0xB2, 0xA7, -1);
            }
        } else if (work->mapNo == 0x263) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xA8, 0xB3, -1);
            } else {
                func_005480E8(0xB3, 0xA8, -1);
            }
        } else if (work->mapNo == 0x264) {
            if (player->pos[1] <= 16.0179) {
                func_005480E8(0xA9, 0xB4, -1);
            } else {
                func_005480E8(0xB4, 0xA9, -1);
            }
        } else if (work->mapNo == 0x265) {
            if (player->pos[1] <= -15.3945) {
                func_005480E8(0xAE, 0xA8, -1);
            } else {
                func_005480E8(0xA8, 0xAE, -1);
            }
        }

        for (i = 0; i < 2; i++) {
            handle = i + 0x9E;
            B3D_GetModel(handle);
            B3D_ModelSetMaterialAlpha(0x80, handle, -1);
        }

        if (work->mapNo == D_00591B38[work->floor][0]) {
            model = B3D_GetModel(0x9E);
            model->unkE |= 1;
            B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00630F68[work->marker].unk8, D_00630F68[work->marker].unkC,
                                    D_00630F68[work->marker].unk10, D_00630F68[work->marker].unk14);
        } else if (work->mapNo == D_00591B38[work->floor][7]) {
            model = B3D_GetModel(0x9F);
            model->unkE |= 1;
            B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00630F68[work->marker].unk8, D_00630F68[work->marker].unkC,
                                    D_00630F68[work->marker].unk10, D_00630F68[work->marker].unk14);
        }

        if (work->mapNo == D_00592580[work->floor][0]) {
            model = B3D_GetModel(0xA5);
            model->unkE |= 1;
            dir = D_00630F68[work->marker].unkC;
            if (dir == -1.0f) {
                B3D_RotateObject(model->matrix, &D_0058EF50, &D_0058EF30, 0.5f, 0);
            } else if (dir == -0.707107f) {
                B3D_RotateObject(model->matrix, &D_0058EF50, &D_0058EF30, 0.25f, 0);
            } else if (dir == 0.707107f) {
                B3D_RotateObject(model->matrix, &D_0058EF50, &D_0058EF30, -0.25f, 0);
            }
            pos = &model->matrix->pos;
            pos->x = D_00592FC8[work->floor][0];
            pos->y = 0.0f;
            pos->z = D_00592FC8[work->floor][1];
            func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[work->marker].unk14, D_00630F68[work->marker].unk8,
                          D_00630F68[work->marker].unkC, D_00630F68[work->marker].unk10);
            rotY = -rotY;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
            B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
        } else if (work->mapNo == D_00592580[work->floor][7]) {
            model = B3D_GetModel(0xA6);
            model->unkE |= 1;
            dir = D_00630F68[work->marker].unkC;
            if (dir == -1.0f) {
                B3D_RotateObject(model->matrix, &D_0058EF50, &D_0058EF30, 0.5f, 0);
            } else if (dir == -0.707107f) {
                B3D_RotateObject(model->matrix, &D_0058EF50, &D_0058EF30, 0.25f, 0);
            } else if (dir == 0.707107f) {
                B3D_RotateObject(model->matrix, &D_0058EF50, &D_0058EF30, -0.25f, 0);
            }
            pos = &model->matrix->pos;
            pos->x = D_00592FC8[work->floor][0];
            pos->y = 0.0f;
            pos->z = D_00592FC8[work->floor][1];
            func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[work->marker].unk14, D_00630F68[work->marker].unk8,
                          D_00630F68[work->marker].unkC, D_00630F68[work->marker].unk10);
            rotY = -rotY;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
            B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
        }

        n = 0;
        for (i = 0; D_00593140[i].mapNo != -1; i++) {
            if (work->mapNo == D_00593140[i].mapNo) {
                model = B3D_GetModel(n + 0xA0);
                model->unkE |= 1;
                model->matrix->right = D_0058EF60;
                model->matrix->up = D_0058EF70;
                model->matrix->at = D_0058EF80;
                pos = &model->matrix->pos;
                pos->x = D_00593140[i].x;
                pos->y = 0.0f;
                pos->z = D_00593140[i].z;
                func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[work->marker].unk14, D_00630F68[work->marker].unk8,
                              D_00630F68[work->marker].unkC, D_00630F68[work->marker].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                model->matrix->right = D_0058EF60;
                model->matrix->up = D_0058EF70;
                model->matrix->at = D_0058EF80;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &objScale, 0);
                n++;
            }
        }

        src = &B3D_GetModel(0x9C)->matrix->pos;
        camera = B3D_GetCamera(0x13);
        camera->texture = work->texture;
        camera->flags = 3;
        pos = &camera->matrix->pos;
        pos->x = src->x;
        pos->y = 100.0f;
        pos->z = src->z;
        camera->viewWindow.x = 2.28426f;
        camera->viewWindow.y = 1.95569f;
        func_00540CF8(0x6B9, 0x13, 0x147, 0x127, 0xA1, 0x81);
        model = B3D_GetModel(0x9B);
        model->unkE |= 1;
        B3D_ModelSetNodeBlend(0x9B, -1, 3);
        B3D_ModelSetMaterialAlpha(0x20, 0x9B, -1);
        D_00630F5C = NULL;
        work->state = 1;
        break;

    case 1:
        player = FMAP_PlayerWorkGet();
        model = B3D_GetModel(0x9C);
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        if (player->rot[1] > 0.0f) {
            angle = player->rot[1] - 3.14;
        } else {
            angle = player->rot[1] + 3.14;
        }
        sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, angle);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
        pos = &model->matrix->pos;
        pos->x = player->pos[0];
        pos->y = 0.0f;
        pos->z = player->pos[2];
        func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[work->marker].unk14, D_00630F68[work->marker].unk8,
                      D_00630F68[work->marker].unkC, D_00630F68[work->marker].unk10);
        rotY = -rotY;
        sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);

        src = &B3D_GetModel(0x9C)->matrix->pos;
        matrix = (B3dRwMatrix *)((B3dCameraParam *)B3D_GetCamera(0x13))->matrix;
        matrix->pos.x = src->x;
        matrix->pos.z = src->z;

        if (work->mapNo == 0x1E0) {
            if (player->pos[1] > 49.0423) {
                func_005481B8(0xA9, 0xA7);
            } else if (player->pos[1] > 16.0179) {
                if (!(B3D_GetModel(0xAD)->unkE & 1)) {
                    func_005481B8(0xA7, 0xA9);
                } else {
                    func_005481B8(0xA7, 0xAD);
                }
            }
        } else if (work->mapNo == 0x1E1) {
            if (player->pos[1] <= 16.0179) {
                func_005481B8(0xB0, 0xAA);
            } else {
                func_005481B8(0xAA, 0xB0);
            }
        } else if (work->mapNo == 0x1E4) {
            if (player->pos[1] <= 16.0179) {
                func_005481B8(0xA8, 0xB3);
            } else {
                func_005481B8(0xB3, 0xA8);
            }
        } else if (work->mapNo == 0x1E5) {
            if (player->pos[1] <= 16.0179) {
                func_005481B8(0xA9, 0xB4);
            } else {
                func_005481B8(0xB4, 0xA9);
            }
        } else if (work->mapNo == 0x1E6) {
            if (player->pos[1] <= -15.3945) {
                func_005481B8(0xAE, 0xA8);
            } else {
                func_005481B8(0xA8, 0xAE);
            }
        } else if (work->mapNo == 0x25F) {
            if (player->pos[1] > 49.0423) {
                func_005481B8(0xA9, 0xA7);
            } else if (player->pos[1] > 16.0179) {
                if (!(B3D_GetModel(0xAD)->unkE & 1)) {
                    func_005481B8(0xA7, 0xA9);
                } else {
                    func_005481B8(0xA7, 0xAD);
                }
            }
        } else if (work->mapNo == 0x260) {
            if (player->pos[1] <= 16.0179) {
                func_005481B8(0xB0, 0xAA);
            } else {
                func_005481B8(0xAA, 0xB0);
            }
        } else if (work->mapNo == 0x263) {
            if (player->pos[1] <= 16.0179) {
                func_005481B8(0xA8, 0xB3);
            } else {
                func_005481B8(0xB3, 0xA8);
            }
        } else if (work->mapNo == 0x264) {
            if (player->pos[1] <= 16.0179) {
                func_005481B8(0xA9, 0xB4);
            } else {
                func_005481B8(0xB4, 0xA9);
            }
        } else if (work->mapNo == 0x265) {
            if (player->pos[1] <= -15.3945) {
                func_005481B8(0xAE, 0xA8);
            } else {
                func_005481B8(0xA8, 0xAE);
            }
        }
        break;

    case 2:
        break;
    }
}
