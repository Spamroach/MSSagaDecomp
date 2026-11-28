#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_0064FAB0;
typedef struct CharaPanelWork { u8 state; s8 unk1; s8 unk2; u8 zeneiNum; u8 koeiNum; u8 unk5; u8 selChara; u8 pad7; u16 zeneiPrim[3]; u16 koeiPrim[3]; s32 unk14; s32 changeMode; s32 unk1C; s32 unk20; } CharaPanelWork;
/* code */
/* Leaves the member-swap mode of the party panel. */
void TMENU_KaiLvWinSuspendOFF(void)
{
    ((CharaPanelWork *)D_0064FAB0->state)->changeMode = 0;
}
