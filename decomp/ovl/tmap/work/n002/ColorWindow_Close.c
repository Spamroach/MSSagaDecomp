#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; u8 pad20[2]; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
extern Task *D_00591BC0;
extern Task *D_00591BC4;
extern s32 D_00591BC8;
/* code */
/* Closes the colour window: deletes its task and tells the window frame to close. */
s32 ColorWindow_Close(void)
{
    SYS_DelTask(D_00591BC0);
    ((TmapWinWork *)D_00591BC4->state)->unk0 = 1;
    D_00591BC8 = 0;
    D_00591BC0 = NULL;
    D_00591BC4 = NULL;
    return 1;
}
