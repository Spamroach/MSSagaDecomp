#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
typedef struct PilotListWork { s16 charNo[6]; u8 enable[6]; u8 kind[6]; char name[6][14]; char msName[6][18]; } PilotListWork;
extern s32 TownNaibu_MsNorikaeKanoChk(u8 order);
extern Task *D_0059AD94;
extern Task *D_0059AD98;
extern char D_005A5FF0[];
extern s32 D_00658A0C;
extern s32 D_00658A14;
extern u32 D_00658A18;
/* code */
/* Rebuilds the pilot list (party pilots and their MS names) and resizes its window. */
s32 PilotList_Refresh(void)
{
    PilotListWork *work;
    BmapWinWork *win;
    u32 i;
    u8 slot;

    work = (PilotListWork *)D_0059AD94->state;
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
    win = (BmapWinWork *)D_0059AD98->state;
    win->unkA = D_00658A14 * 0x18 + 0x35;
    if (D_00658A18 == 0) {
        win->unkC = 0;
    } else {
        win->unkC = 1;
        if (D_00658A0C >= D_00658A14) {
            D_00658A0C = D_00658A14 - 1;
        }
    }
    return 0;
}
