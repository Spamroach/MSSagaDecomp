#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u32 func_00518CB0(u16 type, u32 value, u16 bits);
extern u32 func_00518C10(u8 *data, s32 bitPos, u32 code);
extern u16 func_00518AF8(u32 desc);
extern s32 func_00518AA0(s32 value);
extern u32 func_00518AC8(u32 desc, u8 wide);
extern u16 func_00518AE8(u32 desc);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern s32 func_00518AA8(u32 desc, u8 wide);
/* code */
/* Unpacks the plain members of one nested structure element; returns the definition index after them. */
s32 func_005187B0(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx = work->defIdx;

    while ((work->dataOfs = def[idx]) != -1) {
        u32 type = def[idx + 1];

        if (func_00518AA0(type) == 0) {
            s32 count = func_00518AA8(type, 0);
            u32 size = func_00518AC8(type, 0);
            u16 bitCount = func_00518AE8(type);
            s32 i;

            for (i = 0; i < count; i++) {
                s32 value = func_00518C10(bits, work->bitPos, type);
                u8 *dst;

                value = func_00518CB0(func_00518AF8(type), value, bitCount);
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
