#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 func_00579238(s32 value);
extern u32 func_00579260(u32 desc, u8 wide);
extern u16 func_00579290(u32 desc);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern s32 func_00578F48(s32 *def, u8 *data, u8 *bits, CeWork *work);
extern u32 func_005793A8(u8 *data, s32 bitPos, u32 code);
extern u32 func_00579448(u16 type, u32 value, u16 bits);
extern CeWork D_00652830;
extern u16 func_00579280(u32 desc);
extern s32 func_00579240(u32 desc, u8 wide);
/* code */
/* Unpacks every member of the structure described by def from the bit stream (nested structures one level deep). */
s32 func_00578CE8(s32 *def, u8 *data, u8 *bits)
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

    while ((D_00652830.dataOfs = def[D_00652830.defIdx]) != -1) {
        type = def[D_00652830.defIdx + 1];
        if (func_00579238(type) == 0) {
            count = func_00579240(type, 0);
            size = func_00579260(type, 0);
            bitCount = func_00579280(type);
            for (i = 0; i < count; i++) {
                value = func_005793A8(bits, D_00652830.bitPos, type);
                value = func_00579448(func_00579290(type), value, bitCount);
                dst = data + D_00652830.dataOfs;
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
                D_00652830.bitPos += bitCount;
                D_00652830.dataOfs += size;
            }
            D_00652830.defIdx += 2;
        } else {
            baseOfs = def[D_00652830.defIdx];
            count = func_00579240(type, 1);
            size = func_00579260(type, 1);
            D_00652830.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_00652830.dataOfs = def[D_00652830.defIdx];
                next = func_00578F48(def, data + baseOfs + D_00652830.dataOfs + i * size, bits, &D_00652830);
            }
            D_00652830.defIdx = next + 2;
        }
    }
}
