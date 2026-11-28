#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 func_00537E60(void);
extern s16 D_00587F32;
extern s32 FMAP_statMoveModel(s16 id);
/* code */
/* Returns 1 once the take-off of ship `msNo` (default: the current ship) has finished. */
s32 FMAP_IventStatRiriku(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00537E60();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(msNo) == 0;
    case 0x81:
    case 0x82:
        return D_00587F32 != 1;
    default:
        return 1;
    }
}
