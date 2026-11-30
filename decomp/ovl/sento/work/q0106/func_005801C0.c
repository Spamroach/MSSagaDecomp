#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 oldTop; s32 top; s32 oldCursor; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern void func_00580938(SellistWork *work);
extern void func_00581CD0(SellistWork *work);
extern void func_005818B0(u8 id);
extern void func_00580248(SellistWork *work);
/* code */
/* Task of the charge selection list: steps its state, then draws it or deletes it when finished. */
void func_005801C0(Task *task)
{
    SellistWork *work = (SellistWork *)task->state;

    switch (work->state) {
    case 0:
        work->state = 1;
        work->startVsync = SYS_GetVsyncCnt();
        break;
    case 1:
        func_00580938(work);
        break;
    case 2:
    case 3:
        break;
    }
    func_00581CD0(work);
    if (work->state == 4) {
        func_005818B0(work->id);
    } else {
        func_00580248(work);
    }
}
