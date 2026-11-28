#include "common.h"
#include "staff_decls.h"

/* from ovl/staff/work/s000/STAFF_StartStaffroll.c */
/* Registers the staff-roll task and clears its work area. */
void STAFF_StartStaffroll(void)
{
    Task *task;
    StaffRollWork *work;

    task = SYS_RgstTask(func_00516C00, sizeof(StaffRollWork), 0xFF);
    work = (StaffRollWork *)task->state;
    D_00519D80 = (s32)task;
    work->step = 0;
    work->unk4 = -1;
    work->frame = 0;
    work->unkC = 0;
    work->unk10 = 0;
    work->fade = 0;
    work->unk16 = 0;
    work->unk18 = 0;
    work->unk19 = 0;
    D_00519D84 = 0;
    D_00519D88 = 0;
}

/* from ovl/staff/work/s000/STAFF_StaffrollIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 STAFF_StaffrollIsEnd(void)
{
    return D_00519D80 == 0;
}

/* from ovl/staff/work/s000/func_00516C00.c */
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

/* from ovl/staff/work/s000/func_00516FD8.c */
/* Loads the three staff-roll background textures and sets up their textured quads. */
void func_00516FD8(void)
{
    s32 handle;
    B3d2DTexQuadPrim *prim;

    handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[0]));
    FIFO_LockMemory(handle);
    B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA5);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);
    prim = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E5);
    prim->unk8 = 0x4E89;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 10;
    prim->unkF = 3;
    prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0xFF;
    prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0xFF;
    prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0xFF;
    prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0xFF;
    prim->texture = 0xA5;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = 0x100;
    prim->v[0] = prim->v[1] = 0;
    prim->v[2] = prim->v[3] = 0x100;
    prim->x[0] = prim->x[3] = 0.0f;
    prim->x[1] = prim->x[2] = 256.0f;
    prim->y[0] = prim->y[1] = 512.0f;
    prim->y[2] = prim->y[3] = 768.0f;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    B3D_Link2DDrawPrim(0x5E5);

    handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[1]));
    FIFO_LockMemory(handle);
    B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA6);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);
    prim = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E6);
    prim->unk8 = 0x4E89;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 10;
    prim->unkF = 3;
    prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0xFF;
    prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0xFF;
    prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0xFF;
    prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0xFF;
    prim->texture = 0xA6;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = 0x100;
    prim->v[0] = prim->v[1] = 0;
    prim->v[2] = prim->v[3] = 0x100;
    prim->x[0] = prim->x[3] = 0.0f;
    prim->x[1] = prim->x[2] = 256.0f;
    prim->y[0] = prim->y[1] = 768.0f;
    prim->y[2] = prim->y[3] = 1024.0f;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    B3D_Link2DDrawPrim(0x5E6);

    handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[2]));
    FIFO_LockMemory(handle);
    B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA7);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);
    prim = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E7);
    prim->unk8 = 0x4E89;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 10;
    prim->unkF = 3;
    prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0xFF;
    prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0xFF;
    prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0xFF;
    prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0xFF;
    prim->texture = 0xA7;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = 0x100;
    prim->v[0] = prim->v[1] = 0;
    prim->v[2] = prim->v[3] = 0x100;
    prim->x[0] = prim->x[3] = 0.0f;
    prim->x[1] = prim->x[2] = 256.0f;
    prim->y[0] = prim->y[1] = 1024.0f;
    prim->y[2] = prim->y[3] = 1280.0f;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    B3D_Link2DDrawPrim(0x5E7);
}

/* from ovl/staff/work/s000/func_005173C0.c */
/* Loads the staff-roll logo texture and sets up its 2D primitive. */
void func_005173C0(void)
{
    s32 handle;
    B3d2DDrawPrim *prim;

    handle = FIFO_GetHandle(DISC_GetFifoId(D_00519C10[0]));
    FIFO_LockMemory(handle);
    B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA8);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);
    prim = B3D_Get2DDrawPrim(0x5E8);
    prim->unk8 = 0xF81;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 5;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0;
    prim->unk28 = 0xA8;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x100;
    prim->unk30 = 0x100;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 256.0f;
    prim->y = 128.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x5E8);
}

