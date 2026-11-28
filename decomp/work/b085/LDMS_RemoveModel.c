#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsTaskState { s16 mode[3]; u16 unk6[3]; u8 unkC[3]; u8 unkF[3]; } LdmsTaskState;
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
extern Task *D_00287BCC;
extern u8 D_004EF788[3];
extern LdmsSlot D_004EF790[3];
typedef struct LdmsSlotFlags { u8 unk0; u8 unk1; } LdmsSlotFlags;
extern LdmsSlotFlags D_004EFB00[3];
extern u8 D_004EFB08[3];
extern u8 D_00286608[][3];
extern u8 D_00286680[][3];
extern s32 B3D_RemoveChildModel(s32 id);
extern s32 B3D_DelModel(s32 id);
extern s32 B3D_DelTextureDictionary(s32 id);
extern s32 B3D_RemoveGeometry(s32 id, s32 node);
extern void func_0012DD58(LdmsTaskState *state, u8 slot, u8 part);
/* code */
/* Frees the models and textures of loader slot `no` (1-based): flags bit 0 = everything, bit 1/2 = part groups. */
s32 LDMS_RemoveModel(u8 no, u8 flags)
{
    u8 slot;
    LdmsTaskState *state;
    LdmsSlot *info;
    LdmsSlotFlags *joint;
    u16 id;
    s32 i;

    slot = no - 1;
    state = (LdmsTaskState *)D_00287BCC->state;
    info = &D_004EF790[slot];
    joint = &D_004EFB00[slot];
    id = info->unk2[0][0];
    if (flags & 1) {
        if (id != 0xFFFF) {
            s32 tex = slot * 0x16 + 0x10;
            s32 handle = slot * 6 + 4;

            for (i = 0; i < 3; i++) {
                u8 used;

                if (id < 0x10C) {
                    used = D_00286608[id][i];
                } else {
                    used = D_00286680[id - 0x10C][i];
                }
                if (used) {
                    if (joint->unk0 == 2) {
                        B3D_RemoveChildModel(handle);
                    } else if (joint->unk0 == 1) {
                        B3D_RemoveChildModel(handle + joint->unk1);
                    }
                    B3D_DelModel(handle);
                    B3D_DelTextureDictionary(tex);
                    if (id < 0x10C) {
                        B3D_DelModel(handle + joint->unk1);
                        B3D_DelTextureDictionary(tex + joint->unk1);
                    }
                    tex++;
                    handle++;
                }
            }
        }
        joint->unk0 = 0;
        joint->unk1 = 0;
        if (info->unk1 != 0xFF && info->unk2[0][info->unk1 + 6] != 0xFFFF) {
            B3D_RemoveChildModel(slot + 0x16);
            B3D_DelModel(slot + 0x16);
        }
        info->unk1 = 0xFF;
        B3D_RemoveGeometry(no, -1);
        B3D_DelModel(no);
        D_004EF788[slot] = 0;
        for (i = 0; i < 16; i++) {
            if (info->unk2[0][i] != 0xFFFF) {
                B3D_DelTextureDictionary(slot * 0x16 + i);
                info->unk2[0][i] = 0xFFFF;
                info->unk62[i] = 0;
                info->unk72[i] = -1;
                info->unk82[0][i] = 0xFFFF;
                info->unkE2[i] = 0;
                info->unk112[i] = -1;
                info->unkF2[i] = -1;
            }
        }
    } else {
        if (flags & 2) {
            for (i = 12; i < 16; i++) {
                if (info->unk2[0][i] != 0xFFFF) {
                    func_0012DD58(state, slot, i);
                    info->unk2[0][i] = 0xFFFF;
                    info->unk62[i] = 0;
                    info->unk72[i] = -1;
                    info->unk82[0][i] = 0xFFFF;
                    info->unkE2[i] = 0;
                    info->unk112[i] = -1;
                    info->unkF2[i] = -1;
                }
            }
        }
        if (flags & 4) {
            for (i = 6; i < 10; i++) {
                if (info->unk2[0][i] != 0xFFFF) {
                    func_0012DD58(state, slot, i);
                    info->unk2[0][i] = 0xFFFF;
                    info->unk62[i] = 0;
                    info->unk72[i] = -1;
                    info->unk82[0][i] = 0xFFFF;
                    info->unkE2[i] = 0;
                    info->unk112[i] = -1;
                    info->unkF2[i] = -1;
                }
            }
        }
    }
    state->unkC[slot] = 0;
    state->unkF[slot] = 2;
    D_004EFB08[slot] = 1;
    return 1;
}
