#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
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
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void WIN_TitleDraw(WinNormalParam *param);
typedef struct MSInfoWinWork { u8 state; u8 fade; u8 unk2; u8 mode; s16 val[7]; u8 pad12[2]; s32 chara; s32 x; s32 y; s32 prim; s32 camera; s32 unk28; } MSInfoWinWork;
extern WinNormalParam D_006C43A8;
extern void ComonNaibu_GetMsParam(u16 msNo, s32 *out, s8 kind);
extern void SUBGAMEN_MSInfoWinReset(void);
extern void func_00690CA0(void);
/* code */
/* Mobile suit info window task: fades the frame and prints the suit's name, HP, EN and four stats, with changed values after an arrow. */
void func_00690D40(Task *task)
{
    u8 color[2][3] = { { 0x6B, 0xCA, 0xF2 }, { 0xE9, 0x1C, 0x24 } };
    u32 param[8];
    MSInfoWinWork *work;
    s32 msNo;
    s32 alpha;

    work = (MSInfoWinWork *)task->state;
    if (work->chara >= 0) {
        msNo = work->chara;
    } else {
        msNo = -work->chara - 1;
    }
    switch (work->state) {
    case 0:
        func_00690CA0();
        work->state = 2;
        break;
    case 2:
    case 4:
        break;
    }
    if ((s8)work->unk2 == 1) {
        if ((s8)work->fade > 0) {
            work->fade--;
        }
    } else if ((s8)work->fade < 4) {
        work->fade++;
    }
    alpha = (s8)work->fade * 0x7F / 4 + 0x80;
    D_006C43A8.unk18 = alpha;
    WIN_TitleDraw(&D_006C43A8);
    if (work->state == 4) {
        SUBGAMEN_MSInfoWinReset();
        return;
    }
    ComonNaibu_GetMsParam(msNo, (s32 *)param, (u32)work->chara >> 31);
    FSF_SetDispArea(work->x, work->y, 0xF7, 0x75, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(work->unk28 + 3);
    FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_MoveFocus(1, 17.0f, 9.0f);
    FSF_Print("\202\154\202\162\201\106"); /* "MS:" (full width) */
    FSF_MoveFocus(1, 79.0f, 9.0f);
    FSF_Print("%s", work->chara >= 0 ? (u8 *)&GLB_DATA->unk1DA8[msNo] : (u8 *)&GLB_DATA->unkBD8[msNo]);
    FSF_SetFontColor(alpha * 0x76 / 255, alpha * 0xCC / 255, alpha * 0x6E / 255, 0xFF);
    FSF_MoveFocus(1, 8.0f, 37.0f);
    FSF_Print("HP");
    if (work->mode == 0) {
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_FlagOn(0x8000);
        FSF_SetRegion(0x20, 0x3C, 1);
        if (work->chara >= 0) {
            FSF_PrintNum(work->val[0], 0x4000);
        } else {
            FSF_PrintNum(param[1], 0x4000);
        }
        FSF_SetRegion(0, 0, 0);
        FSF_SetRegion(0x64, 0x3C, 0);
        FSF_MoveFocus(1, 100.0f, 37.0f);
        FSF_PrintNum(work->val[1], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
        FSF_MoveFocus(1, 92.0f, 37.0f);
        FSF_Print("/");
    } else {
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_FlagOn(0x8000);
        FSF_SetRegion(0x20, 0x3C, 1);
        FSF_MoveFocus(1, 32.0f, 37.0f);
        FSF_PrintNum(param[1], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
    }
    FSF_SetFontColor(alpha * 0xED / 255, alpha * 0x46 / 255, alpha * 0x4C / 255, 0xFF);
    FSF_MoveFocus(1, 170.0f, 37.0f);
    FSF_Print("EN");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0xC0, 0xE, 1);
    FSF_MoveFocus(1, 192.0f, 37.0f);
    FSF_PrintNum(param[2], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 10.0f, 60.0f);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_Print("\202\154\202\144\202\153"); /* "MEL" (full width) */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0x3E, 0x15, 1);
    FSF_MoveFocus(1, 62.0f, 60.0f);
    FSF_PrintNum(param[3], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 133.0f, 60.0f);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_Print("\202\140\202\154\202\161"); /* "AMR" (full width) */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0xB9, 0x15, 1);
    FSF_MoveFocus(1, 185.0f, 60.0f);
    FSF_PrintNum(param[5], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 10.0f, 87.0f);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_Print("\202\161\202\155\202\146"); /* "RNG" (full width) */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0x3E, 0x15, 1);
    FSF_MoveFocus(1, 62.0f, 87.0f);
    FSF_PrintNum(param[4], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 133.0f, 87.0f);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_Print("\202\162\202\157\202\143"); /* "SPD" (full width) */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0xB9, 0x15, 1);
    FSF_MoveFocus(1, 185.0f, 87.0f);
    FSF_PrintNum(param[6], 0x4000);
    FSF_SetRegion(0, 0, 0);
    if (work->mode == 1 && work->val[1] != param[1]) {
        FSF_MoveFocus(1, 92.0f, 37.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[1] < work->val[1]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[1] > work->val[1]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0x6C, 0x3C, 0);
        FSF_FlagOn(0x8000);
        FSF_MoveFocus(1, 108.0f, 37.0f);
        FSF_PrintNum(work->val[1], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
    }
    if (work->val[2] != param[2]) {
        FSF_MoveFocus(1, 208.0f, 37.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[2] < work->val[2]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[2] > work->val[2]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0xE0, 0xE, 0);
        FSF_MoveFocus(1, 224.0f, 37.0f);
        FSF_PrintNum(work->val[2], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    if (work->val[3] != param[3]) {
        FSF_MoveFocus(1, 83.0f, 60.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[3] < work->val[3]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[3] > work->val[3]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0x63, 0x15, 0);
        FSF_MoveFocus(1, 99.0f, 60.0f);
        FSF_PrintNum(work->val[3], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    if (work->val[4] != param[5]) {
        FSF_MoveFocus(1, 206.0f, 60.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[5] < work->val[4]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[5] > work->val[4]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0xDE, 0x15, 0);
        FSF_MoveFocus(1, 222.0f, 60.0f);
        FSF_PrintNum(work->val[4], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    if (work->val[5] != param[4]) {
        FSF_MoveFocus(1, 83.0f, 87.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[4] < work->val[5]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[4] > work->val[5]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0x63, 0x15, 0);
        FSF_MoveFocus(1, 99.0f, 87.0f);
        FSF_PrintNum(work->val[5], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    if (work->val[6] != param[6]) {
        FSF_MoveFocus(1, 206.0f, 87.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[6] < work->val[6]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[6] > work->val[6]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0xDE, 0x15, 0);
        FSF_MoveFocus(1, 222.0f, 87.0f);
        FSF_PrintNum(work->val[6], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    FSF_ChangeCamera(work->camera);
}
