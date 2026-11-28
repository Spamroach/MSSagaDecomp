#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MovieSlot { s8 stat; s8 active; u8 pad2[2]; s32 format; s32 flags; s32 fifo; s32 id; s32 ply; f32 unk18; f32 unk1C; f32 unk20; s32 buffer; } MovieSlot;
extern MovieSlot D_004EF680[4];
extern void mwPlyStop(s32 ply);
/* code */
/* Flags a movie slot as stopping and stops its Sofdec player. */
void MOVIE_Stop(s32 no)
{
    D_004EF680[no].flags |= 2;
    mwPlyStop(D_004EF680[no].ply);
}