/* from ovl/staff/work/s000/func_005174C8.c */
/* Unlinks the staff-roll 2D primitives and deletes their textures. */
void func_005174C8(void)
{
    B3D_UnLink2DDrawPrim(0x5E5);
    B3D_UnLink2DDrawPrim(0x5E6);
    B3D_UnLink2DDrawPrim(0x5E7);
    B3D_DelTexture(0xA5);
    B3D_DelTexture(0xA6);
    B3D_DelTexture(0xA7);
    B3D_UnLink2DDrawPrim(0x5E8);
    B3D_UnLink2DDrawPrim(0x5E9);
    B3D_DelTexture(0xA8);
    B3D_DelTexture(0xA9);
}

/* from ovl/staff/work/s001/func_00517530.c */
/* Scrolls the three background picture quads up by 2 per frame; a quad that left the screen gets the next picture and re-enters at the bottom. */
void func_00517530(StaffRollWork *work)
{
    B3d2DTexQuadPrim *prim0;
    B3d2DTexQuadPrim *prim1;
    B3d2DTexQuadPrim *prim2;
    s32 handle;

    prim0 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E5);
    prim0->y[0] -= 2.0f;
    prim0->y[1] -= 2.0f;
    prim0->y[2] -= 2.0f;
    prim0->y[3] -= 2.0f;
    if (prim0->y[0] + 256.0f <= 0.0f) {
        prim0->y[0] = prim0->y[1] = -256.0f;
        prim0->y[2] = prim0->y[3] = 0.0f;
    }
    prim1 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E6);
    prim1->y[0] -= 2.0f;
    prim1->y[1] -= 2.0f;
    prim1->y[2] -= 2.0f;
    prim1->y[3] -= 2.0f;
    if (prim1->y[0] + 256.0f <= 0.0f) {
        prim1->y[0] = prim1->y[1] = -256.0f;
        prim1->y[2] = prim1->y[3] = 0.0f;
    }
    prim2 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E7);
    prim2->y[0] -= 2.0f;
    prim2->y[1] -= 2.0f;
    prim2->y[2] -= 2.0f;
    prim2->y[3] -= 2.0f;
    if (prim2->y[0] + 256.0f <= 0.0f) {
        prim2->y[0] = prim2->y[1] = -256.0f;
        prim2->y[2] = prim2->y[3] = 0.0f;
    }
    if (work->unk10 < 0x23) {
        if (prim0->y[0] + 256.0f <= 0.0f && func_00517CF0() == 1) {
            B3D_DelTexture(0xA5);
            handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[work->unk10]));
            FIFO_LockMemory(handle);
            B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA5);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            prim0 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E5);
            prim0->y[0] = prim0->y[1] = 512.0f;
            prim0->y[2] = prim0->y[3] = 768.0f;
            work->unk10++;
            func_00517C80(work->unk10);
        }
        if (prim1->y[0] + 256.0f <= 0.0f && func_00517CF0() == 1) {
            B3D_DelTexture(0xA6);
            handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[work->unk10]));
            FIFO_LockMemory(handle);
            B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA6);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            prim1 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E6);
            prim1->y[0] = prim1->y[1] = 512.0f;
            prim1->y[2] = prim1->y[3] = 768.0f;
            work->unk10++;
            func_00517C80(work->unk10);
        }
        if (prim2->y[0] + 256.0f <= 0.0f && func_00517CF0() == 1) {
            B3D_DelTexture(0xA7);
            handle = FIFO_GetHandle(DISC_GetFifoId(D_00519B80[work->unk10]));
            FIFO_LockMemory(handle);
            B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, 0xA7);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            prim2 = (B3d2DTexQuadPrim *)B3D_Get2DDrawPrim(0x5E7);
            prim2->y[0] = prim2->y[1] = 512.0f;
            prim2->y[2] = prim2->y[3] = 768.0f;
            work->unk10++;
            func_00517C80(work->unk10);
        }
    }
}

