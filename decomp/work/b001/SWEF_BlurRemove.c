#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dDmaData { u16 unk0; u16 flags; u8 pad4[8]; s32 unkC; s32 unk10; } B3dDmaData;
extern Task *D_0028589C;
extern B3dDmaData *B3D_GetDmaData(s32 id);
extern s32 B3D_UnLinkDmaData(s32 id);
/* code */
/* Unlinks the blur DMA packet and deletes the blur task. */
void SWEF_BlurRemove(void)
{
    B3dDmaData *dma;

    if (D_0028589C != NULL) {
        dma = B3D_GetDmaData(4);
        if (dma->flags & 0x8000) {
            dma->unkC = 0;
            dma->flags &= ~7;
            dma->unk10 = 0;
            B3D_UnLinkDmaData(4);
        }
        SYS_DelTask(D_0028589C);
        D_0028589C = NULL;
    }
}
