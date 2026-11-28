#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WinCursorParam { s32 x; s32 y; s32 w; s32 h; s32 alpha; s32 cursor; s32 lineHeight; s32 prim; s32 anim; u8 *unk24; } WinCursorParam;
typedef struct WincmnFT4Data { B3dRGBA color; u8 pad4[6]; u8 prio; u8 padB[5]; } WincmnFT4Data;
typedef struct WincmnFT4Param { WincmnFT4Data *data; s32 primId; s32 x; s32 y; s32 prio; s32 bright; s32 alpha; f32 unk1C; } WincmnFT4Param;
typedef struct SelectItemWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; WinPadWork pad; s32 itemCount; s32 result; s32 camera; s32 flags; } SelectItemWinWork;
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
extern WinNormalParam D_006C6450;
extern u16 D_006C54E8[];
extern u8 D_006C5C98[];
extern s8 D_006C6070[];
extern s8 D_006C6490;
extern u8 D_006A9C08[];
extern u8 D_006A9DA8[];
extern u8 D_006A9DC8[];
extern s32 win_texHIdxList[];
extern void func_0069E5E0(void);
extern void func_0069E4C8(void);
extern void func_0069EE98(void);
extern void SUBGAMEN_SelectItemWinReset(void);
extern s32 WIN_PadNyuryoku2(WinPadWork *pad);
extern void WINCMN_DrawFT4(WincmnFT4Param *param);
extern void WIN_TitleScrollDraw(WinNormalParam *param);
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_DrawCursor2(WinCursorParam *param);
/* code */
/* Task of the item selection window: handles the list input, fades the window and draws the two-column item list. */
void func_0069E720(Task *task)
{
    WincmnFT4Param ft4;
    WinCursorParam cursor;
    WinDrawParam param;
    SelectItemWinWork *work;
    B3d2DDrawPrim *prim;
    B3d2DDrawPrim *hidePrim;
    s32 ret;
    s32 alpha;
    s32 primId;
    s32 i;
    s32 j;
    s32 odd;
    s32 row;
    s32 last;
    s32 count;
    s32 prevCamera;
    f32 x;
    f32 y;

    work = (SelectItemWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_0069E5E0();
        work->state = 1;
        break;
    case 1:
        ret = WIN_PadNyuryoku2(&work->pad);
        if (ret == 1) {
            if (D_006C6070[work->pad.unk6 + work->pad.cursor] == 0) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (ret == 2) {
            work->state = 2;
            work->result = 2;
            SNDDRV_StartSound(0xFE);
        } else if (ret == 3) {
            work->state = 2;
            work->result = 3;
            SNDDRV_StartSound(0xFD);
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_SelectItemWinReset();
        return;
    }
    if (work->flags & 1) {
        func_0069EE98();
        work->flags &= 0xFFFFFFFE;
    }
    if (work->flags & 2) {
        func_0069E4C8();
        work->flags &= 0xFFFFFFFD;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    if (D_006C6490 == 0) {
        alpha = work->fade * 127 / 4 + 0x80;
        FSF_SetDispArea(8, 0x38, 0x1F0, 0x178, 0);
        count = 0;
        FSF_SetFont(1);
        row = 0;
        FSF_SetCanning(-1);
        FSF_SetPriority(0x98);
        prevCamera = FSF_ChangeCamera(work->camera);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_MoveFocus(1, 30.0f, 9.0f);
        FSF_Print("Item");
        FSF_SetFontColor(alpha * 0x5E / 255, alpha * 0xD9 / 255, alpha * 0x92 / 255, 0xFF);
        FSF_MoveFocus(1, 239.0f, 9.0f);
        FSF_Print("\201\242"); /* triangle button mark */
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_MoveFocus(1, 255.0f, 9.0f);
        FSF_Print(" button: Sort items");
        primId = 0x427;
        last = work->pad.unk6 + (work->pad.unk0 * 2 - 1);
        i = work->pad.unk6;
        ft4.unk1C = 1.0f;
        ft4.alpha = 0xFF;
        ft4.x = 0x100;
        ft4.y = 0xF4;
        ft4.prio = 0x95;
        ft4.bright = alpha;
        for (; i <= last; i++) {
            if (D_006C54E8[i] == 0xFFFF || D_006C5C98[i] == 0) {
                /* empty slot: hide its icon */
                count++;
                B3D_Get2DDrawPrim(primId++)->unk8 &= ~1;
                row += i & 1;
            } else {
                if (D_006C6070[i] == 0) {
                    ft4.bright = alpha;
                } else {
                    ft4.bright = alpha / 2;
                }
                ft4.data = (WincmnFT4Data *)D_006A9C08 + count;
                ft4.primId = primId;
                prim = B3D_Get2DDrawPrim(primId);
                count++;
                primId++;
                odd = i & 1;
                prim->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[D_006C54E8[i]].unk1E + 0xC]];
                WINCMN_DrawFT4(&ft4);
                FSF_SetFontColor(ft4.bright, ft4.bright, ft4.bright, 0xFF);
                x = odd ? 271.0f : 31.0f;
                y = row * 0x18 + 0x2A;
                FSF_MoveFocus(1, x, y);
                FSF_Print("%s", (char *)&GLB_DATA->unk22FC[D_006C54E8[i]]);
                FSF_FlagOn(0x8000);
                FSF_SetRegion(odd ? 0x1BE : 0xCE, 0x1E, 1);
                x = odd ? 446.0f : 206.0f;
                row += odd;
                FSF_MoveFocus(1, x, y);
                FSF_PrintNum(D_006C5C98[i], 0x4000);
                FSF_SetRegion(0, 0, 0);
                FSF_FlagOff(0x8000);
            }
        }
        FSF_ChangeCamera(prevCamera);
        D_006C6450.unk34 = work->pad.unk6 / 2;
        D_006C6450.unk18 = alpha;
        WIN_TitleScrollDraw(&D_006C6450);
        param.unk0 = 0x426;
        param.unk4 = 1;
        param.unk8 = 8;
        param.unkC = 0x38;
        param.unk10 = 0x1F0;
        param.unk14 = 0x178;
        param.unk18 = alpha;
        param.unk1C = 0xFF;
        param.unk20 = 0x94;
        param.unk24 = 0;
        param.unk28 = (s32)D_006A9DA8;
        param.unk2C = 0;
        param.unk30 = 0;
        param.unk34 = 0;
        param.unk38 = D_006A9DC8;
        WIN_Draw(&param);
        cursor.prim = 0x426;
        cursor.x = 8;
        cursor.y = 0x38;
        cursor.w = 0x1F0;
        cursor.h = 0x178;
        cursor.alpha = alpha;
        cursor.cursor = work->pad.cursor;
        cursor.lineHeight = 0x18;
        cursor.anim = work->cursorAnim;
        cursor.unk24 = D_006A9DA8;
        WIN_DrawCursor2(&cursor);
    } else {
        for (j = 0x426; j < 0x441; j++) {
            hidePrim = B3D_Get2DDrawPrim(j);
            hidePrim->unk8 &= ~1;
        }
        for (j = 0; j < 11; j++) {
            hidePrim = B3D_Get2DDrawPrim(j + 0x41B);
            hidePrim->unk8 &= ~1;
        }
    }
}
