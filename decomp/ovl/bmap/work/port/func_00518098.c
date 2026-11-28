#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern CeWork D_005A6200;
extern s32 func_00518368(s32 *def, u8 *data, u8 *bits, CeWork *work);
extern u32 func_00518B48(u32 value, s32 bits);
extern s32 func_00518AA0(s32 value);
extern u32 func_00518AC8(u32 desc, u8 wide);
extern u16 func_00518AE8(u32 desc);
extern void func_00518B60(u8 *buf, s32 bitPos, s32 value);
extern s32 func_00518AA8(u32 desc, u8 wide);
extern u16 func_00518B28(u16 value, s32 bits);
extern u8 func_00518B08(u8 value, s32 bits);
/* code */
/* Packs every member of the structure described by def into the bit stream (nested structures one level deep). */
s32 func_00518098(s32 *def, u8 *data, u8 *bits)
{
    u32 type;
    s32 count;
    u32 size;
    s32 bitCount;
    s32 baseOfs;
    s32 next;
    u32 value;
    s32 i;
    s32 j;
    u8 *src;

    while ((D_005A6200.dataOfs = def[D_005A6200.defIdx]) != -1) {
        type = def[D_005A6200.defIdx + 1];
        if (func_00518AA0(type) == 0) {
            count = func_00518AA8(type, 0);
            size = func_00518AC8(type, 0);
            bitCount = func_00518AE8(type);
            for (i = 0; i < count; i++) {
                src = data + D_005A6200.dataOfs;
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
                    func_00518B60(bits, D_005A6200.bitPos, (value >> (bitCount - j)) & 1);
                    D_005A6200.bitPos++;
                }
                D_005A6200.dataOfs += size;
            }
            D_005A6200.defIdx += 2;
        } else {
            baseOfs = def[D_005A6200.defIdx];
            count = func_00518AA8(type, 1);
            size = func_00518AC8(type, 1);
            D_005A6200.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_005A6200.dataOfs = def[D_005A6200.defIdx];
                next = func_00518368(def, data + baseOfs + D_005A6200.dataOfs + i * size, bits, &D_005A6200);
            }
            D_005A6200.defIdx = next + 2;
        }
    }
}
