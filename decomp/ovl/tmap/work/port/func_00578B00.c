#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 func_00579238(s32 value);
extern u32 func_00579260(u32 desc, u8 wide);
extern void func_005792F8(u8 *buf, s32 bitPos, s32 value);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern u8 func_005792A0(u8 value, s32 bits);
extern u32 func_005792E0(u32 value, s32 bits);
extern u16 func_005792C0(u16 value, s32 bits);
extern u16 func_00579280(u32 desc);
extern s32 func_00579240(u32 desc, u8 wide);
/* code */
/* Packs the plain members of one nested structure element; returns the definition index after them. */
s32 func_00578B00(s32 *def, u8 *data, u8 *bits, CeWork *work)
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
        if (func_00579238(type) == 0) {
            count = func_00579240(type, 0);
            size = func_00579260(type, 0);
            bitCount = func_00579280(type);
            for (i = 0; i < count; i++) {
                src = data + work->dataOfs;
                switch (size) {
                case 1:
                    value = func_005792A0(*src, bitCount);
                    break;
                case 2:
                    value = func_005792C0(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_005792E0(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_005792F8(bits, work->bitPos, (value >> (bitCount - j)) & 1);
                    work->bitPos++;
                }
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}
