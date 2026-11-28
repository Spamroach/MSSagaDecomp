#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 TownNaibu_GetYadoyaCredit(u8 no, s32 *credit);
extern void TownNaibu_Kyukei(s32 credit);
extern s32 func_0056D898(void);
extern s32 func_0();
/* code */
void func_0056F368(s16 no)
{
    s32 credit[2];

    TownNaibu_GetYadoyaCredit(no, credit);
    TownNaibu_Kyukei(credit[1]);
    if (EvtGetHensu(0x20) == 1) {
        EvtSetHensu(0x20, 2);
    }
    func_0(0, func_0056D898());
}
