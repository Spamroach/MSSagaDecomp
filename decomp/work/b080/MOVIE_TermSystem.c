#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MovieSlot { s8 stat; s8 active; u8 pad2[2]; s32 format; s32 flags; s32 fifo; s32 id; s32 ply; s32 unk18; s32 unk1C; s32 unk20; s32 buffer; } MovieSlot;
extern MovieSlot D_004EF680[4];
extern void mwPlyDestroy(s32 ply);
extern void B3D_UnlockTexture(s32 id);
extern void B3D_DelTexture(s32 id);
extern void FIFO_UnLockMemory(s32 id);
extern void FIFO_OpenMemory(s32 id);
extern void FIFO_FreeMemory(s32 id);
extern void mwPlyFinishSfdFx(void);
/* code */
/* Destroys every active movie, releases its texture/prim/FIFO memory and shuts down the Sofdec library. */
void MOVIE_TermSystem(void)
{
    MovieSlot *slot;
    s32 i;

    slot = D_004EF680;
    for (i = 3; i >= 0; i--, slot++) {
        if (slot->active == 1) {
            mwPlyDestroy(slot->ply);
            B3D_UnLinkDmaData(slot->id);
            if (slot->flags & 0x10) {
                B3D_UnlockTexture(slot->id + 0x40);
                B3D_DelTexture(slot->id + 0x40);
                B3D_UnLink2DDrawPrim(slot->id + 0x23A);
            }
            FIFO_UnLockMemory(slot->fifo);
            FIFO_OpenMemory(slot->fifo);
            FIFO_FreeMemory(slot->fifo);
        }
    }
    mwPlyFinishSfdFx();
}
