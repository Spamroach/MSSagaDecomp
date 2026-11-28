#include "common.h"
#include "game_decls.h"
/* decls */
/* Header of a PS-compressed block: data starts at offset 0xC. */
typedef struct PsDecHeader {
    s32 unk0;
    s32 unk4;
    s32 size;
} PsDecHeader;
/* Streaming state of the zero-run decoder. */
typedef struct PsDecZerosWork {
    u8 *dst;
    u8 state;
    u8 pad5[3];
    s32 srcPos;
    s32 outPos;
    s32 unk10;
    s32 total;
    s32 count;
} PsDecZerosWork;
extern PsDecZerosWork D_00437D68;
extern s32 func_0010D5C0(PsDecZerosWork *work, void *src, s32 len);
/* code */
/* Feeds the next len bytes of a block to the streaming zero-run decoder. */
s32 PS_DecZerosContinue(void *src, s32 len)
{
    return func_0010D5C0(&D_00437D68, src, len);
}
