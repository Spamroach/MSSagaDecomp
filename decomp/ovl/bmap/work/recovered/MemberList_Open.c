#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
typedef struct MemberListWork { u8 pad0[4]; u8 chara[11]; u8 noSelect[11]; u8 selFlag[11]; } MemberListWork;
extern Task *func_6A3E28(s32 priority, s32 kind);
extern s32 TownNaibu_MakeGuestAddList(u8 *list, u8 *flags);
extern s32 TownNaibu_MakeGuestSubList(u8 *msList, u8 *lockFlag, u8 *selFlag);
extern void func_00567A60(Task *task);
extern Task *D_00598900;
extern Task *D_00657050;
extern s32 D_00598904;
extern s32 D_00598908;
extern s32 D_0059890C;
extern s32 D_00598910;
extern s32 D_00657054;
extern s32 D_00657058;
extern s32 D_0065705C;
extern s32 D_00657060;
extern f32 D_00657064;
extern s32 D_00657068;
extern s32 D_00657070;
extern s32 D_00657074;
extern u16 D_005A4BE8[6];
/* code */
/* Opens the member list (mode 0: guests that can join, else: party members that can leave) with its window. */
s32 MemberList_Open(s32 mode, s32 camera)
{
    MemberListWork *work;
    BmapWinWork *win;

    D_00657074 = mode;
    D_00657070 = 1;
    D_00657060 = 0;
    D_00657068 = 0;
    D_0065706C = 0;
    D_0065705C = 0;
    D_00598904 = 3;
    D_00598900 = SYS_RgstTask(func_00567A60, 0x28, (u16)D_00598910);
    if (D_00598900 == NULL) {
        return -1;
    }
    work = (MemberListWork *)D_00598900->state;
    D_00657054 = 0;
    if (D_00657074 == 0) {
        D_00657054 = TownNaibu_MakeGuestAddList(work->chara, work->noSelect);
    } else {
        D_00657054 = TownNaibu_MakeGuestSubList(work->chara, work->noSelect, work->selFlag);
    }
    D_00657058 = (D_00657054 >= 7) ? 6 : D_00657054;
    /* called with the priority only */
    D_00657050 = ((Task *(*)(s32))func_6A3E28)(D_00598910 - 1);
    if (D_00657050 == NULL) {
        SYS_DelTask(D_00598900);
        return -1;
    }
    win = (BmapWinWork *)D_00657050->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 8;
    win->unk6 = 0x40;
    win->unk8 = 0x1F0;
    win->unkA = D_00657058 * 30 + 0x3C;
    if (D_00657058 > 0) {
        s32 cursorWidth;
        s32 cursorHeight;
        s32 cursorIndex;
        register u16 cursorY __asm__("$3");
        const u16 *cursorPositions;

        win->unkC = 1;
        cursorPositions = D_005A4BE8;
        __asm__ ("" : "+r"(cursorPositions));
        cursorWidth = 0x1E4;
        cursorIndex = D_0065705C;
        __asm__ ("" : "+r"(cursorIndex));
        cursorHeight = 0x1A;
        win->unkE = 6;
        win->unk12 = cursorWidth;
        win->unk14 = cursorHeight;
        cursorY = cursorPositions[cursorIndex];
        win->unk16 = 100;
        win->unk10 = cursorY;
    } else {
        win->unkC = 0;
    }
    win->unk24 = D_0059890C;
    win->unk28 = 0;
    win->unk2C = camera;
    win->unk30 = D_00598908;
    if (D_00657054 >= 7) {
        win->unk17 = 1;
        win->unk20 = D_005A4BE8[0];
        win->unk1C = 0.0f;
        win->unk22 = (u16)win->unk14 + (D_00657058 - 1) * 30;
        D_00657064 = (f32)win->unk22 / (f32)D_00657054;
        win->unk18 = D_00657064 * (f32)D_00657058 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    return 0;
}
