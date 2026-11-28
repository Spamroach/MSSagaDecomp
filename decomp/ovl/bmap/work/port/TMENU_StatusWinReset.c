#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_6AD150(void);
extern void func_6AEBC0(void);
extern void func_6AB3D8(void);
extern Task *D_00633230;
extern void func_6AE3C8(void);
extern void func_6B2F58(void);
extern void func_6A5E48(void);
/* code */
/* Kills the status window task and all of its sub-windows at once. */
void TMENU_StatusWinReset(void)
{
    if (D_00633230 != NULL) {
        func_6A5E48();
        func_6AD150();
        func_6B2F58();
        func_6AB3D8();
        func_6AEBC0();
        func_6AE3C8();
        SYS_DelTask(D_00633230);
        D_00633230 = NULL;
    }
}
