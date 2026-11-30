#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Makes the info window close (state 2). */
void INFOW_Close(void)
{
    ((InfowWork *)D_00601B58->state)->state = 2;
}
