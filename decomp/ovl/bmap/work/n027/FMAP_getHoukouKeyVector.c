#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void sceVu0CopyVector(f32 v0[4], f32 v1[4]);
extern void sceVu0Normalize(f32 v0[4], f32 v1[4]);
extern double sqrt(double x);
extern s16 D_003C9890;
extern s16 D_003C9898;
extern u16 D_003C98A8;
/* code */
/* Reads the movement direction from the analog stick (or the d-pad) into `out`, scaled by the speed it returns. */
f32 FMAP_getHoukouKeyVector(s32 unused, f32 out[4], f32 walkSpeed, f32 runSpeed, f32 maxSpeed)
{
    f32 vec[4];
    f32 speed;
    s16 stickX;
    s16 stickY;
    u16 buttons;

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    vec[3] = 1.0f;
    stickX = D_003C9890;
    stickY = D_003C9898;
    if (stickX != 0 || stickY != 0) {
        f32 tilt = (sqrt((f32)(stickX * stickX + stickY * stickY)) - 52.3259f) / 75.6741f;

        speed = walkSpeed + (maxSpeed - walkSpeed) * tilt * 1.4285715f;
        if (maxSpeed < speed) {
            speed = runSpeed;
        }
        vec[0] = stickX;
        vec[1] = 0.0f;
        vec[2] = stickY;
        sceVu0Normalize(vec, vec);
    } else {
        buttons = D_003C98A8;
        if (buttons & 0x8000) {
            vec[0] = -1.0f;
        }
        if (buttons & 0x2000) {
            vec[0] += 1.0f;
        }
        if (buttons & 0x1000) {
            vec[2] -= 1.0f;
        }
        if (buttons & 0x4000) {
            vec[2] += 1.0f;
        }
        if (vec[0] == 0.0f && vec[2] == 0.0f) {
            return 0.0f;
        }
        sceVu0Normalize(vec, vec);
        speed = runSpeed;
        if (!(buttons & 0x80)) {
            speed = walkSpeed;
        }
    }
    vec[0] *= speed;
    vec[1] *= speed;
    vec[2] *= speed;
    if (out) {
        sceVu0CopyVector(out, vec);
    }
    return speed;
}
