#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelSlot { u16 msNo; s16 shownMsNo; s16 model; u8 pad6[2]; s32 anim; s16 readId; s16 animFile; B3dV3d pos; B3dV3d rot; s16 flags; s8 scene; s8 state; u8 pad2C[4]; } MsModelSlot;
typedef struct B3dAnimModel { u8 pad0[0xE]; s16 unkE; u8 pad10[4]; B3dRwMatrix *matrix; u8 pad18[0x10]; s16 anim; s16 nextAnim; f32 animTime; f32 animDuration; s32 animBlend; f32 animSpeed; u8 pad3C[0x40]; } B3dAnimModel;
typedef struct MsModelEquipInfo { u8 pad0[2]; u16 level; u8 pad4[0xA]; u8 kind; u8 type; u8 pad10[0x10]; } MsModelEquipInfo;
extern s32 FMAP_B3D_SetAnimation(void *data, s32 handle);
extern s32 FMAP_LDMS_SetModel(u8 no, u16 modelId, u8 mode, u8 flags);
extern void FMAP_LDMS_RemoveModel(u8 no);
extern void FMAP_LDMS_LightModelDisp(s16 no, s16 msNo, s16 disp, s16 mode);
extern void sceVu0RotMatrixX(f32 m0[4][4], f32 m1[4][4], f32 rx);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
/* code */
/* Keep the masked ID unsigned for the EE compiler's bounds check. */
#ifdef __mips__
#define BMAP_IS_ENEMY_MS(id) ({ u32 delta = ((id) - 0x2EE) & 0xFFFF; __asm__("" : "+r"(delta)); delta < 0x10FU; })
#else
#define BMAP_IS_ENEMY_MS(id) ((u32)(u16)((id) - 0x2EE) < 0x10FU)
#endif
/* Steps one MS model slot: picks the model and idle motion for its MS, loads them, shows it and keeps its matrix up to date. */
void func_00516F50(MsModelSlot *slot)
{
    f32 rot[4][4];
    LdmsUnitModel *unit;
    MsModelEquipInfo *equip;
    B3dAnimModel *model;
    B3dV3d *axis;
    u8 *data;
    u16 msNo;
    s16 flags;
    s16 modelId;
    s16 best;
    s16 readId;
    s16 i;

retry:
    {
        switch (slot->state) {
        case -1:
            break;
        case 0:
            if (LDMS_GetMSStat(slot->model) == 1) {
                return;
            }
            ((B3dAnimModel *)B3D_GetModel(slot->model))->unkE = 0;
            msNo = slot->msNo;
            flags = slot->flags;
            if ((u16)(msNo - 0x44C) < 6) {
                modelId = msNo - 0x44C;
            } else if ((u16)(msNo - 0x446) < 6) {
                modelId = msNo - 0x446;
            } else if (msNo >= 0x401 && msNo < 0x40C) {
                modelId = msNo - 0x3FB;
            } else if (msNo >= 0x40C && msNo < 0x417) {
                modelId = msNo - 0x406;
            } else if (msNo >= 0x41A && msNo < 0x447) {
                modelId = msNo - 0x400;
                slot->animFile = -1;
            } else if (BMAP_IS_ENEMY_MS(msNo)) {
                modelId = msNo - 0x2A7;
                slot->animFile = -1;
            }
            if (modelId < 0x47) {
                slot->animFile = 0x43C6;
                if (modelId < 0x1A && (flags & 0x14) == 0x14) {
                    if (modelId < 6) {
                        unit = (LdmsUnitModel *)0x01FDEDA8 + (&LDMS_GetFixedData()->chara[0])[LDMS_GetFixedData()->charaNo[modelId]].msNo;
                    } else if (modelId < 0x1A) {
                        unit = (LdmsUnitModel *)0x01FDEAC0 + modelId;
                    }
                    best = -1;
                    for (i = 0; i < 6; i++) {
                        if (unit->sub[i].kind == 0xFFFF) {
                            continue;
                        }
                        equip = (MsModelEquipInfo *)&LDMS_FIXED->equip[(&LDMS_GetFixedData()->item[0])[unit->sub[i].id].infoNo];
                        if (equip->kind == 1 && best < (s16)equip->level) {
                            switch (equip->type) {
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                            case 9:
                            case 10:
                                slot->animFile = 0x43C7;
                                break;
                            case 11:
                            case 12:
                                slot->animFile = 0x43C8;
                                break;
                            case 13:
                            case 14:
                                slot->animFile = 0x43C9;
                                break;
                            case 15:
                            case 16:
                                slot->animFile = 0x43CA;
                                break;
                            default:
                                continue;
                            }
                            best = equip->level;
                        }
                    }
                }
            } else {
                slot->animFile = -1;
            }
            FMAP_LDMS_SetModel(slot->model, modelId, 1, flags);
            slot->state = 1;
            /* fallthrough */
        case 1:
            if (slot->animFile != -1) {
                readId = (u16)_DISC_RegistReadFile(slot->animFile, 4, 0xFFFFFFFF);
                if (readId < 0) {
                    return;
                }
                slot->readId = readId;
            }
            slot->state = 2;
            /* fallthrough */
        case 2:
            if (slot->animFile != -1) {
                if (DISC_ReadEndChk(slot->readId) != 1) {
                    return;
                }
                data = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(slot->animFile)));
                slot->anim = FMAP_B3D_SetAnimation(data + *(s32 *)(data + 0xC), -1);
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->animFile)));
                slot->animFile = -1;
                slot->readId = -1;
            } else {
                slot->anim = -1;
            }
            model = (B3dAnimModel *)B3D_GetModel(slot->model);
            model->unkE |= 2;
            model->anim = slot->anim;
            model->nextAnim = -1;
            model->animTime = 0.0f;
            if (model->anim != -1) {
                model->animDuration = B3D_GetAnimationDuration(model->anim);
            } else {
                model->animDuration = 0.0f;
            }
            model->animBlend = 0;
            model->animSpeed = 1.0f;
            slot->state = 3;
            /* fallthrough */
        case 3:
            switch (LDMS_GetMSStat(slot->model)) {
            case 0:
                slot->state = 0;
                goto retry;
            case 1:
                break;
            case 2:
                slot->state = 0;
                goto retry;
            case 3:
                model = (B3dAnimModel *)B3D_GetModel(slot->model);
                model->unkE |= 1;
                if (slot->scene != -1) {
                    if ((u16)(slot->msNo - 0x446) < 6) {
                        FMAP_LDMS_LightModelDisp(slot->model, slot->msNo, slot->scene, 1);
                    } else {
                        FMAP_LDMS_LightModelDisp(slot->model, slot->msNo, slot->scene, 2);
                    }
                    LDMS_SceneSetModel(slot->model, slot->scene);
                    slot->shownMsNo = slot->msNo;
                }
                slot->state = 30;
                break;
            }
            /* fallthrough */
        case 30:
            model = (B3dAnimModel *)B3D_GetModel(slot->model);
            if (model->unkE & 1) {
                axis = &model->matrix->pos;
                axis->x = slot->pos.x;
                axis->y = slot->pos.y;
                axis->z = slot->pos.z;
                B3D_MatrixUpdate(model->matrix);
                sceVu0UnitMatrix(rot);
                sceVu0RotMatrixZ(rot, rot, slot->rot.z);
                sceVu0RotMatrixX(rot, rot, slot->rot.x);
                sceVu0RotMatrixY(rot, rot, slot->rot.y);
                axis = &model->matrix->right;
                axis->x = rot[0][0];
                axis->y = rot[0][1];
                axis->z = rot[0][2];
                axis = &model->matrix->up;
                axis->x = rot[1][0];
                axis->y = rot[1][1];
                axis->z = rot[1][2];
                axis = &model->matrix->at;
                axis->x = rot[2][0];
                axis->y = rot[2][1];
                axis->z = rot[2][2];
                B3D_MatrixUpdate(model->matrix);
            }
            break;
        case 40:
            switch (LDMS_GetMSStat(slot->model)) {
            case 1:
                break;
            case 0:
            case 2:
                slot->state = -1;
                break;
            case 3:
                FMAP_LDMS_RemoveModel(slot->model);
                slot->state = -1;
                break;
            default:
                slot->state = -1;
                break;
            }
            break;
        }
        return;
    }
}

#undef BMAP_IS_ENEMY_MS
