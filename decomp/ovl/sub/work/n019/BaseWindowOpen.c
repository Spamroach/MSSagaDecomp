#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubBaseWindowWork { s8 kill; u8 bright; u8 alpha; u8 visible; s16 x; s16 y; s16 w; s16 h; u8 cursorOn; u8 padD; s16 cursorX; s16 cursorY; s16 cursorW; s16 cursorH; u8 cursorBright; u8 scrollOn; f32 scrollBarLen; f32 scrollBarPos; s16 scrollY; s16 scrollH; s32 layer; u8 noTitle; u8 pad29[3]; s32 camera; u16 primBase; s8 hasScroll; s8 hasCursor; s8 init; u8 pad35; s16 prims[12]; } SubBaseWindowWork;
extern void func_00687978(Task *task);
/* code */
/* Registers the base window task with the given priority and marks its work as freshly opened. */
Task *BaseWindowOpen(u16 priority)
{
    Task *task;
    SubBaseWindowWork *work;

    task = SYS_RgstTask(func_00687978, sizeof(SubBaseWindowWork), priority);
    if (task != NULL) {
        work = (SubBaseWindowWork *)task->state;
        work->init = 1;
        work->kill = 0;
        work->hasScroll = 1;
        work->hasCursor = 1;
    }
    return task;
}
