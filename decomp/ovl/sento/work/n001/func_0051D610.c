#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoMainWork { u8 state; u8 unk1; u8 unk2; u8 result; u8 unk4; u8 pad5; u8 unk6; u8 unk7; s8 unk8; s8 unk9; u8 padA[2]; u16 unkC[3]; u16 unk12[3]; s32 unk18; s32 unk1C; s32 unk20; s16 unk24[5]; s16 unk2E[5]; s16 turn; s8 unk3A[4]; s8 unk3E; s8 unk3F; u8 unk40; u8 pad41[0x1F]; } SentoMainWork;
extern u8 sentoScriptBuf[];
/* code */
/* Runs battle script event `kind`: starts it on the first call (returns 1), then returns 4 once it has finished, 0 while it runs. */
s32 func_0051D610(SentoMainWork *work, s8 kind)
{
    if (work->unk4 == 0) {
        EVTHI_StartEvent(sentoScriptBuf, kind);
        work->unk4 = 1;
        return 1;
    }
    if (EVTHI_EventMain() == 1) {
        work->unk4 = 0;
        return 4;
    }
    return 0;
}
