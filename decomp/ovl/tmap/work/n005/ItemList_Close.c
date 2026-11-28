#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_00591C30;
extern Task *D_00591C34;
extern Task *D_00591C38;
extern Task *D_00591C3C;
extern Task *D_00591C40;
extern s32 D_00591C44;
extern s32 D_00591C48;
extern s32 D_00651B54;
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; u16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
/* code */
/* Closes the item list: deletes its task, frees its 12 prims and tells its window tasks to end. */
s32 ItemList_Close(void)
{
    s32 i;
    TmapWinWork *work;

    SYS_DelTask(D_00591C30);
    work = (TmapWinWork *)D_00591C34->state;
    work->unk0 = 1;
    D_00591C44 = 0;
    D_00591C30 = NULL;
    D_00591C34 = NULL;
    for (i = 0; i < 12; i++) {
        B3D_UnLink2DDrawPrim(D_00591C48 + i);
    }
    work = (TmapWinWork *)D_00591C38->state;
    work->unk0 = 1;
    work = (TmapWinWork *)D_00591C3C->state;
    work->unk0 = 1;
    if (D_00651B54 != 0) {
        work = (TmapWinWork *)D_00591C40->state;
        work->unk0 = 1;
    }
    D_00591C38 = NULL;
    D_00591C3C = NULL;
    D_00591C40 = NULL;
    return 0;
}