/* from ovl/staff/work/s001/func_00517960.c */
/* Every 111 frames cross-fades the two picture sprites, then loads the next picture into the hidden one. */
void func_00517960(StaffRollWork *work)
{
    if (work->frame % 111 == 0 && work->unkC < 0x2A) {
        work->unk18 = 1;
    }
    if (work->unk18 == 1 && func_00517E10() == 1) {
        if (work->unk19 == 0) {
            work->fade -= 10;
            if (work->fade <= 0) {
                work->fade = 0;
            }
            B3D_Get2DDrawPrim(0x5E8)->color.a = work->fade;
            work->unk16 += 10;
            if (work->unk16 >= 0xFF) {
                work->unk16 = 0xFF;
            }
            B3D_Get2DDrawPrim(0x5E9)->color.a = work->unk16;
            if (work->fade > 0 || work->unkC >= 0x29) {
                return;
            }
            B3D_DelTexture(0xA8);
            B3D_UnLink2DDrawPrim(0x5E8);
            func_00517B58(work->unkC, 0xA8, 0x5E8);
            work->unkC++;
            func_00517DA0(work->unkC);
            work->unk19 = 1;
        } else {
            work->unk16 -= 10;
            if (work->unk16 <= 0) {
                work->unk16 = 0;
            }
            B3D_Get2DDrawPrim(0x5E9)->color.a = work->unk16;
            work->fade += 10;
            if (work->fade >= 0xFF) {
                work->fade = 0xFF;
            }
            B3D_Get2DDrawPrim(0x5E8)->color.a = work->fade;
            if (work->unk16 > 0 || work->unkC >= 0x29) {
                return;
            }
            B3D_DelTexture(0xA9);
            B3D_UnLink2DDrawPrim(0x5E9);
            func_00517B58(work->unkC, 0xA9, 0x5E9);
            work->unkC++;
            func_00517DA0(work->unkC);
            work->unk19 = 0;
        }
        work->unk18 = 0;
    }
}

/* from ovl/staff/work/s001/func_00517B58.c */
/* Builds texture texHandle from fading picture number index and sets up (transparent) sprite primId showing it. */
void func_00517B58(s32 index, s32 texHandle, s32 primId)
{
    s32 fifo;
    B3d2DDrawPrim *prim;

    fifo = FIFO_GetHandle(DISC_GetFifoId(D_00519C10[index]));
    FIFO_LockMemory(fifo);
    B3D_SetImageTexture(FIFO_GetAddress(fifo), 1, 0, -1, texHandle);
    FIFO_UnLockMemory(fifo);
    FIFO_OpenMemory(fifo);
    prim = B3D_Get2DDrawPrim(primId);
    prim->unk8 = 0xF81;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 5;
    prim->unkF = 3;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0;
    prim->unk28 = texHandle;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x100;
    prim->unk30 = 0x100;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 256.0f;
    prim->y = 128.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(primId);
}

/* from ovl/staff/work/s001/func_00517C80.c */
/* Starts a task that preloads scrolling picture number index (unless the table entry is -1). */
void func_00517C80(s32 index)
{
    s32 *entry = &D_00519B80[index];
    Task *task;
    StaffLoadWork *work;

    if (*entry != -1) {
        task = SYS_RgstTask(func_00517D00, sizeof(StaffLoadWork), 0xFF);
        work = (StaffLoadWork *)task->state;
        D_00519D84 = task;
        work->readId = -1;
        work->step = 0;
        work->fileId = *entry;
    }
}

