#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewEnemy { s16 hp; s8 msStatus[6]; s8 charaStatus[4]; u8 en; u8 padD; } SntanalysewEnemy;
extern SntanalysewEnemy D_00601708[5];
/* code */
/* Stores the EN shown for enemy unit id (units 6-10) in the analyse window. */
void SNTANALYSEW_SetEnemyEN(u8 id, s8 en)
{
    D_00601708[id - 6].en = en;
}
