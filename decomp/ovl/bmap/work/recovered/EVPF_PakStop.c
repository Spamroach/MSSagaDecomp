#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059AD20;
typedef struct EvpfPakWork { u8 pad0[0xC]; s32 unkC; u32 flags; } EvpfPakWork;
extern void func_0057B4C0(s32 handle);
/* code */
void EVPF_PakStop(s32 now)
{
    EvpfPakWork *work;

    if (D_0059AD20 != NULL) {
        work = (EvpfPakWork *)D_0059AD20->state;
        if (now == 0) {
            if (!(work->flags & 0x10000000)) {
                work->flags |= 0x20000000;
            }
        } else {
            func_0057B4C0(work->unkC);
            SYS_DelTask(D_0059AD20);
            D_0059AD20 = NULL;
        }
    }
}
