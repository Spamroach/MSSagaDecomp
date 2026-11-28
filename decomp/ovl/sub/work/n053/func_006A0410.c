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
typedef struct TimePanelWork { u8 state; u8 fade; u8 unk2; u8 pad3; s32 unk4; s32 camera; } TimePanelWork;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
typedef struct WinNoUvwh { s16 tex; u16 u; u16 v; u16 w; u16 h; } WinNoUvwh;
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
extern void WINCMN_SetUVWH_NO(WinNoUvwh *table, s32 prim, s32 value, s32 digits);
extern void SUBGAMEN_TimePanelReset(void);
extern u8 D_006A9E90[];
extern u8 D_006A9F18[];
extern u8 D_006A9F50[];
extern u8 D_006AA020[];
extern u8 D_006AA058[];
/* code */
/* Play time / money panel task: sets up the window prims, then draws the frame, the hour and minute digits, the money and the "TIME" label. */
void func_006A0410(Task *task)
{
    WinDrawParam param;
    WinDrawInitParam init;
    TimePanelWork *work;
    B3d2DDrawPrim *prim;
    WinNoUvwh *digit;
    s32 oldCamera;
    s32 alpha;
    s32 primId;

    work = (TimePanelWork *)task->state;
    switch (work->state) {
    case 0:
        init.unk0 = work->camera;
        init.unk4 = 0x2F8;
        init.unk8 = 0x68;
        init.unkC = 0x42;
        init.unk10 = 0x12;
        init.unk14 = D_006AA058;
        init.unk18 = (s32)D_006A9E90;
        init.unk1C = D_006A9F18;
        init.unk24 = (s32)D_006A9F50;
        init.unk28 = (s32)D_006AA020;
        init.unk20 = 0;
        WIN_DrawInit(&init);
        work->state = 2;
    case 2:
        break;
    case 4:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_TimePanelReset();
        return;
    }
    if (work->unk4 == 1) {
        if ((s8)work->fade > 0) {
            work->fade--;
        }
    } else if ((s8)work->fade < 4) {
        work->fade++;
    }
    alpha = 0xFF;
    primId = 0x2F8;

    param.unk0 = primId;
    param.unk4 = 0x12;
    param.unk8 = 8;
    param.unkC = 0x172;
    param.unk10 = 0x68;
    param.unk14 = 0x42;
    param.unk18 = alpha;
    param.unk1C = alpha;
    param.unk20 = 0x8A;
    param.unk24 = D_006A9F18;
    param.unk28 = 0;
    param.unk2C = (s32)D_006A9F50;
    param.unk30 = (s32)D_006AA020;
    param.unk38 = D_006AA058;
    param.unk34 = (s32)D_006A9E90;
    WIN_Draw(&param);

    prim = B3D_Get2DDrawPrim(0x2FD);
    digit = &((WinNoUvwh *)D_006A9E90)[GLB_DATA->playHour / 10 + 1];
    prim->unk28 = win_texHList[digit->tex];
    prim->unk2A = digit->u;
    prim->unk2C = digit->v;
    prim->unk2E = digit->w;
    prim->unk30 = digit->h;
    if (GLB_DATA->playHour / 10 == 0) {
        prim->unk8 &= 0xFFFE;
    }
    prim = B3D_Get2DDrawPrim(0x2FE);
    digit = &((WinNoUvwh *)D_006A9E90)[GLB_DATA->playHour % 10 + 1];
    prim->unk28 = win_texHList[digit->tex];
    prim->unk2A = digit->u;
    prim->unk2C = digit->v;
    prim->unk2E = digit->w;
    prim->unk30 = digit->h;
    prim = B3D_Get2DDrawPrim(0x300);
    digit = &((WinNoUvwh *)D_006A9E90)[GLB_DATA->playMinute / 10 + 1];
    prim->unk28 = win_texHList[digit->tex];
    prim->unk2A = digit->u;
    prim->unk2C = digit->v;
    prim->unk2E = digit->w;
    prim->unk30 = digit->h;
    prim = B3D_Get2DDrawPrim(0x301);
    digit = &((WinNoUvwh *)D_006A9E90)[GLB_DATA->playMinute % 10 + 1];
    prim->unk28 = win_texHList[digit->tex];
    prim->unk2A = digit->u;
    prim->unk2C = digit->v;
    prim->unk2E = digit->w;
    prim->unk30 = digit->h;
    prim = B3D_Get2DDrawPrim(0x2FF);
    prim->unk8 |= 1;
    WINCMN_SetUVWH_NO((WinNoUvwh *)D_006A9E90 + 1, 0x302, GLB_DATA->unk0, 7);

    FSF_SetDispArea(8, 0x172, 0x68, 0x42, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x8F);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 9.0f, 45.0f);
    FSF_SetFontColor(alpha * 0 / 0xFF, alpha * 0xAC / 0xFF, alpha * 0x64 / 0xFF, 0xFF);
    FSF_Print("TIME");
    FSF_ChangeCamera(oldCamera);
}
