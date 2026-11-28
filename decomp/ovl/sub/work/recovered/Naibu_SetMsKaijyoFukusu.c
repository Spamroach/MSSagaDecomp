#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
void Naibu_SetMsKaijyoFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 6 && list[i] != -1; i++) {
        Naibu_SetMsJyotaiKaijyo(no, list[i]);
    }
}
