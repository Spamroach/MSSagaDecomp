#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dAnimation { void *interpInfo; s32 numFrames; s32 flags; f32 duration; } B3dAnimation;
extern B3dAnimation **D_004430C8;
extern s32 D_004430F8;
extern void func_00121FE8(const char *fmt, ...);
/* code */
/* Returns the duration of the animation in a slot (0 on a bad handle). */
f32 B3D_GetAnimationDuration(s32 handle)
{
    B3dAnimation **slot;
    if (handle >= D_004430F8 || handle < 0) {
        func_00121FE8("B3D_GetAnimationDuration::handle error\n");
        return 0.0f;
    }
    slot = &D_004430C8[handle];
    return (*slot)->duration;
}
