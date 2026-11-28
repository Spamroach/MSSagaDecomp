#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern s32 func_005187B0(s32 *def, u8 *data, u8 *bits, CeWork *work);
extern CeWork D_005A6200;
extern u32 func_00518CB0(u16 type, u32 value, u16 bits);
extern u32 func_00518C10(u8 *data, s32 bitPos, u32 code);
extern u16 func_00518AF8(u32 desc);
extern s32 func_00518AA0(s32 value);
extern u32 func_00518AC8(u32 desc, u8 wide);
extern u16 func_00518AE8(u32 desc);
extern s32 func_00518AA8(u32 desc, u8 wide);
/* code */
/* Unpacks every member of the structure described by def from the bit stream (nested structures one level deep). */
s32 func_00518550(s32 *def, u8 *data, u8 *bits)
{
    u32 type;
    s32 count;
    u32 size;
    u16 bitCount;
    s32 baseOfs;
    s32 next;
    s32 value;
    s32 i;
    u8 *dst;

    while ((D_005A6200.dataOfs = def[D_005A6200.defIdx]) != -1) {
        type = def[D_005A6200.defIdx + 1];
        if (func_00518AA0(type) == 0) {
            count = func_00518AA8(type, 0);
            size = func_00518AC8(type, 0);
            bitCount = func_00518AE8(type);
            for (i = 0; i < count; i++) {
                value = func_00518C10(bits, D_005A6200.bitPos, type);
                value = func_00518CB0(func_00518AF8(type), value, bitCount);
                dst = data + D_005A6200.dataOfs;
                switch (size) {
                case 1:
                    *dst = value;
                    break;
                case 2:
                    *(u16 *)dst = value;
                    break;
                case 4:
                    *(u32 *)dst = value;
                    break;
                }
                D_005A6200.bitPos += bitCount;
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
                next = func_005187B0(def, data + baseOfs + D_005A6200.dataOfs + i * size, bits, &D_005A6200);
            }
            D_005A6200.defIdx = next + 2;
        }
    }
}
