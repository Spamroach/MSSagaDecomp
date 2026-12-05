#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvListWork { s16 floorIdx[10]; u8 enable[10]; } EvListWork;
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *D_00596C90;
extern Task *D_00596C94;
extern s32 D_00596C98;
extern s32 D_00596CA0;
extern s32 D_00596CA4;
extern s32 D_00596CA8;
extern s32 D_00596CAC;
extern s8 D_00596CD8[][9];
extern u8 D_00596D48[];
extern u8 D_00596D78[];
extern f32 D_0063EDF8;
extern s32 D_0063EE00;
extern s32 D_0063EE04;
extern s32 D_0063EE08;
extern void func_0055B258(Task *task);
/* code */
/* Opens the event (floor) list window for the given event and message. */
s32 EvList_Open(s32 event, s32 msg)
{
    Task *task;
    Task *winTask;
    EvListWork *work;
    BmapWinWork *win;
    s32 idx;
    s32 i;

    task = SYS_RgstTask(func_0055B258, sizeof(EvListWork), (u16)D_00596CAC);
    D_00596C90 = task;
    work = (EvListWork *)task->state;
    D_00596C98 = 3;
    D_0063EE00 = 0;
    D_00596CA0 = 0;
    D_0063EE04 = 0;
    D_0063EE08 = 0;
    idx = event - 0xD48;
    /* copy the event's floor list, terminated by -1 */
    i = 0;
    while (D_00596CD8[D_00596D78[idx]][i] != -1) {
        work->floorIdx[D_0063EE08] = D_00596CD8[D_00596D78[idx]][i];
        i++;
        D_0063EE08++;
    }
    for (i = 0; i < D_0063EE08; i++) {
        if (work->floorIdx[i] == D_00596D48[idx]) {
            work->enable[i] = 0;
        } else {
            work->enable[i] = 1;
        }
    }
    D_0063EE04 = (D_0063EE08 >= 10) ? 9 : D_0063EE08;
    winTask = func_6A3E28(D_00596CAC - 1);
    win = (BmapWinWork *)winTask->state;
    D_00596C94 = winTask;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk33 = 1;
    if (D_0063EE08 > 0) {
        win->unkC = 1;
        win->unkE = 4;
        win->unk10 = 8;
        win->unk12 = 0x74;
        win->unk14 = 0x18;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk4 = 0x10;
    win->unk6 = 0x38;
    win->unk8 = 0x7C;
    win->unkA = D_0063EE04 * 0x1C + 0xC;
    win->unk32 = 1;
    if (D_0063EE08 >= 10) {
        win->unk17 = 1;
        win->unk20 = 8;
        win->unk1C = 0.0f;
        win->unk22 = win->unk14 + (D_0063EE04 - 1) * 0x1C;
        D_0063EDF8 = (f32)win->unk22 / (f32)D_0063EE08;
        win->unk18 = D_0063EDF8 * (f32)D_0063EE04 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    win->unk24 = D_00596CA8;
    win->unk28 = 1;
    win->unk30 = D_00596CA4;
    win->unk2C = msg;
    return 0;
}
