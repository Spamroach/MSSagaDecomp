#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Sets a stream slot's start volume and starts fading it toward vol (relative to its table volume) over frames. */
s32 DISC_StreamFadeIn(u32 slot, s32 frames, s32 startVol, s32 vol)
{
    s32 adxt;
    s32 soundNo;
    s32 endVol;
    s32 curVol;
    s32 scale;
    s32 step;

    if (slot >= 2) {
        for (;;) {
        }
    }
    if (D_003D7958[slot].unk0 == 0xFFFF) {
        return -1;
    }
    adxt = D_003D7958[slot].unkC;
    if (adxt == 0 || D_00437D48[slot * 3] > 0) {
        return -1;
    }
    if (startVol > 0) {
        curVol = ADXT_GetOutVol(adxt);
    } else {
        curVol = startVol;
    }
    if (curVol < -400) {
        curVol = -400;
    }
    soundNo = SNDDRV_GetSoundNo(D_003D7958[slot].unk0);
    if (vol > 0) {
        endVol = D_00285C18[soundNo];
    } else {
        scale = (vol + 1000) / 10;
        endVol = (D_00285C18[soundNo] + 1000) * scale / 100 - 1000;
    }
    if (frames != 0) {
        step = abs((curVol - endVol) / frames);
    } else {
        frames = 1;
        step = abs(curVol - endVol);
    }
    ADXT_SetOutVol(D_003D7958[slot].unkC, curVol);
    D_00437D48[slot * 3] = frames;
    D_00437D48[slot * 3 + 1] = step;
    D_00437D48[slot * 3 + 2] = 1;
    return 0;
}
