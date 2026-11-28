#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_005984A8;
extern void func_00562350(Task *task);
/* code */
/* Starts the task that plays the high-detail face animations. */
s32 HFaceAnimRegistTask(void)
{
    D_005984A8 = SYS_RgstTask(func_00562350, 0, 5);
    return 1;
}
