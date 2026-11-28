#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1C8;
typedef struct EvpfPakWork { u8 pad0[0xC]; s32 unkC; u32 flags; } EvpfPakWork;
extern void func_0056BBE8(s32 handle);
/* code */
/* Stops the pack player: requests a soft stop (now == 0) or frees it at once. */
void EVPF_PakStop(s32 now)
{
    EvpfPakWork *work;

    if (D_0059E1C8 != NULL) {
        work = (EvpfPakWork *)D_0059E1C8->state;
        if (now == 0) {
            if (!(work->flags & 0x10000000)) {
                work->flags |= 0x20000000;
            }
        } else {
            func_0056BBE8(work->unkC);
            SYS_DelTask(D_0059E1C8);
            D_0059E1C8 = NULL;
        }
    }
}
