#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewEnemy { s16 hp; s8 msStatus[6]; s8 charaStatus[4]; u8 en; u8 padD; } SntanalysewEnemy;
extern SntanalysewEnemy D_00601708[5];
extern void WINCMN_GetMSStatus(u8 msNo, s8 *list);
extern void WINCMN_GetCharaStatus(u8 charaNo, s8 *list);
/* code */
/* Fills the analyse window's table (HP, EN, MS and pilot status) for every enemy unit present. */
void SNTANALYSEW_SetEnemyInfo(void)
{
    s32 i;
    s32 j;
    u8 unit;
    void *teki;

    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF) {
            for (j = 5; j >= 0; j--) {
                D_00601708[i].msStatus[j] = -1;
            }
            for (j = 3; j >= 0; j--) {
                D_00601708[i].charaStatus[j] = -1;
            }
            unit = i + 6;
            D_00601708[i].hp = Naibu_GetNowHp(unit);
            D_00601708[i].en = SentoNaibu_GetNowCharge(unit);
            WINCMN_GetMSStatus(unit, D_00601708[i].msStatus);
            WINCMN_GetCharaStatus(unit, D_00601708[i].charaStatus);
            RpgNaibu_GetTekiData(unit, &teki);
        }
    }
}
