#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SEF_FuncRgst2(u16 kind, u8 unit, u8 target, u16 arg3, f32 *scale, u8 *color, u16 pattern, u16 delay, s16 arg8);
extern u8 D_00595300[][3];
/* code */
/* Registers three hit effects on a unit, scaled by the enemy's size, with patterns rotated randomly from a table. */
void func_0053E4B0(u8 unit, u8 target, u8 kind, u8 delay, u8 arg4)
{
    f32 scale[3];
    u8 color[4];
    f32 size;
    u32 row;
    u8 col;
    s32 reverse;

    scale[0] = scale[1] = scale[2] = 1.5f;
    color[1] = color[2] = color[3] = 0xFF;
    color[0] = 0xFF;
    if (unit >= 6) {
        size = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2].unk20 / 10.0f;
        scale[0] = scale[1] = scale[2] = size;
        if (size < 1.5f) {
            scale[2] = 1.5f;
            scale[1] = 1.5f;
            scale[0] = 1.5f;
        }
    }
    row = RND_Godo0() >> 30;
    col = (u32)((RND_Godo0() >> 8) * 3) >> 24;
    if ((s32)RND_Godo0() < 0) {
        reverse = 1;
    } else {
        reverse = 0;
    }
    SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_00595300[row][col], delay, arg4);
    if (!reverse) {
        col++;
        if (col >= 3) {
            col = 0;
        }
    } else {
        if (col == 0) {
            col = 3;
        }
        col--;
    }
    SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_00595300[row][col], delay + 4, arg4);
    if (!reverse) {
        col++;
        if (col >= 3) {
            col = 0;
        }
    } else {
        if (col == 0) {
            col = 3;
        }
        col--;
    }
    SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_00595300[row][col], delay + 8, arg4);
}
