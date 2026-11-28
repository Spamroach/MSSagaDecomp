#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 pad8[2]; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
extern SesUnitEffect D_005DE7D8[];
/* code */
/* Clears (on == 1) or sets bit 0 of a unit's effect flags. */
void func_0053D890(u8 unit, u8 on)
{
    SesUnitEffect *effect;

    effect = &D_005DE7D8[unit];
    if (on == 1) {
        effect->unk0 &= ~1;
    } else {
        effect->unk0 |= 1;
    }
}
