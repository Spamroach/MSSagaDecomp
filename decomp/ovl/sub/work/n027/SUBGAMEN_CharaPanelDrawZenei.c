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
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
typedef struct WinNoUvwh { s16 tex; u16 u; u16 v; u16 w; u16 h; } WinNoUvwh;
extern void WINCMN_SetUVWH_NO(WinNoUvwh *table, s32 prim, s32 value, s32 digits);
extern void WINCMN_SetUVWH_NO_LeftShift(WinNoUvwh *table, s32 prim, s32 value, s32 digits);
extern WinNoUvwh D_006A6F68[];
extern u8 D_006A7428[];
extern u8 D_006A7108[];
extern u8 D_006A73A8[];
extern u8 D_006A7178[];
extern u8 D_006A7408[];
extern u32 glb_nextLvlExp[];
extern void ComonNaibu_GetMsParam(u16 msNo, s32 *out, s8 kind);
extern s32 Naibu_GetMsJyotaiIjyo(u8 no, s8 *dst);
extern s32 Naibu_GetCharJyotaiIjyo(u8 no, s8 *dst);
typedef struct CharaPanelZeneiArg { s32 x; s32 y; s32 alpha; s32 priority; s32 color; s32 prim; u8 no; u8 pad19[3]; s32 camera; } CharaPanelZeneiArg;
/* code */
/* Draws one front-row party panel entry (name, MS, EN, HP/TP, level, exp, status icons) at the given place, without the cursor. */
void SUBGAMEN_CharaPanelDrawZenei(CharaPanelZeneiArg *arg)
{
    WinDrawParam param;
    s8 charJyotai[6];
    s8 msJyotai[6];
    s32 iconPrim[2];
    s32 msParam[8];
    B3d2DDrawPrim *p;
    WinNoUvwh *uv;
    s32 oldCamera;
    s32 prim;
    u8 no;

    param.unk0 = arg->prim;
    param.unk4 = 0x2D;
    param.unk8 = arg->x;
    param.unkC = arg->y;
    param.unk10 = 0x185;
    param.unk14 = 0x4E;
    param.unk18 = arg->color;
    param.unk1C = arg->alpha;
    param.unk20 = arg->priority;
    param.unk24 = D_006A7108;
    param.unk28 = (s32)D_006A73A8;
    param.unk2C = (s32)D_006A7178;
    param.unk30 = (s32)D_006A7408;
    param.unk34 = (s32)D_006A6F68;
    param.unk38 = D_006A7428;
    WIN_Draw(&param);
    no = arg->no;
    ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0, msParam, 0);
    FSF_SetDispArea(arg->x, arg->y, 0x185, 0x4E, 0);
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    FSF_SetPriority(arg->priority + 5);
    FSF_SetFontColor(arg->color, arg->color, arg->color, 0xFF);
    oldCamera = FSF_ChangeCamera(arg->camera);
    FSF_FlagOn(0x400);
    FSF_MoveFocus(1, 88.0f, 40.0f);
    FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0]);
    FSF_FlagOff(0x400);
    FSF_SetDispArea(arg->x, arg->y, 0x185, 0x4E, 0);
    FSF_SetPriority(arg->priority + 5);
    FSF_SetFont(1);
    FSF_SetFontColor(arg->color, arg->color, arg->color, 0xFF);
    FSF_MoveFocus(1, 88.0f, 12.0f);
    FSF_Print("%s", &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0]);
    FSF_MoveFocus(1, 297.0f, 12.0f);
    FSF_Print("EN");
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x153, 0x1E, 1);
    FSF_MoveFocus(1, 339.0f, 12.0f);
    FSF_PrintNum(msParam[2], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);
    FSF_ChangeCamera(oldCamera);
    WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0xD, msParam[0], 4);
    WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], arg->prim + 0x12, msParam[1], 4);
    WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0x17, (s16)GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk2, 3);
    WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], arg->prim + 0x1B, (s16)GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unk14[0], 3);
    WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0x27, GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unkE, 2);
    if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unkE != 50) {
        WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0x1F, glb_nextLvlExp[GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unkE + 1] - GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unk10, 6);
    } else {
        WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0x1F, 0, 6);
    }
    if (Naibu_GetMsJyotaiIjyo(no, msJyotai) >= 2) {
        PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::MS JYOTAI OVER");
    }
    if (Naibu_GetCharJyotaiIjyo(no, charJyotai) >= 2) {
        PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::CHARA JYOTAI OVER");
    }
    iconPrim[0] = arg->prim + 0x29;
    iconPrim[1] = arg->prim + 0x2A;
    if (msJyotai[0] != 0 && charJyotai[0] == -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        p->unk8 &= ~1;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else if (msJyotai[0] == 0 && charJyotai[0] == -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[38];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else if (msJyotai[0] != 0 && charJyotai[0] != -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[charJyotai[0] + 29];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[38];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        uv = &D_006A6F68[charJyotai[0] + 29];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p->unk8 &= ~1;
    }
    prim = arg->prim;
    p = B3D_Get2DDrawPrim(prim + 0x2C);
    p->unk8 &= ~1;
    p = B3D_Get2DDrawPrim(prim + 0x2B);
    p->unk8 &= ~1;
    B3D_Get2DDrawPrim(prim + 0xA)->unk8 &= ~1;
}
