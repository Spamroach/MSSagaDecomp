#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct CeWork {
    s32 dataOfs;
    s32 defIdx;
    s32 bitPos;
} CeWork;
extern CeWork D_00543500;
extern s32 func_005175F8(s32 type);
extern s32 func_00517600(u32 type, u8 isStruct);
extern u32 func_00517620(u32 type, u8 isStruct);
extern u16 func_00517640(u32 desc);
extern u8 func_00517660(u8 value, s32 bitCount);
extern u16 func_00517680(u16 value, s32 bitCount);
extern u32 func_005176A0(u32 value, s32 bitCount);
extern void func_005176B8(u8 *bits, s32 bitPos, s32 bit);
extern s32 func_00516EC0(s32 *def, u8 *data, u8 *bits, CeWork *work);
/* code */
/* Packs every member of the structure described by def into the bit stream (nested structures one level deep). */
s32 func_00516BF0(s32 *def, u8 *data, u8 *bits)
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

    while ((D_00543500.dataOfs = def[D_00543500.defIdx]) != -1) {
        type = def[D_00543500.defIdx + 1];
        if (func_005175F8(type) == 0) {
            count = func_00517600(type, 0);
            size = func_00517620(type, 0);
            bitCount = func_00517640(type);
            for (i = 0; i < count; i++) {
                src = data + D_00543500.dataOfs;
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
                    func_005176B8(bits, D_00543500.bitPos, (value >> (bitCount - j)) & 1);
                    D_00543500.bitPos++;
                }
                D_00543500.dataOfs += size;
            }
            D_00543500.defIdx += 2;
        } else {
            baseOfs = def[D_00543500.defIdx];
            count = func_00517600(type, 1);
            size = func_00517620(type, 1);
            D_00543500.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_00543500.dataOfs = def[D_00543500.defIdx];
                next = func_00516EC0(def, data + baseOfs + D_00543500.dataOfs + i * size, bits, &D_00543500);
            }
            D_00543500.defIdx = next + 2;
        }
    }
}
