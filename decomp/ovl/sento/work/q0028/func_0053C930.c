#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 pad8[2]; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
extern SesUnitEffect D_005DE7D8[];
extern s32 func_0053D8D8(u8 id);
extern void func_0053CA00(u8 unit, u16 motion, u8 arg2, u8 arg3);
extern void func_0053CF68(u8 unit, u16 motion, u8 arg2, u8 arg3);
/* code */
/* Sets a unit's motion: enemy units of kind 2 use the alternate handler; a reset to motion 0 while a status is active becomes motion 6. */
void func_0053C930(u8 unit, u16 motion, u8 arg2, u8 arg3)
{
    SesUnitEffect *effect = &D_005DE7D8[unit];

    if (unit < 6) {
        /* party unit */
        if (motion == 0 && (effect->flags & 0xA) != 0) {
            if (effect->unkC == 7) {
                return;
            }
            motion = 6;
        }
        func_0053CA00(unit, motion, arg2, arg3);
    } else if (func_0053D8D8(unit) != 2) {
        /* enemy unit that uses the normal handler (same steps as a party unit) */
        if (motion == 0 && (effect->flags & 0xA) != 0) {
            if (effect->unkC == 7) {
                return;
            }
            motion = 6;
        }
        func_0053CA00(unit, motion, arg2, arg3);
    } else {
        func_0053CF68(unit, motion, arg2, arg3);
    }
}
