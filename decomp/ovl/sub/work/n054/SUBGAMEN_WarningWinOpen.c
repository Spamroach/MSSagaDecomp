#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KakuninWinParam { s32 unk0; s32 choice[3]; u16 *msg16; s32 *msg32; s32 choiceCount; u8 type; } KakuninWinParam;
extern void SUBGAMEN_KakuninWinOpen(KakuninWinParam *param);
extern s32 kakuninMsgStr[];
/* code */
/* Opens a warning window (confirmation window without choices); message 0x1F picks its text by the length of the 0xFFFF-terminated list. */
void SUBGAMEN_WarningWinOpen(s32 msgNo, u16 *msg)
{
    KakuninWinParam param;
    s32 count;
    u16 *p;

    if (msgNo == 0x1F) {
        count = 0;
        while (msg[count] != 0xFFFF) {
            count++;
        }
        msgNo = msgNo + count - 2;
    }
    param.unk0 = kakuninMsgStr[msgNo];
    param.msg16 = msg;
    param.choiceCount = 0;
    param.msg32 = NULL;
    *(s32 *)&param.type = 0;
    SUBGAMEN_KakuninWinOpen(&param);
}
