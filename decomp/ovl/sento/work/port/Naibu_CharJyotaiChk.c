#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_GetMsJyotaiIjyo(u8 no, s8 *dst);
/* code */
/* Returns 1 if the unit's MS has the given status ailment (0x16 = any ailment), 0 if not, -1 for an invalid unit. */
s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai)
{
    s8 list[6];
    s32 count;
    s32 i;

    count = Naibu_GetMsJyotaiIjyo(no, list);
    if (count == -1) {
        return -1;
    }
    if (jyotai == 0x16) {
        return count > 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == jyotai) {
            return 1;
        }
    }
    return 0;
}
