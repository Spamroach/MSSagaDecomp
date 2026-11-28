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
typedef struct TokushuInfoWinWork { u8 state; u8 unk1; u8 slot; u8 item; u16 part; u8 pad6[2]; s32 unk8; s32 unkC; } TokushuInfoWinWork;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
#define TOKUSHU_WEAPON(part) (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part].unk20])
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_NormalDraw(WinNormalParam *param);
extern void func_006A0A88(void);
extern void SUBGAMEN_TokushuInfoWinReset(void);
extern s32 ComonNaibu_GetSobiPos(u8 no, u8 pos);
extern WinNormalParam D_006C6698;
extern u8 D_006AA070[];
extern u8 D_006AA090[];
extern char *D_006AA098[];
/* code */
/* Special-ability info window task: fades the frame in/out and prints the selected part's slot, name, power, hit count and special effect. */
void func_006A0B98(Task *task)
{
    char *slotNames[6] = { "MEL", "RNG", "SDR", "RGT", "LFT", "EX" };
    char *typeNames[6] = { "MEL", "RNG", "SDR", "ARM", "ARM", "EX" };
    WinDrawParam param;
    TokushuInfoWinWork *work;
    s32 alpha;
    s32 oldCamera;
    s32 part;
    s32 power;
    s32 pos;
    B3d2DDrawPrim *prim;
    u8 pilot;

    work = (TokushuInfoWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_006A0A88();
        work->state = 2;
    case 2:
        break;
    case 4:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_TokushuInfoWinReset();
        return;
    }
    if (work->unk8 == 1) {
        if ((s8)work->unk1 > 0) {
            work->unk1--;
        }
    } else if ((s8)work->unk1 < 4) {
        work->unk1++;
    }
    alpha = (s8)work->unk1 * 127 / 4 + 0x80;
    D_006C6698.unk18 = alpha;
    WIN_NormalDraw(&D_006C6698);
    param.unk0 = 0x484;
    param.unk4 = 1;
    param.unk8 = 0x101;
    param.unkC = 0x15D;
    param.unk10 = 0xF7;
    param.unk14 = 0x4B;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = NULL;
    param.unk28 = (s32)D_006AA070;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006AA090;
    WIN_Draw(&param);
    if (work->item == 0xFF) {
        if (work->part != 0xFFFF) {
            FSF_SetDispArea(0x101, 0x15D, 0xF7, 0x4B, 0);
            FSF_SetFont(1);
            FSF_SetPriority(0x97);
            FSF_SetCanning(-1);
            oldCamera = FSF_ChangeCamera(work->unkC);
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            FSF_MoveFocus(1, 5.0f, 10.0f);
            FSF_Print("%s", typeNames[TOKUSHU_WEAPON(work->part).unkE]);
            part = work->part;
            FSF_MoveFocus(1, 38.0f, 10.0f);
            FSF_Print("%s", (char *)&GLB_DATA->unk22FC[part]);
            pilot = GLB_DATA->unkB90[GLB_DATA->unkB89[work->slot]].unk0;
            if ((TOKUSHU_WEAPON(part).unkF >= 5 && TOKUSHU_WEAPON(part).unkF <= 26) || (TOKUSHU_WEAPON(part).unkF >= 31 && TOKUSHU_WEAPON(part).unkF <= 34) || TOKUSHU_WEAPON(part).unkF == 36) {
                if ((s16)GLB_DATA->unk1DA8[pilot].unk16[2] >= 0) {
                    power = (s16)TOKUSHU_WEAPON(part).unk2 + (s16)GLB_DATA->unk1DA8[pilot].unk16[2];
                } else {
                    power = (s16)TOKUSHU_WEAPON(part).unk2;
                }
            } else if ((TOKUSHU_WEAPON(part).unkF >= 1 && TOKUSHU_WEAPON(part).unkF <= 4) || TOKUSHU_WEAPON(part).unkF == 35) {
                if ((s16)GLB_DATA->unk1DA8[pilot].unk16[1] >= 0) {
                    power = (s16)TOKUSHU_WEAPON(part).unk2 + (s16)GLB_DATA->unk1DA8[pilot].unk16[1];
                } else {
                    power = (s16)TOKUSHU_WEAPON(part).unk2;
                }
            } else {
                power = (s16)TOKUSHU_WEAPON(part).unk2;
            }
            if (power > 9999) {
                power = 9999;
            }
            if (power > 0) {
                FSF_SetRegion(0xC2, 0x1C, 1);
                FSF_MoveFocus(1, 194.0f, 10.0f);
                FSF_PrintNum(power, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else if (power < 0) {
                FSF_SetRegion(0xC2, 0x1C, 1);
                FSF_MoveFocus(1, 194.0f, 10.0f);
                FSF_PrintNum(0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                FSF_MoveFocus(1, 206.0f, 10.0f);
                FSF_Print("\201\174"); /* SJIS dash */
            }
            if (TOKUSHU_WEAPON(part).unk0 != 0) {
                FSF_SetRegion(0xE3, 0xE, 1);
                FSF_MoveFocus(1, 227.0f, 10.0f);
                FSF_PrintNum(TOKUSHU_WEAPON(part).unk0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                FSF_MoveFocus(1, 227.0f, 10.0f);
                FSF_Print("\201\174"); /* SJIS dash */
            }
            FSF_MoveFocus(1, 6.0f, 34.0f);
            FSF_Print("SP  :");
            if (TOKUSHU_WEAPON(part).unk6 != 0) {
                FSF_MoveFocus(1, 54.0f, 34.0f);
                FSF_Print("%s", D_006AA098[TOKUSHU_WEAPON(part).unk6 - 1]);
            }
            FSF_ChangeCamera(oldCamera);
        } else {
            prim = B3D_Get2DDrawPrim(0x484);
            prim->unk8 &= ~1;
        }
    } else {
        FSF_SetDispArea(0x101, 0x15D, 0xF7, 0x4B, 0);
        FSF_SetFont(1);
        FSF_SetPriority(0x97);
        FSF_SetCanning(-1);
        oldCamera = FSF_ChangeCamera(work->unkC);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        pos = ComonNaibu_GetSobiPos(work->slot, work->item);
        FSF_MoveFocus(1, 5.0f, 10.0f);
        FSF_Print("%s", slotNames[pos]);
        part = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->slot]].unk0].unk22[work->item].part;
        FSF_MoveFocus(1, 30.0f, 10.0f);
        FSF_Print("%s", (char *)&GLB_DATA->unk22FC[part]);
        pilot = GLB_DATA->unkB90[GLB_DATA->unkB89[work->slot]].unk0;
        if ((TOKUSHU_WEAPON(part).unkF >= 5 && TOKUSHU_WEAPON(part).unkF <= 26) || (TOKUSHU_WEAPON(part).unkF >= 31 && TOKUSHU_WEAPON(part).unkF <= 34) || TOKUSHU_WEAPON(part).unkF == 36) {
            if ((s16)GLB_DATA->unk1DA8[pilot].unk16[2] >= 0) {
                power = (s16)TOKUSHU_WEAPON(part).unk2 + (s16)GLB_DATA->unk1DA8[pilot].unk16[2];
            } else {
                power = (s16)TOKUSHU_WEAPON(part).unk2;
            }
        } else if ((TOKUSHU_WEAPON(part).unkF >= 1 && TOKUSHU_WEAPON(part).unkF <= 4) || TOKUSHU_WEAPON(part).unkF == 35) {
            if ((s16)GLB_DATA->unk1DA8[pilot].unk16[1] >= 0) {
                power = (s16)TOKUSHU_WEAPON(part).unk2 + (s16)GLB_DATA->unk1DA8[pilot].unk16[1];
            } else {
                power = (s16)TOKUSHU_WEAPON(part).unk2;
            }
        } else {
            power = (s16)TOKUSHU_WEAPON(part).unk2;
        }
        if (power > 9999) {
            power = 9999;
        }
        if (power > 0) {
            FSF_SetRegion(0xC2, 0x1C, 1);
            FSF_MoveFocus(1, 194.0f, 10.0f);
            FSF_PrintNum(power, 0x4000);
            FSF_SetRegion(0, 0, 0);
        } else if (power < 0) {
            FSF_SetRegion(0xC2, 0x1C, 1);
            FSF_MoveFocus(1, 194.0f, 10.0f);
            FSF_PrintNum(0, 0x4000);
            FSF_SetRegion(0, 0, 0);
        } else {
            FSF_MoveFocus(1, 206.0f, 10.0f);
            FSF_Print("\201\174"); /* SJIS dash */
        }
        if (TOKUSHU_WEAPON(part).unk0 != 0) {
            FSF_SetRegion(0xE3, 0xE, 1);
            FSF_MoveFocus(1, 227.0f, 10.0f);
            FSF_PrintNum(TOKUSHU_WEAPON(part).unk0, 0x4000);
            FSF_SetRegion(0, 0, 0);
        } else {
            FSF_MoveFocus(1, 227.0f, 10.0f);
            FSF_Print("\201\174"); /* SJIS dash */
        }
        FSF_MoveFocus(1, 6.0f, 34.0f);
        FSF_Print("SP:");
        if (TOKUSHU_WEAPON(part).unk6 != 0) {
            FSF_MoveFocus(1, 54.0f, 34.0f);
            FSF_Print("%s", D_006AA098[TOKUSHU_WEAPON(part).unk6 - 1]);
        }
        FSF_ChangeCamera(oldCamera);
    }
}
