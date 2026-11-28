#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_00121FE8(const char *fmt, ...);
extern void **D_004430C0;
extern s32 D_004430F0;
/* code */
/* Returns a pointer to the scene (RpWorld) slot of the given handle, or NULL for an invalid handle. */
void **B3D_GetScene(s32 handle)
{
    if (handle < 0 || handle >= D_004430F0) {
        func_00121FE8("B3D_GetScene::handle = %d \n", handle);
        return NULL;
    }
    return &D_004430C0[handle];
}
