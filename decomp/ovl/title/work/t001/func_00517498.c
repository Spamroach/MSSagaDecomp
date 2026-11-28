#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct CeWork {
    s32 dataOfs;
    s32 defIdx;
    s32 bitPos;
} CeWork;
extern s32 func_00517600(u32 type, u8 isStruct);
extern u32 func_00517620(u32 type, u8 isStruct);
extern u16 func_00517640(u32 type);
extern u16 func_00517650(u32 type);
extern u32 func_00517768(u8 *data, s32 bitPos, u32 code);
extern u32 func_00517808(u16 type, u32 value, u16 bits);
/* code */
/* Unpacks one plain member (all its elements) from the bit stream into the output record. */
void func_00517498(u8 *data, u8 *bits, u32 type, CeWork *work)
{
    s32 i;
    s32 value;
    u8 *dst;

    for (i = 0; i < func_00517600(type, 0); i++) {
        value = func_00517768(bits, work->bitPos, type);
        value = func_00517808(func_00517650(type), value, func_00517640(type));
        dst = data + work->dataOfs;
        switch (func_00517620(type, 0)) {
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
        work->bitPos += func_00517640(type);
        work->dataOfs += func_00517620(type, 0);
    }
}
