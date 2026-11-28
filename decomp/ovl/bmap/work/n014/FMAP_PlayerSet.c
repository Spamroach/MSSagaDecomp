#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
/* code */
/* Places the player at a position (and optionally sets its number). */
void FMAP_PlayerSet(s16 no, f32 x, f32 y, f32 z)
{
    FmapPlayerWork *player = &FMAP_glb_player;

    player->pos[0] = x;
    player->pos[1] = y;
    player->pos[2] = z;
    player->pos[3] = 1.0f;
    player->unk6 = -1;
    if (no >= 0) {
        player->unk4 = no;
    }
    player->unk8 = -1;
}
