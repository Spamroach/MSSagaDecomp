#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 0 if a party member can use the item command (any item in stock), else -1; enemies never can. */
s32 SentoNaibu_ItemCmdChk(u8 id)
{
    s32 i;

    if (id >= 6) {
        return -1;
    }
    for (i = 0; i < 0x3D7; i++) {
        if (NAIBU_DATA->itemKosu[i] > 0) {
            return 0;
        }
    }
    return -1;
}
