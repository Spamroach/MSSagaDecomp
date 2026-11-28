#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefBlurState { s16 state; s16 paused; s32 camera; void *raster; s16 rasterWidth; s16 rasterHeight; s16 width; s16 height; u8 pad14[4]; f32 unk18; f32 unk1C; f32 unk20; f32 unk24; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[4]; f32 unk58; f32 unk5C; u8 pad60[0xC]; s16 shake[2]; } SwefBlurState;
typedef struct SwefBlurRect { s32 x; s32 y; s32 w; s32 h; } SwefBlurRect;
typedef struct SwefBlurCamera { u8 pad0[0x80]; f32 nearPlane; } SwefBlurCamera;
typedef struct SwefBlurGsPacket { u16 qwc; u8 pad2; u8 id; u32 addr; u8 pad8[8]; unsigned long nloop : 15; unsigned long eop : 1; unsigned long pad16 : 30; unsigned long pre : 1; unsigned long prim : 11; unsigned long flg : 2; unsigned long nreg : 4; unsigned long regs0 : 4; unsigned long regs : 60; unsigned long data; unsigned long reg; } SwefBlurGsPacket;
typedef struct SwefBlurDmaData { u16 unk0; u16 flags; u16 unk4; u8 pad6[6]; void *unkC; void *unk10; s32 unk14; void *unk18; } SwefBlurDmaData;
extern SwefBlurGsPacket D_003CA8B0[2];
extern void func_00105258(SwefBlurCamera *camera, SwefBlurRect *rect, u32 texWidth, u32 texHeight);
extern void func_001055F8(void);
extern void func_00105630(void);
extern s32 B3D_LinkDmaData(s32 id);
/* code */
/* Blur state "init": builds the GS scissor packet and the screen quad, then hooks the blur draw callbacks into DMA slot 4. */
s32 func_00105098(SwefBlurState *blur)
{
    SwefBlurGsPacket *pkt;
    SwefBlurDmaData *dma;
    SwefBlurCamera **camera;
    s32 right;
    s32 bottom;
    s32 i;
    long clampU;    /* GS CLAMP_1: MAXU field */
    long clampV;    /* GS CLAMP_1: MAXV field plus WMS = WMT = 2 (region clamp) */

    right = blur->width - 1;
    bottom = blur->height - 1;
    memset(D_003CA8B0, 0, sizeof(D_003CA8B0));
    clampV = ((long)bottom << 34) | 0xA;
    clampU = (long)right << 14;
    pkt = D_003CA8B0;
    for (i = 0; i < 1; i++) {
        s32 qwc = 2;    /* set before the other tag fields (constant order matters) */
        pkt->id = 0x70;
        pkt->addr = 0;
        pkt->qwc = qwc;
        pkt->nloop = 1;
        pkt->eop = 1;
        pkt->nreg = 1;
        pkt->regs0 = 0xE;
        if (pkt == D_003CA8B0) {
            pkt->data = clampU | clampV;
        } else {
            pkt->data = 0;
        }
        pkt->reg = 8;
        pkt++;
    }
    camera = B3D_GetCamera(blur->camera);
    {
        SwefBlurRect rect = { 0, 0, blur->width, blur->height };
        func_00105258(*camera, &rect, blur->rasterWidth, blur->rasterHeight);
    }
    dma = (SwefBlurDmaData *)B3D_GetDmaData(4);
    dma->unk4 = blur->camera;
    dma->unk18 = D_003CA8B0;
    dma->unk14 = 0x102;
    dma->unkC = func_001055F8;
    dma->unk10 = func_00105630;
    dma->flags |= 7;
    B3D_LinkDmaData(4);
    blur->paused = 0;
    blur->state = 1;
    return 0;
}
