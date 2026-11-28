#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MovieSlot { s8 stat; s8 active; u8 pad2[2]; s32 format; s32 flags; s32 fifo; s32 id; s32 ply; s32 unk18; s32 unk1C; s32 unk20; s32 buffer; } MovieSlot;
typedef struct MovieFrame { s32 buffer; s32 unk4; s32 type; s32 width; s32 height; u8 pad14[0x7C]; } MovieFrame;
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; u16 width; u16 height; void *raster; void *subRaster; void *texture; } B3dTexture;
extern MovieSlot D_004EF680[4];
extern void mwPlyGetCurFrm(s32 ply, MovieFrame *frame);
extern void mwPlyRelCurFrm(s32 ply);
extern void mwPlyFxCnvFrmMbARGB8888(s32 ply, MovieFrame *frame, s32 dst);
extern s32 mwPlyGetStat(s32 ply);
extern void mwPlyDestroy(s32 ply);
extern s32 func_001292F0(MovieFrame *frame);
extern s32 func_00129300(void);
extern void func_00129098(s32 dst, s32 src, s32 size);
extern B3dTexture *B3D_GetTexture(s32 handle);
extern s32 B3D_UnlockTexture(s32 handle);
extern s32 B3D_DelTexture(s32 handle);
extern void FIFO_UnLockMemory(s32 handle);
extern void FIFO_OpenMemory(s32 handle);
extern void FIFO_FreeMemory(s32 handle);
/* code */
/* Per-frame update of the four movie slots: copies decoded frames to their textures and tears down finished movies. */
void MOVIE_Main(void)
{
    MovieFrame frame;
    MovieSlot *slot;
    B3dDmaData *dma;
    s32 i;
    s8 stat;

    for (i = 0, slot = D_004EF680; i < 4; i++, slot++) {
        if (slot->active != 1) {
            continue;
        }
        mwPlyGetCurFrm(slot->ply, &frame);
        dma = B3D_GetDmaData(slot->id);
        if (frame.buffer != 0 && (func_001292F0(&frame) == 0 || func_00129300() != 0)) {
            if (frame.type == 1) {
                mwPlyFxCnvFrmMbARGB8888(slot->ply, &frame, slot->buffer);
            } else {
                switch (slot->format) {
                case 0x21:
                    mwPlyFxCnvFrmMbARGB8888(slot->ply, &frame, frame.buffer);
                    func_00129098(slot->buffer, frame.buffer, frame.width * frame.height * 4);
                    break;
                case 0x11:
                default:
                    func_00129098(slot->buffer, frame.buffer, frame.width * frame.height * 4);
                    break;
                }
            }
            *(s32 *)((u8 *)dma + 0x20) = slot->buffer;
            if (!(slot->flags & 1)) {
                slot->flags |= 1;
            }
            mwPlyRelCurFrm(slot->ply);
        } else {
            *(s32 *)((u8 *)dma + 0x20) = 0;
        }
        if ((slot->flags & 0x11) == 0x11) {
            B3D_Get2DDrawPrim(slot->id + 0x23A)->unk8 |= 1;
        }
        slot->stat = stat = mwPlyGetStat(slot->ply);
        if (stat == 3 || ((slot->flags & 2) && stat == 0)) {
            mwPlyDestroy(slot->ply);
            B3D_UnLinkDmaData(slot->id);
            if (slot->flags & 0x10) {
                if (B3D_GetTexture(slot->id + 0x40)->locked == 1) {
                    B3D_UnlockTexture(slot->id + 0x40);
                }
                B3D_DelTexture(slot->id + 0x40);
                B3D_UnLink2DDrawPrim(slot->id + 0x23A);
            }
            FIFO_UnLockMemory(slot->fifo);
            FIFO_OpenMemory(slot->fifo);
            FIFO_FreeMemory(slot->fifo);
            slot->active = 0;
            stat = 3;
            slot->stat = stat;
        }
    }
}
