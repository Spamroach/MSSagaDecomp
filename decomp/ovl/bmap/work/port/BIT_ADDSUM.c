#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
/* Scrambles size bytes of src with key into work (key, data, 16-bit sum) and packs that into 255-byte blocks with a sum byte each. */
s32 BIT_ADDSUM(u16 *src, u8 *work, u8 *dst, s32 size, u16 key)
{
    s32 i;
    s32 j;
    s32 sum;
    s32 total;
    s32 blocks;
    s32 len;
    u16 offset;
    u16 *in;
    u16 *wp;
    u8 *bp;

    /* word count first, later the payload size (key + data + sum, word aligned) */
    total = size / 2;
    total += size & 1;
    in = src;
    offset = 0;
    *(u16 *)work = key;
    wp = (u16 *)(work + 2);
    for (i = 0; i < total; i++) {
        *wp++ = *in++ ^ (key + offset);
        offset += 2;
    }
    bp = work + 2;
    sum = 0;
    for (i = 0; i < size; i++) {
        sum += *bp++;
    }
    total = size & 1;
    total = (total == 0) ? size + 4 : size + 5;
    *wp = sum;
    if (total % 255 == 0) {
        blocks = total / 255;
    } else {
        blocks = total / 255 + 1;
    }
    for (i = 0; i < blocks; i++) {
        if (total / ((i + 1) * 255) != 0) {
            len = 255;
        } else {
            len = total % 255;
        }
        bp = dst;
        for (j = 0; j < 255; j++) {
            if (j < len) {
                *dst = *work++;
            } else {
                *dst = 0;
            }
            dst++;
        }
        sum = 0;
        for (j = 0; j < 255; j++) {
            sum += *bp++;
        }
        *dst++ = sum;
    }
    return 1;
}
