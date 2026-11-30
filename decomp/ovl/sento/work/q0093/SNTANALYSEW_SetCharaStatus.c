#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewEnemy { s16 hp; s8 msStatus[6]; s8 charaStatus[4]; u8 en; u8 padD; } SntanalysewEnemy;
extern SntanalysewEnemy D_00601708[5];
/* code */
/* Updates the pilot status slots of enemy unit id (units 6-10) from list. */
void SNTANALYSEW_SetCharaStatus(s32 id, s8 *list)
{
    WINCMN_SetCharaStatus(D_00601708[(u8)id - 6].charaStatus, list);
}
