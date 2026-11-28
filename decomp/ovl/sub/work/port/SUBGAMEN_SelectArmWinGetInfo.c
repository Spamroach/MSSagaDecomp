#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KakuninWinInfo { s32 result; s32 type; } KakuninWinInfo;
extern void SUBGAMEN_KakuninWinGetInfo(KakuninWinInfo *info);
/* code */
/* Gets the auto-equip window's result and type; result 1 in a type 2 window is reported as 2. */
void SUBGAMEN_SelectArmWinGetInfo(KakuninWinInfo *out)
{
    KakuninWinInfo info;

    SUBGAMEN_KakuninWinGetInfo(&info);
    if (info.result == 1 && info.type == 2) {
        info.result = 2;
    }
    out->result = info.result;
    out->type = info.type;
}
