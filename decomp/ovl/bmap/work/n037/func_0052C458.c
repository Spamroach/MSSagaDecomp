#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[3]; s16 animNo; s16 animHandle; s16 texNo; s16 texHandle; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; s16 animeInit; s16 mdlTexNo; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[4]; s32 animSize; s32 texSize; s32 visible; } FmapModelObj;
typedef struct FmapAnimBlend { u16 flags; s16 cur; s16 curSub; s16 next; s16 nextSub; s16 curExt; s16 nextExt; u8 padE[2]; f32 curTime; f32 curSpeed; f32 nextTime; f32 nextSpeed; f32 blendTime; f32 blend; s32 unk28; } FmapAnimBlend;
typedef struct FmapKageEntry { s16 id; s16 type; u16 node; } FmapKageEntry;
typedef struct FmapB3dModelAnim { u8 pad0[0x2C]; f32 time; f32 unk30; f32 unk34; f32 speed; } FmapB3dModelAnim;
typedef struct FmapB3dParticleAnim { u8 pad0[0x20]; f32 unk20; f32 unk24; f32 unk28; f32 speed; } FmapB3dParticleAnim;
extern FmapKageEntry D_005875E8[];
extern s32 FMAP_ChkID(s16 id);
extern s16 FMAP_AnHandleSerch(s16 anim);
extern s16 FMAP_TxHandleSerch(s16 tex);
extern s32 FMAP_MlHandleSerch(s16 mdl);
extern s32 FMAP_B3D_SetAnimation(u8 *data, s32 handle);
extern s32 func_00533588(u8 *data, s32 handle);
extern s32 func_005333A0(u8 *data, s16 tex, s32 handle);
extern s32 func_005330B0(u8 *data, s16 tex, s32 handle);
extern s32 func_005331F0(s32 src, s32 handle);
extern s32 func_0052E820(FmapAnimBlend *anim, s16 id, s32 mode, f32 speed, f32 blendTime);
extern void sceVu0RotMatrixX(f32 m0[4][4], f32 m1[4][4], f32 rx);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
/* code */
/* Sets up a map model object from its data block (animation, textures, then the model, particle or scene) and attaches its shadow model. */
void func_0052C458(FmapModelObj *obj, u8 *data)
{
    FmapTaskWork *work;
    s16 no;
    s16 tex;
    s32 kage;
    s16 i;
    u32 type;
    B3dParticle *particle;
    B3dMatrix *m;
    B3dV3d *v;
    B3dModel *model;
    f32 mat[4][4];

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    obj->animHandle = -1;
    if (obj->animSize != 0) {
        if (obj->animNo != -1) {
            no = obj->animNo;
            obj->animNo = -1;
            obj->animHandle = FMAP_AnHandleSerch(no);
            obj->animNo = no;
        }
        if (obj->animHandle == -1) {
            obj->animHandle = FMAP_B3D_SetAnimation(data + 0x84, -1);
        }
    }
    obj->texHandle = -1;
    if (obj->texSize != 0) {
        if (obj->texNo != -1) {
            no = obj->texNo;
            obj->texNo = -1;
            obj->texHandle = FMAP_TxHandleSerch(no);
            obj->texNo = no;
        }
        if (obj->texHandle == -1) {
            obj->texHandle = func_00533588(data + (obj->animSize + 0x84), -1);
        }
    }
    obj->handle = -1;
    if (obj->visible == 0) {
        return;
    }
    tex = FMAP_TxHandleSerch(obj->mdlTexNo);
    if (tex == -1) {
        tex = obj->texHandle;
    }
    if (obj->type == 2) {
        obj->handle = func_005333A0(data + (obj->animSize + obj->texSize + 0x84), tex, -1);
        particle = B3D_GetParticle(obj->handle);
        m = &particle->clump->frame->modelling;
        particle->unk1C = -1;
        particle->unk1E = -1;
        ((FmapB3dParticleAnim *)particle)->unk20 = 0.0f;
        ((FmapB3dParticleAnim *)particle)->unk24 = 0.0f;
        ((FmapB3dParticleAnim *)particle)->unk28 = 0.0f;
        ((FmapB3dParticleAnim *)particle)->speed = 1.0f;
        if (obj->rot[3] <= -1.5f) {
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixZ(mat, mat, obj->rot[2]);
            sceVu0RotMatrixX(mat, mat, obj->rot[0]);
            sceVu0RotMatrixY(mat, mat, obj->rot[1]);
            v = &m->right;
            v->x = mat[0][0];
            v->y = mat[0][1];
            v->z = mat[0][2];
            v = &m->up;
            v->x = mat[1][0];
            v->y = mat[1][1];
            v->z = mat[1][2];
            v = &m->at;
            v->x = mat[2][0];
            v->y = mat[2][1];
            v->z = mat[2][2];
        } else {
            B3D_QuatConvertToMatrix(m, obj->rot[0], obj->rot[1], obj->rot[2], obj->rot[3]);
        }
        v = &m->pos;
        v->x = obj->pos[0];
        v->y = obj->pos[1];
        v->z = obj->pos[2];
        B3D_MatrixUpdate(m);
        return;
    }
    B3D_StreamGetType((B3dStreamData *)(data + (obj->animSize + obj->texSize + 0x84)), &type);
    switch (type) {
    case 16:
        obj->type = 0;
        break;
    case 11:
        obj->type = 1;
        break;
    }
    if (obj->type == 1) {
        B3D_DelScene(work->unk58[0]);
        work->unk58[0] = B3D_SetScene((B3dSceneFile *)(data + (obj->animSize + obj->texSize + 0x84)), tex, work->unk58[0]);
        obj->handle = -2;
        return;
    }
    no = obj->id;
    obj->id = -1;
    kage = FMAP_MlHandleSerch(no);
    obj->id = no;
    if (kage == -1) {
        obj->handle = func_005330B0(data + (obj->animSize + obj->texSize + 0x84), tex, -1);
    } else {
        obj->handle = func_005331F0(kage, -1);
    }
    model = B3D_GetModel(obj->handle);
    model->unk8 = work->unk58[0];
    model->unkE = 0;
    model->unk28 = -1;
    model->unk2A = -1;
    ((FmapB3dModelAnim *)model)->time = 0.0f;
    ((FmapB3dModelAnim *)model)->unk30 = 0.0f;
    ((FmapB3dModelAnim *)model)->unk34 = 0.0f;
    ((FmapB3dModelAnim *)model)->speed = 1.0f;
    func_0052E820((FmapAnimBlend *)&obj->animWork, obj->animeInit, 1, 1.0f, ((FmapB3dModelAnim *)model)->time);

    /* shadow model: a per-id table entry first, else by character kind */
    for (i = 0; D_005875E8[i].id != -1; i++) {
        if (D_005875E8[i].id == obj->id) {
            break;
        }
    }
    if (D_005875E8[i].id == -1) {
        switch (FMAP_ChkID(obj->id)) {
        case 0:
            kage = FMAP_MlHandleSerch(0x3016);
            obj->node = 0x8001;
            obj->yOfs = 0.02f;
            break;
        case 1:
            kage = FMAP_MlHandleSerch(0x3015);
            if ((u16)obj->id >= 0x2EE && (u16)obj->id < 0x3FD) {
                obj->node = -1;
                obj->yOfs = 0.1f;
            } else {
                obj->node = 0x8001;
                obj->yOfs = 0.1f;
            }
            break;
        case 10:
            kage = FMAP_MlHandleSerch(0x30C8);
            obj->node = -1;
            obj->yOfs = 52.1f;
            break;
        default:
            kage = -1;
            break;
        }
        if (kage != -1) {
            obj->kage = func_005331F0(kage, -1);
            switch (FMAP_ChkID(obj->id)) {
            case 0:
            case 1:
            case 10:
                B3D_ModelSetNodeZMask(obj->kage, -1, 1);
                break;
            }
            model = B3D_GetModel(obj->kage);
            model->unkE &= ~1;
            model->unk8 = work->unk58[0];
            model->unkE = 0;
            model->unk28 = -1;
            model->unk2A = -1;
            ((FmapB3dModelAnim *)model)->speed = 1.0f;
            ((FmapB3dModelAnim *)model)->time = 0.0f;
            ((FmapB3dModelAnim *)model)->unk30 = 0.0f;
            ((FmapB3dModelAnim *)model)->unk34 = 0.0f;
            model->matrix->pos.y = -999999.0f;
            if (FMAP_ChkID(obj->id) == 10) {
                model->matrix->pos.y = 1.3f;
                model->matrix->pos.y += obj->yOfs;
            }
        } else {
            obj->kage = kage;
            obj->node = kage;
            obj->yOfs = 0.0f;
        }
    } else {
        switch (D_005875E8[i].type) {
        case 0:
            kage = FMAP_MlHandleSerch(0x3016);
            obj->yOfs = 0.0f;
            break;
        case 1:
            kage = FMAP_MlHandleSerch(0x3015);
            obj->yOfs = 0.0f;
            break;
        default:
            kage = -1;
            break;
        }
        if (kage != -1) {
            obj->kage = func_005331F0(kage, -1);
            obj->node = D_005875E8[i].node;
            model = B3D_GetModel(obj->kage);
            model->unkE &= ~1;
            model->unk8 = work->unk58[0];
            model->unkE = 0;
            model->unk28 = -1;
            model->unk2A = -1;
            ((FmapB3dModelAnim *)model)->speed = 1.0f;
            ((FmapB3dModelAnim *)model)->time = 0.0f;
            ((FmapB3dModelAnim *)model)->unk30 = 0.0f;
            ((FmapB3dModelAnim *)model)->unk34 = 0.0f;
            model->matrix->pos.y = -999999.0f;
        } else {
            obj->kage = kage;
            obj->node = kage;
            obj->yOfs = 0.0f;
        }
    }
}
