#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 unk8; u8 unk9; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 txdFile[16]; s32 modelFile[16]; s32 txdHandle[16]; s32 modelHandle[16]; u8 unk108; u8 pad109[3]; s32 motion[3]; u8 pad118[0x10]; } SesModelEntry;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern void func_0053D448(u8 unit, u8 step, u8 flags, u8 arg3, u8 arg4);
/* code */
/* Advances a battle model to its step animation step once the current one has finished: 0 = still playing, 1 = step step (started unless `hold`), 2 = motion over. */
s32 func_0053D788(u8 unit, u8 hold, u8 arg2, u8 arg3)
{
    SesModelEntry *entry;
    SesUnitEffect *effect;

    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    B3D_GetModel(entry->modelID);
    if (effect->unk18 <= effect->unk14 && effect->unk24 == 0) {
        if (entry->unk108 == 2 || entry->motion[entry->unk108 + 1] == -1) {
            entry->unk108 = 3;
            return 2;
        }
        if (hold == 0) {
            entry->unk108++;
            func_0053D448(unit, entry->unk108, 0, arg2, arg3);
        }
        return 1;
    }
    return 0;
}
