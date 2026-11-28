#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
s32 FMAP_getNpcRoteto(FmapNpc *npc, f32 *x, f32 *y, f32 *z)
{
    s32 type;
    if (npc == NULL) return 0;
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            if (x != NULL) *x = npc->rot[0];
            if (y != NULL) *y = npc->rot[1];
            if (z != NULL) *z = npc->rot[2];
        }
    }
    return 1;
}
