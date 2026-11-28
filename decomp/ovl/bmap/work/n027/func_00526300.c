#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void sceVu0CopyVector(f32 v0[4], f32 v1[4]);
extern void sceVu0Normalize(f32 v0[4], f32 v1[4]);
extern void sceVu0MulMatrix(f32 m0[4][4], f32 m1[4][4], f32 m2[4][4]);
/* code */
/* Builds a rotation matrix (yaw, then pitch) that turns the +Z axis toward `dir`; returns 0 for a zero vector. */
s32 func_00526300(f32 m[4][4], f32 dir[4])
{
    f32 v[4];
    f32 n[4];
    f32 pitch[4][4];
    f32 yaw[4][4];

    if (dir[0] == 0.0 && dir[1] == 0.0 && dir[2] == 0.0f) {
        return 0;
    }
    sceVu0CopyVector(v, dir);
    sceVu0UnitMatrix(yaw);
    sceVu0UnitMatrix(pitch);
    if (v[0] != 0.0 || v[2] != 0.0) {
        n[0] = v[0];
        n[1] = 0.0f;
        n[2] = v[2];
        n[3] = 1.0f;
        sceVu0Normalize(n, n);
        yaw[0][0] = n[2];
        yaw[0][2] = n[0];
        yaw[2][0] = -n[0];
        yaw[2][2] = n[2];
        sceVu0ApplyMatrix(v, yaw, v);
        yaw[2][0] = n[0];
        yaw[0][2] = -n[0];
    }
    if (v[2] != 0.0 || v[1] != 0.0) {
        n[0] = 0.0f;
        n[1] = v[1];
        n[2] = v[2];
        n[3] = 1.0f;
        sceVu0Normalize(n, n);
        pitch[1][1] = n[2];
        pitch[1][2] = -n[1];
        pitch[2][1] = n[1];
        pitch[2][2] = n[2];
    }
    sceVu0MulMatrix(m, yaw, pitch);
    return 1;
}
