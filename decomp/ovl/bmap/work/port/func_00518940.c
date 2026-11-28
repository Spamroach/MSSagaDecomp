#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u32 func_00518CB0(u16 type, u32 value, u16 bits);
extern u32 func_00518C10(u8 *data, s32 bitPos, u32 code);
extern u16 func_00518AF8(u32 desc);
extern u32 func_00518AC8(u32 desc, u8 wide);
extern u16 func_00518AE8(u32 desc);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern s32 func_00518AA8(u32 desc, u8 wide);
/* code */
/* Unpacks one plain member (all its elements) from the bit stream into the output record. */
void func_00518940(u8 *data, u8 *bits, u32 type, CeWork *work)
{
    s32 i;
    s32 value;
    u8 *dst;

    for (i = 0; i < func_00518AA8(type, 0); i++) {
        value = func_00518C10(bits, work->bitPos, type);
        value = func_00518CB0(func_00518AF8(type), value, func_00518AE8(type));
        dst = data + work->dataOfs;
        switch (func_00518AC8(type, 0)) {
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
        work->bitPos += func_00518AE8(type);
        work->dataOfs += func_00518AC8(type, 0);
    }
}
