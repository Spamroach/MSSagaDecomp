#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuNeedEntry { u16 itemNo; u16 need; } GmenuNeedEntry;
extern GmenuNeedEntry D_0058ED38[];
extern u8 D_0058EEC8[];
/* code */
/* Returns how many E-CAPs item itemNo costs in menu kind 'kind' (0 if it is not on that list). */
u16 GMENU_GetNeedECAP(s32 kind, u16 itemNo)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_0058ED38[D_0058EEC8[kind] * 7 + i].itemNo == itemNo) {
            return D_0058ED38[D_0058EEC8[kind] * 7 + i].need;
        }
    }
    return 0;
}
