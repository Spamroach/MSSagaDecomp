#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Removes a registered camera entry: moves the following entries down and clears the last one. */
void func_005709F8(s8 index)
{
    s32 i;

    for (i = index; i < 19; i++) {
        D_005ED040[i] = D_005ED040[i + 1];
    }
    D_005ED040[19].dataNo = -1;
    D_005ED040[19].unk7 = -1;
    D_005ED040[19].loaded = -1;
    D_005ED040[19].cameraNo = -1;
    D_005ED040[19].kind = -1;
    D_005ED040[19].unk9 = -1;
}
