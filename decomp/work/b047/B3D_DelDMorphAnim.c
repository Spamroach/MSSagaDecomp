#include "common.h"
#include "game_decls.h"
/* decls */
extern void **D_004430CC;
extern s32 D_004430FC;
extern void func_00121FE8(const char *fmt, ...);
extern s32 RpDMorphAnimationDestroy(void *anim);
/* code */
/* Destroys the delta-morph animation in a slot and frees the slot. */
s32 B3D_DelDMorphAnim(s32 handle)
{
    void **slot;

    if (handle >= D_004430FC || handle < 0 || *(slot = &D_004430CC[handle]) == NULL) {
        func_00121FE8("B3D_DelDMorphAnim::handle error %d \n", handle);
        return -1;
    }
    RpDMorphAnimationDestroy(*slot);
    *slot = NULL;
    return 1;
}
