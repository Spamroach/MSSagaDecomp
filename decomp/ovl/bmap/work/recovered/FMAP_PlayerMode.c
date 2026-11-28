#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 FMAP_glb_player;
/* code */
void FMAP_PlayerMode(s16 bgNo)
{
    FMAP_glb_player = bgNo;
}
