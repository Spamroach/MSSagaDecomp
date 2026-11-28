#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 func_00579238(s32 value);
extern u32 func_00579260(u32 desc, u8 wide);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern s32 func_00578B00(s32 *def, u8 *data, u8 *bits, CeWork *work);
extern void func_005792F8(u8 *buf, s32 bitPos, s32 value);
extern u8 func_005792A0(u8 value, s32 bits);
extern u32 func_005792E0(u32 value, s32 bits);
extern u16 func_005792C0(u16 value, s32 bits);
extern CeWork D_00652830;
extern u16 func_00579280(u32 desc);
extern s32 func_00579240(u32 desc, u8 wide);
/* code */
/* Packs every member of the structure described by def into the bit stream (nested structures one level deep). */
s32 func_00578830(s32 *def, u8 *data, u8 *bits)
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

    while ((D_00652830.dataOfs = def[D_00652830.defIdx]) != -1) {
        type = def[D_00652830.defIdx + 1];
        if (func_00579238(type) == 0) {
            count = func_00579240(type, 0);
            size = func_00579260(type, 0);
            bitCount = func_00579280(type);
            for (i = 0; i < count; i++) {
                src = data + D_00652830.dataOfs;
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
                    func_005792F8(bits, D_00652830.bitPos, (value >> (bitCount - j)) & 1);
                    D_00652830.bitPos++;
                }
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
                next = func_00578B00(def, data + baseOfs + D_00652830.dataOfs + i * size, bits, &D_00652830);
            }
            D_00652830.defIdx = next + 2;
        }
    }
}
