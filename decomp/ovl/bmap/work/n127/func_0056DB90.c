#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns the party slot (0..5) whose member record holds unit `unitNo`, or -1 if none. */
s32 func_0056DB90(s32 unitNo)
{
    s32 i;
    s32 found;

    found = -1;
    if (unitNo < 0) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF && GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0 == unitNo) {
            found = i;
            break;
        }
    }
    return found;
}
