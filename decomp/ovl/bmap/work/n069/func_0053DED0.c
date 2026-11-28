#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuWinWork { u8 state; u8 ecapMode; s8 fade; s8 suspend; s8 unk4; s8 kind; u8 updated; u8 unk7; s16 dispLines; s16 itemCount; s16 unkC; s16 top; s16 unk10; s16 cursor; s32 result; s32 camera; } GmenuWinWork;
extern Task *D_00630EA8;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WinCursorParam { s32 x; s32 y; s32 w; s32 h; s32 alpha; s32 cursor; s32 lineHeight; s32 prim; s32 anim; u8 *unk24; } WinCursorParam;
typedef struct WincmnFT4Data { B3dRGBA color; u8 pad4[6]; u8 prio; u8 padB[5]; } WincmnFT4Data;
typedef struct WincmnFT4Param { WincmnFT4Data *data; s32 primId; s32 x; s32 y; s32 prio; s32 bright; s32 alpha; f32 unk1C; } WincmnFT4Param;
extern s32 win_texHIdxList[];
extern s16 D_0058EEC0[];
extern u8 D_0058EEB0[];
extern u8 D_0058EDF0[][0x1E];
extern WincmnFT4Data D_0058EE30[];
extern char *D_0058EED8[];
extern WinNormalParam D_00630E68;
extern u16 D_00630EB0[40];
extern u8 D_00630F00[40];
extern u8 D_00630F28[40];
extern void func_0053E8B8(void);
extern void func_0053E998(void);
extern void func_6A0708(WincmnFT4Param *param);
extern void func_6A14A0(WinNormalParam *param);
extern void func_6A1C30(WinNormalParam *param, s32 on);
extern void func_6A24F0(WinDrawParam *param);
extern s32 func_6A2758(WinPadWork *pad);
extern void func_6A2E58(WinCursorParam *param);
/* code */
/* Task of the E-CAP exchange window: list input, then draws the MS list (or the create-item list), frame and cursor. */
void func_0053DED0(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;
    WincmnFT4Param ft4;
    WinCursorParam cursor;
    WinDrawParam frame;
    s32 top;
    s32 last;
    s32 oldCamera;
    s32 ret;
    s32 alpha;
    s32 i = 0;    /* dead initializers: they change the GCSE hash table size, which orders the */
    s32 row = 0;  /* spill slots (bright, &cursor, &frame) as in the original */
    s32 rank;
    s32 prim;
    u8 num;
    f32 y;
    B3d2DDrawPrim *p;

    switch (work->state) {
    case 0:
        if (work->suspend != 0) {
            work->state = 2;
        } else {
            work->state = 1;
        }
        break;
    case 1:
        ret = func_6A2758((WinPadWork *)&work->dispLines);
        if (ret == 1) {
            if (D_00630F28[work->top + work->cursor] == ret) {
                work->result = ret;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (ret == 2) {
            work->state = 2;
            work->result = ret;
            SNDDRV_StartSound(0xFE);
        }
        break;
    case 2:
        break;
    case 4:
        func_0053E998();
        return;
    }

    if (work->suspend == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->unk4 = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->unk4 = (work->unk4 + 1) % 64;
    }
    alpha = work->fade * 0x7F / 4 + 0x80;

    /* the original prototype takes the size as u16 (lhu, no sign extension) */
    ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(8, 0x38, D_0058EEC0[work->ecapMode], 0xF6, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    oldCamera = FSF_ChangeCamera(work->camera);

    if (work->unk7 == 1) {
        if (work->ecapMode == 0) {
            FSF_SetPriority(0x84);
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            FSF_MoveFocus(1, 9.0f, 9.0f);
            FSF_Print("Mobile Suit");
            FSF_MoveFocus(1, 163.0f, 9.0f);
            FSF_Print("Data");
            top = work->top;
            last = top + work->dispLines - 1;
            row = 0;
            for (i = top; i <= last; i++) {
                if (D_00630F28[i] == 1) {
                    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
                } else {
                    FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
                }
                y = (f32)(row * 24 + 39);
                FSF_MoveFocus(1, 4.0f, y);
                if (D_00630EB0[i] == 0xFFFF) {
                    FSF_Print("Cancel");
                } else if (D_00630EB0[i] == 0xFFFE) {
                    FSF_Print("No MS data available");
                } else {
                    FSF_Print("%s", &GLB_DATA->unk22FC[D_00630EB0[i]]);
                    FSF_SetRegion(0xB2, 0xE, 1);
                    FSF_MoveFocus(1, 178.0f, y);
                    FSF_PrintNum(D_00630F00[i], 0x4000);
                    FSF_SetRegion(0, 0, 0);
                    num = D_00630F00[i];
                    if (num < 50) {
                        rank = 0;
                    } else if (num >= 50 && num < 60) {
                        rank = 1;
                    } else if (num >= 60 && num < 70) {
                        rank = 2;
                    } else if (num >= 70 && num < 80) {
                        rank = 3;
                    } else if (num >= 80 && num < 90) {
                        rank = 4;
                    } else if (num >= 90 && num < 99) {
                        rank = 5;
                    } else {
                        rank = 6;
                    }
                    FSF_MoveFocus(1, 203.0f, (f32)(row * 24 + 39));
                    FSF_Print("%s", D_0058EED8[rank]);
                }
                row++;
            }
        } else {
            FSF_SetPriority(0x84);
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            FSF_MoveFocus(1, 12.0f, 9.0f);
            FSF_Print("Create Item");
            FSF_MoveFocus(1, 196.0f, 9.0f);
            FSF_Print("ECAP Cost");
            FSF_SetPriority(0x82);
            for (i = 0; i < 8; i++) {
                p = B3D_Get2DDrawPrim(i + 0x2F3);
                p->unk8 &= ~1;
            }
            top = work->top;
            last = top + work->dispLines - 1;
            i = top;
            ft4.unk1C = 1.0f;
            ft4.alpha = 0xFF;
            ft4.x = D_0058EEC0[work->ecapMode] / 2 + 8;
            ft4.y = 0xB3;
            ft4.prio = 0x81;
            ft4.bright = alpha;
            prim = 0x2F3;
            row = 0;
            for (; i <= last - 1; i++) {
                if (D_00630F28[i] == 1) {
                    ft4.bright = alpha;
                } else {
                    ft4.bright = alpha / 2;
                }
                ft4.data = &D_0058EE30[row];
                ft4.primId = prim;
                FSF_SetFontColor(ft4.bright, ft4.bright, ft4.bright, 0xFF);
                p = B3D_Get2DDrawPrim(prim);
                prim++;
                p->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[D_00630EB0[i]].unk1E + 12]];
                func_6A0708(&ft4);
                y = (f32)(row * 24 + 39);
                row++;
                FSF_MoveFocus(1, 35.0f, y);
                FSF_Print("%s", &GLB_DATA->unk22FC[D_00630EB0[i]]);
                FSF_FlagOn(0x8000);
                FSF_SetRegion(0xE8, 0x1E, 1);
                FSF_MoveFocus(1, 232.0f, y);
                FSF_PrintNum(D_00630F00[i], 0x4000);
                FSF_SetRegion(0, 0, 0);
                FSF_FlagOff(0x8000);
            }
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            FSF_MoveFocus(1, 35.0f, (f32)(row * 24 + 39));
            FSF_Print("Cancel");
        }
    }

    if (work->updated == 1) {
        for (prim = 0x2E7; prim < 0x2F2; prim++) {
            B3D_UnLink2DDrawPrim(prim);
        }
        func_0053E8B8();
        work->updated = 0;
    }
    D_00630E68.unk34 = work->top;
    D_00630E68.unk18 = alpha;
    func_6A14A0(&D_00630E68);

    frame.unk0 = 0x2F2;
    frame.unk4 = 1;
    frame.unk8 = 8;
    frame.unkC = 0x38;
    frame.unk10 = D_0058EEC0[work->ecapMode];
    frame.unk14 = 0xF6;
    frame.unk18 = alpha;
    frame.unk1C = 0xFF;
    frame.unk20 = 0x80;
    frame.unk24 = 0;
    frame.unk28 = (s32)D_0058EDF0[work->ecapMode];
    frame.unk2C = 0;
    frame.unk30 = 0;
    frame.unk34 = 0;
    frame.unk38 = D_0058EEB0;
    func_6A24F0(&frame);

    cursor.x = 8;
    cursor.prim = 0x2F2;
    cursor.y = 0x38;
    cursor.w = D_0058EEC0[work->ecapMode];
    cursor.h = 0xF6 - (8 - work->dispLines) * 0x18;
    cursor.alpha = alpha;
    cursor.cursor = work->cursor;
    cursor.lineHeight = 0x18;
    cursor.anim = work->unk4;
    cursor.unk24 = D_0058EDF0[work->ecapMode];
    func_6A2E58(&cursor);

    if (work->unk7 == 0) {
        for (i = 0; i < 9; i++) {
            switch (D_0058EEB0[i]) {
            case 1:
                B3D_Get2DDrawPrim(i + 0x2F2)->unk8 &= ~1;
                break;
            case 2:
                p = B3D_Get2DDrawPrim(i + 0x2F2);
                p->unk8 &= ~1;
                break;
            }
        }
        func_6A1C30(&D_00630E68, 0);
    }
    FSF_ChangeCamera(oldCamera);
}
