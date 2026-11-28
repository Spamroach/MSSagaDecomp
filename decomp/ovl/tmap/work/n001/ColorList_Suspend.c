#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_00591B18;
/* code */
/* Suspends (non-zero) or resumes the colour list; returns 0 when the list is not open. */
s32 ColorList_Suspend(s32 suspend)
{
    if (D_00591B18 != 0) {
        if (suspend) {
            D_00591B18 = 2;
        } else {
            D_00591B18 = 1;
        }
        return 1;
    }
    return 0;
}
