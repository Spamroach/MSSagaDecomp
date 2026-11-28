#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KakuninWinParam { s32 unk0; s32 choice[3]; u16 *msg16; s32 *msg32; s32 choiceCount; u8 type; } KakuninWinParam;
extern void SUBGAMEN_KakuninWinOpen(KakuninWinParam *param);
extern s32 D_006AA0C8[];
extern s32 kakuninMsgStr[];
/* code */
/* Opens the yes/no window for a message; messages 0x23 and 0x24 have their own pair of answers. */
void YESNOMESW_Open(s32 msgNo, s32 *msg)
{
    KakuninWinParam param;
    s32 choice;

    if (msgNo == 0x23) {
        choice = 0;
        *(s32 *)&param.type = 0;
    } else if (msgNo == 0x24) {
        choice = 2;
        *(s32 *)&param.type = 0;
    } else {
        choice = 4;
        *(s32 *)&param.type = 1;
    }
    param.unk0 = kakuninMsgStr[msgNo];
    param.choice[0] = D_006AA0C8[choice];
    param.choice[1] = D_006AA0C8[choice + 1];
    param.choiceCount = 2;
    param.msg32 = msg;
    param.msg16 = NULL;
    SUBGAMEN_KakuninWinOpen(&param);
}
