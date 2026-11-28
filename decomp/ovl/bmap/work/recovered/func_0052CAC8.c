#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapPlayerWork { u16 unk0; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[4]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; s8 unk11; u8 pad12[0x6E]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
typedef struct FmapHitFace { u8 type; u8 unk1; u16 zokusei; s16 xMin; s16 zMin; s16 xMax; s16 zMax; f32 vtx[7]; f32 plane[4]; } FmapHitFace;
extern FmapHitFace *func_005232F0(f32 *pos, f32 *outHeight);
extern f32 func_00526790(s16 id);
extern s32 func_00532248(u16 *cond);
extern s32 FMAP_ChkID(s16 id);
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
extern s32 MEFFECT_EffectStart(u16 id);
extern void MEFFECT_SozaiRegist(s32 id);
extern s32 MEFFECT_SozaiGetStat(s32 id);
extern void sceVu0RotMatrixX(f32 m0[4][4], f32 m1[4][4], f32 rx);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
extern void sceVu0Normalize(f32 v0[4], f32 v1[4]);
extern void sceVu0MulMatrix(f32 m0[4][4], f32 m1[4][4], f32 m2[4][4]);
extern u8 D_00587F2F;
extern f32 D_00630BE0;
extern f32 D_00630BE4;
extern f32 D_00630BE8;
extern f32 D_00630BEC;
/* A map model object (shadow model, effect or particle placed on the field map). */
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[7]; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; u8 pad2C[4]; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[0xC]; s32 visible; } FmapModelObj;
/* The animation fields of a B3dModel (past the end of what game_decls.h names). */
typedef struct FmapB3dModel { u8 pad0[8]; s8 unk8; u8 pad9[5]; u16 flags; u8 pad10[4]; B3dMatrix *matrix; u8 pad18[0x10]; s16 anime; s16 animeNext; f32 unk2C; f32 unk30; f32 unk34; f32 unk38; } FmapB3dModel;
/* The work of the map effects 3 and 4 (MEFFECT work, viewed for these two effects). */
typedef struct FmapEffectWork { u8 state; u8 unk1; u8 unk2; u8 unk3; u8 pad4[4]; f32 pos[3]; s32 unk14; } FmapEffectWork;
typedef struct FmapEffectEntry { s16 id; s16 param; } FmapEffectEntry;
extern FmapEffectEntry D_00586FF8[];
extern FmapEffectEntry D_00587510[];
extern void func_0052E308(s32 *animWork);
/* code */
/* Updates a map model object: places its model/particle/effect at the object's position (wrapping on loop maps), its shadow and its animation. */
void func_0052CAC8(FmapModelObj *obj, u8 noAnim)
{
    f32 m[4][4];
    f32 rotX[4][4];
    f32 rotZ[4][4];
    f32 pos[4];
    f32 vec[4];
    B3dAlignedMatrix ltm;
    B3dV3d scale;
    f32 height;
    FmapTaskWork *work;
    FmapMapData *map;
    B3dMatrix *frameMtx;
    B3dMatrix *mtx;
    B3dV3d *v;
    FmapB3dModel *model;
    FmapEffectWork *eff;
    FmapEffectWork *smoke;
    FmapHitFace *face;
    FmapHitFace *alt;
    FmapHitFace *face2;
    f32 x;
    f32 z;
    f32 d;
    s16 i;
    u16 id;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    if (obj->type == 1) {
        return;
    }
    if (obj->type == 2) {
        B3dFrame *frame = B3D_GetParticle(obj->handle)->clump->frame;
        frameMtx = &frame->modelling;
        if (D_00587F2F & 2) {
            return;
        }
        if (obj->rot[3] <= -1.5f) {
            sceVu0UnitMatrix(m);
            sceVu0RotMatrixZ(m, m, obj->rot[2]);
            sceVu0RotMatrixX(m, m, obj->rot[0]);
            sceVu0RotMatrixY(m, m, obj->rot[1]);
            v = &frameMtx->right;
            v->x = m[0][0];
            v->y = m[0][1];
            v->z = m[0][2];
            v = &frameMtx->up;
            v->x = m[1][0];
            v->y = m[1][1];
            v->z = m[1][2];
            v = &frameMtx->at;
            v->x = m[2][0];
            v->y = m[2][1];
            v->z = m[2][2];
        } else {
            B3D_QuatConvertToMatrix(frameMtx, obj->rot[0], obj->rot[1], obj->rot[2], obj->rot[3]);
        }
        v = &frameMtx->pos;
        switch (map->unk11) {
        case 0:
            if (obj->pos[0] - FMAP_glb_player.pos[0] > D_00630BE8) {
                v->x = obj->pos[0] - D_00630BE0;
            } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_00630BE8) {
                v->x = D_00630BE0 + obj->pos[0];
            } else {
                v->x = obj->pos[0];
            }
            v->y = obj->pos[1];
            if (obj->pos[2] - FMAP_glb_player.pos[2] > D_00630BEC) {
                v->z = obj->pos[2] - D_00630BE4;
            } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_00630BEC) {
                v->z = D_00630BE4 + obj->pos[2];
            } else {
                v->z = obj->pos[2];
            }
            break;
        case 1:
            v->x = obj->pos[0];
            v->y = obj->pos[1];
            v->z = obj->pos[2];
            break;
        }
        B3D_MatrixUpdate(frameMtx);
        return;
    }

    switch ((s8)FMAP_ChkID(obj->id)) {
    case 5:
        if ((FMAP_glb_player.unk0 & 1) && obj->id >= 0x779) {
            goto common;
        }
        if (obj->handle == -2) {
            break;
        }
        if (func_00532248(obj->cond)) {
            if (obj->handle == -1) {
                id = obj->id;
                if (obj->id >= 0x779) {
                    obj->handle = -2;
                    break;
                }
                for (i = 0; D_00586FF8[i].id != -1 && D_00586FF8[i].id != (s16)id; i++) {
                }
                if ((u16)(D_00586FF8[i].param + 1) < 2) {
                    obj->handle = -2;
                    break;
                }
                switch (work->unkB6[3]) {
                case 0:
                    MEFFECT_SozaiRegist(3);
                    work->unkB6[3] = 1;
                case 1:
                    if (!MEFFECT_SozaiGetStat(3)) {
                        break;
                    }
                    work->unkB6[3] = 2;
                case 2:
                    work->unkA2[3]++;
                    obj->handle = MEFFECT_EffectStart(3);
                    eff = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
                    eff->unk1 = D_00586FF8[i].param - 1;
                    eff->unk2 = work->unk58[0];
                    eff->unk3 = 3;
                    break;
                }
            }
            if (obj->handle >= 0) {
                eff = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
                eff->pos[0] = obj->pos[0];
                eff->pos[1] = obj->pos[1];
                eff->pos[2] = obj->pos[2];
            }
        } else {
            if (obj->handle >= 0) {
                MEFFECT_EffectGetWork(obj->handle)->unk0 = 0xFE;
                for (i = 0; work->unkCA[i] != -2; i++) {
                }
                work->unkCA[i] = obj->handle;
                work->unkDE[i] = 3;
            }
            obj->handle = -1;
        }
        break;
    case 9:
        if (func_00532248(obj->cond)) {
            if (obj->handle == -1) {
                switch (work->unkB6[4]) {
                case 0:
                    MEFFECT_SozaiRegist(4);
                    work->unkB6[4] = 1;
                case 1:
                    if (!MEFFECT_SozaiGetStat(4)) {
                        break;
                    }
                    work->unkB6[4] = 2;
                case 2:
                    work->unkA2[4]++;
                    for (i = 0; D_00587510[i].id != -1 && D_00587510[i].id != obj->id; i++) {
                    }
                    obj->handle = MEFFECT_EffectStart(4);
                    smoke = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
                    smoke->unk14 = D_00587510[i].param;
                    smoke->unk1 = work->unk58[0];
                    break;
                }
                if (obj->handle == -1) {
                    break;
                }
            }
            smoke = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
            smoke->pos[0] = obj->pos[0];
            smoke->pos[1] = obj->pos[1];
            smoke->pos[2] = obj->pos[2];
        } else {
            if (obj->handle != -1) {
                MEFFECT_EffectGetWork(obj->handle)->unk0 = 0xFE;
            }
            for (i = 0; work->unkCA[i] != -2; i++) {
            }
            work->unkCA[i] = obj->handle;
            work->unkDE[i] = 4;
            obj->handle = -1;
        }
        break;
    case 1:
        if (work->flags & 8) {
            break;
        }
    case -1:
    case 10:
    default:
    common:
        if (obj->visible == 0) {
            break;
        }
        if (obj->kage != -1) {
            FmapB3dModel *kage = (FmapB3dModel *)B3D_GetModel(obj->kage & 0x7FFF);

            if (obj->handle != -1 && !(obj->kage & 0x8000) && func_00532248(obj->cond)
                && (B3D_GetModel(obj->handle)->unkE & 1)) {
                if (obj->node != -1) {
                    B3D_ModelGetLTM(obj->handle, obj->node & 0x3FFF, &ltm);
                    kage->matrix->pos.x = ltm.m.pos.x;
                    kage->matrix->pos.z = ltm.m.pos.z;
                    height = ltm.m.pos.y;
                    if (obj->node & 0x8000) {
                        kage->matrix->pos.y = obj->pos[1];
                        kage->matrix->pos.y += obj->yOfs;
                    } else {
                        kage->matrix->pos.y = height;
                    }
                } else {
                    kage->matrix->pos.x = obj->pos[0];
                    kage->matrix->pos.z = obj->pos[2];
                    height = obj->pos[1];
                }
                if (map->unk11 == 0) {
                    while (kage->matrix->pos.x - obj->pos[0] > D_00630BE0) {
                        kage->matrix->pos.x -= D_00630BE0;
                    }
                    while (kage->matrix->pos.x - obj->pos[0] < -D_00630BE0) {
                        kage->matrix->pos.x += D_00630BE0;
                    }
                    while (kage->matrix->pos.z - obj->pos[2] > D_00630BE4) {
                        kage->matrix->pos.z -= D_00630BE4;
                    }
                    while (kage->matrix->pos.z - obj->pos[2] < -D_00630BE4) {
                        kage->matrix->pos.z += D_00630BE4;
                    }
                }
                sceVu0UnitMatrix(m);
                if (obj->node == -1 || !(obj->node & 0x4000)) {
                    pos[0] = kage->matrix->pos.x;
                    pos[1] = height;
                    alt = NULL;
                    pos[2] = kage->matrix->pos.z;
                    face = func_005232F0(pos, &height);
                    if (face == NULL) {
                        pos[0] = obj->pos[0];
                        pos[1] = obj->pos[1];
                        pos[2] = obj->pos[2];
                        face = alt = func_005232F0(pos, &height);
                        if (face == NULL) {
                            goto noFloor;
                        }
                    }
                    if (height - obj->pos[1] > 1.0) {
                        alt = NULL;
                        face = NULL;
                    }
                    if (face != NULL) {
                        kage->matrix->pos.y = height;
                        kage->matrix->pos.y += obj->yOfs;
                    }
                noFloor:
                    x = kage->matrix->pos.x - obj->pos[0];
                    z = kage->matrix->pos.y - obj->pos[2];
                    if (x * x + z * z < 0.1 * 0.1) {
                        if (alt == NULL) {
                            pos[0] = obj->pos[0];
                            pos[1] = obj->pos[1];
                            pos[2] = obj->pos[2];
                            face2 = func_005232F0(pos, NULL);
                            if (face2 != NULL) {
                                face = face2;
                            }
                        } else {
                            face = alt;
                        }
                    }
                    if (face != NULL) {
                        pos[0] = face->plane[0];
                        pos[1] = face->plane[1];
                        pos[2] = face->plane[2];
                        sceVu0UnitMatrix(rotX);
                        sceVu0UnitMatrix(rotZ);
                        if (pos[0] != 0.0 || pos[1] != 0.0) {
                            vec[0] = pos[0];
                            vec[1] = pos[1];
                            vec[3] = 1.0f;
                            vec[2] = 0.0f;
                            sceVu0Normalize(vec, vec);
                            rotZ[0][1] = vec[0];
                            rotZ[1][1] = rotZ[0][0] = vec[1];
                            rotZ[1][0] = -vec[0];
                            sceVu0ApplyMatrix(pos, rotZ, pos);
                        }
                        if (pos[1] != 0.0 || pos[2] != 0.0) {
                            vec[1] = pos[1];
                            vec[2] = pos[2];
                            vec[3] = 1.0f;
                            vec[0] = 0.0f;
                            sceVu0Normalize(vec, vec);
                            rotX[2][1] = vec[2];
                            rotX[2][2] = rotX[1][1] = vec[1];
                            rotX[1][2] = -vec[2];
                        }
                        sceVu0MulMatrix(m, rotZ, rotX);
                    }
                }
                kage->matrix->right.x = m[0][0];
                kage->matrix->right.y = m[1][0];
                kage->matrix->right.z = m[2][0];
                kage->matrix->up.x = m[0][1];
                kage->matrix->up.y = m[1][1];
                kage->matrix->up.z = m[2][1];
                kage->matrix->at.x = m[0][2];
                kage->matrix->at.y = m[1][2];
                kage->matrix->at.z = m[2][2];
                B3D_MatrixUpdate(kage->matrix);
                if (FMAP_ChkID(obj->id) == 10) {
                    scale.y = 1.0f;
                    scale.x = scale.z = (38.0f - (obj->pos[1] - kage->matrix->pos.y)) / 38.0f;
                    B3D_ScaleObject(kage->matrix, &scale, 0);
                }
                if (map->unk11 == 0) {
                    if (obj->pos[0] - FMAP_glb_player.pos[0] > D_00630BE8) {
                        kage->matrix->pos.x = kage->matrix->pos.x - D_00630BE0;
                    } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_00630BE8) {
                        kage->matrix->pos.x = kage->matrix->pos.x + D_00630BE0;
                    }
                    if (obj->pos[2] - FMAP_glb_player.pos[2] > D_00630BEC) {
                        kage->matrix->pos.z = kage->matrix->pos.z - D_00630BE4;
                    } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_00630BEC) {
                        kage->matrix->pos.z = kage->matrix->pos.z + D_00630BE4;
                    }
                }
                B3D_MatrixUpdate(kage->matrix);
                d = (kage->matrix->pos.y - obj->yOfs) - obj->pos[1];
                if (d < 0.0f) {
                    d = -d;
                }
                if (d < 30.0f) {
                    B3D_ModelSetNodeZMask(obj->kage, -1, 1);
                } else {
                    B3D_ModelSetNodeZMask(obj->kage, -1, 3);
                }
                d = kage->matrix->pos.y - obj->yOfs;
                if (obj->pos[1] - d > -2.0) {
                    kage->flags |= 1;
                } else {
                    kage->flags &= ~1;
                }
            } else {
                kage->flags &= ~1;
            }
        }
        if (D_00587F2F & 2) {
            if (!(noAnim & 1) && obj->handle != -1
                && ((u16)obj->id - 0x491 < 10U || (u16)obj->id - 0x469 < 11U)) {
                model = (FmapB3dModel *)B3D_GetModel(obj->handle);
                func_0052E308(&obj->animWork);
                if (obj->anime != -1 && obj->animeNext != -1) {
                    model->flags |= 2;
                    model->anime = obj->anime & 0x7FFF;
                    model->animeNext = obj->animeNext & 0x7FFF;
                    model->unk2C = obj->animeTime;
                    model->unk30 = obj->animeEnd;
                    model->unk34 = obj->animeLen / obj->animeDiv;
                    model->unk38 = 1.0f;
                } else if (obj->anime != -1 && obj->anime != obj->animeNext) {
                    model->flags |= 2;
                    model->anime = obj->anime & 0x7FFF;
                    model->animeNext = -1;
                    model->unk2C = 0.0f;
                    model->unk30 = B3D_GetAnimationDuration(model->anime);
                    model->unk34 = obj->animeTime;
                    model->unk38 = 1.0f;
                } else if (obj->animeNext != -1) {
                    model->flags |= 2;
                    model->anime = obj->animeNext & 0x7FFF;
                    model->animeNext = -1;
                    model->unk2C = 0.0f;
                    model->unk30 = B3D_GetAnimationDuration(model->anime);
                    model->unk34 = obj->animeEnd;
                    model->unk38 = 1.0f;
                } else {
                    model->animeNext = model->anime = -1;
                }
            }
        } else {
            model = (FmapB3dModel *)B3D_GetModel(obj->handle);
            if (func_00532248(obj->cond)) {
                if (!(noAnim & 1)) {
                    func_0052E308(&obj->animWork);
                }
                if (obj->rot[3] <= -1.5f) {
                    sceVu0UnitMatrix(m);
                    sceVu0RotMatrixZ(m, m, obj->rot[2]);
                    sceVu0RotMatrixX(m, m, obj->rot[0]);
                    sceVu0RotMatrixY(m, m, obj->rot[1]);
                    v = &model->matrix->right;
                    v->x = m[0][0];
                    v->y = m[0][1];
                    v->z = m[0][2];
                    v = &model->matrix->up;
                    v->x = m[1][0];
                    v->y = m[1][1];
                    v->z = m[1][2];
                    v = &model->matrix->at;
                    v->x = m[2][0];
                    v->y = m[2][1];
                    v->z = m[2][2];
                } else {
                    B3D_QuatConvertToMatrix(model->matrix, obj->rot[0], obj->rot[1], obj->rot[2], obj->rot[3]);
                }
                mtx = model->matrix;
                v = &mtx->pos;
                switch (map->unk11) {
                case 0:
                    if (model->unk8 == work->unk58[0]) {
                        if (obj->pos[0] - FMAP_glb_player.pos[0] > D_00630BE8) {
                            v->x = obj->pos[0] - D_00630BE0;
                        } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_00630BE8) {
                            v->x = D_00630BE0 + obj->pos[0];
                        } else {
                            v->x = obj->pos[0];
                        }
                        v->y = obj->pos[1];
                        switch (obj->id) {
                        case 0x2E4:
                        case 0x2E5:
                            v->y += func_00526790(obj->id);
                            break;
                        }
                        if (obj->pos[2] - FMAP_glb_player.pos[2] > D_00630BEC) {
                            v->z = obj->pos[2] - D_00630BE4;
                        } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_00630BEC) {
                            v->z = D_00630BE4 + obj->pos[2];
                        } else {
                            v->z = obj->pos[2];
                        }
                    } else {
                        v->x = obj->pos[0];
                        v->y = obj->pos[1];
                        v->z = obj->pos[2];
                    }
                    break;
                case 1:
                    v->x = obj->pos[0];
                    v->y = obj->pos[1];
                    v->z = obj->pos[2];
                    break;
                }
                B3D_MatrixUpdate(model->matrix);
                if (obj->anime != -1 && obj->animeNext != -1) {
                    model->flags |= 2;
                    model->anime = obj->anime & 0x7FFF;
                    model->animeNext = obj->animeNext & 0x7FFF;
                    model->unk2C = obj->animeTime;
                    model->unk30 = obj->animeEnd;
                    model->unk34 = obj->animeLen / obj->animeDiv;
                    model->unk38 = 1.0f;
                } else if (obj->anime != -1 && obj->anime != obj->animeNext) {
                    model->flags |= 2;
                    model->anime = obj->anime & 0x7FFF;
                    model->animeNext = -1;
                    model->unk2C = 0.0f;
                    model->unk30 = B3D_GetAnimationDuration(model->anime);
                    model->unk34 = obj->animeTime;
                    model->unk38 = 1.0f;
                } else if (obj->animeNext != -1) {
                    model->flags |= 2;
                    model->anime = obj->animeNext & 0x7FFF;
                    model->animeNext = -1;
                    model->unk2C = 0.0f;
                    model->unk30 = B3D_GetAnimationDuration(model->anime);
                    model->unk34 = obj->animeEnd;
                    model->unk38 = 1.0f;
                } else {
                    model->animeNext = model->anime = -1;
                }
                model->flags |= 1;
            } else {
                model->flags &= ~1;
            }
        }
        break;
    }
}
