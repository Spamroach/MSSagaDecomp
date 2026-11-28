#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 RpWorldDestroy(void *world);
/* code */
/* Destroys the scene (RpWorld) of the given handle and frees its slot; returns 1 on success, -1 on error. */
s32 B3D_DelScene(s32 id)
{
    if (id < 0 || id >= D_004430F0) {
        func_00121FE8("B3D_DelScene::handle = %d \n", id);
        return -1;
    }
    if (D_004430C0[id].unk0 != NULL) {
        if (RpWorldDestroy(D_004430C0[id].unk0) == 1) {
            D_004430C0[id].unk0 = NULL;
        } else {
            func_00121FE8("B3D_DelScene::RpWorldDestroy error %d \n", id);
            return -1;
        }
    } else {
        func_00121FE8("B3D_DelScene:: sceneData[%d] == NULL\n", id);
        return -1;
    }
    return 1;
}
