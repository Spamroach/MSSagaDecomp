#include "common.h"
#include "game_decls.h"
/* decls */
/* Header of a PS-compressed block: data starts at offset 0xC. */
typedef struct PsDecHeader {
    s32 unk0;
    s32 unk4;
    s32 size;
} PsDecHeader;
/* Streaming state of the run-length decoder. */
typedef struct PsDecRunlensWork {
    u8 state;
    u8 ctrl;
    u8 value;
    u8 pad3;
    u8 *dst;
    s32 count;
    s32 srcPos;
    s32 outPos;
    s32 unk14;
    s32 total;
} PsDecRunlensWork;
extern PsDecRunlensWork D_00437D88;
extern s32 func_0010D738(PsDecRunlensWork *work, void *src, s32 len);
/* code */
/* Feeds the next len bytes of a block to the streaming run-length decoder. */
s32 PS_DecRunlensContinue(void *src, s32 len)
{
    return func_0010D738(&D_00437D88, src, len);
}
