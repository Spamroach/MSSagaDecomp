#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Critical-hit base value of a unit for shooting attacks: its speed plus the pilot's shooting skill. */
s32 SentoNaibu_GetShagekiCritical(u8 id)
{
    s32 hayasa = SentoNaibu_GetHayasa(id);

    return hayasa + (s16)Naibu_GetCharShageki(id);
}
