#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
typedef struct StaffRollWork { s32 step; s32 unk4; s32 frame; s32 unkC; s32 unk10; s16 fade; s16 unk16; s8 unk18; s8 unk19; } StaffRollWork;
extern s32 D_00519D80;
extern void func_00516FD8(void);
extern void func_005173C0(void);
extern void func_005174C8(void);
extern void func_00517530(StaffRollWork *work);
extern void func_00517960(StaffRollWork *work);
extern void func_00517B58(s32 index, s32 texHandle, s32 primId);
extern void func_00517C80(s32 index);
extern s32 func_00517CF0(void);
extern void func_00517DA0(s32 index);
extern s32 func_00517E10(void);
extern void func_00517EC0(s32 mode);
extern s32 func_00518068(void);
extern void func_00518088(void);
/* code */
/* Staff-roll main task: sets up the scene and camera, preloads the images, scrolls the credits and cleans up. */
void func_00516C00(Task *task)
{
    StaffRollWork *work = (StaffRollWork *)task->state;
    B3dV3d sup;
    B3dV3d inf;
    B3dCamera *camera;
    B3d2DDrawPrim *prim;
    s32 loaded;
    B3dV3d *pos;
    GameSysWork *sys;

    switch (work->step) {
    case 0:
        sup.x = sup.y = sup.z = 500.0f;
        inf.x = inf.y = inf.z = -500.0f;
        B3D_MakeSceneSpace(&sup, &inf, 0);
        B3D_CreateCamera(3);
        camera = B3D_GetCamera(3);
        camera->unk11 = 0;
        camera->unk12 = -1;
        camera->unk4C = 0;
        camera->unk4D = 0;
        camera->unk4E = 0;
        camera->unk4F = 0;
        camera->unk18 = 0;
        camera->unk1C = 0;
        camera->unk34 = 1.0f;
        camera->unk38 = 1000.0f;
        camera->unk20 |= 7;
        camera->unk3C = tan(54.432 * 3.1415927f / 180.0 * 0.5);
        camera->unk40 = camera->unk3C / 1.3333334f;
        camera->unk22 = -1;
        B3D_QuatConvertToMatrix(camera->matrix, 0.0f, 0.0f, 0.0f, 1.0f);
        pos = &camera->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
        work->step = 1;
    case 1:
        func_00517C80(work->unk10);
        work->step = 2;
        work->unk10++;
        break;
    case 2:
        if (func_00517CF0() == 1) {
            func_00517C80(work->unk10);
            work->step = 3;
            work->unk10++;
        }
        break;
    case 3:
        if (func_00517CF0() == 1) {
            func_00517C80(work->unk10);
            work->step = 4;
        }
        break;
    case 4:
        if (func_00517CF0() == 1) {
            func_00517DA0(work->unkC);
            work->step = 5;
        }
        break;
    case 5:
        loaded = func_00517E10();
        if (loaded == 1) {
            func_00516FD8();
            func_005173C0();
            work->unkC = loaded;
            work->unk10 = 3;
            func_00517C80(3);
            func_00517DA0(work->unkC);
            work->step = 6;
        }
        break;
    case 6:
        prim = B3D_Get2DDrawPrim(0x5E8);
        work->fade += 10;
        if (work->fade >= 0xFF) {
            if (func_00517E10() == 1) {
                SNDDRV_StartSound(0x2A);
                func_00517B58(work->unkC, 0xA9, 0x5E9);
                work->unkC++;
                func_00517DA0(work->unkC);
                work->fade = 0xFF;
                work->step = 7;
            }
        }
        prim->color.a = work->fade;
        break;
    case 7:
        work->frame++;
        if (work->frame < 0x11BD) {
            func_00517530(work);
        }
        if (work->frame < 0x11EF) {
            func_00517960(work);
        }
        if (work->frame >= 0x131A) {
            func_00517EC0(0);
            work->step = 8;
        }
        break;
    case 8:
        if (func_00518068() == 1) {
            SNDDRV_StopSound(0x42);
            func_00518088();
            func_005174C8();
            work->frame = 0;
            work->step = 9;
        }
        break;
    case 9:
        work->frame++;
        if (work->frame >= 6) {
            B3D_DelScene(0);
            B3D_DelCamera(3);
            sys = GAME_SYS_WORK;
            *(s16 *)((u8 *)sys + 0x257A) = 0xE4;
            *(s16 *)((u8 *)sys + 0x2870) = -2;
            sys->unk25AE = 3;
            SYS_DelTask(task);
            D_00519D80 = 0;
        }
        break;
    }
}
