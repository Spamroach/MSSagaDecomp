#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1C; B3dV3d at; u32 pad2C; B3dV3d pos; u32 pad3C; } B3dMatrix;
typedef struct B3dFrame { u8 pad0[4]; struct B3dFrame *parent; u8 pad8[8]; B3dMatrix modelling; } B3dFrame;
typedef struct B3dClump { u8 pad0[4]; B3dFrame *frame; } B3dClump;
typedef struct B3dAnimInterp { u8 pad0[0x20]; s32 maxKeyFrameSize; } B3dAnimInterp;
typedef struct B3dHAnimHierarchy { s32 flags; u8 pad4[0x1C]; B3dAnimInterp *interp; } B3dHAnimHierarchy;
typedef struct B3dModel { struct B3dModel *next; B3dClump *clump; s8 unk8; u8 pad9; s16 parent; s16 parentNode; s16 unkE; void *unk10; B3dMatrix *matrix; s32 savedFlags; B3dHAnimHierarchy *hierarchy[3]; s16 unk28; s16 unk2A; u8 pad2C[0x20]; s32 unk4C[2]; s32 unk54; s32 unk58; u8 pad5C[0x20]; } B3dModel;
typedef struct LdmsSlotFlags { u8 unk0; u8 unk1; } LdmsSlotFlags;
typedef struct LdmsCharaRec { u8 msNo; u8 pad1[3]; s32 unk4; s32 unk8; } LdmsCharaRec;
typedef struct LdmsMsRec { u16 modelId; u8 pad2[2]; s32 unk4; u8 pad8[0x40]; } LdmsMsRec;
typedef struct LdmsUnitRec { u16 unk0; u16 modelId; s32 unk4; u8 pad8[0x74]; } LdmsUnitRec;
typedef struct LdmsEnemyRec { s32 unk0; u8 pad4[0x36]; u16 modelId; u8 pad3C[4]; u16 unk40; u16 unk42; u16 unk44; u8 pad46[0x1E]; } LdmsEnemyRec;
typedef struct GameFixedData { s32 unk0; u8 pad4[0xB85]; u8 unkB89[6]; u8 padB8F; LdmsCharaRec chara[8]; u8 padBF0[8]; LdmsMsRec ms[45]; u8 pad18A0[0x558]; LdmsUnitRec unit[20]; u8 pad27A8[0x19340]; LdmsEnemyRec enemy[1]; } GameFixedData;
#define GAME_FIXED_DATA ((GameFixedData *)0x01FDD000)
extern LdmsSlotFlags D_004EFB00[3];
extern u8 D_00286600[];
extern u8 D_00286608[][3];
extern u8 D_00286680[][3];
extern B3dModel *B3D_GetModel(s32 handle);
extern s32 B3D_RemoveChildModel(s32 id);
extern s32 B3D_JointModel(s32 parentHandle, s32 childHandle, s32 parentNodeId, s32 childNodeId);
/* code */
/* Re-joins the weapon models of loader slot `no` to the body (mode 2) or to the sub model (mode 1) and shows them. */
void LDMS_LightModelDisp(u8 no, u16 msNo, s8 disp, u8 mode)
{
    u16 id;
    u8 slot;
    LdmsSlotFlags *joint;
    B3dModel *model;
    s32 handle;
    s32 i;

    if (msNo < 6) {
        id = GAME_FIXED_DATA->unit[GAME_FIXED_DATA->chara[GAME_FIXED_DATA->unkB89[msNo]].msNo].modelId;
    } else if (msNo < 0x1A) {
        id = GAME_FIXED_DATA->unit[msNo - 6].modelId;
    } else if (msNo < 0x47) {
        id = GAME_FIXED_DATA->ms[msNo - 0x1A].modelId;
    } else {
        id = GAME_FIXED_DATA->enemy[msNo - 0x47].modelId;
    }
    slot = no - 1;
    joint = &D_004EFB00[slot];
    handle = slot * 6 + 4;
    for (i = 0; i < 3; i++) {
        u8 used;

        if (id < 0x10C) {
            used = D_00286608[id][i];
        } else {
            used = D_00286680[id - 0x10C][i];
        }
        if (used) {
            if (mode == 2) {
                if (joint->unk0 != mode) {
                    if (joint->unk0 == 1) {
                        B3D_RemoveChildModel(handle + joint->unk1);
                        model = B3D_GetModel(handle + joint->unk1);
                        model->unkE = (u16)model->unkE & 0xFFFE;
                    }
                    B3D_JointModel(slot + 1, handle, D_00286600[i], D_00286600[i]);
                    model = B3D_GetModel(handle);
                    model->unk8 = disp;
                    model->unkE |= 1;
                }
            } else if (mode == 1) {
                if (joint->unk0 != mode) {
                    if (joint->unk0 == 2) {
                        B3D_RemoveChildModel(handle);
                        model = B3D_GetModel(handle);
                        model->unkE = (u16)model->unkE & 0xFFFE;
                    }
                    B3D_JointModel(slot + 1, handle + joint->unk1, D_00286600[i], D_00286600[i]);
                    model = B3D_GetModel(handle + joint->unk1);
                    model->unk8 = disp;
                    model->unkE |= 1;
                }
            }
            handle++;
        }
    }
    joint->unk0 = mode;
}
