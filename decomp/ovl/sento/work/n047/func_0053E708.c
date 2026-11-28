#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SEF_FuncRgst2(u16 kind, u8 unit, u8 target, u16 arg3, f32 *scale, u8 *color, u16 pattern, u16 delay, s16 arg8);
extern void func_00536820(u16 id, u16 value);
extern void func_00536938(u32 startType, u32 stopType, u16 time, u16 delay);
extern u8 D_0059B650[10];
/* code */
/* Schedules a burst of randomly chosen hit effects on a unit over `duration` frames, plus a final one. */
void func_0053E708(u8 unit, u8 target, u8 kind, u16 duration)
{
    f32 scale[3];
    u8 color[4];
    f32 size;
    u8 wait;
    s32 waiting;
    s32 time;
    u8 range;
    u8 pattern;
    u8 last;

    scale[0] = scale[1] = scale[2] = 1.5f;
    color[0] = color[1] = color[2] = color[3] = 0xFF;
    if (unit >= 6) {
        size = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2].unk20 / 10.0f;
        scale[0] = scale[1] = scale[2] = size;
        if (size < 1.5f) {
            scale[0] = scale[1] = scale[2] = 1.5f;
        }
    }
    wait = 5;
    waiting = 0;
    range = duration / 7;
    for (time = 0; time < duration; time++) {
        if (wait == 0) {
            if (!waiting) {
                pattern = (RND_Godo0() >> 8) * range >> 24;
                waiting = 1;
            } else if (pattern == 0) {
                pattern = (RND_Godo0() >> 8) * 10 >> 24;
                if (last == pattern) {
                    pattern += 1 + ((RND_Godo0() >> 8) * 9 >> 24);
                    if (pattern >= 10) {
                        pattern = (u8)(pattern - 10);
                    }
                }
                SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_0059B650[pattern], time, 1);
                last = pattern;
                func_00536820(0x11F, time);
                wait = 5;
                func_00536938(4, 0, 0, time);
                waiting = 0;
            } else {
                pattern--;
            }
        } else {
            wait--;
        }
    }
    pattern = (RND_Godo0() >> 8) * 10 >> 24;
    if (last == pattern) {
        pattern += 1 + ((RND_Godo0() >> 8) * 9 >> 24);
        if (pattern >= 10) {
            pattern = (u8)(pattern - 10);
        }
    }
    SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_0059B650[pattern], duration, 1);
    func_00536820(0x11F, time);
    func_00536938(4, 0, 0, duration);
}
