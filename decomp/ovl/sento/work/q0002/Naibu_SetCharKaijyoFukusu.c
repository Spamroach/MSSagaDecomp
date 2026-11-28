#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 Naibu_SetCharJyotaiKaijyo(u8 no, s8 jyotai);
/* code */
/* Cures every pilot status ailment of the unit that is in a -1 terminated list (at most 4). */
void Naibu_SetCharKaijyoFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 4 && list[i] != -1; i++) {
        Naibu_SetCharJyotaiKaijyo(no, list[i]);
    }
}
