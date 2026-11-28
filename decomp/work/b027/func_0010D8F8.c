#include "common.h"
#include "game_decls.h"
/* decls */
/* State of the resumable LZ decompressor (func_0010D8F8). */
typedef struct LzWork {
    u8 flags;       /* current flag byte: bit set = back-reference token */
    u8 state;       /* resume point when input ran out */
    u8 bit;         /* current bit of flags (0..7) */
    u8 pad3;
    u16 code;       /* current 16-bit token */
    u8 pad6[2];
    u8 *dst;        /* output buffer */
    u8 padC[4];
    s32 dstSize;    /* output size */
    s32 srcPos;     /* read position in the input */
    s32 dstPos;     /* write position in the output */
    s16 dist;       /* back-reference distance */
    s16 count;      /* bytes left in the current run */
} LzWork;
extern void *func_0010DF10(void *dst, u8 value, s32 n);
/* code */
/* Decompresses up to `avail` input bytes; returns the output size when done, or minus the bytes written so far. */
s32 func_0010D8F8(LzWork *w, u8 *src, s32 avail)
{
    u16 code;
    s32 n;

top:
    if (w->state == 0 && avail >= 25) {
        avail--;
        w->flags = src[w->srcPos++];
        for (w->bit = 0; w->bit < 8; w->bit++) {
            if (!((w->flags >> w->bit) & 1)) {
                avail--;
                w->dst[w->dstPos++] = src[w->srcPos++];
            } else {
                avail -= 2;
                code = src[w->srcPos++];
                code |= src[w->srcPos++] << 8;
                w->code = code;
                switch (w->code & 0xF) {
                case 0:
                    w->count = src[w->srcPos++] + 16;
                    w->dist = w->code >> 4;
                    avail--;
                    while (w->count > 0) {
                        *(w->dst + w->dstPos) = *(w->dst + w->dstPos - w->dist);
                        w->dstPos++;
                        w->count--;
                    }
                    break;
                case 1:
                    w->count = ((w->code >> 4) & 0xF) + 3;
                    func_0010DF10(w->dst + w->dstPos, w->code >> 8, w->count);
                    w->dstPos += w->count;
                    w->count = 0;
                    break;
                case 2:
                    w->state = 7;
                    w->count = (w->code >> 4) + 18;
                    if (avail < w->count + (8 - w->bit) * 3) {
                        goto dispatch;
                    }
                    while (w->count != 0) {
                        avail--;
                        w->dst[w->dstPos++] = src[w->srcPos++];
                        w->count--;
                    }
                    break;
                default:
                    w->count = w->code & 0xF;
                    w->dist = w->code >> 4;
                    while (w->count > 0) {
                        *(w->dst + w->dstPos) = *(w->dst + w->dstPos - w->dist);
                        w->dstPos++;
                        w->count--;
                    }
                    break;
                }
            }
            if (w->dstPos >= w->dstSize) {
                return w->dstPos;
            }
        }
        w->bit = 0;
        w->state = 0;
        goto top;
    }
dispatch:
    switch (w->state) {
    case 0:
    default:
        w->state = 0;
        if (avail <= 0) {
            goto suspend;
        }
        avail--;
        w->flags = src[w->srcPos++];
    case 1:
    state1:
        w->state = 1;
        if (avail <= 0) {
            goto suspend;
        }
        if (!((w->flags >> w->bit) & 1)) {
    case 8:
            w->state = 8;
            avail--;
            w->dst[w->dstPos++] = src[w->srcPos++];
            break;
        }
    case 2:
        w->state = 2;
        if (avail <= 0) {
            goto suspend;
        }
        avail--;
        w->code = src[w->srcPos++];
    case 3:
        w->state = 3;
        if (avail <= 0) {
            goto suspend;
        }
        avail--;
        w->code |= src[w->srcPos++] << 8;
    case 4:
        w->state = 4;
        if (avail <= 0) {
            goto suspend;
        }
        switch (w->code & 0xF) {
        case 0:
            w->count = src[w->srcPos++] + 16;
            w->dist = w->code >> 4;
            while (w->count > 0) {
                *(w->dst + w->dstPos) = *(w->dst + w->dstPos - w->dist);
                w->dstPos++;
                w->count--;
            }
            break;
        case 1:
            w->count = ((w->code >> 4) & 0xF) + 3;
            func_0010DF10(w->dst + w->dstPos, w->code >> 8, w->count);
            w->dstPos += w->count;
            w->count = 0;
            break;
        case 2:
            w->state = 7;
            w->count = (w->code >> 4) + 18;
        state7:
            if (avail < w->count) {
                n = avail;
            } else {
                n = w->count;
            }
            w->count -= n;
            avail -= n;
            while (n != 0) {
                n--;
                w->dst[w->dstPos++] = src[w->srcPos++];
            }
            if (w->count > 0) {
                goto suspend;
            }
            break;
        default:
            w->count = w->code & 0xF;
            w->dist = w->code >> 4;
            while (w->count != 0) {
                *(w->dst + w->dstPos) = *(w->dst + w->dstPos - w->dist);
                w->dstPos++;
                w->count--;
            }
            break;
        }
        break;
    case 7:
        goto state7;
    }
    w->state = 0;
    w->bit++;
    if (w->dstPos >= w->dstSize) {
        return w->dstPos;
    }
    if (w->bit < 8) {
        goto state1;
    }
    w->bit = 0;
    goto top;
suspend:
    return -w->dstPos;
}
