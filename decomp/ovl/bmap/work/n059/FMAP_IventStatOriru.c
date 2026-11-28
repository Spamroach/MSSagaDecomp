#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 func_00537E60(void);
extern s32 FMAP_statMoveModel(s16 id);
/* code */
/* Returns 1 once the ship sent off by FMAP_IventSetOriru has stopped moving. */
s32 FMAP_IventStatOriru(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00537E60();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(0x44C) == 0;
    case 0x81:
    case 0x82:
        return 1;
    default:
        return 1;
    }
}
