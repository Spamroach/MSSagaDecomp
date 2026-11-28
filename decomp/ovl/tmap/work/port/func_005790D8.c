#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern u32 func_00579260(u32 desc, u8 wide);
extern u16 func_00579290(u32 desc);
extern u32 func_005793A8(u8 *data, s32 bitPos, u32 code);
extern u32 func_00579448(u16 type, u32 value, u16 bits);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern u16 func_00579280(u32 desc);
extern s32 func_00579240(u32 desc, u8 wide);
/* code */
/* Unpacks one plain member (all its elements) from the bit stream into the output record. */
void func_005790D8(u8 *data, u8 *bits, u32 type, CeWork *work)
{
    s32 i;
    s32 value;
    u8 *dst;

    for (i = 0; i < func_00579240(type, 0); i++) {
        value = func_005793A8(bits, work->bitPos, type);
        value = func_00579448(func_00579290(type), value, func_00579280(type));
        dst = data + work->dataOfs;
        switch (func_00579260(type, 0)) {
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
        work->bitPos += func_00579280(type);
        work->dataOfs += func_00579260(type, 0);
    }
}
