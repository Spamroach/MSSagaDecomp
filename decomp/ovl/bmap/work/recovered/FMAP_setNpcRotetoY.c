#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
void FMAP_setNpcRotetoY(FmapNpc *npc, f32 angle)
{
    if (npc != NULL) {
        s32 type = npc->type;
        if (type < 3) {
            if (type >= 0) {
                npc->rot[1] = angle;
            }
        }
    }
}
