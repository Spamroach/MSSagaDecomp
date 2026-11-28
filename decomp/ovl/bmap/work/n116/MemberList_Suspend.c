#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00598904;
/* code */
/* Suspends (state 2) or resumes (state 1) the member list; -1 when it is not open. */
s32 MemberList_Suspend(s32 suspend)
{
    if (D_00598904 != 0) {
        if (suspend) {
            D_00598904 = 2;
        } else {
            D_00598904 = 1;
        }
        return 0;
    }
    return -1;
}
