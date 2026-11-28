#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectBusoWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; s16 x; s16 y; s32 loading; WinPadWork pad; s32 result; s32 camera; } SelectBusoWinWork;
typedef struct GlbPartEntry { u16 type; u16 part; } GlbPartEntry;
typedef struct GlbRecB90 { u8 unk0; u8 unk1; u16 unk2; u16 unk4; u16 unk6; s32 unk8; } GlbRecB90;
typedef struct GlbRecBD8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u16 unk20[10]; u8 unk34[11]; u8 pad3F; s32 unk40; s32 unk44; } GlbRecBD8;
typedef struct GlbRec1880 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 unkF; s32 unk10; u16 unk14[6]; u16 unk20[28]; u16 unk58[14]; u8 unk74; u8 unk75; u16 unk76; } GlbRec1880;
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[10]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
typedef struct GlbRec22FC { u8 unk0; u8 pad1[0x1D]; u8 unk1E; u8 unk1F; u16 unk20; u8 pad22[2]; s32 unk24; } GlbRec22FC;
typedef struct GlbRecBC94 { u8 unk0; u8 unk1; u8 unk2; u8 unk3[2]; u8 unk5; } GlbRecBC94;
typedef struct GlbRecBFA8 { u8 unk0; u8 pad1; u16 unk2; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u16 unk8; u16 unkA; u16 unkC; u8 unkE; u8 unkF; s32 unk10; u8 unk14; u8 pad15; u16 unk16; u16 unk18; u8 unk1A; u8 unk1B; u8 unk1C; u8 pad1D[3]; } GlbRecBFA8;
typedef struct GlbRecF6A8 { u8 unk0; u8 unk1; u16 unk2; u8 unk4; u8 pad5; u16 unk6; u16 unk8; u16 unkA; u16 unkC; u16 unkE; s32 unk10; } GlbRecF6A8;
typedef struct GlbRec116D8 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; } GlbRec116D8;
typedef struct GlbRec12024 { u8 unk0; u8 pad1[0x17]; u8 unk18; u8 unk19; u8 unk1A; u8 unk1B; u8 unk1C[3]; u8 unk1F; u8 unk20; u8 unk21; u8 unk22; } GlbRec12024;
typedef struct GlbRec12F60 { u16 unk0; u16 unk2; s32 unk4; u8 unk8; u8 pad9; u16 unkA; s32 unkC; } GlbRec12F60;
typedef struct GlbRec12FB0 { u16 unk0; u16 unk2; u16 unk4; u16 unk6; u16 unk8; u8 unkA; u8 unkB; u16 unkC; u16 unkE; u8 unk10; u8 unk11; u8 unk12; u8 unk13; } GlbRec12FB0;
typedef struct GlbRec144C8 { u8 unk0; u8 pad1[0xD]; u8 unkE; u8 padF; u16 unk10[6]; u16 unk1C[28]; u16 unk54[14]; } GlbRec144C8;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x12]; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct GlbRec22B34 { s32 unk0; s32 unk4; s32 unk8; } GlbRec22B34;
typedef struct GlbData { s32 unk0; u16 unk4[983]; u8 unk7B2[983]; u8 unkB89[6]; u8 unkB8F; GlbRecB90 unkB90[6]; GlbRecBD8 unkBD8[45]; GlbRec1880 unk1880[11]; GlbRec1DA8 unk1DA8[11]; GlbRec22FC unk22FC[983]; GlbRecBC94 unkBC94[131]; u8 padBFA6[2]; GlbRecBFA8 unkBFA8[440]; GlbRecF6A8 unkF6A8[412]; GlbRec116D8 unk116D8[70]; GlbRec12024 unk12024[111]; u8 pad12F51; u8 unk12F52; u8 unk12F53; u16 unk12F54[4]; u16 unk12F5C; u8 unk12F5E; u8 pad12F5F; GlbRec12F60 unk12F60[5]; GlbRec12FB0 unk12FB0[270]; GlbRec144C8 unk144C8[270]; GlbRec1BAE8 unk1BAE8[270]; u8 playHour; u8 playMinute; u8 playSecond; u8 unk22463[270]; u8 unk22571; u8 unk22572; u8 unk22573; u8 unk22574; u8 unk22575; u8 unk22576; u8 unk22577; u8 unk22578; u8 pad22579; u16 unk2257A; s32 unk2257C[3]; s32 unk22588[3]; s32 unk22594[3]; s32 unk225A0[3]; u8 unk225AC; u8 unk225AD; u8 unk225AE; u8 unk225AF; u8 unk225B0; u8 pad225B1[3]; s32 unk225B4[175]; u16 unk22870; u16 unk22872; u16 unk22874; u8 pad22876[2]; s32 unk22878; s32 unk2287C; u8 unk22880[683]; u8 pad22B2B; s32 unk22B2C; s32 unk22B30; GlbRec22B34 unk22B34[27]; u8 unk22C78; u8 unk22C79[6]; u8 unk22C7F[6][2]; u8 pad22C8B; u16 unk22C8C[6][2]; u16 unk22CA4[6][2]; u16 unk22CBC[6][2]; u16 unk22CD4[6][2]; u16 unk22CEC[2]; u16 unk22CF0[6][2]; u16 unk22D08[2]; u16 unk22D0C[2]; u16 unk22D10[2]; u16 unk22D14[2]; u8 unk22D18; u8 pad22D19; u16 unk22D1A; u16 unk22D1C; u16 unk22D1E; u8 unk22D20; u8 unk22D21; u8 unk22D22; u8 unk22D23; u16 unk22D24; u8 pad22D26[2]; s32 unk22D28; s8 unk22D2C; u8 unk22D2D[6]; u8 pad22D33; s32 unk22D34[3]; } GlbData;
#define GLB_DATA ((GlbData *)0x01FDD000)
extern Task *D_006C50D0;
extern s8 D_006C5118;
extern u16 D_006C44A8[];
extern u8 D_006C4C58[];
extern void func_006941C8(Task *task);
extern s32 SUBGAMEN_SelectBusoGetBusoUseNum(u16 item);
extern void WINCMN_CursorPosShusei1(s32 *top, s32 *cursor, s32 lines, s32 count);
/* code */
/* Opens the weapon select window: lists the owned, unequipped weapons of every category and sets up the cursor. */
void SUBGAMEN_SelectBusoWinOpen(void)
{
    u16 first[9] = { 531, 550, 562, 477, 503, 457, 446, 435, 412 };
    u16 last[9] = { 549, 561, 572, 502, 530, 476, 456, 445, 434 };
    s32 top;
    s32 cursor;
    SelectBusoWinWork *work;
    s32 count;
    s32 i;
    u16 item;
    u8 left;

    if (D_006C50D0 != NULL) {
        work = (SelectBusoWinWork *)D_006C50D0->state;
        work->state = 1;
        work->result = -1;
        work->loading = 0;
        return;
    }
    D_006C50D0 = SYS_RgstTask(func_006941C8, sizeof(SelectBusoWinWork), 0xFD);
    if (D_006C50D0 == NULL) {
        PS2_SysError2("SUBGAMEN_SELECT_BUSO_WIN_OPEN::RGST TASK FAILED\n");
    }
    count = 0;
    for (i = 0; i < 9; i++) {
        for (item = first[i]; item <= last[i]; item++) {
            /* weapon items whose equip record is usable, with at least one copy not equipped */
            if (GLB_DATA->unk22FC[item].unk1F == 1 && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C != 0xFF) {
                left = GLB_DATA->unk7B2[item] - SUBGAMEN_SelectBusoGetBusoUseNum(item);
                if (left != 0) {
                    D_006C44A8[count] = item;
                    count++;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        D_006C4C58[i] = GLB_DATA->unk7B2[D_006C44A8[i]] - SUBGAMEN_SelectBusoGetBusoUseNum(D_006C44A8[i]);
    }
    for (i = count; i < 0x3D7; i++) {
        D_006C44A8[i] = 0xFFFF;
        D_006C4C58[i] = 0;
    }
    work = (SelectBusoWinWork *)D_006C50D0->state;
    work->pad.unk0 = 10;
    work->fade = 4;
    work->x = 0x101;
    work->y = 0x38;
    work->result = -1;
    work->camera = 3;
    work->state = 0;
    work->cursorAnim = 0;
    work->closing = 0;
    work->loading = 0;
    if (count >= work->pad.unk0) {
        work->pad.unk2 = count;
    } else {
        work->pad.unk2 = work->pad.unk0;
    }
    if (count == 0) {
        work->pad.unk2 = work->pad.unk0 = 1;
    } else {
        work->pad.unk2 = count;
        if (count > 10) {
            work->pad.unk0 = 10;
        } else {
            work->pad.unk0 = count;
        }
    }
    if (GLB_DATA->unk22577 == 0) {
        work->pad.unk8 = work->pad.cursor = work->pad.unk4 = work->pad.unk6 = 0;
    } else {
        top = (s16)GLB_DATA->unk22D08[0];
        cursor = (s16)GLB_DATA->unk22D08[1];
        WINCMN_CursorPosShusei1(&top, &cursor, work->pad.unk0, work->pad.unk2);
        GLB_DATA->unk22D08[0] = top;
        GLB_DATA->unk22D08[1] = cursor;
        work->pad.unk4 = work->pad.unk6 = GLB_DATA->unk22D08[0];
        work->pad.unk8 = work->pad.cursor = GLB_DATA->unk22D08[1];
    }
    D_006C5118 = 0;
}
