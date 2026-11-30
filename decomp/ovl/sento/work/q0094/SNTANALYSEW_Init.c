#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unit; u8 active; u8 pad3; s16 fade; u8 pad6[2]; s32 padData; s32 camera; s32 padMask; u32 lastVsync; } Sub6A2358Work;
extern void SNTANALYSEW_SetEnemyInfo(void);
/* code */
/* Clears the analyse window task and collects the enemy info shown in it. */
void SNTANALYSEW_Init(void)
{
    D_00601750 = NULL;
    SNTANALYSEW_SetEnemyInfo();
}
