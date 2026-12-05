#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Gets the weapon list's result and charge; flags 0x8000 when the selected entry is of kind 4. */
void SELLIST_BukiGetInfo(s32 *info)
{
    SellistWork *work = (SellistWork *)D_00601B68[0]->state;

    func_00581938(0, info);
    if ((s16)D_006027C0[0][work->top + work->cursor] == 4) {
        info[1] |= 0x8000;
    }
}
