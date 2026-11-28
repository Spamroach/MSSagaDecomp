#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *D_0059B690;
extern Task *D_0059B694;
/* code */
/* Closes the controls guide: tells its window to close and deletes the guide task. */
s32 SosaGuide_Close(void)
{
    if (D_0059B690 != NULL) {
        ((BmapWinWork *)D_0059B694->state)->unk0 = 1;
        SYS_DelTask(D_0059B690);
        D_0059B690 = NULL;
        return 0;
    }
    return -1;
}
