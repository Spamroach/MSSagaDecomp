#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapEffectEntry { s16 id; s16 param; } FmapEffectEntry;
extern FmapEffectEntry D_00586FF8[];
/* code */
/* Looks up the target color of an id in the effect table (0 when it has none). */
s32 FMAP_getTargetColor(s16 id)
{
    s16 i;
    s16 color;

    for (i = 0; D_00586FF8[i].id != -1 && D_00586FF8[i].id != id; i++) {
    }
    color = D_00586FF8[i].param;
    if (color == -1) {
        return 0;
    }
    return color;
}
