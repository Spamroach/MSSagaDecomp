#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern s32 D_006A8620[];
extern void SUBGAMEN_KakuninWinOpen(KakuninWinParam *param);

/* code */
/* Opens the auto-equip window: a confirmation window with three choices. */
void SUBGAMEN_SelectArmWinOpen(void)
{
    KakuninWinParam param;

    param.unk0 = kakuninMsgStr[0];
    param.choice[0] = D_006A8620[0];
    param.choice[1] = D_006A8620[1];
    param.choice[2] = D_006A8620[2];
    param.choiceCount = 3;
    param.msg16 = NULL;
    param.msg32 = NULL;
    *(s32 *)&param.type = 0;
    SUBGAMEN_KakuninWinOpen(&param);
}
