#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dTexDic { void *texDic; } B3dTexDic;
extern void func_00121FE8(const char *fmt, ...);
extern B3dTexDic *D_004430D4;
extern s32 D_00443104;
/* code */
/* Returns the texture dictionary slot for a handle, or NULL (with a debug message) if out of range. */
B3dTexDic *B3D_GetTextureDictionary(s32 handle)
{
    if (handle >= D_00443104 || handle < 0) {
        func_00121FE8("B3D_GetTextureDictionary::handle error\n");
        return NULL;
    }
    return &D_004430D4[handle];
}
