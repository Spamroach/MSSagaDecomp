#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; s16 stickLatch; s16 stickX; s16 stickY; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
/* code */
/* Clears the player's stick latch once the left stick is released or turned away from the latched direction. */
void func_00525EC8(void)
{
    s16 x, y, len;
    s16 latchLen;
    s16 dirX, dirY;
    s16 padX, padY;

    if (FMAP_glb_player.stickLatch == 0) {
        return;
    }
    if (FMAP_glb_player.stickLatch == 1) {
        x = (f32)sys_padL3X[0];
        y = (f32)sys_padL3Y[0];
        len = sqrt((f32)(x * x) + (f32)(y * y)) + 1.0;
        latchLen = sqrt((f32)(FMAP_glb_player.stickX * FMAP_glb_player.stickX)
                        + (f32)(FMAP_glb_player.stickY * FMAP_glb_player.stickY)) + 1.0;
        dirX = (x << 7) / len;
        dirY = (y << 7) / len;
        if (dirX * (s16)((FMAP_glb_player.stickX << 7) / latchLen)
            + dirY * (s16)((FMAP_glb_player.stickY << 7) / latchLen) < 0x376C) {
            FMAP_glb_player.stickLatch = 0;
            return;
        }
    }
    padX = sys_padL3X[0];
    padY = sys_padL3Y[0];
    if (padX == 0 && padY == 0) {
        FMAP_glb_player.stickLatch = 0;
    }
}
