#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void sceVu0Normalize(f32 v0[4], f32 v1[4]);
extern f32 sceVu0InnerProduct(f32 v0[4], f32 v1[4]);
/* code */
/* Projects vec onto the direction of axis: out = normalize(axis) * dot(vec, normalize(axis)). */
void func_00534F98(f32 out[4], f32 vec[4], f32 axis[4])
{
    f32 dir[4];
    f32 dot;

    sceVu0Normalize(dir, axis);
    dot = sceVu0InnerProduct(vec, dir);
    out[0] = dir[0] * dot;
    out[1] = dir[1] * dot;
    out[2] = dir[2] * dot;
    out[3] = 1.0f;
}
