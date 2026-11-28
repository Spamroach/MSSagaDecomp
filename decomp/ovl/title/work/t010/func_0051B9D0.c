#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct GlbUnitSobi { u16 ichi; u16 itemNo; } GlbUnitSobi;
typedef struct GlbCharaUnit { u8 pad0[0x12]; u8 unk12; u8 unk13; u8 unk14; s8 unk15; s16 unk16; s16 unk18; s16 unk1A; s16 unk1C; s16 unk1E; u8 pad20[2]; GlbUnitSobi sobi[6]; u8 pad3A[0x18]; u16 parts[6]; u16 weapons[4]; u8 pad66[0x16]; } GlbCharaUnit;
typedef struct GlbEnemyUnit { u8 pad0[0x22]; GlbUnitSobi sobi[6]; u16 parts[6]; u8 pad46[0x1E]; } GlbEnemyUnit;
extern void GLB_SetCharaUnitSobiIchi(GlbCharaUnit *unit, s32 slot);
extern void func_0051BAA8(GlbEnemyUnit *unit, s32 slot);
/* code */
/* Works out the mount position of all six sub equipment slots of every character unit and enemy unit. */
void func_0051B9D0(void)
{
    s32 i;
    s32 slot;

    for (i = 0; i < 11; i++) {
        for (slot = 0; slot < 6; slot++) {
            GLB_SetCharaUnitSobiIchi((GlbCharaUnit *)0x01FDEDA8 + i, slot);
        }
    }
    for (i = 0; i < 270; i++) {
        for (slot = 0; slot < 6; slot++) {
            func_0051BAA8((GlbEnemyUnit *)0x01FF8AE8 + i, slot);
        }
    }
}
