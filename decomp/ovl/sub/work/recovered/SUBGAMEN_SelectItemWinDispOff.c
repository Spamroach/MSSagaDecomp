#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_SelectItemWinDispOff(void)
{
    D_006C6490 = 1;
    ((SelectItemWinWork *)D_006C6448->state)->state = 2;
}
