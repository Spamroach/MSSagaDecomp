#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_0059716A;
extern void EVPF_PakPause(s32 pause);
/* code */
void func_00561248(s32 arg0, s32 arg1, s32 pause)
{
    if (pause) {
        EVPF_PakPause(0);
        D_0059716A = 1;
    } else {
        EVPF_PakPause(1);
        D_0059716A = 0;
    }
}
