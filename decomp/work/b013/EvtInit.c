#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_003CAB88;
extern s32 evtHensu;
extern s32 EvtFunc;
extern s32 ExVarFunc;
/* code */
/* Initializes the event interpreter with its work area and variable table. */
void EvtInit(s32 work, s32 hensu)
{
    D_003CAB88 = work;
    evtHensu = hensu;
    EvtFunc = 0;
    ExVarFunc = 0;
}
