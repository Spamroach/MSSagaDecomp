#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *D_0059AD94;
extern Task *D_0059AD98;
extern s32 D_0059AD9C;
/* code */
s32 PilotList_Close(void)
{
    if (D_0059AD9C != 0) {
        SYS_DelTask(D_0059AD94);
        ((BmapWinWork *)D_0059AD98->state)->unk0 = 1;
        D_0059AD9C = 0;
        D_0059AD94 = NULL;
        D_0059AD98 = NULL;
        return 0;
    }
    return -1;
}
