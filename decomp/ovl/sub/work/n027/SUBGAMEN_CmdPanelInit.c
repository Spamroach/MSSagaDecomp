#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3ABC;
extern u8 D_006C3AC0;
extern u8 D_006C3AC1;
/* code */
/* Resets the command panel: no task, cursor memory not initialised, six commands. */
void SUBGAMEN_CmdPanelInit(void)
{
    D_006C3ABC = NULL;
    D_006C3AC0 = 0;
    D_006C3AC1 = 6;
}
