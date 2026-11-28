#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *func_6A3E28(s32 priority, s32 kind);
extern void func_00583340(Task *task);
extern Task *D_0059B690;
extern Task *D_0059B694;
extern s32 D_0059B698;
extern s32 D_0059B69C;
extern s32 D_0059B6A0;
/* code */
/* Opens the controls guide ("Right analog stick: Rotate", ...) with its window. */
s32 SosaGuide_Open(s32 camera)
{
    Task *task;
    BmapWinWork *win;

    D_0059B690 = SYS_RgstTask(func_00583340, 0, (u16)D_0059B6A0);
    task = ((Task *(*)(s32))func_6A3E28)(D_0059B6A0 - 1);
    win = (BmapWinWork *)task->state;
    D_0059B694 = task;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk17 = 0;
    win->unk32 = 0;
    win->unkC = 0;
    win->unk33 = 0;
    win->unk4 = 0x129;
    win->unk6 = 0x185;
    win->unk8 = 0xC8;
    win->unkA = 0x2B;
    win->unk24 = D_0059B69C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = D_0059B698;
    return 0;
}
