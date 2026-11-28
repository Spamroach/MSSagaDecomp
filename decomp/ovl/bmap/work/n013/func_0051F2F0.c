#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_0051F218(f32 m[4][4], f32 q[4]);
extern f32 D_0058DB90[4];
/* code */
/* Rotates the vector D_0058DB90 by the quaternion q (w, x, y, z) into out. */
void func_0051F2F0(f32 out[4], f32 q[4])
{
    f32 m[4][4];

    func_0051F218(m, q);
    sceVu0ApplyMatrix(out, m, D_0058DB90);
}
