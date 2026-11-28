#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MovieSlot { s8 stat; s8 active; u8 pad2[2]; s32 format; s32 flags; s32 fifo; s32 id; s32 ply; s32 unk18; s32 unk1C; s32 unk20; s32 buffer; } MovieSlot;
extern MovieSlot D_004EF680[4];
extern void mwPlySetLimitTime(s32 ply, s32 time);
/* code */
/* Forwards to the Sofdec player: sets the playback time limit. */
void MOVIE_SetLimitTime(s32 index, s32 time)
{
    mwPlySetLimitTime(D_004EF680[index].ply, time);
}
