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
extern void *func_0010DF10(void *dst, s32 value, s32 count);
/* code */
/* Streaming zero-run decoder: consumes up to len bytes of src from the saved state; returns -outPos while it needs more input, outPos when done. */
s32 func_0010D5C0(PsDecZerosWork *work, void *src, s32 len)
{
    s32 n;

    switch (work->state) {
    default:
        while (work->outPos < work->total) {
    case 1:
            work->state = 1;
            if (len <= 0) {
                goto suspend;
            }
            len--;
            n = ((u8 *)src)[work->srcPos++];
            func_0010DF10(work->dst + work->outPos, 0, n);
            work->outPos += n;
    case 2:
            work->state = 2;
            if (len <= 0) {
                goto suspend;
            }
            len--;
            work->count = ((u8 *)src)[work->srcPos++];
    case 3:
            work->state = 3;
            if (len <= 0) {
                goto suspend;
            }
            n = len;
            if (work->count < len) {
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
        }
    }
    return work->outPos;
suspend:
    return -work->outPos;
}
