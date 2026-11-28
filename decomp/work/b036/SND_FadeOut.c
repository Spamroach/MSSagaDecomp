#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndRpcClient {
    u8 pad0[0x40];
    s32 unk40;
} SndRpcClient;
extern s32 SND_ExecRPC(SndRpcClient *client, u32 cmd, s32 arg);
extern SndRpcClient D_00442FC0;
extern s32 D_00443094;
extern s32 D_00443098;
extern s32 D_0044309C;
/* code */
/* Starts a fade-out over `frames` frames: polls the driver for the current volume, then stores the frame count, volume and per-frame step (at least 1). */
s32 SND_FadeOut(s32 frames)
{
    s32 volume;
    s32 step;

    do {
        SND_ExecRPC(&D_00442FC0, 0x80000013, 0);
    } while ((volume = D_00442FC0.unk40) == 0);
    D_00443094 = frames;
    D_00443098 = volume;
    step = volume / frames;
    /* Never true after the loop, but it keeps gcse from hoisting %hi(D_0044309C) out of the loop. */
    if (volume == 0) {
        return 0;
    }
    if (step <= 0) {
        D_0044309C = 1;
    } else {
        D_0044309C = step;
    }
    return 0;
}
