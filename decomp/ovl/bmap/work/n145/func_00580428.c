#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefScreenWork { u8 *fade; s32 camera; s32 prevCamera; s32 priority; u8 wnd[0x2C]; B3dRGBA *colors; u8 pad40[0x3A]; s16 step; s16 id; u16 timer; u16 flags; } EsefScreenWork;
extern u8 D_0059ADF0[][4];
extern u8 D_00658DC0[];
extern Task **func_0057FF88(s32 id);
extern void func_0057FFD0(s32 camera);
extern s32 ESEF_ScreenEffectStop(s32 id);
extern s32 MSF_Setup2DSprite(void *sprite, s32 priority, s32 camera, s32 texture, void *image, B3dRwRect *rect, s16 x, s16 y, u8 mode, s32 arg9);
/* code */
/* Screen effect 20: captures the frame buffer into a full-screen sprite, then fades the sprite out. */
s32 func_00580428(EsefScreenWork *work)
{
    B3dDmaPacket *dma;
    B3dDmaPacket *packet;
    B3dRwRect rect;
    s32 i;
    s32 j;
    s32 alpha;
    s32 height;
    s32 y;

    switch (work->step) {
    case 0:
        for (i = 0; i < 11; i++) {
            if (func_0057FF88(i) != NULL) {
                ESEF_ScreenEffectStop(i);
            }
        }
        work->fade = D_0059ADF0[work->id];
        work->camera = 0x17;
        work->priority = 0x6B4;
        B3D_MakeNullTexture(0x18, 0x200, 0x1C0, 1, 1, 0x4B);
        func_0057FFD0(work->camera);
        dma = (B3dDmaPacket *)B3D_GetDmaData(5);
        dma->flags |= 7;
        dma->unk4 = 3;
        dma->unk18 = D_00658DC0;
        dma->unk14 = 0x102;
        dma->callback = B3D_MakeFrameBufToTextureRasterPacketCB;
        dma->unk1C = 0x4B;
        dma->unk10 = 0;
        B3D_LinkDmaData(5);
        work->step++;
    case 1:
        if (func_0057FF88(0x1B) != NULL) {
            height = 0x158;
            y = 0x34;
        } else {
            height = 0x1C0;
            y = 0;
        }
        rect.x = 0;
        rect.y = y;
        rect.w = 0x200;
        rect.h = height;
        MSF_Setup2DSprite(work->wnd, work->priority, work->camera, 0x4B, NULL, &rect, 0, y, 1, 0);
        (*(SwefSwEffectSprite **)work->wnd)->u[0] = (*(SwefSwEffectSprite **)work->wnd)->u[3] = -0.5f;
        (*(SwefSwEffectSprite **)work->wnd)->u[1] = (*(SwefSwEffectSprite **)work->wnd)->u[2] = 511.5f;
        (*(SwefSwEffectSprite **)work->wnd)->v[0] = (*(SwefSwEffectSprite **)work->wnd)->v[1] = y - 0.5f;
        (*(SwefSwEffectSprite **)work->wnd)->v[3] = (*(SwefSwEffectSprite **)work->wnd)->v[2] = (y + height - 1) + 0.5f;
        (*(SwefSwEffectSprite **)work->wnd)->unkD = 1;
        work->step++;
        break;
    case 2:
        packet = (B3dDmaPacket *)B3D_GetDmaData(5);
        packet->unk10 = 0;
        packet->callback = NULL;
        packet->flags &= ~7;
        B3D_UnLinkDmaData(5);
        work->step++;
    case 3:
        if (work->colors[0].a <= work->fade[0]) {
            ESEF_ScreenEffectStop(work->id);
        } else {
            alpha = work->colors[0].a;
            alpha -= work->fade[0];
            if (alpha < 0) {
                alpha = 0;
            }
            for (j = 0; j < 4; j++) {
                work->colors[j].a = alpha;
            }
        }
        break;
    }
    return 1;
}
