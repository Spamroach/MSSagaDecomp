#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 func_00537E60(void);
extern s32 FMAP_statMoveModel(s16 id);
extern void FMAP_DeleteObj(s16 id);
/* code */
/* Returns 1 once the ship called by FMAP_IventSetToujyo has arrived (and removes the temporary ship model). */
s32 FMAP_IventStatToujyo(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00537E60();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        if (FMAP_statMoveModel(0x44C) != 0) {
            return 0;
        }
        FMAP_DeleteObj(0x44C);
        return 1;
    case 0x81:
    case 0x82:
        if (FMAP_statMoveModel(0x44C) != 0) {
            return 0;
        }
        FMAP_DeleteObj(0x44C);
        return 1;
    }
    return 1;
}
