#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
typedef struct MSListWork { s8 kind[52]; char name[52][18]; u8 total[52]; u8 enable[52]; s32 msNo[52]; } MSListWork;
extern Task *func_6A3E28(s32 priority);
extern s32 TownNaibu_MsNorikaeKanoChk(u8 order);
extern s32 TownNaibu_PartsColorNameChangeChk(u8 slot);
extern void func_0057A298(Task *task);
extern Task *D_0059ACF8;
extern Task *D_0059ACFC;
extern s32 D_0059AD04;
extern s32 D_0059AD0C;
extern s32 D_0059AD10;
extern s32 D_0059AD14;
extern s32 D_0059AD18;
extern const u16 D_005A5BC8[2];
extern char D_005A5BF0[];
extern f32 D_00657E20;
extern s32 D_00657E28;
extern s32 D_00657E2C;
extern s32 D_00657E30;
extern s32 D_00657E34;
extern s32 D_00657E38;
/* code */
/* Opens the MS list (party MS, then stored MS) for the given mode with its window. */
s32 MSList_Open(s32 mode, s32 curMs, s32 camera)
{
    MSListWork *work;
    BmapWinWork *win;
    s32 i;
    u8 ms;

    D_0059ACF8 = SYS_RgstTask(func_0057A298, sizeof(MSListWork), (u16)D_0059AD18);
    work = (MSListWork *)D_0059ACF8->state;
    D_0059AD04 = 1;
    D_0059AD00 = 3;
    D_00657E28 = 0;
    D_0059AD0C = 0;
    D_00657E38 = curMs;
    D_00657E34 = mode;
    D_00657E30 = 0;
    for (i = 0; i < sizeof(GLB_DATA->unkB89) && GLB_DATA->unkB89[i] != 0xFF; i++) {
        ms = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;
        if (D_00657E34 == 4) {
            if (curMs == ms) {
                continue;
            }
            work->enable[D_00657E30] = TownNaibu_MsNorikaeKanoChk(i);
        } else if ((u32)(D_00657E34 - 1) < 3) {
            work->enable[D_00657E30] = TownNaibu_PartsColorNameChangeChk(i);
        } else {
            work->enable[D_00657E30] = 1;
        }
        work->kind[D_00657E30] = i + 1;
        work->msNo[D_00657E30] = ms;
        work->total[D_00657E30] = GLB_DATA->unk1DA8[ms].unk12 + GLB_DATA->unk1DA8[ms].unk13 + GLB_DATA->unk1DA8[ms].unk14;
        sprintf(work->name[D_00657E30], D_005A5BF0, &GLB_DATA->unk1DA8[ms]);
        D_00657E30++;
    }
    for (i = 0; i < 45; i++) {
        if (GLB_DATA->unkBD8[i].unk20[0] != 0xFFFF) {
            if (mode == 4 && (GLB_DATA->unkBD8[i].unk20[3] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[4] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[5] == 0xFFFF)) {
                work->kind[D_00657E30] = -1;
            } else {
                work->kind[D_00657E30] = 0;
            }
            work->enable[D_00657E30] = 1;
            work->msNo[D_00657E30] = -(i + 1);
            work->total[D_00657E30] = GLB_DATA->unkBD8[i].unk12 + GLB_DATA->unkBD8[i].unk13 + GLB_DATA->unkBD8[i].unk14;
            sprintf(work->name[D_00657E30], D_005A5BF0, &GLB_DATA->unkBD8[i]);
            D_00657E30++;
        }
    }
    D_00657E2C = (D_00657E30 >= 7) ? 6 : D_00657E30;
    D_0059ACFC = func_6A3E28(D_0059AD18 - 1);
    win = (BmapWinWork *)D_0059ACFC->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk33 = 1;
    if (D_00657E30 > 0) {
        win->unkC = 1;
        win->unkE = D_005A5BC8[0];
        win->unk10 = D_005A5BC8[1];
        win->unk12 = 0x10B;
        win->unk14 = 0x14;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk4 = 0xD8;
    win->unk6 = 0x38;
    win->unk8 = 0x120;
    win->unkA = D_00657E2C * 0x18 + 0x35;
    win->unk32 = 1;
    if (D_00657E30 >= 7) {
        win->unk17 = 1;
        win->unk20 = D_005A5BC8[1];
        win->unk1C = 0.0f;
        win->unk22 = win->unk14 + (D_00657E2C - 1) * 0x18;
        D_00657E20 = (f32)win->unk22 / (f32)D_00657E30;
        win->unk18 = D_00657E20 * (f32)D_00657E2C - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    win->unk24 = D_0059AD14;
    win->unk28 = 0;
    win->unk2C = camera;
    win->unk30 = D_0059AD10;
    return 0;
}
