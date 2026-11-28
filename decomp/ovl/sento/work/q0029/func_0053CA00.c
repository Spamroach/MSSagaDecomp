#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 txdFile[16]; s32 modelFile[16]; s32 txdHandle[16]; s32 modelHandle[16]; u8 unk108; u8 pad109[3]; s32 motion[3]; u8 pad118[0x10]; } SesModelEntry;
typedef struct SesFadeFlag { u8 unk0; u8 unk1; u16 unk2; } SesFadeFlag;
extern SesLink D_005954F0[];
extern SesLink D_005954F2[];
extern u8 D_00595338[];
extern char D_005CBD78[];
/* code */
/* Starts motion `motion` on a battle model (player units and ordinary enemies): resolves its (up to three) animation files, sets the model's animation and the unit's play speed. */
void func_0053CA00(u8 unit, u16 motion, u8 arg2, u8 arg3)
{
    SesModelEntry *entry;
    SesUnitEffect *effect;
    SesModelAnim *model;
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *enemy;
    SesAnimSlot *slot;
    SesFadeFlag *step;
    s32 alt;
    s32 i;
    s32 k;
    s16 fileNo;
    f32 frames;

    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    alt = 0;
    model = (SesModelAnim *)B3D_GetModel(entry->modelID);
    if (motion != 0x13 && motion == effect->unkC) {
        return;
    }
    if (motion == 6 && effect->unkC == 7) {
        return;
    }
    if (motion == 0 && effect->unkC == 7 && (effect->flags & 0xA)) {
        return;
    }
    if (motion == 0xFE) {
        motion = 0x1A;
        alt = 1;
    }
    for (i = 0; i < 3 && (step = &D_00595750[motion][i])->unk2 != 0xFFFF; i++) {
        slot = D_005E0F64;
        fileNo = D_005954F2[step->unk2].unk0;
        if (motion == 0x1A || motion == 0x1D) {
            if (alt == 0) {
                if (unit < 6) {
                    fileNo += GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[unit]].unk0].unkF;
                } else {
                    fileNo += GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk4].unkE;
                }
            } else {
                fileNo += 5;
            }
        } else if (motion == 0x1E || motion == 0x23) {
            if (unit < 6) {
                ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[unit]].unk0];
                for (k = 0; k < 6 && ms->unk22[k].type != 0; k++) {
                }
                fileNo += (s8)D_00595338[ms->unk22[k].part - 0x19C] - 1;
            } else {
                enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2];
                for (k = 0; k < 6 && enemy->unk22[k].type != 0; k++) {
                }
                fileNo += (s8)D_00595338[enemy->unk22[k].part - 0x19C] - 1;
            }
        }
        if (fileNo < 0x3E59) {
            entry->motion[i] = fileNo;
        } else {
            for (k = 0x21; k < 0x46 && fileNo != slot->fileNo; k++, slot++) {
            }
            if (k == 0x46) {
                PS2_SysError3(D_005CBD78, fileNo, motion, 0, 0);
            }
            entry->motion[i] = k + 3;
        }
    }
    step = &D_00595750[motion][i - 1];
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
    effect->unk18 = frames = D_005954F0[D_00595750[motion][0].unk2].unk0;
    effect->unk10 = model->duration / frames;
    effect->unk14 = 0;
    effect->unk24 = arg2;
    effect->unk1C = (arg3 != 0xFF) ? arg3 : D_00595750[motion][0].unk1;
}
