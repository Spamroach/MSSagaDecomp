#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0059AD78;
/* code */
s32 PartsInfoPanel_Suspend(s32 suspend)
{
    if (D_0059AD78 != 0) {
        if (suspend) {
            D_0059AD78 = 2;
        } else {
            D_0059AD78 = 1;
        }
        return 0;
    }
    return -1;
}
