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
/* Feeds the next len bytes of a block to the streaming sliding-window decoder. */
s32 PS_DecSlidesContinue(void *src, s32 len)
{
    return func_0010D8F8(&D_00437DA8, src, len);
}
