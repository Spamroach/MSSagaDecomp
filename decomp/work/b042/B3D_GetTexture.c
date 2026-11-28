#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dTexture { u8 type; s8 unk1; u8 unk2; u8 locked; s32 unk4; void *raster; void *subRaster; void *texture; } B3dTexture;
extern void func_00121FE8(const char *fmt, ...);
extern B3dTexture *D_004430D0;
extern s32 D_00443100;
/* code */
/* Returns the texture slot for a handle, or NULL (with a debug message) if the handle is out of range. */
B3dTexture *B3D_GetTexture(s32 handle)
{
    if (handle < 0 || handle >= D_00443100) {
        func_00121FE8("B3D_GetRaster:: handle error \n", handle);
        return NULL;
    }
    return &D_004430D0[handle];
}
