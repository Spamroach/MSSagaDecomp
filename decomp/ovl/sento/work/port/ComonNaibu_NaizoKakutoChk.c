#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Returns 1 if the item is a built-in melee weapon (item numbers 0x260-0x26A and 0x343-0x353). */
s32 ComonNaibu_NaizoKakutoChk(u16 itemNo)
{
    s32 no = itemNo;

    while (no >= 0x260) {
        if (no >= 0x26B) {
            if (no >= 0x354) {
                break;
            }
            if (no < 0x343) {
                break;
            }
        }
        return 1;
    }
    return 0;
}
