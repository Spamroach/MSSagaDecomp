#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_GetShutokuTech(u8 id, u16 *list);
extern s32 func_00520F18(u16 itemNo);
/* code */
/* Returns 0 if a unit has a learned technique it can use now (tech command available), else -1. */
s32 SentoNaibu_TechCmdChk(u8 id)
{
    u16 tech[32];
    s32 num;
    s32 i;

    num = SentoNaibu_GetShutokuTech(id, tech);
    if (num == 0) {
        return -1;
    }
    for (i = 0; i < num; i++) {
        if (func_00520F18(tech[i]) != 0) {
            return 0;
        }
    }
    return -1;
}
