#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Swaps the party slots of two front-line positions (unit change). */
void SentoNaibu_KotaiJikko(u8 a, u8 b)
{
    u8 tmp = NAIBU_DATA->mikata[a];

    NAIBU_DATA->mikata[a] = NAIBU_DATA->mikata[b];
    NAIBU_DATA->mikata[b] = tmp;
}
