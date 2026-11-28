#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s16 D_0059CAD0[2];
extern s16 D_0059CAD8[2];
extern s32 D_005E1C94;
extern s16 D_005E1C98[1];
extern s16 D_005E1CA0[1];
extern u8 D_005E1CB0[0x4000];
extern s32 D_005EC0B0[8];
extern void MSF_Init(void);
/* code */
/* Starts loading event message file msgNo (if any) and resets the message system and window state; 0 if the read could not be queued. */
s32 EVMF_InitMsg(s32 msgNo)
{
    s32 i;
    u32 j;

    D_0059CAD0[0] = msgNo;
    D_0059CAD8[1] = -1;
    D_0059CAD8[0] = -1;
    if (msgNo >= 0) {
        D_0059CAD8[0] = _DISC_RegistReadFile(msgNo, 4, (u32)D_005E1CB0);
        if (D_0059CAD8[0] < 0) {
            return 0;
        }
    }
    MSF_Init();
    D_005E1C94 = 0;
    for (i = 0; i < 1; i++) {
        D_005E1C98[i] = D_005E1CA0[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        D_005EC0B0[j] = 0;
    }
    return 1;
}
