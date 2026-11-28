#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 pad8[2]; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x104]; u8 unk108; u8 pad109[3]; s32 motion[3]; u8 pad118[0x10]; } SesModelEntry;
typedef struct SesModelAnim { u8 pad0[0xE]; u16 flags; u8 pad10[0x18]; s16 anim; s16 nextAnim; s32 unk2C; f32 duration; f32 time; f32 speed; } SesModelAnim;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern void func_0053C930(u8 unit, u16 motion, u8 arg2, u8 arg3);
/* code */
/* Sets a unit's motion and jumps the model and the unit's frame counter to the end of its first animation step. */
void func_0053D708(u8 unit, u8 motion)
{
    SesModelEntry *entry;
    SesUnitEffect *effect;
    SesModelAnim *model;

    func_0053C930(unit, motion, 1, 0xFF);
    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    model = (SesModelAnim *)B3D_GetModel(entry->modelID);
    entry->unk108 = 0;
    effect->unk14 = effect->unk18;
    model->time = model->duration;
}
