#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_003CAB9C;
/* code */
/* Selects the memory card port. */
void MC_SetPort(s32 port)
{
    D_003CAB9C = port;
}
