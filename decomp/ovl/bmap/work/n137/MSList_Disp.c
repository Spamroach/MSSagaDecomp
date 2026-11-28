#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *D_0059ACFC;
/* code */
/* Shows or hides the MS list window; -1 when it is not open. */
s32 MSList_Disp(s32 disp)
{
    if (D_0059ACFC != NULL) {
        ((BmapWinWork *)D_0059ACFC->state)->unk3 = disp;
        return 0;
    }
    return -1;
}
