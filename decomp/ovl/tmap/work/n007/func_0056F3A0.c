#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 TownNaibu_KonyujiSobiChk(s32 msNo, s32 itemIdx);
/* code */
/* Tells whether the mobile suit can equip the stock item (wrapper of TownNaibu_KonyujiSobiChk). */
s32 func_0056F3A0(s32 msNo, s32 itemIdx)
{
    return TownNaibu_KonyujiSobiChk((u8)msNo, (s16)itemIdx);
}
