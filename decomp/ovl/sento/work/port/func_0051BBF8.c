#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
/* code */
/* Returns the first free slot (0-5) of an MS's first equipment list, or -1 when it is full. */
s32 func_0051BBF8(GlbRec1DA8 *ms)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].type == 0xFFFF) {
            return i;
        }
    }
    return -1;
}
