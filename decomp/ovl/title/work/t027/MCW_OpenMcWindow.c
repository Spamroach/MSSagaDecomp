#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct McWinWork { s32 state; s32 message; s32 key; s32 dataSize; s32 unk10; s32 unk14; s32 unk18; u8 unk1C; u8 unk1D; u8 unk1E; } McWinWork;
extern Task *D_00545E00;
typedef struct McWinParam { u8 unk0; char text[0x100]; } McWinParam;
extern McWinParam gMCWIN_PARAM[];
extern void func_00525F18(Task *task);
/* code */
/* Opens the memory card message window for the given message. */
void MCW_OpenMcWindow(s32 message)
{
    McWinWork *work;

    D_00545E00 = SYS_RgstTask(func_00525F18, 0x20, 0xFF);
    work = (McWinWork *)D_00545E00->state;
    work->state = 0;
    work->message = message;
    work->unk1C = gMCWIN_PARAM[message].unk0;
    work->unk1E = 1;
    work->key = -1;
    work->unk1D = 0;
    if (message == 17) {
        work->unk10 = 0x68;
        work->unk14 = 0xF0;
        work->unk18 = 0xB2;
    } else if (message == 18) {
        work->unk10 = 0x5C;
        work->unk14 = 0x108;
        work->unk18 = 0xCA;
    } else if (message == 6) {
        work->unk10 = 0x74;
        work->unk14 = 0xD8;
        work->unk18 = 0x9A;
    } else if (message == 14) {
        work->unk14 = 0xBC;
        work->unk10 = 0x82;
        work->unk18 = 0x82;
    } else {
        work->unk10 = 0x94;
        work->unk14 = 0x98;
        work->unk18 = 0x5C;
    }
    if (message == 3) {
        work->dataSize = 0xF066;
    } else {
        work->dataSize = 0x162C0;
    }
}
