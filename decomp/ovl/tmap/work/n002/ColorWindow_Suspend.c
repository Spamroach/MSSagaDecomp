#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_00591BC8;
/* code */
/* Suspends (on != 0) or resumes the colour window; returns 0 when it is not open. */
s32 ColorWindow_Suspend(s32 on)
{
    if (D_00591BC8 != 0) {
        if (on == 0) {
            D_00591BC8 = 1;
        } else {
            D_00591BC8 = 2;
        }
        return 1;
    }
    return 0;
}
