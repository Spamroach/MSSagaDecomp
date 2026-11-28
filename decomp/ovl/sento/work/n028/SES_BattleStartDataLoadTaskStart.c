#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_005950B8;
typedef struct SesLoadWork { u8 unk0; u8 unk1; u8 fileNo; u8 unk3; u8 unk4; u8 done; u8 unk6; } SesLoadWork;
typedef struct SesCursor { u8 unk0; u8 unk1; u8 pad2[4]; u16 prim; u8 partMask; u8 pad9[0xE3]; } SesCursor;
typedef struct SesLink { u16 unk0; u16 unk2; } SesLink;
typedef struct SesLoadSlot { u16 unk0; u8 unk2; u8 unk3; } SesLoadSlot;
extern SesCursor D_005DD9F0[11];
extern SesLoadSlot D_005DEFB0[2];
extern SesLink D_005E0FF8;
extern void func_00536BC0(Task *task);
/* code */
/* Starts the battle-start data load task and resets the battle cursors and load slots. */
void SES_BattleStartDataLoadTaskStart(u8 fileNo)
{
    Task *task;
    SesLoadWork *work;
    s32 i;

    task = SYS_RgstTask(func_00536BC0, 0x20, 0xFF);
    work = (SesLoadWork *)task->state;
    D_005950B8 = task;
    work->fileNo = fileNo;
    work->unk0 = 0;
    work->unk1 = 0;
    work->unk3 = 0;
    work->unk4 = 0;
    work->done = 0;
    work->unk6 = 0;
    for (i = 0; i < 11; i++) {
        D_005DD9F0[i].prim = 0x5E5 + i * 7;
        D_005DD9F0[i].unk1 = 0xFF;
        D_005DD9F0[i].partMask = 0;
    }
    for (i = 0; i < 2; i++) {
        D_005DEFB0[i].unk0 = 0xFFFF;
        D_005DEFB0[i].unk2 = 0;
        D_005DEFB0[i].unk3 = 0xFF;
    }
    D_005E0FF8.unk2 = 0xFFFF;
    D_005E0FF8.unk0 = 0xFFFF;
}
