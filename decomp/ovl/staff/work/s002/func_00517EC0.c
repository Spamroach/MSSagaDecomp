#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffFadeWork { s32 mode; s32 alpha; s32 done; } StaffFadeWork;
extern Task *D_00519D8C;
extern void func_00517FD0(Task *task);
/* code */
/* Creates the staff-roll fade task and its full-screen cover primitive (fadeOut: start opaque and fade to clear). */
void func_00517EC0(s8 fadeOut)
{
    Task *task;
    StaffFadeWork *work;
    B3d2DDrawPrim *prim;

    task = SYS_RgstTask(func_00517FD0, sizeof(StaffFadeWork), 0xFF);
    work = (StaffFadeWork *)task->state;
    D_00519D8C = task;
    work->done = 0;
    prim = B3D_Get2DDrawPrim(0x5EA);
    prim->unkC = 3;
    prim->unk8 = 0xF81;
    prim->unkD = 1;
    prim->unkF = 3;
    prim->unk28 = -1;
    prim->unkE = 0xFF;
    prim->color.r = 0;
    prim->color.g = 0;
    prim->color.b = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x200;
    prim->unk38 = 1.0f;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5EA);
    if (!fadeOut) {
        prim->color.a = 0;
        work->mode = 1;
        work->alpha = 0;
    } else {
        prim->color.a = 0xFF;
        work->alpha = 0xFF;
        work->mode = 0;
    }
}
