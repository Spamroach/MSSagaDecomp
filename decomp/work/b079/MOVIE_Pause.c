#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MovieSlot { s8 stat; s8 active; u8 pad2[2]; s32 format; s32 flags; s32 fifo; s32 id; s32 ply; f32 unk18; f32 unk1C; f32 unk20; s32 buffer; } MovieSlot;
extern MovieSlot D_004EF680[4];
extern void mwPlyPause(s32 ply, s32 sw);
/* code */
/* Resumes a paused movie slot (pause == 0) or pauses a playing one (pause == 1). */
void MOVIE_Pause(s32 no, s32 pause)
{
    MovieSlot *slot = &D_004EF680[no];

    if (pause == 0 && slot->active == 2) {
        mwPlyPause(slot->ply, 0);
        slot->active = 1;
    } else if (pause == 1 && slot->active == 1) {
        mwPlyPause(slot->ply, 1);
        slot->active = 2;
    }
}
