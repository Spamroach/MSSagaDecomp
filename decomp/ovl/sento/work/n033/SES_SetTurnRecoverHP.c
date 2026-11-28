#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005E0CF8[11];
/* code */
/* Stores the HP a character recovered this turn. */
void SES_SetTurnRecoverHP(s32 id, s32 hp)
{
    D_005E0CF8[id] = hp;
}
