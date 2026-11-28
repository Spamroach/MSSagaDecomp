#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KakuninWinWork { u8 state; u8 type; u8 pad2[2]; s32 msg[9]; s32 unk28; s32 choice[3]; s32 width; s32 choiceCount; s32 result; s32 unk44; } KakuninWinWork;
typedef struct KakuninWinInfo { s32 result; s32 type; } KakuninWinInfo;
extern Task *D_006A7EE8;
/* code */
/* Returns the confirmation window's result and type. */
void SUBGAMEN_KakuninWinGetInfo(KakuninWinInfo *info)
{
    KakuninWinWork *work = (KakuninWinWork *)D_006A7EE8->state;

    info->result = work->result;
    info->type = work->type;
}
