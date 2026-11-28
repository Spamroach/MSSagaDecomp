#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void SUBGAMEN_PartsInfoWinSetCursor(s8 cursor)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    work->cursor = cursor;
}
