#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1C8;
typedef struct EvpfPakWork { u8 pad0[0xC]; s32 unkC; u32 flags; } EvpfPakWork;
/* code */
/* Pauses (pause != 0) or resumes the running face/lip-sync pack player. */
void EVPF_PakPause(s32 pause)
{
    EvpfPakWork *work;

    if (D_0059E1C8 != NULL) {
        work = (EvpfPakWork *)D_0059E1C8->state;
        if (pause != 0) {
            work->flags |= 0x08000000;
            return;
        }
        work->flags &= ~0x08000000;
    }
}
