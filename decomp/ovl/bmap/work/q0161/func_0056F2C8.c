#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Inn: if the party can pay the second (repair) price of inn `no`, remembers it and returns 1, else 0. */
s32 func_0056F2C8(s16 no)
{
    s32 credit[2];
    TownNaibu_GetYadoyaCredit(no, credit);
    if (GLB_DATA->unk0 >= credit[1]) {
        D_00598920[0] = credit[1];
        return 1;
    }
    return 0;
}
