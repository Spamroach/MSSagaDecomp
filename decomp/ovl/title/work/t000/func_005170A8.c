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
extern u16 func_00517650(u32 desc);
extern u32 func_00517768(u8 *data, s32 bitPos, u32 code);
extern u32 func_00517808(u16 type, u32 value, u16 bits);
extern s32 func_00517308(s32 *def, u8 *data, u8 *bits, CeWork *work);
/* code */
/* Unpacks every member of the structure described by def from the bit stream (nested structures one level deep). */
s32 func_005170A8(s32 *def, u8 *data, u8 *bits)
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

    while ((D_00543500.dataOfs = def[D_00543500.defIdx]) != -1) {
        type = def[D_00543500.defIdx + 1];
        if (func_005175F8(type) == 0) {
            count = func_00517600(type, 0);
            size = func_00517620(type, 0);
            bitCount = func_00517640(type);
            for (i = 0; i < count; i++) {
                value = func_00517768(bits, D_00543500.bitPos, type);
                value = func_00517808(func_00517650(type), value, bitCount);
                dst = data + D_00543500.dataOfs;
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
                D_00543500.bitPos += bitCount;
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
                next = func_00517308(def, data + baseOfs + D_00543500.dataOfs + i * size, bits, &D_00543500);
            }
            D_00543500.defIdx = next + 2;
        }
    }
}
