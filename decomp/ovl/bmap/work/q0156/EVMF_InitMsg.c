#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 EVMF_InitMsg(s32 msgNo);
extern void MSF_Init(void);
extern s16 D_0063EE38[1];
extern s16 D_00597158[2];
extern s32 D_00649248[8];
extern s16 D_00597160[2];
extern s32 D_0063EE2C;
extern s16 D_0063EE30[1];
extern u8 D_0063EE48[0x4000];
/* code */
/* Starts loading event message file msgNo (if any) and resets the message system and window state; 0 if the read could not be queued. */
s32 EVMF_InitMsg(s32 msgNo)
{
    s32 i;
    u32 j;

    D_00597158[0] = msgNo;
    D_00597160[1] = -1;
    D_00597160[0] = -1;
    if (msgNo >= 0) {
        D_00597160[0] = _DISC_RegistReadFile(msgNo, 4, (u32)D_0063EE48);
        if (D_00597160[0] < 0) {
            return 0;
        }
    }
    MSF_Init();
    D_0063EE2C = 0;
    for (i = 0; i < 1; i++) {
        D_0063EE30[i] = D_0063EE38[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        D_00649248[j] = 0;
    }
    return 1;
}
