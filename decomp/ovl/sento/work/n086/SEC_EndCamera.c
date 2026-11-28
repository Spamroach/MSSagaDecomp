#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005ED02C;
/* code */
/* Releases the battle camera (camera 3), its animation and its camera task. */
void SEC_EndCamera(void)
{
    B3dCamera *camera;

    camera = B3D_GetCamera(3);
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
    }
    if (D_005ED02C != NULL) {
        SYS_DelTask(D_005ED02C);
        D_005ED02C = NULL;
    }
    B3D_DelCamera(3);
}
