#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 FMAP_ChkID(s16 id);
extern u8 D_005868D8[];
extern s8 D_0059BAC0[];
/* code */
/* Returns the animation number of animation kind `kind` for map model id `id` (-1 when the id has no animations). */
s16 func_0052E240(s16 id, s16 kind)
{
    switch (FMAP_ChkID(id)) {
    case 1:
        return kind + 5000;
    case 0:
    case 4:
        if (id >= 60) {
            return D_005868D8[id - 1] * 86 + (s16)(kind + 5020);
        }
        return D_0059BAC0[id - 1] * 86 + kind + 5794;
    default:
        return -1;
    }
}
