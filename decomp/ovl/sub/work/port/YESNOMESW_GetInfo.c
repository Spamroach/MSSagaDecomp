#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KakuninWinInfo { s32 result; s32 type; } KakuninWinInfo;
extern void SUBGAMEN_KakuninWinGetInfo(KakuninWinInfo *info);
/* code */
/* Gets the yes/no window's result; "no" picked in a type 1 window is reported as 2. */
void YESNOMESW_GetInfo(s32 *result)
{
    KakuninWinInfo info;

    SUBGAMEN_KakuninWinGetInfo(&info);
    if (info.result == 1 && info.type == 1) {
        info.result = 2;
    }
    *result = info.result;
}
