#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 unk2; u8 unk3; u8 unk4; u8 unk5; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; s16 unk14; s16 unk16; s16 unk18; } CptPart;
/* code */
/* Starts closing a monitor frame part: state 4 (shrink first) when `animate` is nonzero, otherwise state 5 (remove its prims now). */
void func_005596B0(CptPart *part, s32 animate)
{
    part->unk5 = animate;
    if (part->unk5 != 0) {
        part->unk0 = 4;
    } else {
        part->unk0 = 5;
    }
}
