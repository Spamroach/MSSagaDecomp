#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BigDGMapWork { u8 state; s8 jotai; u8 pad2[2]; s32 unk4; s32 unk8; s32 texture; f32 xMin; f32 xMax; u8 pad18[4]; f32 zMin; f32 zMax; s16 mapNo; s16 floor; s16 unk28; s8 readId; s8 unk2B; } BigDGMapWork;
typedef struct BmapDgMarker { f32 unk0; f32 unk4; f32 unk8; f32 unkC; f32 unk10; f32 unk14; } BmapDgMarker;
typedef struct BmapDgGrid { f32 x0; f32 z0; s16 countX; s16 countZ; } BmapDgGrid;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
typedef struct BmapDgObject { s32 mapNo; f32 x; f32 z; } BmapDgObject;
typedef struct BmapDgDoor { s32 mapNo; f32 x; f32 z; f32 quat[4]; } BmapDgDoor;
typedef struct BmapDgDoorPair { BmapDgDoor door[2]; } BmapDgDoorPair;
typedef struct BmapDgCamArea { f32 xMin; f32 xMax; f32 zMin; f32 zMax; f32 xNear; f32 zNear; f32 yMin; f32 yMax; } BmapDgCamArea;
extern FmapPlayerWork *FMAP_PlayerWorkGet(void);
extern s32 FMAP_GetPlayerIriguchiPosition(s16 id, f32 *x, f32 *y, f32 *z);
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
extern void GM_EndDGMap(void);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
extern void func_00540CF8(s32 id, u8 layer, s16 x, s16 y, s16 width, s16 height);
extern void func_00540E20(f32 *rotX, f32 *rotY, f32 *rotZ, f32 w, f32 x, f32 y, f32 z);
extern void func_00541390(s32 arg0);
extern void func_005415A0(void);
extern void func_00547440(s16 floor);
extern void func_00547518(f32 *src, s16 floor, s16 mapNo);
extern void func_00547EC8(s16 floor);
extern B3dV3d D_0058EF60;
extern B3dV3d D_0058EF70;
extern B3dV3d D_0058EF80;
extern s32 D_0058F328[][36];
extern BmapDgCamArea D_00590D98[];
extern BmapDgGrid D_00591378[];
extern BmapDgDoorPair D_00591B38[];
extern BmapDgDoorPair D_00592580[];
extern BmapDgObject D_00593140[];
extern B3dV3d D_00593368;
extern BmapDgMarker D_00630F68[36];
extern s32 D_006312CC;
/* code */
/* Task of the big dungeon map window: loads the floor, places the room, door, object and player markers, then runs the zoom/scroll/close states. */
void func_00543588(Task *task)
{
    B3dV3d gridFarX = { 2.0f, 1.0f, 5.0f };
    B3dV3d gridMidX = { 1.0f, 1.0f, 5.0f };
    B3dV3d gridNearX = { 0.5f, 1.0f, 5.0f };
    B3dV3d gridFarZ = { 5.0f, 1.0f, 2.0f };
    B3dV3d gridMidZ = { 5.0f, 1.0f, 1.0f };
    B3dV3d gridNearZ = { 5.0f, 1.0f, 0.5f };
    s16 fmapNo;
    s16 areaNo;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    f32 entX;
    f32 entY;
    f32 entZ;
    BigDGMapWork *work;
    FmapPlayerWork *player;
    B3dCameraParam *camera;
    B3dModel *model;
    B3dV3d *pos;
    B3dV3d *src;
    f32 height;
    f32 step;
    f32 rate;
    f32 angle;
    s32 handle;
    s32 fifo;
    s32 ret;
    s32 count;
    s32 i;
    s32 j;

    work = (BigDGMapWork *)task->state;
    switch (work->state) {
    case 0:
        work->readId = _DISC_RegistReadFile(work->unk4, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 1;
        }
        break;
    case 1:
        ret = DISC_ReadEndChk(work->readId);
        if (ret != 1) {
            break;
        }
        GM_EndDGMap();
        fifo = FIFO_GetHandle(DISC_GetFifoId(work->unk4));
        FIFO_LockMemory(fifo);
        func_00547518(FIFO_GetAddress(fifo), work->floor, work->mapNo);
        FIFO_UnLockMemory(fifo);
        FIFO_OpenMemory(fifo);
        work->unk2B = ret;
        work->state = 2;
    case 2:
        work->texture = B3D_MakeSubRaster(5, 5, 0x1F6, 0x1B6, 0xAF);
        D_00593368.x = 1.0f;
        D_00593368.y = 1.0f;
        D_00593368.z = 1.0f;
        work->xMin = D_00590D98[work->floor].xMin;
        work->xMax = D_00590D98[work->floor].xMax;
        work->zMin = D_00590D98[work->floor].zMin;
        work->zMax = D_00590D98[work->floor].zMax;
        player = FMAP_PlayerWorkGet();

        /* rooms already visited */
        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            FMAP_getMapAreaNo(D_0058F328[work->floor][i], &fmapNo, &areaNo, NULL);
            fmapNo--;
            areaNo--;
            /* visited-area bits of the save data (three words per field map at 0x01FFFB34) */
            if ((*(s32 *)(0x01FFFB34 + (areaNo / 32) * 4 + fmapNo * 12) >> areaNo) & 1) {
                handle = i + 0xAC;
                model = B3D_GetModel(handle);
                model->unkE |= 1;
                B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00630F68[i].unk8, D_00630F68[i].unkC,
                                        D_00630F68[i].unk10, D_00630F68[i].unk14);
                pos = &model->matrix->pos;
                pos->x = D_00630F68[i].unk0;
                pos->y = 0.0f;
                pos->z = D_00630F68[i].unk4;
                B3D_ModelSetNodeZMask(handle, -1, 3);
                B3D_ModelSetNodeBlend(handle, -1, 3);
                B3D_ModelSetMaterialAlpha(0x50, handle, -1);
            }
        }

        /* player marker */
        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            if (D_0058F328[work->floor][i] == work->mapNo) {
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
                pos->x += D_00630F68[i].unk0;
                pos->z += D_00630F68[i].unk4;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                break;
            }
        }

        /* map camera: centred on the player, zoomed in to the starting height */
        camera = B3D_GetCamera(0x13);
        camera->texture = work->texture;
        camera->flags |= 7;
        src = &B3D_GetModel(0x9C)->matrix->pos;
        pos = &camera->matrix->pos;
        pos->x = src->x;
        if (pos->x < work->xMin) {
            pos->x = work->xMin;
        } else if (pos->x > work->xMax) {
            pos->x = work->xMax;
        }
        step = (D_00590D98[work->floor].yMax - D_00590D98[work->floor].yMin) * 0.25f;
        pos->y = D_00590D98[work->floor].yMin;
        pos->z = src->z;
        if (pos->z < work->zMin) {
            pos->z = work->zMin;
        } else if (pos->z > work->zMax) {
            pos->z = work->zMax;
        }
        while (pos->y < D_00590D98[work->floor].yMax - step) {
            pos->y += 5.0f;
            if (pos->y > D_00590D98[work->floor].yMax) {
                pos->y = D_00590D98[work->floor].yMax;
            } else {
                D_00593368.x += 0.1;
                D_00593368.z += 0.1;
            }
            if (pos->y == D_00590D98[work->floor].yMax) {
                work->xMin = D_00590D98[work->floor].xNear;
                work->xMax = D_00590D98[work->floor].xNear;
                work->zMin = D_00590D98[work->floor].zNear;
                work->zMax = D_00590D98[work->floor].zNear;
            } else {
                rate = (pos->y - D_00590D98[work->floor].yMin) /
                       (D_00590D98[work->floor].yMax - D_00590D98[work->floor].yMin) * 100.0f;
                work->xMin = D_00590D98[work->floor].xMin +
                             (D_00590D98[work->floor].xNear - D_00590D98[work->floor].xMin) * rate / 100.0f;
                work->xMax = D_00590D98[work->floor].xMax -
                             (D_00590D98[work->floor].xMax - D_00590D98[work->floor].xNear) * rate / 100.0f;
                work->zMin = D_00590D98[work->floor].zMin +
                             (D_00590D98[work->floor].zNear - D_00590D98[work->floor].zMin) * rate / 100.0f;
                work->zMax = D_00590D98[work->floor].zMax -
                             (D_00590D98[work->floor].zMax - D_00590D98[work->floor].zNear) * rate / 100.0f;
            }
            if (pos->x < work->xMin) {
                pos->x = work->xMin;
            } else if (pos->x > work->xMax) {
                pos->x = work->xMax;
            }
            if (pos->z < work->zMin) {
                pos->z = work->zMin;
            } else if (pos->z > work->zMax) {
                pos->z = work->zMax;
            }
        }
        camera->viewWindow.x = tan(170.0 * 3.1415927f / 180.0 * 0.5);
        camera->viewWindow.y = camera->viewWindow.x / 1.3333334f;
        B3D_ScaleObject((B3dMatrix *)B3D_GetModel(0x9C)->matrix, &D_00593368, 0);
        for (i = 0; i < 2; i++) {
            camera = B3D_GetCamera(i + 0x14);
            camera->texture = work->texture;
            camera->flags |= 3;
        }
        func_00540CF8(0x6B9, 0x13, 0, 0, 0x200, 0x1C0);
        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0x4E);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x4E, -1, 3);
            B3D_ModelSetMaterialAlpha(0xFA, i + 0x4E, -1);
        }

        /* grid lines */
        for (i = 0; i < D_00591378[work->floor].countX; i++) {
            model = B3D_GetModel(i + 0x50);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x50, -1, 3);
            B3D_ModelSetMaterialAlpha(0x20, i + 0x50, -1);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearX, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidX, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarX, 0);
            }
        }
        for (i = 0; i < D_00591378[work->floor].countZ; i++) {
            model = B3D_GetModel(i + 0x7D);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x7D, -1, 3);
            B3D_ModelSetMaterialAlpha(0x20, i + 0x7D, -1);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearX, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidX, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarX, 0);
            }
        }
        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0x9E);
            B3D_ModelSetMaterialAlpha(0x80, i + 0x9E, -1);
        }

        /* doors of the visited rooms */
        if (D_00591B38[work->floor].door[0].mapNo != -1) {
            for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
                if (D_0058F328[work->floor][i] == D_00591B38[work->floor].door[0].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0x9E);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00591B38[work->floor].door[0].quat[0], D_00591B38[work->floor].door[0].quat[1],
                                                D_00591B38[work->floor].door[0].quat[2], D_00591B38[work->floor].door[0].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00591B38[work->floor].door[0].x;
                        pos->y = 0.0f;
                        pos->z = D_00591B38[work->floor].door[0].z;
                    }
                    break;
                }
            }
        }
        if (D_00591B38[work->floor].door[1].mapNo != -1) {
            for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
                if (D_0058F328[work->floor][i] == D_00591B38[work->floor].door[1].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0x9F);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00591B38[work->floor].door[1].quat[0], D_00591B38[work->floor].door[1].quat[1],
                                                D_00591B38[work->floor].door[1].quat[2], D_00591B38[work->floor].door[1].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00591B38[work->floor].door[1].x;
                        pos->y = 0.0f;
                        pos->z = D_00591B38[work->floor].door[1].z;
                    }
                    break;
                }
            }
        }

        /* stairs of the visited rooms */
        if (D_00592580[work->floor].door[0].mapNo != -1) {
            for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
                if (D_0058F328[work->floor][i] == D_00592580[work->floor].door[0].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0xA5);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00592580[work->floor].door[0].quat[0], D_00592580[work->floor].door[0].quat[1],
                                                D_00592580[work->floor].door[0].quat[2], D_00592580[work->floor].door[0].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00592580[work->floor].door[0].x;
                        pos->y = 0.0f;
                        pos->z = D_00592580[work->floor].door[0].z;
                        B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
                    }
                    break;
                }
            }
        }
        if (D_00592580[work->floor].door[1].mapNo != -1) {
            for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
                if (D_0058F328[work->floor][i] == D_00592580[work->floor].door[1].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0xA6);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00592580[work->floor].door[1].quat[0], D_00592580[work->floor].door[1].quat[1],
                                                D_00592580[work->floor].door[1].quat[2], D_00592580[work->floor].door[1].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00592580[work->floor].door[1].x;
                        pos->y = 0.0f;
                        pos->z = D_00592580[work->floor].door[1].z;
                        B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
                    }
                    break;
                }
            }
        }

        /* objects in the visited rooms */
        count = 0;
        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            for (j = 0; D_00593140[j].mapNo != -1; j++) {
                if (D_0058F328[work->floor][i] == D_00593140[j].mapNo && (B3D_GetModel(i + 0xAC)->unkE & 1)) {
                    model = B3D_GetModel(count + 0xA0);
                    count++;
                    model->unkE |= 1;
                    pos = &model->matrix->pos;
                    pos->x = D_00593140[j].x;
                    pos->y = 0.0f;
                    pos->z = D_00593140[j].z;
                    func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[i].unk14, D_00630F68[i].unk8, D_00630F68[i].unkC,
                                  D_00630F68[i].unk10);
                    rotY = -rotY;
                    sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                    pos->x += D_00630F68[i].unk0;
                    pos->z += D_00630F68[i].unk4;
                    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                    model->matrix->right = D_0058EF60;
                    model->matrix->up = D_0058EF70;
                    model->matrix->at = D_0058EF80;
                    B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
                }
            }
        }

        /* entrance marker */
        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            if (D_0058F328[work->floor][i] == work->mapNo) {
                model = B3D_GetModel(0x9D);
                model->unkE |= 1;
                if (D_006312CC == 0x305C || D_006312CC == 0x305E) {
                    if (D_00592580[work->floor].door[0].mapNo == work->mapNo) {
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00592580[work->floor].door[0].quat[0], D_00592580[work->floor].door[0].quat[1],
                                                D_00592580[work->floor].door[0].quat[2], D_00592580[work->floor].door[0].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00592580[work->floor].door[0].x;
                        pos->y = 0.0f;
                        pos->z = D_00592580[work->floor].door[0].z;
                    } else {
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00592580[work->floor].door[1].quat[0], D_00592580[work->floor].door[1].quat[1],
                                                D_00592580[work->floor].door[1].quat[2], D_00592580[work->floor].door[1].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00592580[work->floor].door[1].x;
                        pos->y = 0.0f;
                        pos->z = D_00592580[work->floor].door[1].z;
                    }
                } else {
                    FMAP_GetPlayerIriguchiPosition(D_006312CC, &entX, &entY, &entZ);
                    pos = &model->matrix->pos;
                    pos->x = entX;
                    pos->y = 0.0f;
                    pos->z = entZ;
                    func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[i].unk14, D_00630F68[i].unk8, D_00630F68[i].unkC,
                                  D_00630F68[i].unk10);
                    rotY = -rotY;
                    sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                    pos->x += D_00630F68[i].unk0;
                    pos->z += D_00630F68[i].unk4;
                    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                }
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
                break;
            }
        }

        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0x4A);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x4A, -1, 0);
            B3D_ModelSetMaterialAlpha(0xFF, i + 0x4A, -1);
        }
        for (i = 0; i < 3; i++) {
            if (B3D_GetModel(i + 0xA0)->unkE & 1) {
                model = B3D_GetModel(0x4C);
                model->unkE |= 1;
                B3D_ModelSetNodeBlend(i + 0x4E, -1, 3);
                B3D_ModelSetMaterialAlpha(0xFA, i + 0x4E, -1);
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            if (B3D_GetModel(i + 0xA5)->unkE & 1) {
                model = B3D_GetModel(0x4D);
                model->unkE |= 1;
                break;
            }
        }
        func_00541390(1);
        work->jotai = 1;
        work->state = 3;
        break;
    case 3:
        func_00547440(work->floor);
        for (i = 0; i < D_00591378[work->floor].countX; i++) {
            model = B3D_GetModel(i + 0x50);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            height = ((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos.y;
            if (height < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearX, 0);
            } else if (height < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidX, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarX, 0);
            }
        }
        for (i = 0; i < D_00591378[work->floor].countZ; i++) {
            model = B3D_GetModel(i + 0x7D);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            height = ((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos.y;
            if (height < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearZ, 0);
            } else if (height < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidZ, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarZ, 0);
            }
        }
        if (func_00541558() == 1) {
            func_005415A0();
            work->state = 4;
        }
        break;
    case 4:
        func_00547440(work->floor);
        if (work->jotai == 2) {
            work->state = 5;
        }
        break;
    case 5:
        if (sys_padTrig[0] & 0x20) {
            func_00547440(work->floor);
            func_00541390(0);
            if ((s8)work->unk2B == 1) {
                work->state = 6;
            } else {
                work->state = 7;
            }
            break;
        }
        pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;

        /* scroll */
        if (sys_pad[0] & 0x1000) {
            if (pos->y < 100.0f) {
                pos->z -= 30.0f;
            } else if (pos->y < 200.0f) {
                pos->z -= 20.0f;
            } else {
                pos->z -= 10.0f;
            }
            if (pos->z < work->zMin) {
                pos->z = work->zMin;
            }
        } else if (sys_pad[0] & 0x4000) {
            if (pos->y < 100.0f) {
                pos->z += 30.0f;
            } else if (pos->y < 200.0f) {
                pos->z += 20.0f;
            } else {
                pos->z += 10.0f;
            }
            if (pos->z > work->zMax) {
                pos->z = work->zMax;
            }
        }
        if (sys_pad[0] & 0x8000) {
            if (pos->y < 100.0f) {
                pos->x -= 30.0f;
            } else if (pos->y < 200.0f) {
                pos->x -= 20.0f;
            } else {
                pos->x -= 10.0f;
            }
            if (pos->x < work->xMin) {
                pos->x = work->xMin;
            }
        } else if (sys_pad[0] & 0x2000) {
            if (pos->y < 100.0f) {
                pos->x += 30.0f;
            } else if (pos->y < 200.0f) {
                pos->x += 20.0f;
            } else {
                pos->x += 10.0f;
            }
            if (pos->x > work->xMax) {
                pos->x = work->xMax;
            }
        }

        /* zoom */
        if (sys_pad[0] & 8) {
            pos->y -= 5.0f;
            if (pos->y < D_00590D98[work->floor].yMin) {
                pos->y = D_00590D98[work->floor].yMin;
            } else {
                D_00593368.x -= 0.1;
                D_00593368.z -= 0.1;
            }
            if (pos->y == D_00590D98[work->floor].yMin) {
                work->xMin = D_00590D98[work->floor].xMin;
                work->xMax = D_00590D98[work->floor].xMax;
                work->zMin = D_00590D98[work->floor].zMin;
                work->zMax = D_00590D98[work->floor].zMax;
            } else {
                rate = (pos->y - D_00590D98[work->floor].yMin) /
                       (D_00590D98[work->floor].yMax - D_00590D98[work->floor].yMin) * 100.0f;
                work->xMin = D_00590D98[work->floor].xMin +
                             (D_00590D98[work->floor].xNear - D_00590D98[work->floor].xMin) * rate / 100.0f;
                work->xMax = D_00590D98[work->floor].xMax -
                             (D_00590D98[work->floor].xMax - D_00590D98[work->floor].xNear) * rate / 100.0f;
                work->zMin = D_00590D98[work->floor].zMin +
                             (D_00590D98[work->floor].zNear - D_00590D98[work->floor].zMin) * rate / 100.0f;
                work->zMax = D_00590D98[work->floor].zMax -
                             (D_00590D98[work->floor].zMax - D_00590D98[work->floor].zNear) * rate / 100.0f;
            }
            if (pos->x < work->xMin) {
                pos->x = work->xMin;
            } else if (pos->x > work->xMax) {
                pos->x = work->xMax;
            }
            if (pos->z < work->zMin) {
                pos->z = work->zMin;
            } else if (pos->z > work->zMax) {
                pos->z = work->zMax;
            }
        } else if (sys_pad[0] & 4) {
            pos->y += 5.0f;
            if (pos->y > D_00590D98[work->floor].yMax) {
                pos->y = D_00590D98[work->floor].yMax;
            } else {
                D_00593368.x += 0.1;
                D_00593368.z += 0.1;
            }
            if (pos->y == D_00590D98[work->floor].yMax) {
                work->xMin = D_00590D98[work->floor].xNear;
                work->xMax = D_00590D98[work->floor].xNear;
                work->zMin = D_00590D98[work->floor].zNear;
                work->zMax = D_00590D98[work->floor].zNear;
            } else {
                rate = (pos->y - D_00590D98[work->floor].yMin) /
                       (D_00590D98[work->floor].yMax - D_00590D98[work->floor].yMin) * 100.0f;
                work->xMin = D_00590D98[work->floor].xMin +
                             (D_00590D98[work->floor].xNear - D_00590D98[work->floor].xMin) * rate / 100.0f;
                work->xMax = D_00590D98[work->floor].xMax -
                             (D_00590D98[work->floor].xMax - D_00590D98[work->floor].xNear) * rate / 100.0f;
                work->zMin = D_00590D98[work->floor].zMin +
                             (D_00590D98[work->floor].zNear - D_00590D98[work->floor].zMin) * rate / 100.0f;
                work->zMax = D_00590D98[work->floor].zMax -
                             (D_00590D98[work->floor].zMax - D_00590D98[work->floor].zNear) * rate / 100.0f;
            }
            if (pos->x < work->xMin) {
                pos->x = work->xMin;
            } else if (pos->x > work->xMax) {
                pos->x = work->xMax;
            }
            if (pos->z < work->zMin) {
                pos->z = work->zMin;
            } else if (pos->z > work->zMax) {
                pos->z = work->zMax;
            }
        }

        for (i = 0; i < D_00591378[work->floor].countX; i++) {
            model = B3D_GetModel(i + 0x50);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearX, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidX, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarX, 0);
            }
        }
        for (i = 0; i < D_00591378[work->floor].countZ; i++) {
            model = B3D_GetModel(i + 0x7D);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearZ, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidZ, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarZ, 0);
            }
        }

        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            if (D_0058F328[work->floor][i] == work->mapNo) {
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
                func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[i].unk14, D_00630F68[i].unk8, D_00630F68[i].unkC,
                              D_00630F68[i].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                pos->x += D_00630F68[i].unk0;
                pos->z += D_00630F68[i].unk4;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
                break;
            }
        }
        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0xA5);
            if (model->unkE & 1) {
                model->matrix->right = D_0058EF60;
                model->matrix->up = D_0058EF70;
                model->matrix->at = D_0058EF80;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
            }
        }
        for (i = 0; i < 3; i++) {
            model = B3D_GetModel(i + 0xA0);
            if (model->unkE & 1) {
                model->matrix->right = D_0058EF60;
                model->matrix->up = D_0058EF70;
                model->matrix->at = D_0058EF80;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
            }
        }
        model = B3D_GetModel(0x9D);
        model->matrix->right = D_0058EF60;
        model->matrix->up = D_0058EF70;
        model->matrix->at = D_0058EF80;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);

        /* scrolling background */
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
        func_00547440(work->floor);
        break;
    case 6:
        func_00547440(work->floor);
        work->readId = _DISC_RegistReadFile(work->unk8, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 7;
        }
        break;
    case 7:
        func_00547440(work->floor);
        if (func_00541558() == 1) {
            if ((s8)work->unk2B == 1) {
                func_00547EC8(work->floor);
                work->state = 8;
            } else {
                work->jotai = 4;
                work->state = 9;
            }
        }
        break;
    case 8:
        if (DISC_ReadEndChk(work->readId) == 1) {
            work->floor = work->unk28;
            fifo = FIFO_GetHandle(DISC_GetFifoId(work->unk8));
            FIFO_LockMemory(fifo);
            func_00547518(FIFO_GetAddress(fifo), work->floor, work->mapNo);
            FIFO_UnLockMemory(fifo);
            FIFO_OpenMemory(fifo);
            work->jotai = 4;
            work->state = 9;
        }
        break;
    case 9:
        func_00547440(work->floor);
        break;
    }
}
