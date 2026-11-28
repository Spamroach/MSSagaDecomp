#include "common.h"
#include "game_decls.h"
/* decls */
extern void ADXT_SetOutputMono(s32 mono);
/* code */
/* Switches the ADX output between mono and stereo. */
void DISC_SetChannel(s32 mono)
{
    ADXT_SetOutputMono(mono);
}
