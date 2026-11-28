#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SecRgstCamera { s32 dataNo; s16 cameraNo; s8 kind; s8 unk7; s8 loaded; s8 unk9; u8 padA[2]; } SecRgstCamera;
extern SecRgstCamera D_005ED040[20];
/* code */
/* Marks all 20 registered battle-camera slots as free. */
void SEC_ClearRgstCamera(void)
{
    s32 i;
    s32 none = -1;

    for (i = 0; i < 20; i++) {
        D_005ED040[i].dataNo = none;
        D_005ED040[i].cameraNo = none;
        D_005ED040[i].unk7 = -1;
        D_005ED040[i].loaded = -1;
        D_005ED040[i].kind = -1;
        D_005ED040[i].unk9 = -1;
    }
}
