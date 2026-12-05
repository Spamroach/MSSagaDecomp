#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Inn: pays for the stay at inn `no` and repairs, advances event variable 0x20 from 1 to 2, then calls an unresolved import. */
void func_0056F310(s16 no)
{
    s32 credit[2];

    TownNaibu_GetYadoyaCredit(no, credit);
    TownNaibu_ShukuhakuShuri(credit[0]);
    if (EvtGetHensu(0x20) == 1) {
        EvtSetHensu(0x20, 2);
    }
    func_0(0, func_0056D898());
}
