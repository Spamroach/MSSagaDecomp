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
/* Starts a streaming zero-run decode of a block into dst and feeds the first len bytes. */
s32 PS_DecZerosBegin(u8 *dst, PsDecHeader *src, s32 len)
{
    D_00437D68.dst = dst;
    D_00437D68.state = 1;
    D_00437D68.srcPos = 0xC;
    D_00437D68.outPos = 0;
    D_00437D68.unk10 = src->unk4;
    D_00437D68.total = src->size;
    return func_0010D5C0(&D_00437D68, src, len);
}
