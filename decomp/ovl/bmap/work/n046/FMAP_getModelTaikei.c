#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 FMAP_ChkID(s16 id);
extern u8 D_005868D8[];
/* code */
/* Returns the body type (taikei) of model id, or -1 when the id is not a plain model id. */
s32 FMAP_getModelTaikei(s16 id)
{
    if (FMAP_ChkID(id) != 0) {
        return -1;
    }
    return D_005868D8[id - 1];
}
