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
typedef struct PartsInfoWinWork { u8 state; u8 unk1; u8 unk2; u8 unk3; s8 cursor; s8 suspend; u8 unk6; u8 redraw; s32 chara; s32 x; s32 y; s32 camera; s32 unk18; u16 item[10]; s32 result; u8 unk34; u8 pad35[3]; } PartsInfoWinWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_NormalDraw(WinNormalParam *param);
extern void WIN_CursorAnim(s32 primId, B3dRGBA *colors, s32 frame, s32 alpha);
extern void SUBGAMEN_WarningWinOpen(s32 code, u16 *parts);
extern void SUBGAMEN_WarningWinClose(void);
extern void SUBGAMEN_PartsInfoWinReset(void);
extern void SUBGAMEN_PartsInfoWinSuspendOFF(void);
extern s32 func_006939C0(u16 itemNo);
extern s32 func_0();
extern char *partsParamStr[];
extern WinNormalParam D_006C4460;
extern u8 D_006A8610[];
extern u8 D_006A84F8[];
extern u8 D_006A85B0[];
/* Views of the save data with the four weapon slots as their own array (GlbRecBD8.unk20[6..9], GlbRec1DA8.unk52[6..9]). */
typedef struct PartsInfoStockUnit { u8 pad0[0x2C]; u16 weapons[4]; u8 pad34[0x14]; } PartsInfoStockUnit;
typedef struct PartsInfoCharaUnit { u8 pad0[0x5E]; u16 weapons[4]; u8 pad66[0x16]; } PartsInfoCharaUnit;
typedef struct PartsInfoGlbData { u8 pad0[0xBD8]; PartsInfoStockUnit stock[45]; u8 pad1880[0x528]; PartsInfoCharaUnit unit[11]; } PartsInfoGlbData;
#define PARTSINFO_GLB ((PartsInfoGlbData *)0x01FDD000)
/* The engine's FSF_MoveFocus is declared (s32 mode, f32 x, f32 y); this module's calls load the float arguments first, i.e. (f32 x, f32 y, s32 mode). */
#define MOVE_FOCUS(x, y) ((void (*)(f32, f32, s32))FSF_MoveFocus)(x, y, 1)
/* code */
/* Parts info window task: lists the unit's body parts and weapons (names or spec strings), handles cursor/confirm/cancel input and the "not in party" warning. */
void func_00692810(Task *task)
{
    WinDrawParam param;
    u16 parts[2];
    s32 rowY[12];
    s32 rowH[12];
    PartsInfoWinWork *work;
    s32 no;
    s32 y;
    s32 rowCount;
    s32 used;
    s32 i;
    s32 j;
    u8 size;
    s32 itemNo;
    s32 alpha;
    s32 top;
    s32 rowTop;
    s32 oldCamera;
    s32 primId;
    s32 rows;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    B3dRGBA *colors;

    work = (PartsInfoWinWork *)task->state;
    if (work->chara >= 0) {
        no = work->chara;
    } else {
        no = -work->chara - 1;
    }

    y = 0;
    rowCount = 0;
    used = 0;
    for (i = 0; i < 4; i++) {
        if (work->chara >= 0) {
            if (PARTSINFO_GLB->unit[no].weapons[i] == 0xFFFF) {
                break;
            }
            size = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[PARTSINFO_GLB->unit[no].weapons[i]].unk20].unk1;
        } else {
            if (PARTSINFO_GLB->stock[no].weapons[i] == 0xFFFF) {
                break;
            }
            size = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[PARTSINFO_GLB->stock[no].weapons[i]].unk20].unk1;
        }
        rowY[rowCount] = y;
        used += size;
        rowH[rowCount] = size * 0x18;
        work->item[rowCount] = i;
        y += size * 0x18;
        rowCount++;
    }
    if (used < 4) {
        rowY[rowCount] = y;
        rowH[rowCount] = (4 - used) * 0x18;
        work->item[rowCount] = i;
        y += (4 - used) * 0x18;
        rowCount++;
    }
    for (i = 0; i < 5; i++) {
        rowY[rowCount] = y;
        rowH[rowCount] = 0x18;
        work->item[rowCount] = i + 4;
        y += 0x18;
        rowCount++;
    }

    if (work->redraw != 0) {
        if (work->suspend != 0) {
            if (work->unk6 != 0) {
                SUBGAMEN_WarningWinClose();
                SUBGAMEN_PartsInfoWinSuspendOFF();
                work->unk6 = 0;
            }
            if (work->chara >= 0) {
                for (i = 0; i < 6; i++) {
                    if (GLB_DATA->unkB89[i] != 0xFF && GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0 == work->chara) {
                        if (func_0((u8)i) == 0) {
                            parts[1] = 0xFFFF;
                            parts[0] = no;
                            SUBGAMEN_WarningWinOpen(0x25, parts);
                            work->unk2 = 1;
                            work->state = 2;
                            work->unk6 = 1;
                        }
                        break;
                    }
                }
            }
        }
        work->redraw = 0;
    }

    switch (work->state) {
    case 0:
        if (work->suspend != 0) {
            work->state = 1;
        } else {
            work->state = 2;
        }
        break;
    case 1:
        if (sys_padRepeat[0] & 0x1000) {
            if (work->cursor != 0 || (sys_padTrig[0] & 0x1000)) {
                work->cursor = (work->cursor + rowCount - 1) % rowCount;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            if (work->cursor != rowCount - 1 || (sys_padTrig[0] & 0x4000)) {
                work->cursor = (work->cursor + 1) % rowCount;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 0x20) {
            work->state = work->result = 2;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            work->result = 1;
            work->state = 2;
            SNDDRV_StartSound(0xFD);
        } else if (sys_padTrig[0] & 0x800) {
            if (work->unk6 == 0) {
                work->result = 10;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        }
        break;
    case 2:
        if (work->unk6 != 0 && (sys_padTrig[0] & 0x60)) {
            SUBGAMEN_WarningWinClose();
            work->result = 2;
            work->unk2 = 0;
            work->unk6 = 0;
        }
        break;
    }

    if ((s8)work->unk2 == 1) {
        if ((s8)work->unk1 > 0) {
            work->unk1--;
        }
        work->unk3 = 0x20;
    } else {
        if ((s8)work->unk1 < 4) {
            work->unk1++;
        }
        work->unk3 = ((s8)work->unk3 + 1) % 64;
    }
    if (work->state == 2) {
        work->unk3 = 0x20;
    }

    alpha = (s8)work->unk1 * 0x7F / 4 + 0x80;
    D_006C4460.unk18 = alpha;
    WIN_NormalDraw(&D_006C4460);
    param.unk0 = 0x2B0;
    param.unk4 = 0xD;
    param.unk8 = work->x;
    param.unkC = work->y;
    param.unk10 = 0xF7;
    param.unk14 = 0xF2;
    param.unk1C = 0xFF;
    param.unk18 = alpha;
    param.unk20 = work->unk18;
    param.unk24 = D_006A84F8;
    param.unk38 = D_006A8610;
    param.unk28 = (s32)D_006A85B0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    WIN_Draw(&param);
    if (work->state == 4) {
        SUBGAMEN_PartsInfoWinReset();
        return;
    }

    prim = B3D_Get2DDrawPrim(0x2BC);
    colors = (B3dRGBA *)(D_006A85B0 + 0x3C);
    if (work->suspend != 0) {
        s32 cursor = work->cursor;
#ifdef __mips__
        /* Keep the cursor inputs ready before setting up the animation call. */
        __asm__("" : : "r"(work->y) : "$4");
#endif
        quad = (B3d2DDrawQuad *)prim;
        rowTop = rowY[cursor] + 0x1A;
        top = work->y + rowTop;
        quad->y[1] = quad->y[0] = top;
        quad->y[3] = quad->y[2] = top + rowH[work->cursor];
        WIN_CursorAnim(0x2BC, colors, (s8)work->unk3, alpha);
    } else {
        prim->unk8 &= 0xFFFE;
    }

    FSF_SetDispArea(work->x, work->y, 0xF7, 0xF2, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(work->unk18 + 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    oldCamera = FSF_ChangeCamera(work->camera);

    MOVE_FOCUS(8.0f, 5.0f);
    if (work->unk34 == 0) {
        FSF_Print("BODY");
    } else {
        FSF_Print("Specs");
    }
    MOVE_FOCUS(8.0f, 125.0f);
    FSF_Print("R-SLD");
    MOVE_FOCUS(8.0f, 149.0f);
    FSF_Print("L-SLD");
    MOVE_FOCUS(8.0f, 173.0f);
    FSF_Print("R-ARM");
    MOVE_FOCUS(8.0f, 197.0f);
    FSF_Print("L-ARM");
    MOVE_FOCUS(8.0f, 221.0f);
    FSF_Print("LEGS");

    if (work->chara >= 0) {
        if (work->unk34 == 0) {
            if (GLB_DATA->unk1DA8[no].unk52[0] != 0xFFFF) {
                MOVE_FOCUS(66.0f, 5.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[1] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 125.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[1]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[2] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 149.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[2]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[3] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 173.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[3]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[4] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 197.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[4]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[5] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 221.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[5]]);
            }
        } else {
            MOVE_FOCUS(56.0f, 5.0f);
            FSF_Print("MEL RNG AMR SPD HP  SP");
            if (GLB_DATA->unk1DA8[no].unk52[1] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 125.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[1])]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[2] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 149.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[2])]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[3] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 173.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[3])]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[4] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 197.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[4])]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[5] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 221.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[5])]);
            }
        }
    } else {
        if (work->unk34 == 0) {
            if (GLB_DATA->unkBD8[no].unk20[0] != 0xFFFF) {
                MOVE_FOCUS(66.0f, 5.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[0]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[1] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 125.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[1]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[2] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 149.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[2]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[3] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 173.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[3]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[4] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 197.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[4]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[5] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 221.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[5]]);
            }
        } else {
            MOVE_FOCUS(56.0f, 5.0f);
            FSF_Print("MEL RNG AMR SPD HP  SP");
            if (GLB_DATA->unkBD8[no].unk20[1] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 125.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[1])]);
            }
            if (GLB_DATA->unkBD8[no].unk20[2] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 149.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[2])]);
            }
            if (GLB_DATA->unkBD8[no].unk20[3] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 173.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[3])]);
            }
            if (GLB_DATA->unkBD8[no].unk20[4] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 197.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[4])]);
            }
            if (GLB_DATA->unkBD8[no].unk20[5] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 221.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[5])]);
            }
        }
    }

    used = 0;
    primId = 0x2B8;
    for (i = 0; i < 3; i++) {
        B3D_Get2DDrawPrim(i + 0x2B8)->unk2E = 0;
    }
    for (i = 0; i < 4; i++) {
        top = used * 0x18 + 0x1D;
        if (work->chara >= 0) {
            itemNo = PARTSINFO_GLB->unit[no].weapons[i];
            if (itemNo == 0xFFFF) {
                continue;
            }
        } else {
            itemNo = PARTSINFO_GLB->stock[no].weapons[i];
        }
        if (itemNo == 0xFFFF) {
            continue;
        }
        size = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20].unk1;
        rows = size - 1;
        top += rows * 0xC;
        for (j = 0; j < rows; j++) {
            if (primId >= 0x2BB) {
                break;
            }
            primId++;
        }
        if (primId < 0x2BB) {
            B3D_Get2DDrawPrim(primId++)->unk2E = 0xC3;
        }
        MOVE_FOCUS(56.0f, top);
        if (work->chara >= 0) {
            if (work->unk34 == 0) {
                FSF_Print("%s", &GLB_DATA->unk22FC[PARTSINFO_GLB->unit[no].weapons[i]]);
            } else {
                FSF_Print("%s", partsParamStr[func_006939C0(PARTSINFO_GLB->unit[no].weapons[i])]);
            }
        } else {
            if (work->unk34 == 0) {
                FSF_Print("%s", &GLB_DATA->unk22FC[PARTSINFO_GLB->stock[no].weapons[i]]);
            } else {
                FSF_Print("%s", partsParamStr[func_006939C0(PARTSINFO_GLB->stock[no].weapons[i])]);
            }
        }
        used += size;
    }

    MOVE_FOCUS(10.0f, 54.0f);
    FSF_Print("OPT");
    MOVE_FOCUS(2.0f, 79.0f);
    FSF_Print("[%d/4]", used);
    FSF_ChangeCamera(oldCamera);
}
