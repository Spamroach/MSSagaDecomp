#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_00591C44;
/* code */
/* Resumes the suspended item list: back to input (1) or to the redraw state (2). */
s32 ItemList_SuspendOff(s32 redraw)
{
    if (D_00591C44 == 3) {
        if (redraw == 1) {
            D_00591C44 = 2;
        } else {
            D_00591C44 = 1;
        }
        return 0;
    }
    return -1;
}
