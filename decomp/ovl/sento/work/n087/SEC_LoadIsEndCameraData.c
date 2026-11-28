#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecRgstCamera { s32 dataNo; s16 cameraNo; s8 kind; s8 unk7; s8 loaded; s8 unk9; u8 padA[2]; } SecRgstCamera;
extern SecRgstCamera D_005ED040[20];
/* code */
/* Returns 1 once every registered slot with camera data has finished loading. */
s32 SEC_LoadIsEndCameraData(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].loaded == 0) {
            return 0;
        }
    }
    return 1;
}
