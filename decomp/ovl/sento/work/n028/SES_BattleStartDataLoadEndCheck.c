#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B8;
typedef struct SesLoadWork { u8 unk0; u8 unk1; u8 fileNo; u8 unk3; u8 unk4; u8 done; u8 unk6; } SesLoadWork;
/* code */
/* Returns nonzero once the battle data load task has finished. */
s32 SES_BattleStartDataLoadEndCheck(void)
{
    return ((SesLoadWork *)D_005950B8->state)->done != 0;
}
