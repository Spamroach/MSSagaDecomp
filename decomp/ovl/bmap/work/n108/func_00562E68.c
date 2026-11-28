#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct Kakunin2Work { Task *win; s32 type; s32 cursor; s32 stat; s32 button; s32 unk14; } Kakunin2Work;
typedef struct Kakunin2WinParam { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 x; s16 y; u16 unk8; u16 unkA; u8 unkC; u8 padD; u16 unkE; u16 unk10; u16 unk12; u16 unk14; u8 unk16; u8 unk17; u8 pad18[0xC]; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; u16 unk30; u8 unk32; u8 unk33; } Kakunin2WinParam;
typedef struct Kakunin2Triple { u16 unk0; u16 unk2; u16 unk4; } Kakunin2Triple;
extern s32 D_005984B8;
extern char *D_005984C0[];
extern s16 D_005984E0[][3];
extern Kakunin2Triple D_005984F0[];
/* code */
/* Task of the two-choice confirmation window: pad input, cursor blink and the two choice labels. */
void func_00562E68(Task *task)
{
    Kakunin2Work *work;
    Kakunin2WinParam *param;
    s32 blink;
    s32 i;
    s32 choice;

    work = (Kakunin2Work *)task->state;
    param = (Kakunin2WinParam *)work->win->state;
    if (work->stat == 3) {
        work->stat = 1;
    } else if (work->stat == 1) {
        if (sys_padTrig[0] & 0x5000) {
            SNDDRV_StartSound(0xFC);
            work->cursor = (work->cursor + 1) % 2;
        } else if (sys_padTrig[0] & 0x40) {
            if (work->type == 0) {
                SNDDRV_StartSound(0xFD);
            } else if (work->cursor == 0) {
                SNDDRV_StartSound(0x100);
            } else {
                SNDDRV_StartSound(0xFD);
            }
            work->stat = 2;
            work->button = 1;
        } else if (sys_padTrig[0] & 0x20) {
            SNDDRV_StartSound(0xFE);
            work->button = 0;
            work->stat = 2;
        }
    }
    if (work->stat == 2) {
        param->unk16 = 50;
    } else if (work->unk14 != 0) {
        blink = param->unk16;
        blink += B3D_GetVSyncInterval();
        if (blink < 101) {
            param->unk16 = blink;
        } else {
            param->unk16 = 100;
            work->unk14 = 0;
        }
    } else {
        blink = param->unk16;
        blink -= B3D_GetVSyncInterval();
        if (blink < 0) {
            param->unk16 = 0;
            work->unk14 = 1;
        } else {
            param->unk16 = blink;
        }
    }
    /* entries 1 and 2 of the type's triple belong to the two cursor positions */
    choice = work->cursor + 1;
    param->unk10 = *(u16 *)((u8 *)D_005984F0 + choice * 2 + work->type * 6);
    if (param->unk3 != 0) {
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(param->x, param->y, param->unk8, param->unkA, 0);
        FSF_SetCanning(-1);
        FSF_SetFont(0);
        FSF_SetPriority((u16)D_005984B8 + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(param->unk1 * 0xFF / 100, param->unk1 * 0xFF / 100, param->unk1 * 0xFF / 100, 0xFF);
        for (i = 0; i < 2; i++) {
            FSF_MoveFocus(1, D_005984E0[work->type][0], D_005984E0[work->type][i + 1]);
            FSF_Print(D_005984C0[work->type * 2 + i]);
        }
    }
}
