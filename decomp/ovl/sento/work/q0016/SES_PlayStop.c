#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Clears the step of the battle sequence main task. */
void SES_PlayStop(void)
{
    ((SesMainWork *)D_005950B4->state)->step = 0;
}
