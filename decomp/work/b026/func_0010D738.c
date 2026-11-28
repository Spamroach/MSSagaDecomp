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
extern void *func_0010DF10(void *dst, s32 value, s32 count);
/* code */
/* Streaming run-length decoder: consumes up to len bytes of src from the saved state; returns -outPos while it needs more input, outPos when done. */
s32 func_0010D738(PsDecRunlensWork *work, void *src, s32 len)
{
    s32 n;

    switch (work->state) {
    default:
        while (work->outPos < work->total) {
    case 0:
            work->state = 0;
            if (len <= 0) {
                goto suspend;
            }
            len--;
            work->ctrl = ((u8 *)src)[work->srcPos++];
    case 1:
            work->state = 1;
            if (len <= 0) {
                goto suspend;
            }
            if ((s8)work->ctrl < 0) {
                work->count = (u16)(2 - (s8)work->ctrl);
                len--;
                work->value = ((u8 *)src)[work->srcPos++];
                goto fill;
            }
            work->count = (u16)((s8)work->ctrl + 1);
    case 3:
            work->state = 3;
            if (work->count > len) {
                n = len;
            } else {
                n = work->count;
            }
            len -= n;
            work->count -= n;
            while (n != 0) {
                n--;
                work->dst[work->outPos++] = ((u8 *)src)[work->srcPos++];
            }
            if (work->count > 0) {
                goto suspend;
            }
            continue;
    case 2:
        fill:
            work->state = 2;
            if (len <= 0) {
                goto suspend;
            }
            func_0010DF10(work->dst + work->outPos, work->value, work->count);
            work->outPos += work->count;
            work->count = 0;
        }
    }
    return work->outPos;
suspend:
    return -work->outPos;
}
