#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; } FmapChengInfo;
/* code */
/* Fills a map change record from the current player work. */
void FMAP_ChengGet(FmapChengInfo *info)
{
    info->unk2 = FMAP_glb_player.unk4;
    info->unk4 = -1;
    info->pos[0] = FMAP_glb_player.pos[0];
    info->pos[1] = FMAP_glb_player.pos[1];
    info->pos[2] = FMAP_glb_player.pos[2];
    info->rot[0] = FMAP_glb_player.rot[0];
    info->rot[1] = FMAP_glb_player.rot[1];
    info->rot[2] = FMAP_glb_player.rot[2];
}
