#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
void Naibu_SetCharKaijyoFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 4 && list[i] != -1; i++) {
        Naibu_SetCharJyotaiKaijyo(no, list[i]);
    }
}
