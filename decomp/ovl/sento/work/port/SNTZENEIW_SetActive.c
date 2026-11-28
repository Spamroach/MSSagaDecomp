#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00602874;
typedef struct CharaPanelWork { u8 state; s8 unk1; s8 unk2; u8 zeneiNum; u8 koeiNum; u8 unk5; u8 selChara; u8 pad7; u16 zeneiPrim[3]; u16 koeiPrim[3]; s32 unk14; s32 changeMode; s32 unk1C; s32 unk20; } CharaPanelWork;
/* code */
/* Sets the character highlighted on the party panel (0xFF = none). */
void SNTZENEIW_SetActive(s32 chara)
{
    ((CharaPanelWork *)D_00602874->state)->selChara = chara;
}
