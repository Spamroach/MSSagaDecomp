#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
typedef struct MemberListWork { u8 pad0[4]; u8 chara[11]; u8 noSelect[11]; u8 selFlag[11]; } MemberListWork;
extern s32 TownNaibu_MakeGuestAddList(u8 *list, u8 *flags);
extern s32 TownNaibu_MakeGuestSubList(u8 *msList, u8 *lockFlag, u8 *selFlag);
extern Task *D_00598900;
extern Task *D_00657050;
extern s32 D_00657054;
extern s32 D_00657058;
extern s32 D_0065705C;
extern s32 D_00657060;
extern f32 D_00657064;
extern s32 D_00657074;
/* code */
/* Rebuilds the member list and fixes up its window height, scroll bar, scroll position and cursor. */
s32 MemberList_Refresh(void)
{
    MemberListWork *work;
    BmapWinWork *win;

    work = (MemberListWork *)D_00598900->state;
    D_00657054 = 0;
    if (D_00657074 == 0) {
        D_00657054 = TownNaibu_MakeGuestAddList(work->chara, work->noSelect);
    } else {
        D_00657054 = TownNaibu_MakeGuestSubList(work->chara, work->noSelect, work->selFlag);
    }
    D_00657058 = (D_00657054 >= 7) ? 6 : D_00657054;
    win = (BmapWinWork *)D_00657050->state;
    win->unkA = D_00657058 * 30 + 0x3C;
    if (D_00657054 >= 7) {
        win->unk17 = 1;
        win->unk20 = 0x2A;
        win->unk22 = D_00657058 * 30;
        D_00657064 = (f32)win->unk22 / (f32)D_00657054;
        win->unk18 = D_00657064 * (f32)D_00657058 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
        if (D_00657054 < D_00657060 + D_00657058) {
            D_00657060 = D_00657054 - D_00657058;
        }
    } else {
        D_00657060 = 0;
        win->unk17 = 0;
    }
    if (D_00657054 == 0) {
        win->unkC = 0;
    } else if (D_0065705C >= D_00657058) {
        D_0065705C = D_00657058 - 1;
    }
    return 0;
}
