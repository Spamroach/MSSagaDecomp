#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_GetShutokuCharge(u8 id, u16 *list);
/* code */
/* Returns 0 if a unit has learned a charge skill (charge command available), else -1. */
s32 SentoNaibu_ChargeCmdChk(u8 id)
{
    u16 list[16];

    TekiMikataHantei(id);
    if (SentoNaibu_GetShutokuCharge(id, list)) {
        return 0;
    }
    return -1;
}
