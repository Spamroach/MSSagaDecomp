#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct CharaPanelWork { u8 state; s8 unk1; s8 unk2; u8 zeneiNum; u8 koeiNum; u8 unk5; u8 selChara; u8 pad7; u16 zeneiPrim[3]; u16 koeiPrim[3]; s32 unk14; s32 changeMode; s32 unk1C; s32 unk20; } CharaPanelWork;
extern Task *D_006C3AB8;
/* code */
/* Reports the result of the party panel: decided slot, selected character, and whether it is done (1) or waiting (0). */
void SUBGAMEN_CharaPanelGetInfo(s32 *info)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;

    info[0] = work->unk1C;
    info[1] = work->selChara;
    if (work->state == 4) {
        info[2] = 1;
    } else if (work->state == 3) {
        info[2] = 0;
    }
}
