#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *D_0059B5F4;
extern Task *D_0059B5F8;
/* code */
/* Closes the shop menu: tells its window to close and deletes the menu task. */
s32 ShopMenu_Close(void)
{
    BmapWinWork *win;

    if (D_0059B5F8 != NULL && D_0059B5F4 != NULL) {
        win = (BmapWinWork *)D_0059B5F4->state;
        win->unk0 = 1;
        SYS_DelTask(D_0059B5F8);
        D_0059B5F8 = NULL;
        D_0059B5F4 = NULL;
        return 0;
    }
    return -1;
}
