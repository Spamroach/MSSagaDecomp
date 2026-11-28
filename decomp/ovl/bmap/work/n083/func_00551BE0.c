#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvMainWork { u8 pad0[2]; s16 step; u8 pad4[0xA]; s16 mode; u32 flags; u8 pad14[0x4C]; s16 unk60; s16 unk62; u32 unk64; } CmmvMainWork;
extern void EVMF_ExitMsg(void);
extern void MNMF_MapMenuMsgExit(void);
extern void HFaceAnimDelTask(void);
/* code */
/* Closes the event message, map menu message, pachi effect and face animation once. */
void func_00551BE0(CmmvMainWork *work)
{
    if (!(work->flags & 0x08000000)) {
        work->flags |= 0x08000000;
        EVMF_ExitMsg();
        MNMF_MapMenuMsgExit();
        EVPF_PachiStop();
        HFaceAnimDelTask();
    }
}
