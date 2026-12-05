#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Inn: if the party can pay the stay price of inn `no`, remembers the price and returns 1, else 0. */
s32 func_0056F280(s16 no)
{
    s32 credit[2];

    TownNaibu_GetYadoyaCredit(no, credit);
    if (credit[0] <= GLB_DATA->unk0) {
        D_00598920[0] = credit[0];
        return 1;
    }
    return 0;
}
