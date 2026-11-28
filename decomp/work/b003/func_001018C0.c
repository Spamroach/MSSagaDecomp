#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefSwEffectType { u8 unk0; u8 unk1; u8 unk2; s8 unk3; } SwefSwEffectType;
typedef struct SwefSwEffectSprite { u8 pad0[0xD]; u8 unkD; u8 padE[0x5A]; f32 u[4]; f32 v[4]; } SwefSwEffectSprite;
typedef struct SwefSwEffectWork { SwefSwEffectSprite *sprite; u8 pad4[0x30]; s16 unk34; u16 type; SwefSwEffectType *typeEntry; s16 phase; s16 step; s16 state; u8 pad42[4]; s16 unk46; u16 unk48; u8 pad4A[2]; B3dRGBA unk4C; B3dRGBA unk50; B3dRGBA unk54; u8 pad58[0x19A]; s16 trigger; u8 pad1F4[4]; } SwefSwEffectWork;
typedef struct B3dDmaPacket { u16 unk0; u16 flags; u16 unk4; u8 pad6[6]; void (*callback)(s32 id); s32 unk10; s32 unk14; void *unk18; s32 unk1C; } B3dDmaPacket;
extern s32 EvtGetHairetsu(u16 id, s32 index);
extern s32 B3D_MakeNullTexture(s32 depth, s16 width, s16 height, s32 addressMode, s32 filterMode, s32 handle);
extern void func_00104B90(void);
extern s32 B3D_LinkDmaData(s32 id);
extern void B3D_MakeFrameBufToTextureRasterPacketCB(s32 id);
extern u8 D_003CA740[];
extern s32 D_003B3428[];
extern B3dRGBA D_003B3438;
extern B3dRGBA D_003B3440;
extern s32 func_0();
extern s32 SWEF_BlurMake(s32 camera);
extern s32 SWEF_BlurStart(u32 type);
/* code */
/* Switch-effect start phase: sets up the null texture, the frame-buffer capture and the blur. */
s32 func_001018C0(SwefSwEffectWork *work)
{
    B3dDmaPacket *dma;
    B3dDmaPacket *packet;
    s32 found;
    s32 i;

    switch (work->step) {
    case 0:
        SNDDRV_StartSound(0x105);
        found = 0;
        for (i = 0; i < 2; i++) {
            if (EvtGetHairetsu(0x66, i) == 1) {
                found = 1;
                break;
            }
        }
        if (*(u8 *)0x01FFFD21 != 0 || found) {
            work->unk46 = -1;
        } else {
            work->unk46 = work->unk48;
            *(s32 *)0x01FFF878 = work->unk46;
        }
        B3D_MakeNullTexture(0x18, 0x200, 0x1C0, 1, 1, 0x4B);
        func_00104B90();
        work->step++;
        break;
    case 1:
        work->state = 1;
        dma = (B3dDmaPacket *)B3D_GetDmaData(4);
        dma->flags |= 7;
        dma->unk4 = 3;
        dma->unk18 = D_003CA740;
        dma->unk14 = 0x102;
        dma->callback = B3D_MakeFrameBufToTextureRasterPacketCB;
        dma->unk1C = 0x4B;
        dma->unk10 = 0;
        B3D_LinkDmaData(4);
        func_0(work, 0x6BF, 0x17, 0x4B, 0, D_003B3428, 0, 0, 1, 0);
        work->sprite->u[0] = work->sprite->u[3] = -0.5f;
        work->sprite->u[1] = work->sprite->u[2] = 511.5f;
        work->sprite->v[0] = work->sprite->v[1] = -0.5f;
        work->sprite->v[3] = work->sprite->v[2] = 447.5f;
        work->sprite->unkD = 1;
        work->unk34 = 1;
        work->step++;
        break;
    case 2:
        packet = (B3dDmaPacket *)B3D_GetDmaData(4);
        packet->unk10 = 0;
        packet->callback = NULL;
        packet->flags &= ~7;
        B3D_UnLinkDmaData(4);
        /* the original passes a second argument (0) that SWEF_BlurMake does not take */
        ((s32 (*)(s32, s32))SWEF_BlurMake)(0x17, 0);
        SWEF_BlurStart(0);
        if (work->typeEntry->unk3 == 3 || work->typeEntry->unk3 == 4) {
            SWEF_BlurParam_Blend(0.8f, 1.0f, 1.0f);
        }
        work->unk54 = D_003B3438;
        if (work->typeEntry->unk3 == 2) {
            work->unk54 = D_003B3440;
        }
        work->unk4C = work->unk54;
        work->unk50 = work->unk54;
        work->state = 2;
        work->phase = 2;
        work->step = 0;
        break;
    }
    return 1;
}
