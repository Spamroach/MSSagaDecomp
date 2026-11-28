#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059AD20;
typedef struct EvpfPakWork { u8 pad0[0xC]; s32 unkC; u32 flags; } EvpfPakWork;
/* code */
void EVPF_PakPause(s32 pause)
{
    EvpfPakWork *work;

    if (D_0059AD20 != NULL) {
        work = (EvpfPakWork *)D_0059AD20->state;
        if (pause != 0) {
            work->flags |= 0x08000000;
            return;
        }
        work->flags &= ~0x08000000;
    }
}
