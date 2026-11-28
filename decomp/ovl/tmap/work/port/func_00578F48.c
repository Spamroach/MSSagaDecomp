#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 func_00579238(s32 value);
extern u32 func_00579260(u32 desc, u8 wide);
extern u16 func_00579290(u32 desc);
extern u32 func_005793A8(u8 *data, s32 bitPos, u32 code);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern u32 func_00579448(u16 type, u32 value, u16 bits);
extern u16 func_00579280(u32 desc);
extern s32 func_00579240(u32 desc, u8 wide);
/* code */
/* Unpacks the plain members of one nested structure element; returns the definition index after them. */
s32 func_00578F48(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx = work->defIdx;

    while ((work->dataOfs = def[idx]) != -1) {
        u32 type = def[idx + 1];

        if (func_00579238(type) == 0) {
            s32 count = func_00579240(type, 0);
            u32 size = func_00579260(type, 0);
            u16 bitCount = func_00579280(type);
            s32 i;

            for (i = 0; i < count; i++) {
                s32 value = func_005793A8(bits, work->bitPos, type);
                u8 *dst;

                value = func_00579448(func_00579290(type), value, bitCount);
                dst = data + work->dataOfs;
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
                work->bitPos += bitCount;
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}
