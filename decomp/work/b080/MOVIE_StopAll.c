#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MovieSlot { s8 stat; s8 active; u8 pad2[2]; s32 format; s32 flags; s32 fifo; s32 id; s32 ply; s32 unk18; s32 unk1C; s32 unk20; s32 buffer; } MovieSlot;
extern MovieSlot D_004EF680[4];
extern void mwPlyStop(s32 ply);
/* code */
/* Requests a stop on every active movie slot. */
void MOVIE_StopAll(void)
{
    MovieSlot *slot;
    s32 i;

    slot = D_004EF680;
    for (i = 3; i >= 0; i--, slot++) {
        if (slot->active == 1) {
            slot->flags |= 2;
            mwPlyStop(slot->ply);
        }
    }
}
