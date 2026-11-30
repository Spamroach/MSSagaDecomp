#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; u8 unkD; u8 unkE; u8 padF; s32 count; s32 total; u8 pad18[4]; s32 top; u8 pad20[4]; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern void func_00580538(SellistWork *work);
extern void func_00581CD0(SellistWork *work);
extern void func_005818B0(u8 id);
extern void func_0057FBA0(SellistWork *work);
/* code */
/* Task of the technique selection list: steps its state, then draws it or deletes it when finished. */
void func_0057FB18(Task *task)
{
    SellistWork *work = (SellistWork *)task->state;

    switch (work->state) {
    case 0:
        work->state = 1;
        work->startVsync = SYS_GetVsyncCnt();
        break;
    case 1:
        func_00580538(work);
        break;
    case 2:
    case 3:
        break;
    }
    func_00581CD0(work);
    if (work->state == 4) {
        func_005818B0(work->id);
    } else {
        func_0057FBA0(work);
    }
}
