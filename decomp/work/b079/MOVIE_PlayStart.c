#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MovieParam { f32 x; f32 y; f32 z; u16 width; u16 height; s32 format; s32 bitrate; u8 blend; } MovieParam;
typedef struct MovieCreatePrm { s32 bitrate; s32 maxBps; s32 width; s32 height; s32 nfrmPoolWfr; s32 maxStm; s32 work; s32 workSize; s32 format; s32 bufMode; u8 pad28[8]; } MovieCreatePrm;
typedef struct MovieDmaFrame { s16 texture; u8 pad2[2]; s32 buffer; s16 u; s16 v; u16 width; u16 height; s32 swap; } MovieDmaFrame;
typedef struct MovieDmaData { u16 unk0; u16 flags; u16 unk4; u8 pad6[6]; void *callback; s32 unk10; s32 unk14; void *packet; MovieDmaFrame frame; } MovieDmaData;
typedef struct MovieDrawPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA color[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 texture; u8 pad9A[2]; } MovieDrawPrim;
extern MovieSlot D_004EF680[4];
extern char D_003B6FB0[];
extern char D_003B6FD0[];
extern u8 D_00457280[];
extern void B3D_MakeMoviePacketCB(void);
extern s32 mwPlyCalcWorkCprmSfd(MovieCreatePrm *prm);
extern s32 mwPlyCreateSofdec(MovieCreatePrm *prm);
extern void mwPlyStartAfs(s32 ply, s32 ptId, s32 fileId);
extern void mwPlyStartAfsLp(s32 ply, s32 ptId, s32 fileId);
extern s32 FIFO_GetMemory(s32 fifoId, s32 size);
extern void FIFO_LockMemory(s32 handle);
extern void *FIFO_GetAddress(s32 handle);
extern s32 B3D_MakeNullTexture(s32 depth, s16 width, s16 height, s32 addressMode, s32 filterMode, s32 handle);
extern B3dTexture *B3D_GetTexture(s32 handle);
extern s32 B3D_LinkDmaData(s32 id);
extern s32 DISC_GetPtId(u16 *index, u8 *id);
/* code */
/* Finds a free movie slot, creates a Sofdec player streaming from AFS and sets up its texture, DMA packet and optional 2D sprite. */
s32 MOVIE_PlayStart(s32 fileId, s32 noSprite, s32 loop, MovieParam *param)
{
    MovieCreatePrm prm;
    u8 ptId;
    MovieSlot *slot;
    MovieDmaData *dma;
    MovieDrawPrim *prim;
    MovieDmaFrame *frame;
    s32 i;
    s32 no;
    s32 size;
    u16 height;

    slot = D_004EF680;
    for (i = 0; i < 4; i++, slot++) {
        if (slot->stat == 0 || slot->stat == 3) {
            break;
        }
    }
    if (i == 4) {
        PS2_SysError3(D_003B6FB0, 0, 0, 0, 0);
    }
    no = i;
    height = param->height;
    if (param->format == 0x21) {
        height *= 2;
    }
    memset(&prm, 0, sizeof(prm));
    prm.format = param->format;
    prm.bitrate = param->bitrate;
    prm.maxBps = 6000000;
    prm.width = param->width;
    prm.height = height;
    prm.nfrmPoolWfr = 3;
    prm.maxStm = 2;
    prm.workSize = mwPlyCalcWorkCprmSfd(&prm);
    size = param->width * param->height * 4 + 0x100;
    slot->fifo = FIFO_GetMemory(no + 0xD822, prm.workSize + size);
    if (slot->fifo < 0) {
        PS2_SysError3(D_003B6FD0, 0, 0, 0, 0);
    }
    FIFO_LockMemory(slot->fifo);
    prm.work = (s32)FIFO_GetAddress(slot->fifo);
    if (param->format == 0x31 || param->format == 0x41) {
        prm.bufMode = 1;
    } else {
        prm.bufMode = 2;
    }
    slot->ply = mwPlyCreateSofdec(&prm);
    slot->stat = 1;
    slot->active = 1;
    slot->flags = 0;
    slot->format = param->format;
    slot->x = param->x;
    slot->y = param->y;
    slot->z = param->z;
    slot->id = i;
    slot->buffer = ((s32)FIFO_GetAddress(slot->fifo) + prm.workSize + 0x100) & 0xFFFFFF00;
    B3D_MakeNullTexture(0x20, param->width, param->height, 0, 0, slot->id + 0x40);
    B3D_GetTexture(slot->id + 0x40)->unk1 = -1;
    dma = (MovieDmaData *)B3D_GetDmaData(slot->id);
    dma->unk4 = 3;
    dma->unk14 = 0x102;
    dma->packet = &D_00457280[no * 0x26100];
    dma->callback = B3D_MakeMoviePacketCB;
    dma->flags |= 1;
    dma->unk10 = 0;
    frame = &dma->frame;
    dma->frame.texture = slot->id + 0x40;
    frame->u = 0;
    frame->v = 0;
    frame->width = param->width;
    frame->height = param->height;
    frame->buffer = 0;
    if (param->format == 0x21) {
        frame->swap = 1;
    } else {
        frame->swap = 0;
    }
    B3D_LinkDmaData(slot->id);
    DISC_GetPtId((u16 *)&fileId, &ptId);
    if (loop == 0) {
        mwPlyStartAfs(slot->ply, ptId, fileId);
    } else {
        mwPlyStartAfsLp(slot->ply, ptId, fileId);
        slot->flags |= 4;
    }
    if (noSprite == 0) {
        prim = (MovieDrawPrim *)B3D_Get2DDrawPrim(slot->id + 0x23A);
        if (param->blend == 0) {
            prim->unkD = 0;
        } else if (param->blend == 1) {
            prim->unkD = 1;
        } else {
            prim->unkD = 3;
        }
        prim->unkC = 3;
        prim->unk8 = 0x4108;
        prim->texture = slot->id + 0x40;
        prim->unkF = 3;
        prim->unkE = 0xFF;
        prim->u[3] = 0;
        prim->u[0] = 0;
        prim->u[1] = prim->u[2] = param->width;
        prim->v[1] = 0;
        prim->v[0] = 0;
        prim->v[2] = prim->v[3] = param->height;
        prim->x[0] = prim->x[3] = slot->x;
        prim->x[1] = prim->x[2] = prim->x[0] + param->width;
        prim->y[0] = prim->y[1] = slot->y;
        prim->y[2] = prim->y[3] = prim->y[0] + param->height;
        prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = slot->z;
        for (i = 0; i < 4; i++) {
            prim->color[i].r = 0xFF;
            prim->color[i].g = 0xFF;
            prim->color[i].b = 0xFF;
            prim->color[i].a = 0xFF;
        }
        B3D_Link2DDrawPrim(slot->id + 0x23A);
        slot->flags |= 0x10;
    }
    return no;
}
