#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[4]; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[2]; s16 unk16; s16 unk18; } CptPart;
extern u16 D_00596790[];
extern u16 D_005967A8[];
/* code */
/* Sets a monitor frame part's rectangle from the position table of monitor `kind` (size 0xAE x 0x94). */
void func_0055A4E0(CptPart *part, s32 kind)
{
    part->unkA = D_00596790[kind];
    part->unkC = D_005967A8[kind];
    part->unkE = part->unkA + 0xAE;
    part->unk10 = part->unkC + 0x94;
}
