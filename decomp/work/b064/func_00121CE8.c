#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_001219C8(s32 dbp, u32 packet, s32 src, s32 stride, s32 dsax, s32 dsay, s32 width, s32 height,
                          s32 srcY, s32 srcX, s32 gap, s32 bpp);
/* code */
/* Builds the image upload DMA chain for a source with a fixed 0x400-byte stride. */
void func_00121CE8(s32 dbp, u32 packet, s32 src, s32 dsax, s32 dsay, s32 width, s32 height, s32 srcY, s32 srcX,
                   s32 gap, s32 bpp)
{
    func_001219C8(dbp, packet, src, 0x400, dsax, dsay, width, height, srcY, srcX, gap, bpp);
}
