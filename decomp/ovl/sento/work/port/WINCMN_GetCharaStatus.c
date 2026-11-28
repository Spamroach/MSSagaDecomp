#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Fills `list` (4 entries, -1 terminated) with the status ailments of a character. */
void WINCMN_GetCharaStatus(u8 charaNo, s8 *list)
{
    s32 count;
    s32 i;

    count = func_0(charaNo, list);
    for (i = count; i < 4; i++) {
        list[i] = -1;
    }
    if (func_0(charaNo, 6) == 1) {
        return;
    }
    if (func_0(charaNo, 8) != 1) {
        if (func_0(charaNo, 7) == 1) {
            list[count] = 8;
            count++;
        }
    }
    if (func_0(charaNo, 9) == 1) {
        list[count] = 9;
    }
}
