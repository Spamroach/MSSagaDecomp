#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct CeWork {
    s32 dataOfs;
    s32 defIdx;
    s32 bitPos;
} CeWork;
extern s32 func_005175F8(s32 type);
extern s32 func_00517600(u32 type, u8 isStruct);
extern u32 func_00517620(u32 type, u8 isStruct);
extern u16 func_00517640(u32 desc);
extern u16 func_00517650(u32 desc);
extern u32 func_00517768(u8 *data, s32 bitPos, u32 code);
extern u32 func_00517808(u16 type, u32 value, u16 bits);
/* code */
/* Unpacks the plain members of one nested structure element; returns the definition index after them. */
s32 func_00517308(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx = work->defIdx;

    while ((work->dataOfs = def[idx]) != -1) {
        u32 type = def[idx + 1];

        if (func_005175F8(type) == 0) {
            s32 count = func_00517600(type, 0);
            u32 size = func_00517620(type, 0);
            u16 bitCount = func_00517640(type);
            s32 i;

            for (i = 0; i < count; i++) {
                s32 value = func_00517768(bits, work->bitPos, type);
                u8 *dst;

                value = func_00517808(func_00517650(type), value, bitCount);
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
