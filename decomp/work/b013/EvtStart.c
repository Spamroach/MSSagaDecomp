#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 *D_003CAB8C;
extern s32 D_003CAB90;
/* code */
/* Starts interpreting the event script at the given address. */
void EvtStart(u8 *script)
{
    D_003CAB8C = script;
    D_003CAB90 = 0;
}
