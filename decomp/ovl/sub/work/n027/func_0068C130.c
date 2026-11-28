#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct CharaPanelWork { u8 state; s8 unk1; s8 unk2; u8 zeneiNum; u8 koeiNum; u8 unk5; u8 selChara; u8 pad7; u16 zeneiPrim[3]; u16 koeiPrim[3]; s32 unk14; s32 changeMode; s32 unk1C; s32 unk20; } CharaPanelWork;
extern Task *D_006C3AB8;
extern void SUBGAMEN_CharaPanelDrawDataUnlink(u16 prim, u8 type);
/* code */
/* Unlinks the draw prims of every front-row and back-row entry of the party panel. */
void func_0068C130(void)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;
    s32 i;

    for (i = 0; i < work->zeneiNum; i++) {
        SUBGAMEN_CharaPanelDrawDataUnlink(work->zeneiPrim[i], 0);
    }
    for (i = 0; i < work->koeiNum; i++) {
        SUBGAMEN_CharaPanelDrawDataUnlink(work->koeiPrim[i], 1);
    }
}
