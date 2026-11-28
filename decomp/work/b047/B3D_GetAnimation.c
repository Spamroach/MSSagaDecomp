#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dAnimation { void *interpInfo; s32 numFrames; s32 flags; f32 duration; } B3dAnimation;
extern B3dAnimation **D_004430C8;
extern s32 D_004430F8;
extern void func_00121FE8(const char *fmt, ...);
/* code */
/* Returns the animation slot for a handle (NULL on a bad handle). */
B3dAnimation **B3D_GetAnimation(s32 handle)
{
    if (handle >= D_004430F8 || handle < 0) {
        func_00121FE8("B3D_GetAnimation::handle error\n");
        return NULL;
    }
    return &D_004430C8[handle];
}
