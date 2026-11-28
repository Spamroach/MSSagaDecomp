#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005DD808[11][2];
extern u8 D_005DD820[11][4];
extern s32 D_005DD850[11];
extern u8 D_005DD880[11][10];
extern u8 D_005DD8F0[5];
/* code */
/* Resets the battle-internal per-unit tables: MS/character turns, counters, flags and the enemies' max charge (10). */
void SentoNaibu_Init(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 11; i++) {
        for (j = 0; j < 2; j++) {
            D_005DD808[i][j] = 0xFF;
        }
        for (j = 0; j < 4; j++) {
            D_005DD820[i][j] = 0xFF;
        }
        D_005DD850[i] = 0;
        for (j = 0; j < 10; j++) {
            D_005DD880[i][j] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        D_005DD8F0[i] = 10;
    }
}
