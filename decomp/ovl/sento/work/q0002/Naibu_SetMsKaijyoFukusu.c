#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_SetMsJyotaiKaijyo(u8 no, s8 jyotai);
/* code */
/* Cures every MS status ailment of the unit that is in a -1 terminated list (at most 6). */
void Naibu_SetMsKaijyoFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 6 && list[i] != -1; i++) {
        Naibu_SetMsJyotaiKaijyo(no, list[i]);
    }
}
