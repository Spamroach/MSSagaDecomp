#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00598920;
/* code */
s32 func_0056F2C8(u8 no)
{
    s32 credit[2];
    TownNaibu_GetYadoyaCredit(no, credit);
    if (*(s32 *)0x01FDD000 >= credit[1]) {
        D_00598920 = credit[1];
        return 1;
    }
    return 0;
}
