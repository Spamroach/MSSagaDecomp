#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_SetMsJyotaiIjyo(u8 no, s8 jyotai);
/* code */
/* Gives the unit's MS every status ailment of a -1 terminated list (at most 6). */
void Naibu_SetCharJyotaiFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 6 && list[i] != -1; i++) {
        Naibu_SetMsJyotaiIjyo(no, list[i]);
    }
}
