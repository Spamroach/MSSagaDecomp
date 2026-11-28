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
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectTechWinWork { u8 state; s8 fade; u8 unk2; u8 unk3; u8 chara; u8 unk5; u8 unk6; u8 charaNum; WinPadWork pad; s32 result; s32 techNum; s32 camera; } SelectTechWinWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WinCursorParam { s32 x; s32 y; s32 w; s32 h; s32 alpha; s32 cursor; s32 lineHeight; s32 prim; s32 anim; u8 *unk24; } WinCursorParam;
typedef struct CharaPanelZeneiArg { s32 x; s32 y; s32 alpha; s32 priority; s32 color; s32 prim; u8 no; u8 pad19[3]; s32 camera; } CharaPanelZeneiArg;
extern void WIN_TitleScrollDrawInit(WinNormalParam *param);
extern void WIN_TitleScrollDraw(WinNormalParam *param);
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_DrawCursor2(WinCursorParam *param);
extern s32 WIN_PadNyuryoku2(WinPadWork *pad);
extern void WINCMN_CursorPosShusei2(s32 *top, s32 *cursor, s32 lines, s32 count);
extern void SUBGAMEN_CharaPanelDrawInit(s32 unused, u16 prim, u8 type, u8 no);
extern void SUBGAMEN_CharaPanelDrawDataUnlink(u16 prim, u8 type);
extern void SUBGAMEN_CharaPanelDrawZenei(CharaPanelZeneiArg *arg);
extern void SUBGAMEN_SelectTechWinUpdate(u8 chara);
extern void SUBGAMEN_SelectTechWinReset(void);
extern s32 Naibu_MsJyotaiChk(u8 no, s8 jyotai);
extern void FSF_FlagOn(u16 mask);
extern void FSF_FlagOff(u16 mask);
extern u16 FSF_SetPriority(u16 priority);
extern WinNormalParam D_006C65E8;
extern u16 D_006C6590[];
extern s8 D_006C65C8[];
extern u8 D_006C6498[];
extern u8 D_006C6518[];
extern u8 D_006A9E08[];
extern u8 D_006A9E20[];
extern u8 D_006A9E60[];
extern u8 D_006A9E80[];
extern u8 D_006A9E88[];
/* code */
/* Task of the technique select window: switches the shown character, handles the pad, fades and draws the technique list with its TP costs, the frame and the cursor. */
void func_0069FA08(Task *task)
{
    WinCursorParam cursorParam;
    CharaPanelZeneiArg panel;
    WinDrawParam param;
    s32 top;
    s32 cursor;
    SelectTechWinWork *work;
    s32 lines;
    s32 result;
    s32 color;
    s32 row;
    s32 oldCamera;
    s32 i;
    s32 last;
    s32 column;
    u16 id;
    f32 x;
    f32 y;

    work = (SelectTechWinWork *)task->state;
    if (work->unk5 != work->chara) {
        if (GLB_DATA->unk22577 != 0) {
            GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][0] = work->pad.unk6;
            GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][1] = work->pad.cursor;
        }
        work->chara = work->unk5;
        SUBGAMEN_CharaPanelDrawDataUnlink(0x44C, 0);
        SUBGAMEN_CharaPanelDrawInit(work->camera, 0x44C, 0, work->chara);
        SUBGAMEN_SelectTechWinUpdate(work->chara);
        if (work->techNum == 0) {
            work->pad.unk0 = 1;
            work->pad.unk2 = 1;
        } else {
            lines = (work->techNum + 1) / 2;
            if (lines > 10) {
                work->pad.unk2 = lines;
                work->pad.unk0 = 10;
            } else {
                work->pad.unk0 = lines;
                work->pad.unk2 = lines;
            }
        }
        if (GLB_DATA->unk22577 == 0) {
            work->pad.unk4 = work->pad.unk6 = 0;
            work->pad.unk8 = work->pad.cursor = 0;
        } else {
            top = (s16)GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][0];
            cursor = (s16)GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][1];
            WINCMN_CursorPosShusei2(&top, &cursor, work->pad.unk0, work->pad.unk2);
            GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][0] = top;
            GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][1] = cursor;
            work->pad.unk4 = work->pad.unk6 = GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][0];
            work->pad.unk8 = work->pad.cursor = GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][1];
        }
        for (i = 0x441; i < 0x44C; i++) {
            B3D_UnLink2DDrawPrim(i);
        }
        D_006C65E8.unk0 = work->camera;
        D_006C65E8.unk4 = 0x441;
        D_006C65E8.unk8 = 8;
        D_006C65E8.unkC = 0x7B;
        D_006C65E8.unk10 = 0x1F0;
        D_006C65E8.unk14 = 0x130 - (10 - work->pad.unk0) * 0x18;
        D_006C65E8.unk1C = 0xFF;
        D_006C65E8.unk18 = 0xFF;
        D_006C65E8.unk20 = 0x94;
        D_006C65E8.unk24 = 0x27;
        D_006C65E8.unk28 = 0xF0;
        D_006C65E8.unk2C = work->pad.unk0;
        D_006C65E8.unk30 = work->pad.unk2;
        D_006C65E8.unk34 = 0;
        D_006C65E8.unk38 = D_006C6498;
        D_006C65E8.unk3C = D_006C6518;
        WIN_TitleScrollDrawInit(&D_006C65E8);
    }
    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        result = WIN_PadNyuryoku2(&work->pad);
        if (result == 1) {
            if (D_006C65C8[work->pad.unk6 + work->pad.cursor] == 0) {
                work->result = result;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (result == 2) {
            work->state = 2;
            work->result = result;
            SNDDRV_StartSound(0xFE);
        } else if (result == 5) {
            if (work->charaNum >= 2) {
                work->state = 2;
                work->result = result;
                SNDDRV_StartSound(0xFC);
            }
        } else if (result == 6) {
            if (work->charaNum >= 2) {
                work->state = 2;
                work->result = result;
                SNDDRV_StartSound(0xFC);
            }
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_SelectTechWinReset();
        return;
    }
    if ((s8)work->unk2 == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->unk3 = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->unk3 = ((s8)work->unk3 + 1) % 64;
    }
    SUBGAMEN_SelectTechWinUpdate(work->chara);
    color = work->fade * 0x7F / 4 + 0x80;
    param.unk0 = 0x479;
    param.unk4 = 5;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = color;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = D_006A9E08;
    param.unk28 = 0;
    param.unk2C = (s32)D_006A9E20;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A9E80;
    WIN_Draw(&param);
    panel.prim = 0x44C;
    panel.x = 0x33;
    panel.y = 0x2A;
    panel.alpha = 0xFF;
    if (Naibu_MsJyotaiChk(work->chara, 6) != 1) {
        panel.color = color;
    } else {
        panel.color = color * 4 / 10;
    }
    panel.priority = 0x93;
    panel.no = work->chara;
    panel.camera = work->camera;
    SUBGAMEN_CharaPanelDrawZenei(&panel);
    FSF_SetDispArea(8, 0x7B, 0x1F0, 0x130, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x97);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(color, color, color, 0xFF);
    FSF_MoveFocus(1, 30.0f, 9.0f);
    FSF_Print("Technique");
    row = 0;
    last = work->pad.unk6 + (work->pad.unk0 * 2 - 1);
    i = work->pad.unk6;
    for (; i <= last; i++) {
        id = D_006C6590[i];
        if (id != 0xFFFF) {
            if (D_006C65C8[i] == 0) {
                FSF_SetFontColor(color, color, color, 0xFF);
            } else {
                FSF_SetFontColor(color / 2, color / 2, color / 2, 0xFF);
            }
            column = i & 1;
            x = column ? 261.0f : 21.0f;
            y = row * 0x18 + 0x2A;
            FSF_MoveFocus(1, x, y);
            FSF_Print("%s", &GLB_DATA->unk116D8[id]);
            FSF_FlagOn(0x8000);
            FSF_SetRegion(column ? 0x1BE : 0xCE, 0x1E, 1);
            FSF_MoveFocus(1, column ? 446.0f : 206.0f, y);
            row += column;
            FSF_PrintNum(GLB_DATA->unk116D8[id].unk18, 0x4000);
            FSF_SetRegion(0, 0, 0);
            FSF_FlagOff(0x8000);
        }
    }
    FSF_ChangeCamera(oldCamera);
    D_006C65E8.unk34 = work->pad.unk6 / 2;
    D_006C65E8.unk18 = color;
    WIN_TitleScrollDraw(&D_006C65E8);
    param.unk0 = 0x47E;
    param.unk4 = 1;
    param.unk8 = 8;
    param.unkC = 0x7B;
    param.unk10 = 0x1F0;
    param.unk14 = 0x130;
    param.unk18 = color;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = NULL;
    param.unk28 = (s32)D_006A9E60;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A9E88;
    WIN_Draw(&param);
    cursorParam.prim = 0x47E;
    cursorParam.x = 8;
    cursorParam.y = 0x7B;
    cursorParam.w = 0x1F0;
    cursorParam.h = 0x130;
    cursorParam.alpha = color;
    cursorParam.cursor = work->pad.cursor;
    cursorParam.lineHeight = 0x18;
    cursorParam.anim = (s8)work->unk3;
    cursorParam.unk24 = D_006A9E60;
    WIN_DrawCursor2(&cursorParam);
}
