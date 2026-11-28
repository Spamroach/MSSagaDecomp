#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRecBD8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u16 unk20[10]; u8 unk34[11]; u8 pad3F; s32 unk40; s32 unk44; } GlbRecBD8;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
/* code */
/* Returns the total number of upgrades (three kinds) of a unit: no >= 0 is a custom unit, no < 0 is stock unit -no - 1. */
s32 func_00570318(s32 no)
{
    if (no < 0) {
        GlbRecBD8 *ms = (GlbRecBD8 *)(no * -sizeof(GlbRecBD8) + (0x01FDDBD8 - sizeof(GlbRecBD8)));

        return ms->unk12 + ms->unk13 + ms->unk14;
    } else {
        GlbRec1DA8 *unit = &((GlbRec1DA8 *)0x01FDEDA8)[no];

        return unit->unk12 + unit->unk13 + unit->unk14;
    }
}
