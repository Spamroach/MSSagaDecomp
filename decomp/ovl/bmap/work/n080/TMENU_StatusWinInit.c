#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00633230;
extern void func_6A5CA0(void);
extern void func_6ACFD0(void);
extern void func_6B2E18(void);
extern void func_6AB2A0(void);
extern void func_6AE240(void);
extern void func_6AE7F8(void);
/* code */
/* Initialises the status screen and the info windows it uses (sub module's PilotInfo/MSInfo/SobiInfo/KaizoLvInfo/MSWin/PartsInfo inits). */
void TMENU_StatusWinInit(void)
{
    D_00633230 = NULL;
    func_6A5CA0();
    func_6ACFD0();
    func_6B2E18();
    func_6AB2A0();
    func_6AE240();
    func_6AE7F8();
}
