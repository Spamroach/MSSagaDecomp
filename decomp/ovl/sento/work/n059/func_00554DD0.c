#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s16 D_0059CAE2;
extern void EVPF_PakPause(s32 pause);
/* code */
/* Event command: pauses (value != 0) or resumes the event pack playback and records the pause state. */
void func_00554DD0(s32 arg0, s32 arg1, s32 pause)
{
    if (pause) {
        EVPF_PakPause(0);
        D_0059CAE2 = 1;
    } else {
        EVPF_PakPause(1);
        D_0059CAE2 = 0;
    }
}
