#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0059AD9C;
/* code */
s32 PilotList_Suspend(s32 suspend)
{
    if (D_0059AD9C != 0) {
        if (suspend) {
            D_0059AD9C = 2;
        } else {
            D_0059AD9C = 1;
        }
        return 0;
    }
    return -1;
}
