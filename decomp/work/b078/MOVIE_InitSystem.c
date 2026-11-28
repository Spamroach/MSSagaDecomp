#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MovieSlot { s8 stat; s8 active; u8 pad2[2]; s32 format; s32 flags; s32 fifo; s32 id; s32 ply; s32 unk18; s32 unk1C; s32 unk20; s32 buffer; } MovieSlot;
typedef struct MovieSfdFxPrm { f32 fps; s32 unk4; s32 unk8; s32 unkC; u8 pad10[0x10]; } MovieSfdFxPrm;
extern void mwPlyInitSfdFx(MovieSfdFxPrm *prm);
extern MovieSlot D_004EF680[4];
/* code */
/* Initializes the Sofdec player library and clears the four movie slots. */
void MOVIE_InitSystem(void)
{
    MovieSfdFxPrm prm;
    MovieSlot *slot;
    s32 i;

    memset(&prm, 0, sizeof(prm));
    prm.fps = 59.94f;
    prm.unk4 = 1;
    prm.unk8 = 1;
    prm.unkC = 0;
    mwPlyInitSfdFx(&prm);
    for (i = 3, slot = D_004EF680; i >= 0; i--, slot++) {
        slot->stat = 0;
        slot->active = 0;
        slot->format = 0;
        slot->flags = 0;
        slot->ply = 0;
        slot->unk18 = 0;
        slot->unk1C = 0;
        slot->unk20 = 0;
        slot->id = 0;
    }
}
