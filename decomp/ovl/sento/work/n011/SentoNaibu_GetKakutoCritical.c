#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 SentoNaibu_GetHayasa(u8 id);
/* code */
/* Returns the melee critical value of a unit: its speed plus the pilot's melee skill. */
s32 SentoNaibu_GetKakutoCritical(u8 id)
{
    s32 hayasa = SentoNaibu_GetHayasa(id);

    return hayasa + (s16)Naibu_GetCharKakuto(id);
}
