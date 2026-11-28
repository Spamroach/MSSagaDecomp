#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern void SUBGAMEN_SelectItemWinOpen(void);
extern void SUBGAMEN_CharaPanelSetChangeMode(void);
extern void ConfigWindowOpen(s32 mode);
extern void ZUKAN_Init(void);
extern s32 ZUKAN_Main(void);
extern void func_00680D30(SubMainWork *work);
extern void func_00680D78(SubMainWork *work);
/* code */
/* Starts the command chosen on the command panel: opens its window (or activates the character panel) and switches the sub-screen to the command's state. */
void func_0067F3B8(SubMainWork *work, s32 cmd)
{
    s16 state;

    switch (cmd) {
    case 0:
        SUBGAMEN_SelectItemWinOpen();
        state = 3;
        func_00680D30(work);
        break;
    case 1:
        work->unkA = work->unk16;
        state = 4;
        goto chara_panel;
    case 2:
        work->unkA = work->unk18;
        state = 5;
        goto chara_panel;
    case 3:
        work->unkA = work->unk1A;
        state = 6;
        goto chara_panel;
    case 4:
        work->unkA = work->unk1C;
        SUBGAMEN_CharaPanelSetChangeMode();
        state = 7;
    chara_panel:
        /* shared tail (written as a goto: separate calls per case compile to different tail merging) */
        func_00680D78(work);
        break;
    case 5:
        ConfigWindowOpen(3);
        state = 8;
        func_00680D30(work);
        break;
    case 6:
        ZUKAN_Init();
        ZUKAN_Main();
        state = 9;
        func_00680D30(work);
        break;
    }
    work->unk8 = cmd;
    work->unk0 = state;
    work->unk2 = 0;
}
