#include "common.h"
#include "game_decls.h"
/* decls */
/* Header of a PS-compressed block: data starts at offset 0xC. */
typedef struct PsDecHeader {
    s32 unk0;
    s32 unk4;
    s32 size;
} PsDecHeader;
extern void func_0010DF10(void *dst, s32 value, s32 count);
/* code */
/* Decodes a run-length compressed block into dst; returns the number of bytes written. */
s32 PS_DecRunlen(u8 *dst, PsDecHeader *src)
{
    s32 pos = 0;
    s32 total = src->size;
    u8 *in;
    u8 count;
    s8 ctrl;

    if (total > 0) {
        in = (u8 *)src + 0xC;
        do {
            ctrl = *in++;
            if (ctrl < 0) {
                count = 2 - ctrl;
                func_0010DF10(dst + pos, *in, count);
                pos += count;
                in++;
            } else {
                count = ctrl + 1;
                while (count != 0) {
                    dst[pos] = *in++;
                    count--;
                    pos++;
                }
            }
        } while (pos < total);
    }
    return pos;
}
