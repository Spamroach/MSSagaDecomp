#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_003CAB80;
extern s32 D_003CAB84;
/* code */
/* Puts the event script to sleep for the given number of frames. */
s32 EVTHI_SetSleepCnt(s32 frames)
{
    D_003CAB80 = 1;
    D_003CAB84 = frames;
    return 0;
}
