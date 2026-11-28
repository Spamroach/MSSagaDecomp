#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Event handler: stores the id in event variable 0 and sets variable 1. */
s16 func_00553CD0(s16 id)
{
    EvtSetHensu(0, id);
    EvtSetHensu(1, 1);
    return 2;
}
