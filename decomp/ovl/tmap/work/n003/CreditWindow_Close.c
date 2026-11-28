#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct TmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; u8 pad20[2]; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } TmapWinWork;
typedef struct CreditWindowWork { s32 no; s32 credit; Task *win; } CreditWindowWork;
extern Task *D_0064FAF8[];
/* code */
/* Closes credit window no: tells its window frame to close and deletes the task. */
s32 CreditWindow_Close(s32 no)
{
    CreditWindowWork *work;

    if (D_0064FAF8[no] != NULL) {
        work = (CreditWindowWork *)D_0064FAF8[no]->state;
        ((TmapWinWork *)work->win->state)->unk0 = 1;
        SYS_DelTask(D_0064FAF8[no]);
        D_0064FAF8[no] = NULL;
        return 0;
    }
    return -1;
}
