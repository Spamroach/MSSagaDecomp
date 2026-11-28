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
typedef struct LdmsSlot {
    u8 unk0;
    u8 unk1;
    u16 unk2[3][16];
    u8 unk62[16];
    s8 unk72[16];
    u16 unk82[3][16];
    u8 unkE2[16];
    s16 unkF2[16];
    s8 unk112[16];
} LdmsSlot;
typedef struct LdmsSlotFlags { u8 unk0; u8 unk1; } LdmsSlotFlags;
extern LdmsSlot D_004EF790[3];
extern LdmsSlotFlags D_004EFB00[3];
extern u8 D_00286608[][3];
extern u8 D_00286680[][3];
extern B3dModel *B3D_GetModel(s32 handle);
/* code */
/* Sets the display flag of every model that belongs to loader slot `no` (1-based). */
void LDMS_SceneSetModel(u8 no, s8 disp)
{
    u8 slot = no - 1;
    B3dModel *model;
    LdmsSlot *info;
    LdmsSlotFlags *joint;
    u16 id;
    s32 handle;
    s32 i;

    model = B3D_GetModel(no);
    model->unk8 = disp;
    info = &D_004EF790[slot];
    if (info->unk1 != 0xFF) {
        model = B3D_GetModel(slot + 0x16);
        model->unk8 = disp;
        model->unkE = 1;
    }
    id = info->unk2[0][0];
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
            if (joint->unk0 == 2) {
                model = B3D_GetModel(handle);
            } else if (joint->unk0 == 1) {
                model = B3D_GetModel(handle + joint->unk1);
            }
            model->unk8 = disp;
            handle++;
        }
    }
}
