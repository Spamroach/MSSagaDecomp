#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefBlurState { s16 state; s16 paused; s32 camera; void *raster; s16 rasterWidth; s16 rasterHeight; s16 width; s16 height; u8 pad14[4]; f32 unk18; f32 unk1C; f32 unk20; f32 unk24; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[4]; f32 unk58; f32 unk5C; u8 pad60[0xC]; s16 shake[2]; } SwefBlurState;
/* code */
/* Blur state "run": decays the blur parameters each frame, jitters the shake offsets and turns the DMA off once faded. */
s32 func_001054B0(SwefBlurState *blur)
{
    B3dDmaData *dma;
    s32 i;

    if (blur->paused == 0 && blur->unk18 != 0.0f) {
        blur->unk18 *= blur->unk1C;
        blur->unk1C *= blur->unk20;
        blur->unk2C *= blur->unk30;
        blur->unk4C *= blur->unk50;
        blur->unk58 *= blur->unk5C;
        blur->unk24 *= blur->unk28;
        if (blur->unk24 != 0.0f) {
            for (i = 0; i < 2; i++) {
                blur->shake[i] = (((u32 (*)(void))RND_Godo0)() >> 1) % 101 - 50;
            }
        }
        dma = B3D_GetDmaData(4);
        dma->flags |= 7;
        if (blur->unk18 < 0.005f) {
            blur->unk18 = 0.0f;
            dma->flags &= 0xFFF8;
        }
    }
    return 1;
}
