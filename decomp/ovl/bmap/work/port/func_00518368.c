#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u32 func_00518B48(u32 value, s32 bits);
extern s32 func_00518AA0(s32 value);
extern u32 func_00518AC8(u32 desc, u8 wide);
extern u16 func_00518AE8(u32 desc);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern void func_00518B60(u8 *buf, s32 bitPos, s32 value);
extern s32 func_00518AA8(u32 desc, u8 wide);
extern u16 func_00518B28(u16 value, s32 bits);
extern u8 func_00518B08(u8 value, s32 bits);
/* code */
/* Packs the plain members of one nested structure element; returns the definition index after them. */
s32 func_00518368(s32 *def, u8 *data, u8 *bits, CeWork *work)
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
        if (func_00518AA0(type) == 0) {
            count = func_00518AA8(type, 0);
            size = func_00518AC8(type, 0);
            bitCount = func_00518AE8(type);
            for (i = 0; i < count; i++) {
                src = data + work->dataOfs;
                switch (size) {
                case 1:
                    value = func_00518B08(*src, bitCount);
                    break;
                case 2:
                    value = func_00518B28(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_00518B48(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_00518B60(bits, work->bitPos, (value >> (bitCount - j)) & 1);
                    work->bitPos++;
                }
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}
