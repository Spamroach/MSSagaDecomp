#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 txdFile[16]; s32 modelFile[16]; s32 txdHandle[16]; s32 modelHandle[16]; u8 unk108; u8 pad109[3]; s32 motion[3]; u8 pad118[0x10]; } SesModelEntry;
typedef struct SesFadeFlag { u8 unk0; u8 unk1; u16 unk2; } SesFadeFlag;
extern SesLink D_005962F8[][34];
extern SesLink D_005962FA[][34];
extern u8 D_005960F0[];
extern char D_005CBD78[];
/* code */
/* Starts motion `motion` on an enemy battle model of the alternate kind: its animation files come from the per-kind table of its MS. */
void func_0053CF68(u8 unit, u16 motion, u8 arg2, u8 arg3)
{
    s32 kind;
    SesModelEntry *entry;
    SesUnitEffect *effect;
    SesModelAnim *model;
    GlbRec1BAE8 *ms;
    SesAnimSlot *slot;
    SesFadeFlag *step;
    s32 i;
    s32 k;
    s16 fileNo;
    f32 frames;

    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    model = (SesModelAnim *)B3D_GetModel(entry->modelID);
    ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2];
    kind = D_005960F0[ms->unk3A[0] - 0x10C];
    if (motion != 6 && motion == effect->unkC) {
        return;
    }
    if (motion == 0xFE) {
        motion = 0xA;
    }
    for (i = 0; i < 3 && (step = &D_00595BB0[motion][i])->unk2 != 0xFFFF; i++) {
        fileNo = D_005962FA[kind][step->unk2].unk0;
        slot = D_005E0F64;
        if (fileNo == 0x80) {
            if (D_005E0FF8.unk0 == GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2) {
                entry->motion[i] = 0x19;
            } else {
                entry->motion[i] = 0x1D;
            }
        } else if (fileNo == 0x81) {
            if (D_005E0FF8.unk0 == GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2) {
                entry->motion[i] = 0x1A;
            } else {
                entry->motion[i] = 0x1E;
            }
        } else if (fileNo == 0x82) {
            if (D_005E0FF8.unk0 == GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2) {
                entry->motion[i] = 0x1B;
            } else {
                entry->motion[i] = 0x1F;
            }
        } else if (fileNo == 0x83) {
            if (D_005E0FF8.unk0 == GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2) {
                entry->motion[i] = 0x1C;
            } else {
                entry->motion[i] = 0x20;
            }
        } else {
            for (k = 0x21; k < 0x46 && fileNo != slot->fileNo; k++, slot++) {
            }
            if (k == 0x46) {
                PS2_SysError3(D_005CBD78, fileNo, motion, 0, 0);
            }
            entry->motion[i] = k + 3;
        }
    }
    step = &D_00595BB0[motion][i - 1];
    for (; i < 3; i++) {
        entry->motion[i] = -1;
    }
    if ((step->unk0 & 1) || arg2 >= 2) {
        model->flags |= 4;
    } else {
        model->flags &= ~4;
    }
    model->anim = entry->motion[0];
    model->unk2C = 0;
    model->duration = B3D_GetAnimationDuration(entry->motion[0]);
    model->speed = 1.0f;
    model->time = 0;
    entry->unk108 = 0;
    effect->unkC = motion;
    effect->unk0 |= 1;
    effect->unk18 = frames = D_005962F8[kind][D_00595BB0[motion][0].unk2].unk0;
    effect->unk10 = model->duration / frames;
    effect->unk14 = 0;
    effect->unk24 = arg2;
    if (arg3 != 0xFF) {
        effect->unk1C = arg3;
    } else {
        effect->unk1C = D_00595BB0[motion][0].unk1;
    }
}
