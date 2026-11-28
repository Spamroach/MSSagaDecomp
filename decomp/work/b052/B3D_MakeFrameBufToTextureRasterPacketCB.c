#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRwRaster { struct B3dRwRaster *parent; u8 pad4[8]; s32 width; s32 height; s32 depth; } B3dRwRaster;
typedef struct B3dFrameBufPacket { u16 unk0; u16 flags; u8 pad4[0x10]; s32 type; s32 dest; s32 texture; u8 pad20[0x1C]; } B3dFrameBufPacket;
extern s32 RpSkyTexCacheRasterGetAddr(void *raster);
/* code */
/* Packet callback: copies the display buffer into a texture's raster (locking it in the texture cache first). */
void B3D_MakeFrameBufToTextureRasterPacketCB(s32 id)
{
    B3dFrameBufPacket *packet;
    B3dTexture *tex;
    SwefRaster *camRas;
    B3dRwRaster *raster;
    s32 texAddr;
    s32 camAddr;
    s32 locked;

    packet = (B3dFrameBufPacket *)&D_004430E8[id];
    packet->type = 0x102;
    tex = B3D_GetTexture(packet->texture);
    if (tex->raster != NULL) {
        if (tex->locked == 0) {
            locked = RpSkyTexCacheRasterLock(tex->raster, 1);
            if (locked == 1) {
                tex->locked = locked;
            } else {
                func_00121FE8("B3D_MakeFrameBufToTextureRasterPacketCB::skyTexCacheRasterLock error\n");
            }
        }
        ourGlobals.fpRenderStateSet(1, tex->raster);
        texAddr = RpSkyTexCacheRasterGetAddr(tex->raster);
        if (tex->locked != 0) {
            camRas = RpSkyGetDisplayBufferRaster();
            if (camRas != NULL) {
                ourGlobals.fpRenderStateSet(1, camRas);
                camAddr = RpSkyTexCacheRasterGetAddr(camRas);
                ourGlobals.fpRenderStateSet(1, NULL);
                raster = tex->raster;
                func_00121D40(packet->dest, texAddr, camAddr, ((s32 *)camRas)[5], 0, 0, raster->width, raster->height);
                packet->flags = (packet->flags | 2) & ~1;
            } else {
                func_00121FE8("B3D_MakeFrameBufToTextureRasterPacketCB::camRas == NULL \n");
                packet->flags &= ~2;
            }
        } else {
            func_00121FE8("B3D_MakeFrameBufToTextureRasterPacketCB::tp->lockFlag == 0 \n");
            packet->flags &= ~2;
        }
    } else {
        func_00121FE8("B3D_MakeFrameBufToTextureRasterPacketCB::tp->raster == NULL \n");
        packet->flags &= ~2;
    }
}
