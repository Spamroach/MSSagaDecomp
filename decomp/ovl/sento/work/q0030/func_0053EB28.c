#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelState { u8 active; u8 unk1; u8 partCount; } SesModelState;
typedef struct SesPartShown { u8 value; } SesPartShown;
extern SesModelState D_005DF028[11];
extern u8 D_00593AC8[3];
extern u8 D_00593AD0[][3];
extern u8 D_00593B48[][3];
extern s32 SES_GetModelID(u8 slot);
extern s32 func_0053D8D8(u8 id);
/* code */
/* Shows (mode 2) or hides and re-attaches (modes 0/1) the extra part models of a battle slot. */
void func_0053EB28(u8 slot, u8 mode)
{
    SesModelState *state;
    B3dModel *model;
    s32 type;
    s32 partModel;
    u8 flag;
    SesPartShown shown; /* one-byte struct: keeps the stored flag an 8-bit temporary, as the original has it */
    s32 j;

    state = &D_005DF028[slot];
    if (slot < 6) {
        if (slot < 3) {
            partModel = slot * 6 + 4;
        } else {
            partModel = (slot - 3) * 6 + 0x2D;
        }
        type = 0;
    } else {
        type = 2;
        if (func_0053D8D8(slot) == 0) {
            type = 1;
        }
        partModel = (slot - 6) * 6 + 0x3F;
    }
    for (j = 0; j < 3; j++) {
        if (type == 0) {
            flag = D_00593AD0[GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[0]][j];
        } else if (type == 1) {
            flag = D_00593AD0[GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0]][j];
        } else {
            flag = D_00593B48[GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0] - 0x10C][j];
        }
        if (flag != 0) {
            if (mode == 2) {
                if (state->active == 1) {
                    model = B3D_GetModel(partModel);
                } else if (state->active == 0) {
                    model = B3D_GetModel(partModel + state->partCount);
                }
                model->unkE = (u16)model->unkE & 0xFFFE;
                shown.value = 1;
                state->unk1 = shown.value;
            } else {
                if (mode == 1) {
                    if (state->active != mode && state->active == 0) {
                        B3D_RemoveChildModel(partModel + state->partCount);
                        model = B3D_GetModel(partModel + state->partCount);
                        model->unkE = (u16)model->unkE & 0xFFFE;
                        B3D_JointModel(SES_GetModelID(slot), partModel, D_00593AC8[j], D_00593AC8[j]);
                    }
                    model = B3D_GetModel(partModel);
                } else if (mode == 0) {
                    if (state->active != mode && state->active == 1) {
                        B3D_RemoveChildModel(partModel);
                        model = B3D_GetModel(partModel);
                        model->unkE = (u16)model->unkE & 0xFFFE;
                        B3D_JointModel(SES_GetModelID(slot), partModel + state->partCount, D_00593AC8[j], D_00593AC8[j]);
                    }
                    model = B3D_GetModel(partModel + state->partCount);
                }
                model->unk8 = 0;
                model->unkE |= 1;
                shown.value = 0;
                state->unk1 = shown.value;
            }
            partModel++;
        }
    }
    if (mode != 2) {
        state->active = mode;
    }
}
