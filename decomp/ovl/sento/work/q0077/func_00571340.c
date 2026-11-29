#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the part number of the unit's body part of the given type (5 when it has none); enemy selects the enemy table. */
u16 func_00571340(s8 enemy, s8 no, u16 type)
{
    s32 i;

    if (!enemy) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0];

        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part == type) {
                return ms->unk22[i].type;
            }
        }
    } else {
        GlbRec1BAE8 *ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[no - 6].unk0].unk2];

        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part == type) {
                return ms->unk22[i].type;
            }
        }
    }
    return 5;
}
