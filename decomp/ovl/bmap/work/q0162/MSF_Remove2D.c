#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Unlinks a 2D form element's draw prim (optionally freeing its texture); returns 1 on success. */
s32 MSF_Remove2D(MsfFormElem *elem, s32 freeTexture)
{
    if (elem->sprite == NULL) {
        return 0;
    }
    if (freeTexture != 0 && elem->sprite->texture >= 0) {
        B3D_DelTexture(elem->sprite->texture);
    }
    return B3D_UnLink2DDrawPrim(elem->sprite->id) == 1;
}
