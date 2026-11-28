#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct CeWork {
    s32 dataOfs;
    s32 defIdx;
    s32 bitPos;
} CeWork;
extern s32 func_005175F8(s32 type);
extern s32 func_00517600(u32 type, u8 isStruct);
extern u32 func_00517620(u32 type, u8 isStruct);
extern u16 func_00517640(u32 desc);
extern u8 func_00517660(u8 value, s32 bitCount);
extern u16 func_00517680(u16 value, s32 bitCount);
extern u32 func_005176A0(u32 value, s32 bitCount);
extern void func_005176B8(u8 *bits, s32 bitPos, s32 bit);
/* code */
/* Packs the plain members of one nested structure element; returns the definition index after them. */
s32 func_00516EC0(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx;
    u32 type;
    s32 count;
    u32 size;
    s32 bitCount;
    u32 value;
    s32 i;
    s32 j;
    u8 *src;

    idx = work->defIdx;
    while ((work->dataOfs = def[idx]) != -1) {
        type = def[idx + 1];
        if (func_005175F8(type) == 0) {
            count = func_00517600(type, 0);
            size = func_00517620(type, 0);
            bitCount = func_00517640(type);
            for (i = 0; i < count; i++) {
                src = data + work->dataOfs;
                switch (size) {
                case 1:
                    value = func_00517660(*src, bitCount);
                    break;
                case 2:
                    value = func_00517680(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_005176A0(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_005176B8(bits, work->bitPos, (value >> (bitCount - j)) & 1);
                    work->bitPos++;
                }
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}
