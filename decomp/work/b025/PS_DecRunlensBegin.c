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
/* Starts a streaming run-length decode of a block into dst and feeds the first len bytes. */
s32 PS_DecRunlensBegin(u8 *dst, PsDecHeader *src, s32 len)
{
    D_00437D88.state = 0;
    D_00437D88.dst = dst;
    D_00437D88.srcPos = 0xC;
    D_00437D88.ctrl = 0;
    D_00437D88.count = 0;
    D_00437D88.outPos = 0;
    D_00437D88.unk14 = src->unk4;
    D_00437D88.total = src->size;
    return func_0010D738(&D_00437D88, src, len);
}
