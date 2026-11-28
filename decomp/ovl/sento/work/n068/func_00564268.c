#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_SentoTokushuChk(u8 id, s8 kind);
extern s16 Sento_GetSentoTurn(void);
/* code */
/* Returns 1 if unit `id` has battle special state 0xB, or (on turn 0) MS special 0x1C. */
s32 func_00564268(u8 id)
{
    if (SentoNaibu_SentoTokushuChk(id, 0xB) > 0 || (Sento_GetSentoTurn() == 0 && Naibu_GetMsTokushu(id, 0x1C) > 0)) {
        return 1;
    }
    return 0;
}
