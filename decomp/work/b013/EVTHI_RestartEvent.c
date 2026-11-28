#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_003CAB80;
extern u8 gEvtStat;
extern u8 *func_00106DC0(u8 *file, u8 idx);
extern void EvtStart(u8 *script);
/* code */
/* Starts event number idx of an event file without clearing the function slots. */
void EVTHI_RestartEvent(u8 *file, u8 idx)
{
    gEvtStat = 0;
    D_003CAB80 = 0;
    EvtStart(func_00106DC0(file, idx));
}
