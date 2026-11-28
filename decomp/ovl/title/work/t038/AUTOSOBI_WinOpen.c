#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct KakuninWinParam { s32 unk0; s32 choice[3]; u16 *msg16; s32 *msg32; s32 choiceCount; u8 type; } KakuninWinParam;
extern s32 D_0052ED8C;
extern s32 D_00531390[];
extern void SUBGAMEN_KakuninWinOpen(KakuninWinParam *param);
/* code */
/* Opens the auto-equip window: a confirmation window with three choices. */
void AUTOSOBI_WinOpen(void)
{
    KakuninWinParam param;

    param.unk0 = D_0052ED8C;
    param.choice[0] = D_00531390[0];
    param.choice[1] = D_00531390[1];
    param.choice[2] = D_00531390[2];
    param.choiceCount = 3;
    param.msg16 = NULL;
    param.msg32 = NULL;
    *(s32 *)&param.type = 0;
    SUBGAMEN_KakuninWinOpen(&param);
}
