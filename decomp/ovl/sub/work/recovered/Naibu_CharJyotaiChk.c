#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai)
{
    s8 list[4];
    s32 count;
    s32 i;

    count = Naibu_GetCharJyotaiIjyo(no, list);
    if (count == -1) {
        return -1;
    }
    if (jyotai == 0xA) {
        return count > 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == jyotai) {
            return 1;
        }
    }
    return 0;
}
