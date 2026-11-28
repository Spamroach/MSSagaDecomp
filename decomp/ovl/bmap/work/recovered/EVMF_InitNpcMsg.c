#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_00597160[2];
extern u8 D_00642E48[0x4000];
extern s16 D_0059715A;
/* code */
s32 EVMF_InitNpcMsg(s32 msgNo)
{
    D_0059715A = msgNo;
    D_00597160[1] = -1;
    if (msgNo >= 0) {
        D_00597160[1] = _DISC_RegistReadFile(msgNo, 4, (u32)D_00642E48);
        if (D_00597160[1] < 0) {
            return 0;
        }
    }
    return 1;
}
