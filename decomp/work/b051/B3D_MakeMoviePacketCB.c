#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRwRaster { struct B3dRwRaster *parent; u8 pad4[8]; s32 width; s32 height; s32 depth; } B3dRwRaster;
extern s32 RpSkyTexCacheRasterGetAddr(void *raster);
/* code */
/* DMA callback: locks the movie texture's raster in the texture cache and builds the movie upload packet. */
void B3D_MakeMoviePacketCB(s32 id)
{
    B3dDmaLink *entry;
    B3dDmaMovie *movie;
    B3dTexture *texture;
    s32 addr;
    s32 result;

    entry = (B3dDmaLink *)&D_004430E8[id];
    movie = &entry->movie;
    entry->unk14 = 0x102;
    texture = B3D_GetTexture(movie->texture);
    if (texture->raster != NULL) {
        if (texture->locked == 0) {
            result = RpSkyTexCacheRasterLock(texture->raster, 1);
            if (result == 1) {
                texture->locked = result;
            } else {
                func_00121FE8("B3D_MakeMoviePacketCB::skyTexCacheRasterLock error\n");
            }
        }
        ourGlobals.fpRenderStateSet(1, texture->raster);
        addr = RpSkyTexCacheRasterGetAddr(texture->raster);
        if (texture->locked != 0 && movie->data != NULL) {
            func_00121CE8(addr, entry->unk18, (s32)movie->data, movie->x, movie->y, movie->w, movie->h, 0, 0, 0,
                          ((B3dRwRaster *)texture->raster)->depth);
            entry->flags |= 2;
        } else {
            entry->flags &= ~2;
        }
    } else {
        func_00121FE8("B3D_MakeMoviePacketCB::tp->raster == NULL\n");
    }
}
