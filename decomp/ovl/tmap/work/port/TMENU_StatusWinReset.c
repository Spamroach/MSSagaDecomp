#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern void func_6A2CC8(void);
extern void func_6ABA40(void);
extern void func_6AB248(void);
extern Task *D_0064FABC;
extern void func_6A8258(void);
extern void func_6AFDD8(void);
extern void func_6A9FD0(void);
/* code */
/* Kills the status window task and all of its sub-windows at once. */
void TMENU_StatusWinReset(void)
{
    if (D_0064FABC != NULL) {
        func_6A2CC8();
        func_6A9FD0();
        func_6AFDD8();
        func_6A8258();
        func_6ABA40();
        func_6AB248();
        SYS_DelTask(D_0064FABC);
        D_0064FABC = NULL;
    }
}
