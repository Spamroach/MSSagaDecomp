#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; f32 blend; s16 target; u8 pad1A[6]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0x20]; f32 unk60[4]; f32 unk70[4]; f32 unk80[4]; f32 unk90[4]; u8 padA0[0x40]; f32 moveMatrix[4][4]; } FmapCamera;
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x17]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; f32 lookRate; s16 moveMode; u8 pad9A[2]; f32 moveTarget[3]; f32 moveSpeed; } FmapNpc;
typedef struct FmapGatePoint { s16 id; s16 gate; f32 pos[3]; u8 pad10[4]; f32 rotY; u8 pad18[4]; } FmapGatePoint;
typedef struct FmapMdlObj { u8 pad0[0x22]; s16 model; u8 pad24[2]; u16 flags; u8 pad28[8]; f32 pos[3]; f32 rot[3]; u8 pad48[8]; u16 anim; u8 pad52[2]; u16 animNext; u8 pad56[6]; f32 animTime; f32 animPrevTime; f32 animNextTime; f32 animNextPrevTime; f32 animBlend; f32 animBlendSpeed; } FmapMdlObj;
typedef struct FmapCamPreset { f32 ofs[3]; f32 quat[4]; f32 fov; } FmapCamPreset;
extern FmapCamera FMAP_glb_camera;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 handle);
extern s32 FMAP_ChkID(s16 id);
extern s32 FMAP_getModelTaikei(s16 id);
extern void *FMAP_getNpcData(s16 flags, s16 msNo, s16 id);
extern FmapGatePoint *func_0052A3B8(s32 handle, s32 gate, s32 id);
extern u8 *FMAP_MdlSerch(s32 list, s32 a1, s16 id, s32 a3);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
extern f32 D_0058DDF0[4];
extern B3dV3d D_0058DE00;
extern f32 D_0058DE10[8];
extern f32 D_0058DE30[5][2];
extern FmapCamPreset D_0058DE58[9][12];
/* code */
/* Event camera of the field map: places the camera around the target NPC/gate from a preset table and updates the B3D camera. */
void func_00530F40(void)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapNpc *npc;
    FmapGatePoint *gate;
    FmapMdlObj *mdl;
    FmapCamPreset *preset;
    B3dCamera *camera;
    B3dV3d *vec;
    f32 pos[4];
    f32 ofs[4];
    f32 rot[4][4];
    f32 quatRot[4][4];
    B3dV3d target;
    B3dAlignedMatrix ltm;
    f32 scale;
    f32 rotY;
    f32 baseX;
    f32 baseY;
    f32 baseZ;
    s32 type;
    s32 zone;
    s32 step;
    s32 sector;

    switch (FMAP_ChkID(FMAP_glb_camera.dist)) {
    case 1:
    case 10:
        scale = 5.0f;
        type = 0;
        break;
    case 0:
        scale = 1.0f;
        switch (FMAP_getModelTaikei(FMAP_glb_camera.dist)) {
        case 0:
            type = 4;
            break;
        case 1:
            type = 5;
            break;
        case 3:
            type = 1;
            break;
        case 4:
            type = 0;
            break;
        case 5:
            type = 2;
            break;
        case 6:
            type = 3;
            break;
        case 7:
            type = 7;
            break;
        case 8:
            type = 8;
            break;
        default:
            type = 6;
            break;
        }
        break;
    default:
        scale = 1.0f;
        type = 6;
        break;
    }

    zone = FMAP_glb_camera.angle / 96;
    sector = FMAP_glb_camera.angle % 96 / 8;
    step = FMAP_glb_camera.angle % 96 % 8;
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    preset = &D_0058DE58[type][sector];
    if (func_00534038(work->unk68) != 0) {
        return;
    }
    map = FMAP_maddress(work->unk68);

    if (FMAP_glb_camera.moved == 0) {
        npc = FMAP_getNpcData(-1, -1, FMAP_glb_camera.dist);
        if (npc == NULL) {
            gate = func_0052A3B8(map->unk88, FMAP_glb_camera.dist, -1);
            if (gate == NULL) {
                return;
            }
            pos[0] = gate->pos[0];
            pos[1] = gate->pos[1];
            pos[2] = gate->pos[2];
            baseX = gate->pos[0];
            baseY = gate->pos[1];
            baseZ = gate->pos[2];
            rotY = gate->rotY;
        } else {
            switch (FMAP_ChkID(npc->model)) {
            case 2:
            case 6:
            case 8:
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                break;
            default:
                mdl = (FmapMdlObj *)FMAP_MdlSerch(map->mdlList, -1, npc->model, npc->unk82);
                if (mdl == NULL) {
                    return;
                }
                if (mdl->model == -1) {
                    return;
                }
                B3D_ModelGetLTM(mdl->model, 1, &ltm);
                vec = &ltm.m.pos;
                pos[0] = vec->x;
                pos[1] = vec->y;
                pos[2] = vec->z;
                break;
            }
            baseX = npc->pos[0];
            baseY = npc->pos[1];
            baseZ = npc->pos[2];
            rotY = npc->rot[1];
        }

        pos[0] -= baseX;
        pos[1] -= baseY;
        pos[2] -= baseZ;
        ofs[0] = 0.0f;
        ofs[1] = 0.0f;
        ofs[2] = FMAP_glb_camera.fov;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, rotY);
        sceVu0ApplyMatrix(ofs, rot, ofs);
        pos[0] += ofs[0];
        pos[1] += ofs[1];
        pos[2] += ofs[2];
        ofs[0] = preset->ofs[0];
        ofs[1] = preset->ofs[1];
        ofs[2] = preset->ofs[2];
        sceVu0RotMatrixY(rot, rot, D_0058DE10[step]);
        sceVu0ApplyMatrix(ofs, rot, ofs);
        pos[0] += ofs[0];
        pos[1] += ofs[1];
        pos[2] += ofs[2];
        FMAP_glb_camera.unk60[0] = pos[0] * scale;
        FMAP_glb_camera.unk60[1] = pos[1] * scale;
        FMAP_glb_camera.unk60[2] = pos[2] * scale;
        B3D_QuatConvertToMatrix((B3dMatrix *)&ltm, preset->quat[0], preset->quat[1], preset->quat[2], preset->quat[3]);
        sceVu0UnitMatrix(quatRot);
        vec = &ltm.m.right;
        quatRot[0][0] = vec->x;
        quatRot[0][1] = vec->y;
        quatRot[0][2] = vec->z;
        vec = &ltm.m.up;
        quatRot[1][0] = vec->x;
        quatRot[1][1] = vec->y;
        quatRot[1][2] = vec->z;
        vec = &ltm.m.at;
        quatRot[2][0] = vec->x;
        quatRot[2][1] = vec->y;
        quatRot[2][2] = vec->z;
        sceVu0ApplyMatrix(pos, quatRot, D_0058DDF0);
        sceVu0ApplyMatrix(pos, rot, pos);
        FMAP_glb_camera.moved = 1;
        FMAP_glb_camera.unk70[0] = FMAP_glb_camera.unk60[0] + pos[0];
        FMAP_glb_camera.unk70[1] = FMAP_glb_camera.unk60[1] + pos[1];
        FMAP_glb_camera.unk70[2] = FMAP_glb_camera.unk60[2] + pos[2];
    }

    if (FMAP_glb_camera.moved != 1) {
        return;
    }
    npc = FMAP_getNpcData(-1, -1, FMAP_glb_camera.dist);
    if (npc == NULL) {
        gate = func_0052A3B8(map->unk88, FMAP_glb_camera.dist, -1);
        if (gate == NULL) {
            FMAP_glb_camera.moved = 0;
            return;
        }
        baseX = gate->pos[0];
        baseY = gate->pos[1];
        baseZ = gate->pos[2];
    } else {
        baseX = npc->pos[0];
        baseY = npc->pos[1];
        baseZ = npc->pos[2];
    }
    FMAP_glb_camera.unk20[0] = baseX + FMAP_glb_camera.unk60[0];
    FMAP_glb_camera.unk20[1] = baseY + FMAP_glb_camera.unk60[1];
    FMAP_glb_camera.unk20[2] = baseZ + FMAP_glb_camera.unk60[2];
    FMAP_glb_camera.unk30[0] = baseX + FMAP_glb_camera.unk70[0];
    FMAP_glb_camera.unk30[1] = baseY + FMAP_glb_camera.unk70[1];
    FMAP_glb_camera.unk30[2] = baseZ + FMAP_glb_camera.unk70[2];
    if (work->camera[0] == -1) {
        return;
    }
    camera = B3D_GetCamera(work->camera[0]);
    camera->unk34 = D_0058DE30[zone][0];
    camera->unk38 = D_0058DE30[zone][1];
    if (camera->unk38 <= camera->unk54) {
        camera->unk54 = camera->unk38 - 1.0f;
    }
    camera->unk3C = tan(preset->fov * 3.1415927f / 180.0f * 0.5f) * FMAP_glb_camera.speed;
    camera->unk40 = camera->unk3C * 0.75f;
    vec = &camera->matrix->pos;
    vec->x = FMAP_glb_camera.unk20[0];
    vec->y = FMAP_glb_camera.unk20[1];
    vec->z = FMAP_glb_camera.unk20[2];
    target.x = FMAP_glb_camera.unk30[0];
    target.y = FMAP_glb_camera.unk30[1];
    target.z = FMAP_glb_camera.unk30[2];
    B3D_SetMatrixLookAt(camera->matrix, &target, &D_0058DE00);
}
