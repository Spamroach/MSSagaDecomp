#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct CharaPanelWork { u8 state; s8 unk1; s8 unk2; u8 zeneiNum; u8 koeiNum; u8 unk5; u8 selChara; u8 pad7; u16 zeneiPrim[3]; u16 koeiPrim[3]; s32 unk14; s32 changeMode; s32 unk1C; s32 unk20; } CharaPanelWork;
extern Task *D_006C3AB8;
extern void func_0068AED0(Task *task);
extern s32 WINCMN_GetZeneiNum(void);
extern s32 WINCMN_GetKoeiNum(void);
/* code */
/* Starts the party panel task and assigns the first draw prim of every front-row and back-row entry. */
void SUBGAMEN_CharaPanelOpen(void)
{
    CharaPanelWork *work;
    s32 i;

    if (D_006C3AB8 == NULL) {
        D_006C3AB8 = SYS_RgstTask(func_0068AED0, sizeof(CharaPanelWork), 0);
        work = (CharaPanelWork *)D_006C3AB8->state;
        work->state = 0;
        work->unk14 = 0;
        work->unk1 = 4;
        work->zeneiNum = WINCMN_GetZeneiNum();
        work->koeiNum = WINCMN_GetKoeiNum();
        work->unk1C = -1;
        work->unk2 = 0;
        work->unk5 = 0xFF;
        work->selChara = 0xFF;
        work->unk20 = 3;
        work->changeMode = 0;
        for (i = 0; i < work->zeneiNum; i++) {
            work->zeneiPrim[i] = 0x30A + i * 0x2D;
        }
        for (i = 0; i < work->koeiNum; i++) {
            work->koeiPrim[i] = 0x391 + i * 0x2E;
        }
    }
}
