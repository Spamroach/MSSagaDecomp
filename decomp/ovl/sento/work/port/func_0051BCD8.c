#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
/* code */
/* Removes entry idx from both equipment lists of an MS: moves the following entries up and marks the freed last one empty. */
void func_0051BCD8(GlbRec1DA8 **ms, s32 idx)
{
    for (; idx < 5; idx++) {
        (*ms)->unk22[idx].type = (*ms)->unk22[idx + 1].type;
        (*ms)->unk22[idx].part = (*ms)->unk22[idx + 1].part;
        (*ms)->unk3A[idx].type = (*ms)->unk3A[idx + 1].type;
        (*ms)->unk3A[idx].part = (*ms)->unk3A[idx + 1].part;
    }
    (*ms)->unk22[idx].type = 0xFFFF;
    (*ms)->unk22[idx].part = 0xFFFF;
    (*ms)->unk3A[idx].type = 0xFFFF;
    (*ms)->unk3A[idx].part = 0xFFFF;
}