/* from ovl/staff/work/s001/func_00517CF0.c */
/* Returns 1 once the scrolling-picture loader task has finished. */
s32 func_00517CF0(void)
{
    return D_00519D84 == NULL;
}

/* from ovl/staff/work/s001/func_00517D00.c */
/* Loader task of the scrolling pictures: requests the file, waits for the read, then deletes itself. */
void func_00517D00(Task *task)
{
    StaffLoadWork *work = (StaffLoadWork *)task->state;

    switch (work->step) {
    case 0:
        work->readId = _DISC_RegistReadFile(work->fileId, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->step = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            SYS_DelTask(task);
            D_00519D84 = NULL;
        }
        break;
    }
}

/* from ovl/staff/work/s001/func_00517DA0.c */
/* Starts a task that preloads fading picture number index (unless the table entry is -1). */
void func_00517DA0(s32 index)
{
    s32 *entry = &D_00519C10[index];
    Task *task;
    StaffLoadWork *work;

    if (*entry != -1) {
        task = SYS_RgstTask(func_00517E20, sizeof(StaffLoadWork), 0xFF);
        work = (StaffLoadWork *)task->state;
        D_00519D88 = task;
        work->readId = -1;
        work->step = 0;
        work->fileId = *entry;
    }
}

/* from ovl/staff/work/s001/func_00517E10.c */
/* Returns 1 once the fading-picture loader task has finished. */
s32 func_00517E10(void)
{
    return D_00519D88 == NULL;
}

/* from ovl/staff/work/s001/func_00517E20.c */
/* Loader task of the fading pictures: requests the file, waits for the read, then deletes itself. */
void func_00517E20(Task *task)
{
    StaffLoadWork *work = (StaffLoadWork *)task->state;

    switch (work->step) {
    case 0:
        work->readId = _DISC_RegistReadFile(work->fileId, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->step = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            SYS_DelTask(task);
            D_00519D88 = NULL;
        }
        break;
    }
}

/* from ovl/staff/work/s002/func_00517EC0.c */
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

/* from ovl/staff/work/s002/func_00517FD0.c */
/* Fade task: steps the cover alpha by 10 per frame (mode 0 down, mode 1 up) and flags completion. */
void func_00517FD0(Task *task)
{
    StaffFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (StaffFadeWork *)task->state;
    prim = B3D_Get2DDrawPrim(0x5EA);
    switch (work->mode) {
    case 1:
        work->alpha += 10;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->mode = 2;
            work->done = 1;
        }
        break;
    case 0:
        work->alpha -= 10;
        if (work->alpha <= 0) {
            work->mode = 2;
            work->done = 1;
            work->alpha = 0;
        }
        break;
    default:
        return;
    }
    prim->color.a = work->alpha;
}

/* from ovl/staff/work/s002/func_00518068.c */
/* Returns 1 once the staff-roll fade has finished. */
s32 func_00518068(void)
{
    return ((StaffFadeWork *)D_00519D8C->state)->done == 1;
}

/* from ovl/staff/work/s002/func_00518088.c */
/* Removes the fade cover primitive and deletes the fade task. */
void func_00518088(void)
{
    B3D_UnLink2DDrawPrim(0x5EA);
    SYS_DelTask(D_00519D8C);
    D_00519D8C = NULL;
}

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __do_global_dtors);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __do_global_ctors);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __main);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __pack_d);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __unpack_d);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", func_005183B8);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", dpadd);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", dpsub);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", dpmul);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", dpdiv);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __fpcmp_parts_d);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", dpcmp);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", litodp);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", dptoli);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", dptoul);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __negdf2);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __make_dp);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", dptofp);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __pack_f);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __unpack_f);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", func_00519080);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", fpadd);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", fpsub);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", fpmul);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", fpdiv);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __fpcmp_parts_f);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", fpcmp);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", sitofp);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", fptosi);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", fptoui);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __negsf2);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __make_fp);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", fptodp);

INCLUDE_ASM("ovl/staff/asm/nonmatchings/staff", __muldi3);
