#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_006573A0;
extern s32 D_006573A4;
/* code */
/* Sets the unit shown by the viewer: a chara unit number, or a stock unit as its bitwise complement (~no). */
s32 MSDispWindow_SetUnitNo(s32 unitNo)
{
    if (unitNo >= 0) {
        D_006573A4 = unitNo;
        D_006573A0 = 0;
    } else {
        D_006573A0 = 1;
        D_006573A4 = ~unitNo;
    }
    return 0;
}
