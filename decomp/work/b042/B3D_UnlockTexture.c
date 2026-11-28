#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; s32 unk4; void *raster; void *subRaster; void *texture; } B3dTexture;
extern void func_00121FE8(const char *fmt, ...);
extern B3dTexture *D_004430D0;
extern s32 D_00443100;
extern s32 RpSkyTexCacheRasterLock(void *raster, s32 lock);
/* code */
/* Unlocks the cached raster of a type 1/3 texture slot; returns 1, or -1 if nothing could be unlocked. */
s32 B3D_UnlockTexture(s32 handle)
{
    B3dTexture *tex;

    if (handle < D_00443100 && handle >= 0) {
        tex = &D_004430D0[handle];
        if (tex->type == 1 || tex->type == 3) {
            if (tex->raster != NULL && tex->locked != 0) {
                RpSkyTexCacheRasterLock(tex->raster, 0);
                tex->locked = 0;
                return 1;
            }
        }
    }
    func_00121FE8("B3D_UnlockTexture::handle = %d \n", handle);
    return -1;
}
