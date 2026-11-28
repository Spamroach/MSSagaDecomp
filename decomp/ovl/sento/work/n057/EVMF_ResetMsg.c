#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct MrgArchive { u32 magic; u32 unk4; u32 count; u32 offsets[1]; } MrgArchive;
extern s16 D_005E1C90;
extern s32 D_005E1C94;
extern s16 D_005E1C98[1];
extern u8 D_005E1CB0[0x4000];
extern u8 D_005E5CB0[0x4000];
extern void *func_005557F8(MrgArchive *archive, s32 index);
extern s32 MSF_MsgAdd(s32 id, void *msgData, s32 arg2);
/* code */
/* Swaps the current window's message file for msgNo (event or NPC file): first call queues the read, a later call adds it once loaded; 0 when done. */
s32 EVMF_ResetMsg(s32 msgNo, s32 isNpc)
{
    u8 *file;
    s16 state;

    if (isNpc) {
        file = D_005E5CB0;
    } else {
        file = D_005E1CB0;
    }
    state = D_005E1C98[D_005E1C94];
    switch (state) {
    case 0:
        if (msgNo < 0) {
            return 0;
        }
        MSF_MsgAdd(D_005E1C94, func_005557F8((MrgArchive *)file, 0), 0);
        D_005E1C90 = _DISC_RegistReadFile(msgNo, 4, (u32)file);
        if (D_005E1C90 >= 0) {
            D_005E1C98[D_005E1C94]++;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(D_005E1C90) != state) {
            return 1;
        }
        MSF_MsgAdd(D_005E1C94, func_005557F8((MrgArchive *)file, 0), 1);
        D_005E1C98[D_005E1C94] = 0;
        return 0;
    }
    return 1;
}
