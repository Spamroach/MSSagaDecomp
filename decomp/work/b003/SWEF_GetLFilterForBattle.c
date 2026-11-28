#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns the battle light filter (or NULL when not set) and reports its blend mode through mode. */
SwefLFilter *SWEF_GetLFilterForBattle(s32 *mode)
{
    if (D_003CA910.unk10 == 0) {
        return NULL;
    }
    if (mode != NULL) {
        if (((u8 *)&D_003CA910)[0x21] == 0) {
            *mode = 1;
        } else {
            *mode = 3;
        }
    }
    return &D_003CA910;
}
