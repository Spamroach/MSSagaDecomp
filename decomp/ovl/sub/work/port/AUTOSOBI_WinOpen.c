#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KakuninWinParam { s32 unk0; s32 choice[3]; u16 *msg16; s32 *msg32; s32 choiceCount; u8 type; } KakuninWinParam;
extern s32 D_006AA0E8[];
extern s32 D_006A7EF4;
extern void SUBGAMEN_KakuninWinOpen(KakuninWinParam *param);
/* code */
/* Opens the auto-equip window: a confirmation window with three choices. */
void AUTOSOBI_WinOpen(void)
{
    KakuninWinParam param;

    param.unk0 = D_006A7EF4;
    param.choice[0] = D_006AA0E8[0];
    param.choice[1] = D_006AA0E8[1];
    param.choice[2] = D_006AA0E8[2];
    param.choiceCount = 3;
    param.msg16 = NULL;
    param.msg32 = NULL;
    *(s32 *)&param.type = 0;
    SUBGAMEN_KakuninWinOpen(&param);
}
