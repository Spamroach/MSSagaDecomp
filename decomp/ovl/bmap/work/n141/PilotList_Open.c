#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
typedef struct PilotListWork { s16 charNo[6]; u8 enable[6]; u8 kind[6]; char name[6][14]; char msName[6][18]; } PilotListWork;
extern Task *func_6A3E28(s32 priority, s32 kind);
extern s32 TownNaibu_MsNorikaeKanoChk(u8 order);
extern void func_0057EB60(Task *task);
extern Task *D_0059AD94;
extern Task *D_0059AD98;
extern s32 D_0059AD9C;
extern s32 D_0059ADA0;
extern s32 D_0059ADA8;
extern s32 D_0059ADAC;
extern s32 D_0059ADB0;
extern char D_005A5FF0[];
extern s32 D_00658A0C;
extern s32 D_00658A10;
extern s32 D_00658A14;
extern u32 D_00658A18;
/* code */
/* Opens the pilot list (party pilots and their MS names) with its window. */
s32 PilotList_Open(s32 mode, s32 camera)
{
    Task *listTask;
    Task *winTask;
    PilotListWork *work;
    BmapWinWork *win;
    u32 i;
    u8 slot;

    if (D_0059AD9C != 0) {
        return 0;
    }
    listTask = SYS_RgstTask(func_0057EB60, sizeof(PilotListWork), (u16)D_0059ADB0);
    work = (PilotListWork *)listTask->state;
    D_0059AD94 = listTask;
    D_00658A18 = 0;
    for (i = 0; i < 6; i++) {
        slot = GLB_DATA->unkB89[i];
        if (slot != 0xFF) {
            work->charNo[D_00658A18] = GLB_DATA->unkB90[slot].unk0;
            work->kind[D_00658A18] = i + 1;
            work->enable[D_00658A18] = TownNaibu_MsNorikaeKanoChk(i);
            sprintf(work->name[D_00658A18], D_005A5FF0, &GLB_DATA->unk1880[work->charNo[D_00658A18]]);
            sprintf(work->msName[D_00658A18], D_005A5FF0, &GLB_DATA->unk1DA8[work->charNo[D_00658A18]]);
            D_00658A18++;
        }
    }
    D_00658A14 = (D_00658A18 >= 7) ? 6 : D_00658A18;
    /* the window task creator takes only the priority (see MemberList_Open / Kakunin2_Open) */
    winTask = ((Task *(*)(s32))func_6A3E28)(D_0059ADB0 - 1);
    win = (BmapWinWork *)winTask->state;
    D_0059AD98 = winTask;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk4 = 0xD8;
    win->unk6 = 0x38;
    win->unk8 = 0x120;
    win->unk3 = 1;
    win->unkA = D_00658A14 * 0x18 + 0x35;
    if (D_00658A14 > 0) {
        win->unk33 = 1;
        win->unkC = 1;
        win->unkE = 5;
        win->unk10 = 0x29;
        win->unk12 = 0x116;
        win->unk14 = 0x14;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk18 = 0.0f;
    win->unk32 = 0;
    win->unk1C = 0.0f;
    win->unk17 = 0;
    win->unk24 = D_0059ADAC;
    win->unk28 = 0;
    win->unk22 = 0;
    win->unk30 = D_0059ADA8;
    win->unk2C = camera;
    D_00658A0C = 0;
    D_0059ADA0 = 1;
    D_00658A10 = 0;
    D_0059AD9C = 3;
    return 0;
}
