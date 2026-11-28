#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KakuninWinInfo { s32 result; s32 type; } KakuninWinInfo;
extern void SUBGAMEN_KakuninWinGetInfo(KakuninWinInfo *info);
/* code */
/* Gets the warning window's result. */
void SUBGAMEN_WarningWinGetInfo(s32 *result)
{
    KakuninWinInfo info;

    SUBGAMEN_KakuninWinGetInfo(&info);
    *result = info.result;
}
