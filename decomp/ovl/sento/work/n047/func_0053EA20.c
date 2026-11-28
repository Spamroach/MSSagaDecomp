#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 arg5, s16 arg6);
extern void func_00536820(u16 id, u16 value);
/* code */
/* Registers a random number (3..6) of hit effects per wave, each wave delayed 25 frames more. */
void func_0053EA20(u8 unit, u8 target, u8 kind, u8 delay, u8 waves)
{
    s32 count;
    s32 wave;
    s32 i;
    u16 start;

    count = (RND_Godo0() >> 30) + 3;
    for (wave = 0; wave < waves; wave++) {
        for (i = 0; i < count; i++) {
            start = delay + ((RND_Godo0() >> 8) * 20 >> 24);
            SEF_FuncRgst(kind, unit, target, 0, 0, start, 1);
            func_00536820(0x119, start);
        }
        delay += 25;
    }
}
