#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00596C7C;
extern Task *D_00596C74;
extern void func_0055AB70(Task *task);
/* code */
/* Starts the task that loads the encounter radar textures. */
s32 ENCRADAR_RegistData(void)
{
    if (D_00596C7C != 0) {
        PS2_SysError2("ENCRADAR_RegistData::error\n");
    } else {
        D_00596C74 = SYS_RgstTask(func_0055AB70, 0x40, 10);
        *D_00596C74->state = 0;
    }
    return 0;
}
