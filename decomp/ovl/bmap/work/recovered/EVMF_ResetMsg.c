#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern s16 D_0063EE28;
extern s32 D_0063EE2C;
extern s16 D_0063EE30[1];
extern u8 D_0063EE48[0x4000];
extern u8 D_00642E48[0x4000];
extern void *func_00561C70(MrgArchive *archive, s32 index);
extern s32 MSF_MsgAdd(s32 id, void *msgData, s32 arg2);
/* code */
s32 EVMF_ResetMsg(s32 msgNo, s32 isNpc)
{
    u8 *file;
    s16 state;

    if (isNpc) {
        file = D_00642E48;
    } else {
        file = D_0063EE48;
    }
    state = D_0063EE30[D_0063EE2C];
    switch (state) {
    case 0:
        if (msgNo < 0) {
            return 0;
        }
        MSF_MsgAdd(D_0063EE2C, func_00561C70((MrgArchive *)file, 0), 0);
        D_0063EE28 = _DISC_RegistReadFile(msgNo, 4, (u32)file);
        if (D_0063EE28 >= 0) {
            D_0063EE30[D_0063EE2C]++;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(D_0063EE28) != state) {
            return 1;
        }
        MSF_MsgAdd(D_0063EE2C, func_00561C70((MrgArchive *)file, 0), 1);
        D_0063EE30[D_0063EE2C] = 0;
        return 0;
    }
    return 1;
}
