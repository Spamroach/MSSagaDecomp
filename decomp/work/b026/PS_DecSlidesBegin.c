#include "common.h"
#include "game_decls.h"
/* decls */
/* Header of a PS-compressed block: data starts at offset 0xC. */
typedef struct PsDecHeader {
    s32 unk0;
    s32 unk4;
    s32 size;
} PsDecHeader;
/* Streaming state of the sliding-window (LZ) decoder. */
typedef struct PsDecSlidesWork {
    u8 state;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    s16 unk4;
    u8 pad6[2];
    u8 *dst;
    s32 unkC;
    s32 total;
    s32 srcPos;
    s32 outPos;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} PsDecSlidesWork;
extern PsDecSlidesWork D_00437DA8;
extern s32 func_0010D8F8(PsDecSlidesWork *work, void *src, s32 len);
/* code */
/* Starts a streaming sliding-window decode of a block into dst and feeds the first len bytes. */
s32 PS_DecSlidesBegin(u8 *dst, PsDecHeader *src, s32 len)
{
    s32 total;
    D_00437DA8.state = 0;
    D_00437DA8.unk4 = 0;
    D_00437DA8.unkC = src->unk4;
    total = src->size;
    D_00437DA8.dst = dst;
    D_00437DA8.total = total;
    D_00437DA8.srcPos = 0xC;
    D_00437DA8.unk1C = 0;
    D_00437DA8.unk1E = 0;
    D_00437DA8.unk1 = 0;
    D_00437DA8.unk2 = 0;
    D_00437DA8.unk20 = 0;
    D_00437DA8.outPos = 0;
    return func_0010D8F8(&D_00437DA8, src, len);
}
