#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s16 D_0059CAD0[2];
extern s16 D_0059CAD8[2];
extern u8 D_005E5CB0[0x4000];
/* code */
/* Starts loading NPC message file msgNo (if any); 0 if the read could not be queued. */
s32 EVMF_InitNpcMsg(s32 msgNo)
{
    D_0059CAD0[1] = msgNo;
    D_0059CAD8[1] = -1;
    if (msgNo >= 0) {
        D_0059CAD8[1] = _DISC_RegistReadFile(msgNo, 4, (u32)D_005E5CB0);
        if (D_0059CAD8[1] < 0) {
            return 0;
        }
    }
    return 1;
}
