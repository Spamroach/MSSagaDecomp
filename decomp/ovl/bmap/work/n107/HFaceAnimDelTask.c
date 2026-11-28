#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_005984A8;
/* code */
/* Stops the high-detail face animation task. */
s32 HFaceAnimDelTask(void)
{
    SYS_DelTask(D_005984A8);
    D_005984A8 = NULL;
    return 1;
}
