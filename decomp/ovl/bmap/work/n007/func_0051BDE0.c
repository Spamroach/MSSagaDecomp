#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Finds the equipment entry of an MS that holds the given part (for slots 6 and 7 only an entry of type 3 or 4); -1 if none. */
s32 func_0051BDE0(s16 msNo, u16 infoNo, u8 slot)
{
    GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
    s32 i;

    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].type == 0xFFFF) {
            return -1;
        }
        if (ms->unk22[i].part == infoNo) {
            if (slot == 6) {
                if (ms->unk22[i].type == 3) {
                    return i;
                }
            } else if (slot == 7) {
                if (ms->unk22[i].type == 4) {
                    return i;
                }
            } else {
                return i;
            }
        }
    }
    return -1;
}
