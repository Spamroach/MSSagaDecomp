#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MovieSlot { s8 stat; s8 active; u8 pad2[2]; s32 format; s32 flags; s32 fifo; s32 id; s32 ply; s32 unk18; s32 unk1C; s32 unk20; s32 buffer; } MovieSlot;
extern MovieSlot D_004EF680[4];
extern void mwPlySetOutVol(s32 ply, s32 vol);
/* code */
/* Forwards to the Sofdec player: sets the output volume. */
void MOVIE_SetVolume(s32 index, s32 vol)
{
    mwPlySetOutVol(D_004EF680[index].ply, vol);
}
