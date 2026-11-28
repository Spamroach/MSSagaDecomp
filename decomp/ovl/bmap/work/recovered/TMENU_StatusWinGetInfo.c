#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct KakuninWinWork { u8 state; u8 type; u8 pad2[2]; s32 msg[9]; s32 unk28; s32 choice[3]; s32 width; s32 choiceCount; s32 result; s32 unk44; } KakuninWinWork;
extern Task *D_00633230;
typedef struct KakuninWinInfo { s32 result; s32 type; } KakuninWinInfo;
/* code */
void TMENU_StatusWinGetInfo(KakuninWinInfo *info)
{
    KakuninWinWork *work = (KakuninWinWork *)D_00633230->state;

    info->result = *(s32 *)((u8 *)work + 0x4);
    info->type = work->type;
}
