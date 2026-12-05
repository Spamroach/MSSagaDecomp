#include "common.h"
#include "fmap_decls.h"

/* from ovl/fmap/work/port/CHARFACE_LoadStart.c */
/* Starts (or restarts) loading of the character face textures: registers the loader task, cancels a pending read and resets the work. */
void CHARFACE_LoadStart(void)
{
    CharFaceWork *work;

    if (D_00577680 != NULL) {
        work = (CharFaceWork *)D_00577680->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
    } else {
        D_00577680 = SYS_RgstTask(func_00516C20, sizeof(CharFaceWork), 0xFF);
    }
    CHARFACE_DelTexture();
    work = (CharFaceWork *)D_00577680->state;
    work->unk4 = 0;
    work->state = 0;
    work->unk8 = -1;
    work->readId = -1;
}

/* from ovl/fmap/work/port/CHARFACE_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 CHARFACE_IsEndLoad(void)
{
    return D_00577680 == 0;
}

/* from ovl/fmap/work/port/func_00516C20.c */
/* Task: loads the two face textures of every party slot that has a character and no texture yet. */
void func_00516C20(Task *task)
{
    CharFaceWork *work = (CharFaceWork *)task->state;
    s32 handle;
    void *file;
    s32 slot;
    u8 chara;

    switch (work->state) {
    case 0:
        slot = work->unk4;
        if (slot == 6) {
            SYS_DelTask(task);
            D_00577680 = NULL;
        } else if (GLB_DATA->unkB90[slot].unk0 != 0xFF && win_texHList[slot] == -1) {
            chara = GLB_DATA->unkB90[slot].unk0;
            face_charaNo[slot] = chara;
            work->unk8 = chara + 0x1EA;
            work->readId = _DISC_RegistReadFile(work->unk8, 4, 0xFFFFFFFF);
            if (work->readId != -1) {
                work->state = 1;
                work->unk4++;
            }
        } else {
            work->unk4 = slot + 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(work->unk8));
            FIFO_LockMemory(handle);
            file = FIFO_GetAddress(handle);
            win_texHList[work->unk4 - 1] = B3D_SetImageTexture(func_683230(file, 0), 1, 0, -1, win_texHTop + (work->unk4 - 1));
            win_texHList[work->unk4 + 5] = B3D_SetImageTexture(func_683230(file, 1), 1, 0, -1, win_texHTop + 5 + work->unk4);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            if (work->unk4 == 6) {
                SYS_DelTask(task);
                D_00577680 = NULL;
            } else {
                work->state = 0;
            }
        }
        break;
    }
}

/* from ovl/fmap/work/port/CHARFACE_DelTexture.c */
/* Frees the face textures of the party slots whose character changed and records the new character. */
void CHARFACE_DelTexture(void)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[i].unk0 == 0xFF) {
            if (face_charaNo[i] != 0xFF) {
                face_charaNo[i] = 0xFF;
                if (win_texHList[i] != -1) {
                    B3D_DelTexture(win_texHList[i]);
                    B3D_DelTexture(win_texHList[i + 6]);
                    win_texHList[i] = -1;
                    win_texHList[i + 6] = -1;
                }
            }
        } else if (face_charaNo[i] != GLB_DATA->unkB90[i].unk0) {
            face_charaNo[i] = GLB_DATA->unkB90[i].unk0;
            if (win_texHList[i] != -1) {
                B3D_DelTexture(win_texHList[i]);
                B3D_DelTexture(win_texHList[i + 6]);
                win_texHList[i] = -1;
                win_texHList[i + 6] = -1;
            }
        }
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00516F50);

/* from ovl/fmap/work/port/func_00517538.c */
/* Releases one MS model slot: cancels a pending animation read, frees the animation and removes the model. */
void func_00517538(MsModelSlot *slot)
{
    B3dAnimModel *model;

    if (slot->state == -1) {
        return;
    }
    if (slot->readId != -1) {
        switch (DISC_ReadEndChk(slot->readId)) {
        case 0:
            FMAP_DISC_ReadCancel(slot->readId, slot->animFile);
            break;
        case 1:
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->animFile)));
            break;
        }
    }
    slot->readId = -1;
    slot->animFile = -1;
    model = (B3dAnimModel *)B3D_GetModel(slot->model);
    model->unkE = 0;
    if (slot->anim != -1) {
        model->anim = -1;
        model->nextAnim = -1;
        model->animTime = 0.0f;
        model->animDuration = 0.0f;
        model->animBlend = 0;
        model->animSpeed = 0.0f;
        FMAP_B3D_DelAnimation(slot->anim);
        slot->anim = -1;
    }
    switch (LDMS_GetMSStat(slot->model)) {
    case 1:
        slot->state = 0x28;
        break;
    case 0:
        slot->state = -1;
        break;
    case 2:
    case 3:
        slot->shownMsNo = -1;
        FMAP_LDMS_RemoveModel(slot->model);
        slot->state = -1;
        break;
    }
}

/* from ovl/fmap/work/port/func_00517688.c */
/* Updates all four MS model slots and deletes the model task once every slot is free. */
void func_00517688(void)
{
    MsModelSlot *slots;
    s16 i;

    if (D_00577690 == NULL) {
        return;
    }
    slots = (MsModelSlot *)D_00577690->state;
    for (i = 0; i < 4; i++) {
        func_00516F50(&slots[i]);
    }
    for (i = 0; i < 4; i++) {
        if (slots[i].state != -1) {
            return;
        }
    }
    SYS_DelTask(D_00577690);
    D_00577690 = NULL;
}

/* from ovl/fmap/work/port/CALL_Test.c */
/* Test entry: sets up the MS model cameras and lights. */
void CALL_Test(s16 count, s16 texture, f32 aspect)
{
    initMsModel(count, texture, aspect);
}

/* from ovl/fmap/work/port/initMsModel.c */
/* Creates the cameras, scenes and the four lights of each MS model view; returns the first camera handle. */
s32 initMsModel(s16 count, s16 texture, f32 aspect)
{
    B3dV3d up;
    f32 rot[4][4];
    B3dCameraParam *camera;
    B3dLightEntry *light;
    MsModelLightDef *def;
    register s32 minusOne __asm__("$2");
    register B3dV3d *pos __asm__("$3");
    register B3dMatrix *matrix __asm__("$4");
    register u32 flags __asm__("$3");
    B3dV3d *axis;
    s32 lightHandle;
    s16 i;
    s16 j;
    f32 farPlane;

    D_00577694 = count;
    for (i = 0; i < count; i++) {
        B3D_CreateCamera(i + 0x11);
        camera = B3D_GetCamera(i + 0x11);
        minusOne = -1;
        __asm__ ("" : "+r"(minusOne));
        if (texture != minusOne) {
            camera->texture = texture + i;
        } else {
            camera->texture = texture;
        }
        camera->world = B3D_MakeSceneSpace(&D_005777A0, &D_005777B0, i + 2);
        flags = camera->flags | 3;
        matrix = camera->matrix;
        camera->flags = flags;
        matrix->pos.x = 0.0f;
        /* Keep the position base calculation after the first component store. */
        __asm__ ("addiu %0, %1, %2" : "=r"(pos)
                 : "r"(matrix), "i"((s32)&((B3dMatrix *)0)->pos), "m"(matrix->pos.x));
        pos->y = 0.0f;
        pos->z = 0.0f;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        __asm__ ("li.s %0, 100.0" : "=f"(farPlane) : "m"(up));
        camera->clearColor[0] = 0;
        camera->clearColor[1] = 0;
        camera->clearColor[2] = 0;
        camera->clearColor[3] = 0;
        camera->nearPlane = 1.0f;
        camera->animParam[0] = 0.0f;
        camera->animParam[1] = 0.0f;
        camera->animParam[2] = 0.0f;
        camera->animParam[3] = 0.0f;
        camera->viewOffset.x = 0.0f;
        camera->viewOffset.y = 0.0f;
        camera->farPlane = farPlane;
        camera->animHn = -1;
        camera->viewWindow.x = tan(0.34555775f);
        camera->viewWindow.y = camera->viewWindow.x * aspect;
        lightHandle = i * 2 + 2;
        def = D_005776A0;
        for (j = 0; j < 4; j++) {
            B3D_MakeLight(def->kind & 0xF, lightHandle);
            light = (B3dLightEntry *)B3D_GetLight(lightHandle);
            light->unk8 = camera->world;
            switch (def->kind & 0xF) {
            case 0:
                *(B3dRGBA *)&light->r = def->color;
                light->unkA = def->unk30;
                light->unkC = def->unk38;
                *(f32 *)light->pad10 = def->unk3C;
                break;
            case 1:
                *(B3dRGBA *)&light->r = def->color;
                light->unkA = def->unk30;
                light->unkC = def->unk38;
                *(f32 *)light->pad10 = def->unk3C;
                if (def->kind & 0x80) {
                    B3D_QuatConvertToMatrix(light->matrix, def->rot[0], def->rot[1], def->rot[2], def->rot[3]);
                } else {
                    sceVu0UnitMatrix(rot);
                    sceVu0RotMatrixZ(rot, rot, def->rot[2]);
                    sceVu0RotMatrixX(rot, rot, def->rot[0]);
                    sceVu0RotMatrixY(rot, rot, def->rot[1]);
                    axis = &light->matrix->right;
                    axis->x = rot[0][0];
                    axis->y = rot[0][1];
                    axis->z = rot[0][2];
                    axis = &light->matrix->up;
                    axis->x = rot[1][0];
                    axis->y = rot[1][1];
                    axis->z = rot[1][2];
                    axis = &light->matrix->at;
                    axis->x = rot[2][0];
                    axis->y = rot[2][1];
                    axis->z = rot[2][2];
                }
                B3D_MatrixUpdate(light->matrix);
                break;
            }
            lightHandle++;
            def++;
        }
    }
    return 0x11;
}

/* from ovl/fmap/work/port/cameraMsModel.c */
/* Returns the camera handle of an MS model view (the index itself). */
s16 cameraMsModel(s16 index)
{
    return index;
}

/* from ovl/fmap/work/port/endMsModel.c */
/* Deletes the scenes, cameras and lights of the MS model views and releases every model slot. */
void endMsModel(void)
{
    s16 i;
    s16 j;
    MsModelSlot *slots;

    for (i = 0; i < D_00577694; i++) {
        B3D_DelScene(((B3dCamera *)B3D_GetCamera(i + 0x11))->unk11);
        B3D_DelCamera(i + 0x11);
        for (j = 0; j < 4; j++) {
            B3D_DelLight(i * 4 + 2 + j);
        }
    }
    if (D_00577690 != NULL) {
        slots = (MsModelSlot *)D_00577690->state;
        for (i = 0; i < 3; i++) {
            func_00517538(&slots[i]);
        }
    }
}

/* from ovl/fmap/work/port/openMsModel2.c */
/* Reserves an MS model slot (id -1 = first free one from the top) and starts loading it into a scene. */
s32 openMsModel2(s16 id, s16 msNo, s16 scene, s16 flags)
{
    MsModelSlot *slots;
    MsModelSlot *slot;
    s16 i;

    if (id == -1) {
        for (id = 3; id >= 0; id--) {
            if (slots[id].state == -1) {
                break;
            }
        }
        if (id < 0) {
            return -1;
        }
    }
    if (D_00577690 == NULL) {
        D_00577690 = SYS_RgstTask((void (*)(Task *))func_00517688, 0xC0, 0x18);
        if (D_00577690 == NULL) {
            return -1;
        }
        slots = (MsModelSlot *)D_00577690->state;
        for (i = 0; i < 4; i++) {
            slots[i].state = -1;
            slots[i].model = -1;
            slots[i].msNo = slots[i].model;
            slots[i].shownMsNo = -1;
            slots[i].scene = -1;
            slots[i].anim = -1;
            slots[i].readId = -1;
            slots[i].animFile = -1;
            slots[i].flags = 7;
        }
    } else {
        slots = (MsModelSlot *)D_00577690->state;
    }
    slot = &slots[id];
    if (slot->readId != -1) {
        switch (DISC_ReadEndChk(slot->readId)) {
        case 0:
            FMAP_DISC_ReadCancel(slot->readId, slot->animFile);
            break;
        case 1:
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->animFile)));
            break;
        }
    }
    slot->flags = flags;
    slot->model = id + 1;
    slot->msNo = msNo;
    slot->scene = scene;
    slot->animFile = slot->readId = slot->anim = -1;
    slot->state = 0;
    return id;
}

/* from ovl/fmap/work/port/openMsModel.c */
/* Opens an MS model slot in the scene of the given camera with the default setting. */
s32 openMsModel(s16 id, s16 msNo, s16 camera)
{
    return openMsModel2(id, msNo, ((B3dCamera *)B3D_GetCamera(camera))->unk11, 0x27);
}

/* from ovl/fmap/work/port/waitMsModel.c */
/* Returns 1 when the MS model of a slot has finished loading (state 0x1E or 0x1F). */
s32 waitMsModel(s16 id)
{
    MsModelSlot *slot;

    if (D_00577690 == NULL) {
        return 0;
    }
    slot = &((MsModelSlot *)D_00577690->state)[id];
    if (slot->state == 0x1E) {
        return 1;
    }
    return slot->state == 0x1F;
}

/* from ovl/fmap/work/port/cutMsModel.c */
/* Stops the animation of a slot's MS model and marks the slot idle; returns the model handle. */
s32 cutMsModel(s16 id)
{
    MsModelSlot *slot;
    B3dModelParam *model;

    if (D_00577690 == NULL) {
        return -1;
    }
    slot = &((MsModelSlot *)D_00577690->state)[id];
    model = (B3dModelParam *)B3D_GetModel(slot->model);
    model->flags &= ~2;
    model->animHn[0] = -1;
    model->animHn[1] = -1;
    model->animParam[0] = 0.0f;
    model->animParam[1] = 0.0f;
    model->animParam[2] = 0.0f;
    model->animParam[3] = 0.0f;
    if (slot->anim != -1) {
        FMAP_B3D_DelAnimation(slot->anim);
        slot->anim = -1;
    }
    slot->state = -1;
    return slot->model;
}

/* from ovl/fmap/work/port/closeMsModel.c */
/* Releases the MS model of a slot; returns the slot or -1 when the task is not running. */
s32 closeMsModel(s16 id)
{
    s32 ret;

    if (D_00577690 != NULL) {
        func_00517538(&((MsModelSlot *)D_00577690->state)[id]);
        ret = id;
    } else {
        ret = -1;
    }
    return ret;
}

/* from ovl/fmap/work/port/setMsModel.c */
/* Sets the position and/or rotation of a slot's MS model. */
s32 setMsModel(s16 id, B3dV3d *pos, B3dV3d *rot)
{
    MsModelSlot *slots;

    if (D_00577690 == NULL) {
        return -1;
    }
    slots = (MsModelSlot *)D_00577690->state;
    if (pos != NULL) {
        slots[id].pos = *pos;
    }
    if (rot != NULL) {
        slots[id].rot = *rot;
    }
    return id;
}

/* from ovl/fmap/work/port/sceneMsModel.c */
/* Moves a slot's MS model to the scene of the given camera. */
s32 sceneMsModel(s16 id, s16 camera)
{
    MsModelSlot *slots;
    B3dCamera *cam;
    s32 ret;

    if (D_00577690 != NULL) {
        slots = (MsModelSlot *)D_00577690->state;
        cam = (B3dCamera *)B3D_GetCamera(camera);
        slots += id;
        slots->scene = cam->unk11;
        ret = id;
    } else {
        ret = -1;
    }
    return ret;
}

/* from ovl/fmap/work/port/EvtScene_SetSceneAdr.c */
void EvtScene_SetSceneAdr(s32 arg0) {
    D_00594308 = arg0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EvtScene_Init);

/* from ovl/fmap/work/port/EvtScene_EndChk.c */
/* Returns the battle result flag. */
s8 EvtScene_EndChk(void)
{
    return D_00594304;
}

/* from ovl/fmap/work/port/func_00518E48.c */
/* Event scene task: waits for the scene's stream, runs the scene frame by frame, then tears it down and gives control back to the field. */
void func_00518E48(Task *task)
{
    EvtSceneWork *work;
    EvtScene *scene;
    B3dCamera *camera;
    B3dModel *model;
    B3dLightSlot *light;
    s32 handle;
    s32 stat;
    s32 i;

    work = (EvtSceneWork *)D_00594300->state;
    scene = D_0059430C;
    if (work->unk26 == 0) {
        if (func_0051A7D8(D_00594BE8) != 0) {
            work->unk26 = 1;
        }
        return;
    }
    if (work->unk26 == 1 && D_00594BE8 >= 0) {
        if (SNDDRV_IsReadyPlayStart(D_00594BE8) != 0) {
            work->unk26 = 2;
        }
        return;
    }
    func_0051A830(scene, work);
    if (work->unk26 == 3) {
        if (func_005196B0(scene, work) != 0) {
            work->unk26 = 4;
        }
        return;
    }
    if (D_005777D0 == 1) {
        return;
    }
    if ((u16)work->unk1C == 0) {
        camera = B3D_GetCamera(3);
        camera->unk20 |= 1;
        FMAP_TaskDispOn();
    }
    if ((u16)work->unk1C < scene->unk8) {
        func_00519408(scene, work);
        func_00519890(scene, work);
        func_00519B10(scene, work);
        handle = -1;
        func_00519BC0(scene, work, &handle);
        func_0051A758(handle);
        func_00519DB8(scene, work);
        func_00519F50(scene, work);
        func_0051A1C8(scene, work);
        func_0051A290(scene, work);
    } else if ((u16)work->unk1C == scene->unk8) {
        for (i = 0; i < D_005943A4; i++) {
            B3D_GetParticle(D_00594390[i])->unkA = 0;
        }
        for (i = 0; i < D_005943F8; i++) {
            MEFFECT_EffectGetWork(D_005943A8[i])->unk0 = 0xFE;
        }
        for (i = 0; i < D_00594BE0; i++) {
            MEFFECT_EffectGetWork(D_00594BB8[i])->unk0 = 0xFE;
        }
        for (i = 0; i < D_00594388; i++) {
            model = B3D_GetModel(D_00594310[i]);
            model->unk2A = -1;
            model->unk28 = -1;
            model->unkE = (u16)model->unkE & 0xFFFD;
        }
        camera = B3D_GetCamera(3);
        camera->unk22 = -1;
        camera->unk20 &= ~8;
        CPT_StopEffectModelAnime(5);
        EVMF_DelMsg(1);
        ESEF_ScreenEffectStop(-1);
        for (i = 0x1F; i < 0x32; i++) {
            ESEF_ScreenEffectStop(i);
        }
        func_0051AEB8();
        FMAP_TaskDispOff();
        if (D_00594BE4 >= 0) {
            SNDDRV_StopSound(D_00594BE4);
        }
        if (D_00594BE8 >= 0) {
            SNDDRV_StopSound(D_00594BE8);
        }
        work->unk27 = 1;
    } else if (work->unk27 != 0) {
        for (i = 0; i < D_005943F8; i++) {
            if (D_005943A8[i] >= 0) {
                if (MEFFECT_EffectGetWork(D_005943A8[i])->unk0 != 0xFF) {
                    return;
                }
                MEFFECT_EffectDel(D_005943A8[i]);
                D_005943A8[i] = -1;
            }
        }
        for (i = 0; i < D_00594BE0; i++) {
            if (D_00594BB8[i] >= 0) {
                if (MEFFECT_EffectGetWork(D_00594BB8[i])->unk0 != 0xFF) {
                    return;
                }
                MEFFECT_EffectDel(D_00594BB8[i]);
                D_00594BB8[i] = -1;
            }
        }
        if (D_00594BE4 >= 0) {
            stat = SNDDRV_GetStat(D_00594BE4);
            if (stat != 0 && stat != 4) {
                return;
            }
            D_00594BE4 = -1;
        }
        if (D_00594BE8 >= 0) {
            stat = SNDDRV_GetStat(D_00594BE8);
            if (stat != 0 && stat != 4) {
                return;
            }
            D_00594BE8 = -1;
        }
        for (i = 0; i < scene->lightCount; i++) {
            if (D_00594400[i] >= 0) {
                B3D_DelLight(D_00594400[i]);
                D_00594400[i] = -1;
            }
        }
        if (scene->unk10 > 0) {
            for (i = 0; i < 2; i++) {
                B3D_DelLight(D_00594498[i]);
            }
        }
        FMAP_CameraMode(0);
        light = B3D_GetLight(0);
        light->unkA |= 1;
        light = B3D_GetLight(1);
        light->unkA |= 1;
        FMAP_TaskSleepOff();
        SYS_DelTask(D_00594300);
        D_00594300 = NULL;
        D_00594304 = 1;
        D_005777D0 = 0;
        return;
    }
    if ((u16)work->unk1C <= 0xFFFE) {
        work->unk1C++;
    }
}

/* from ovl/fmap/work/port/func_00519408.c */
/* Runs the scene's sound commands due on the current frame: stops, starts, pauses or fades the sounds they name. */
void func_00519408(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneCommand *cmd;
    s32 mode;
    s8 stop;

    for (; work->unk1E < (s16)scene->commandCount; work->command++, work->unk1E++) {
        cmd = work->command;
        if ((u16)work->unk1C != cmd->frame) {
            return;
        }
        mode = func_0051A700(cmd->type);
        if (mode == 0) {
            if (cmd->code == D_00594BE8) {
                D_00594BE8 = -1;
            } else if (cmd->code == *(s32 *)0x01FFF878 || cmd->code == *(s32 *)0x01FFF87C) {
            } else if (cmd->code == D_00594BE4) {
                D_00594BE4 = -1;
            } else {
                for (;;) {
                }
            }
            if (SNDDRV_StopSound(cmd->code) < 0) {
                for (;;) {
                }
            }
        } else if (mode == 1) {
            if (cmd->code == D_00594BE8) {
                if (SNDDRVN_StreamPause(D_00594BE8, 0) < 0) {
                    for (;;) {
                    }
                }
            } else {
                if (SNDDRV_StartSound(cmd->code) < 0) {
                    for (;;) {
                    }
                }
                if (cmd->type == 1) {
                    D_00594BE4 = cmd->code;
                } else {
                    *(s32 *)0x01FFF878 = cmd->code;
                }
            }
        } else if (mode == 2) {
            SNDDRV_StreamFade(cmd->code, cmd->unkA, cmd->unk6, cmd->unk8, 0);
            if (cmd->type == 2) {
                D_00594BE4 = cmd->code;
            } else {
                *(s32 *)0x01FFF878 = cmd->code;
            }
        } else if (mode == 3) {
            stop = 0;
            if (cmd->type == 4) {
                stop = 1;
            }
            SNDDRV_StreamFade(cmd->code, cmd->unkA, cmd->unk6, cmd->unk8, stop);
            if (cmd->type == 3 && cmd->code != *(s32 *)0x01FFF878 && cmd->code != *(s32 *)0x01FFF87C) {
                for (;;) {
                }
            }
        } else {
            for (;;) {
            }
        }
    }
}

/* from ovl/fmap/work/port/func_005196B0.c */
/* Runs the scene's remaining sound commands at scene end (stops, starts or fades the sounds they name); returns 0 if a sound could not be started. */
s32 func_005196B0(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneCommand *cmd;
    s32 mode;

    for (; work->unk1E < (s16)scene->commandCount; work->command++, work->unk1E++) {
        cmd = work->command;
        mode = func_0051A700(cmd->type);
        if (mode == 0) {
            if (cmd->code == *(s32 *)0x01FFF878 || cmd->code == *(s32 *)0x01FFF87C) {
                SNDDRV_EndSound(cmd->code);
            } else if (cmd->code == D_00594BE4) {
                SNDDRV_EndSound(cmd->code);
                D_00594BE4 = -1;
            } else if (cmd->code == D_00594BE8) {
                SNDDRV_EndSound(cmd->code);
                D_00594BE8 = -1;
            }
        } else if (mode == 1) {
            if (cmd->type == 5) {
                if (SNDDRV_StartSound(cmd->code) < 0) {
                    return 0;
                }
                *(s32 *)0x01FFF878 = cmd->code;
            }
        } else if (mode == 2) {
            if (cmd->type == 6) {
                SNDDRV_StreamFade(cmd->code, 0, cmd->unk6, cmd->unk8, 0);
                *(s32 *)0x01FFF878 = cmd->code;
            }
        } else if (mode == 3) {
            if (cmd->type == 7) {
                SNDDRV_StreamFade(cmd->code, 0, cmd->unk6, cmd->unk8, 0);
            } else if (cmd->code == *(s32 *)0x01FFF878) {
                SNDDRV_EndSound(cmd->code);
            } else if (cmd->code == D_00594BE4) {
                SNDDRV_EndSound(cmd->code);
                D_00594BE4 = -1;
            } else if (cmd->code == D_00594BE8) {
                SNDDRV_EndSound(cmd->code);
                D_00594BE8 = -1;
            }
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/func_00519890.c */
/* Runs the scene's sound commands due at the current frame: stop, start, set the volume or fade each named sound. */
void func_00519890(EvtScene *scene, EvtSceneWork *work)
{
    s16 fade[3];
    s16 *src;
    EvtSceneSound *snd;
    s32 size;
    s16 vol;

    if (work->unk1F >= scene->soundCount) {
        return;
    }
    do {
        snd = work->unk4;
        if ((u16)work->unk1C != snd->frame) {
            return;
        }
        if (snd->flags & 4) {
            vol = *(s16 *)(snd + 1);
            size = 2;
        } else if (snd->flags & 8) {
            src = (s16 *)(snd + 1);
            fade[0] = src[0];
            fade[1] = src[1];
            fade[2] = src[2];
            size = 6;
        } else {
            size = 2;
        }
        if ((s16)snd->flags == 0) {
            if (SNDDRV_StopSound(snd->id) < 0) {
                for (;;) {
                }
            }
        }
        if (snd->flags & 2) {
            if (SNDDRV_StartSound(snd->id) < 0) {
                for (;;) {
                }
            }
            SNDDRV_SetVolume(snd->id, 0x7F);
        }
        if (snd->flags & 4) {
            SNDDRV_SetVolume(snd->id, vol);
        }
        if (snd->flags & 8) {
            SNDDRV_StreamFade(snd->id, fade[2], fade[0], fade[1], 0);
        }
        work->unk4 = (u8 *)work->unk4 + (size + 6);
        work->unk1F++;
    } while (work->unk1F < scene->soundCount);
}

/* from ovl/fmap/work/port/func_00519A40.c */
/* At scene end, stops every remaining plain sound command's sound that is still playing. */
void func_00519A40(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneSound *snd;
    s32 size;

    if (work->unk1F >= scene->soundCount) {
        return;
    }
    do {
        snd = work->unk4;
        size = (snd->flags & 8) ? 6 : 2;
        if (snd->flags == 0 && SNDDRV_GetStat(snd->id) == 2) {
            SNDDRV_StopSound(snd->id);
        }
        work->unk4 = (u8 *)work->unk4 + (size + 6);
        work->unk1F++;
    } while (work->unk1F < scene->soundCount);
}

/* from ovl/fmap/work/port/func_00519B10.c */
/* Shows the scene message that starts at the current frame and removes the ones that end at it. */
void func_00519B10(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneMessage *msg;
    s32 shown;

    shown = 0;
    while (work->unk20 < scene->messageCount) {
        msg = work->unk8;
        if ((u16)work->unk1C == msg->start && !shown) {
            EVMF_SetCharMsg(-1, msg->msg, 0, 0);
            shown = 1;
            continue;
        }
        if ((u16)work->unk1C != msg->end) {
            break;
        }
        EVMF_DelMsg(msg->handle);
        work->unk8 = (EvtSceneMessage *)work->unk8 + 1;
        work->unk20++;
    }
}

/* from ovl/fmap/work/port/func_00519BC0.c */
/* Starts or stops the screen effects scheduled for the current frame; a started fade effect (11..19) is stored in *fade. */
void func_00519BC0(EvtScene *scene, EvtSceneWork *work, s32 *fade)
{
    s32 id;

    while (work->unk21 < D_00594BA0) {
        if ((u16)work->unk1C != D_00594A60[work->unk21].frame) {
            return;
        }
        id = D_00594A60[work->unk21].id;
        if (id >= 100) {
            ESEF_ScreenEffectStop(id - 101);
        } else {
            id--;
            ESEF_ScreenEffectStart(id);
            if ((u32)(id - 11) < 9) {
                *fade = id;
            }
        }
        work->unk21++;
    }
}

/* from ovl/fmap/work/port/func_00519CB0.c */
/* Applies the scene's first scheduled screen effect of kind 0..4 (searches the sorted effect list until one is found). */
void func_00519CB0(EvtScene *scene)
{
    s32 i;
    s32 id;

    for (i = 0; ; i++) {
        id = D_00594A60[i].id;
        if (id < 100) {
            id--;
            if ((u32)id < 5) {
                func_0051A758(id);
                break;
            }
        }
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519D08);

/* from ovl/fmap/work/port/func_00519DB8.c */
/* Swaps between the scene's own lights and the two default lights during the light-switch periods that start or end at the current frame. */
void func_00519DB8(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneLightSwitch *sw;
    B3dLightSlot *light;
    s32 state;
    s32 i;

    state = 0;
    while (work->unk22 < scene->unk10) {
        sw = work->unk10;
        if ((u16)work->unk1C == sw->start && state == 0) {
            for (i = 0; i < 5; i++) {
                if (D_00594400[i] >= 0) {
                    light = B3D_GetLight(D_00594400[i]);
                    light->unkA = (u16)light->unkA & 0xFFFE;
                }
            }
            for (i = 0; i < 2; i++) {
                if (D_00594498[i] >= 0) {
                    light = B3D_GetLight(D_00594498[i]);
                    light->unkA |= 7;
                }
            }
            state = 1;
            continue;
        }
        if ((u16)work->unk1C != sw->end) {
            break;
        }
        for (i = 0; i < 2; i++) {
            if (D_00594498[i] >= 0) {
                light = B3D_GetLight(D_00594498[i]);
                light->unkA = (u16)light->unkA & 0xFFFE;
            }
        }
        for (i = 0; i < 5; i++) {
            if (D_00594400[i] >= 0) {
                light = B3D_GetLight(D_00594400[i]);
                light->unkA |= 7;
            }
        }
        state = 2;
        work->unk10 = (EvtSceneLightSwitch *)work->unk10 + 1;
        work->unk22++;
    }
}

/* from ovl/fmap/work/port/func_00519F50.c */
/* Starts the light colour fades scheduled for the current frame, each in a free fade slot (colours kept in 1/100 steps). */
void func_00519F50(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneLightFade *fade;
    s32 found;
    s32 i;
    s32 j;
    s32 k;
    s16 *step;
    u8 *target;
    s16 *color;

    if (work->unk23 >= scene->lightFadeCount) {
        return;
    }
    do {
        fade = work->unk14;
        if ((u16)work->unk1C != fade->frame) {
            return;
        }
        found = 0;
        for (i = 0; i < 5; i++) {
            if (D_00594420[i] < 0) {
                j = 0;
                while (fade->light != (s8)D_00594418[j]) {
                    j++;
                }
                D_00594420[i] = D_00594400[j];
                k = i * 3;
                step = &((s16 *)D_00594428)[k];
                step[0] = (fade->to.x - fade->from.x) * 100 / fade->duration;
                step[1] = (fade->to.y - fade->from.y) * 100 / fade->duration;
                step[2] = (fade->to.z - fade->from.z) * 100 / fade->duration;
                D_00594448[i] = fade->duration - 1;
                D_00594458[i] = 1;
                target = &((u8 *)D_00594468)[k];
                target[0] = fade->to.x;
                target[1] = fade->to.y;
                target[2] = fade->to.z;
                color = &((s16 *)D_00594478)[k];
                color[0] = fade->from.x * 100;
                color[1] = fade->from.y * 100;
                color[2] = fade->from.z * 100;
                found = 1;
                break;
            }
        }
        if (!found) {
            for (;;) {
            }
        }
        work->unk14 = (EvtSceneLightFade *)work->unk14 + 1;
        work->unk23++;
    } while (work->unk23 < scene->lightFadeCount);
}

/* from ovl/fmap/work/port/func_0051A1C8.c */
/* Starts the next camera field-of-view interpolation key of the event scene when its frame is reached. */
void func_0051A1C8(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneFovKey *key;
    f32 start;
    f32 end;
    u16 length;

    if (work->unk24 < scene->fovKeyCount) {
        key = (EvtSceneFovKey *)work->unk18;
        if ((u16)work->unk1C == key->frame) {
            if (D_00594BB2 != 0) {
                for (;;) {
                }
            }
            start = key->start;
            end = key->end;
            length = key->length;
            D_00594BB0 = length;
            D_00594BA8 = start;
            D_00594BAC = end;
            D_00594BB2 = 1;
            D_00594BA4 = (end - start) * 100.0f / (f32)D_00594BB0;
            work->unk18 = (EvtSceneFovKey *)work->unk18 + 1;
            work->unk24++;
        }
    }
}

/* from ovl/fmap/work/port/func_0051A290.c */
/* Per-frame event scene update: syncs effect frames, animation time of models/particles/camera, the field-of-view interpolation and the light colour fades. */
void func_0051A290(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneB3dCamera *camera;
    EvtSceneModel *model;
    EvtSceneParticle *particle;
    EvtSceneB3dLight *light;
    f32 time;
    s32 i;
    s32 j;
    s32 r;
    s32 g;
    s32 b;
    u16 *cur;

    for (i = 0; i < D_005943F8; i++) {
        MEFFECT_EffectGetWork(D_005943A8[i])->unk2 = work->unk1C;
    }
    for (i = 0; i < D_00594BE0; i++) {
        MEFFECT_EffectGetWork(D_00594BB8[i])->unk6 = work->unk1C;
    }

    time = (f32)((u16)work->unk1C * SYS_GetVsyncVal()) / 60.0f;
    camera = (EvtSceneB3dCamera *)B3D_GetCamera(3);
    camera->unk2C = time;
    if (D_00594BB2 != 0) {
        if (--D_00594BB0 == 0) {
            D_00594BB2 = 0;
        }
        D_00594BA8 += D_00594BA4 / 100.0f;
        B3D_AngleToViewWindow(&camera->viewX, &camera->viewY, D_00594BA8, 4.0f / 3.0f);
    }

    for (i = 0; i < D_00594388; i++) {
        model = (EvtSceneModel *)B3D_GetModel(D_00594310[i]);
        if (model->anime >= 0 && (model->unkE & 2)) {
            model->unk34 = time;
        }
    }
    for (i = 0; i < D_005943A4; i++) {
        particle = (EvtSceneParticle *)B3D_GetParticle(D_00594390[i]);
        if (particle->anime >= 0) {
            particle->unk28 = time;
        }
    }

    for (i = 0; i < 5; i++) {
        if (D_00594420[i] == -1) {
            continue;
        }
        light = (EvtSceneB3dLight *)B3D_GetLight(D_00594420[i]);
        j = i * 3;
        if (D_00594458[i] != 0) {
            cur = &((u16 *)D_00594478)[j];
            light->r = cur[0] / 100;
            light->g = cur[1] / 100;
            light->b = cur[2] / 100;
            D_00594458[i] = 0;
        } else if (D_00594448[i] == 0) {
            r = j;
            g = j + 1;
            b = j + 2;
            light->r = ((u8 *)D_00594468)[r];
            light->g = ((u8 *)D_00594468)[g];
            light->b = ((u8 *)D_00594468)[b];
            D_00594420[i] = -1;
        } else {
            r = j;
            g = j + 1;
            b = j + 2;
            ((u16 *)D_00594478)[r] += ((u16 *)D_00594428)[r];
            ((u16 *)D_00594478)[g] += ((u16 *)D_00594428)[g];
            ((u16 *)D_00594478)[b] += ((u16 *)D_00594428)[b];
            light->r = ((u16 *)D_00594478)[r] / 100;
            light->g = ((u16 *)D_00594478)[g] / 100;
            light->b = ((u16 *)D_00594478)[b] / 100;
            D_00594448[i]--;
        }
    }
}

/* from ovl/fmap/work/port/func_0051A650.c */
/* Light update callback: copies the world matrix of the model node the light is attached to into the light's matrix. */
void func_0051A650(s32 handle)
{
    B3dAlignedMatrix ltm;
    EvtSceneB3dLight *light;

    light = (EvtSceneB3dLight *)B3D_GetLight((s8)handle);
    B3D_ModelGetLTM(light->unk20, light->unk24, &ltm);
    light->matrix->pos = ltm.m.pos;
    light->matrix->right = ltm.m.right;
    light->matrix->up = ltm.m.up;
    light->matrix->at = ltm.m.at;
}

/* from ovl/fmap/work/port/func_0051A700.c */
/* Maps an event scene command type to its group (0-3), or -1 for an unknown type. */
s32 func_0051A700(s16 type)
{
    switch (type) {
    case 0:
        return 0;
    case 1:
    case 5:
        return 1;
    case 2:
    case 6:
        return 2;
    case 3:
    case 4:
    case 7:
        return 3;
    default:
        return -1;
    }
}

/* from ovl/fmap/work/port/func_0051A758.c */
/* Sets the screen fade colour of the event camera (black, white or red) for fade mode `mode`. */
void func_0051A758(s32 mode)
{
    EvtSceneB3dCamera *camera;

    if (mode < 0) {
        return;
    }
    camera = (EvtSceneB3dCamera *)B3D_GetCamera(3);
    switch (mode) {
    case 0:
    case 2:
    case 11:
    case 13:
        camera->fadeR = 0;
        camera->fadeG = 0;
        camera->fadeB = 0;
        break;
    case 1:
    case 3:
    case 12:
    case 14:
        camera->fadeR = 0xFF;
        camera->fadeG = 0xFF;
        camera->fadeB = 0xFF;
        break;
    case 4:
    case 15:
        camera->fadeR = 0xFF;
        break;
    }
}

/* from ovl/fmap/work/port/func_0051A7D8.c */
/* Registers sound `code`, pauses its stream and starts it; returns 1 when everything succeeded. */
s32 func_0051A7D8(s32 code)
{
    u16 id;

    id = code;
    if (SNDDRV_RegistSndData_SYS(id) < 0) {
        return 0;
    }
    if (SNDDRVN_StreamPause(id, 1) < 0) {
        return 0;
    }
    if (SNDDRV_StartSound(id) < 0) {
        return 0;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0051A830.c */
/* Event scene pause: START pauses sounds, particles, effects and screen effects and shows the pause panel; while paused, triangle skips the scene and circle resumes it. */
void func_0051A830(EvtScene *scene, EvtSceneWork *work)
{
    s32 i;
    s32 camera;
    B3dParticle *particle;

    if ((u16)work->unk1C < 30) {
        return;
    }
    if (scene->unk8 - 30 < (u16)work->unk1C) {
        return;
    }
    if (work->unk27 != 0) {
        return;
    }
    if (D_005777D0 == 0) {
        if (!(sys_padTrig[0] & 0x800)) {
            return;
        }
        if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
            SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 1);
        }
        if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
            SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 1);
        }
        if (D_00594BE4 >= 0) {
            SNDDRVN_StreamPause(D_00594BE4, 1);
        }
        if (D_00594BE8 >= 0) {
            SNDDRVN_StreamPause(D_00594BE8, 1);
        }
        for (i = 0; i < D_005943A4; i++) {
            particle = B3D_GetParticle(D_00594390[i]);
            particle->unkA = (u16)particle->unkA & ~0x10;
        }
        for (i = 0; i < D_005943F8; i++) {
            MEFFECT_EffectGetWork(D_005943A8[i])->unk0 = 2;
        }
        for (i = 0; i < 19; i++) {
            if (ESEF_ScreenEffectQuery(i) != 0) {
                ESEF_ScreenEffectPause(i, 1);
            }
        }
        CPT_PauseOnEffectModelAnime();
        D_005777D0 = 1;
        func_0051ADF0();
    } else if (D_005777D0 == 1) {
        if (sys_padTrig[0] & 0x10) {
            if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 0);
            }
            if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 0);
            }
            if (D_00594BE4 >= 0) {
                SNDDRVN_StreamPause(D_00594BE4, 0);
            }
            if (D_00594BE8 >= 0) {
                SNDDRVN_StreamPause(D_00594BE8, 0);
                SNDDRV_SetVolume(D_00594BE8, 0);
            }
            func_00519D08(scene, work);
            if (func_005196B0(scene, work) != 0) {
                work->unk26 = 4;
            } else {
                work->unk26 = 3;
            }
            for (i = 0; i < D_005943A4; i++) {
                particle = B3D_GetParticle(D_00594390[i]);
                particle->unkA = (u16)particle->unkA & ~0x10;
            }
            CPT_PauseOffEffectModelAnime();
            func_00519A40(scene, work);
            work->unk1C = scene->unk8;
            D_005777D0 = 2;
        } else if (sys_padTrig[0] & 0x20) {
            if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 0);
            }
            if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 0);
            }
            if (D_00594BE4 >= 0) {
                SNDDRVN_StreamPause(D_00594BE4, 0);
            }
            if (D_00594BE8 >= 0) {
                SNDDRVN_StreamPause(D_00594BE8, 0);
            }
            for (i = 0; i < D_005943A4; i++) {
                particle = B3D_GetParticle(D_00594390[i]);
                particle->unkA |= 0x10;
            }
            for (i = 0; i < D_005943F8; i++) {
                MEFFECT_EffectGetWork(D_005943A8[i])->unk0 = 1;
            }
            for (i = 0; i < 19; i++) {
                if (ESEF_ScreenEffectQuery(i) != 0) {
                    ESEF_ScreenEffectPause(i, 0);
                }
            }
            CPT_PauseOffEffectModelAnime();
            func_0051AEB8();
            D_005777D0 = 0;
            return;
        }
        FSF_SetDispArea(0xD4, 0xC8, 0xC6, 0x2C, 0);
        FSF_SetFont(0);
        FSF_FlagOn(0x400);
        FSF_SetPriority(0xFE);
        camera = FSF_ChangeCamera(0x17);
        FSF_Print("\202\157\202\140\202\164\202\162\202\144\n"); /* "PAUSE" (full-width) */
        FSF_ChangeCamera(camera);
        FSF_SetFont(1);
        FSF_SetDispArea(0xB8, 0xF0, 0xC6, 0x2C, 0);
        FSF_FlagOn(0x400);
        FSF_SetPriority(0xFE);
        camera = FSF_ChangeCamera(0x17);
        FSF_Print("<CL=$5ed991>\201\242</CL> button\201\106SKIP\n"); /* triangle: SKIP */
        FSF_Print("<CL=$E02020>\201\233</CL> button\201\106CONTINUE\n"); /* circle: CONTINUE */
        FSF_ChangeCamera(camera);
    }
}

/* from ovl/fmap/work/port/func_0051ADF0.c */
/* Sets up and links the translucent black full-screen 2D prim (0x6BE) shown behind the event scene's pause text. */
void func_0051ADF0(void)
{
    B3d2DDrawPrim *prim;

    prim = B3D_Get2DDrawPrim(0x6BE);
    if (prim == NULL) {
        PS2_SysError2("EvtScene:Handle Error\n");
    }
    prim->unkC = 0x17;
    prim->unk8 = 0xF81;
    prim->unkD = 1;
    prim->unkE = 0xF0;
    prim->unkF = 3;
    prim->color.r = 0;
    prim->color.g = 0;
    prim->color.b = 0;
    prim->color.a = 0xDC;
    prim->unk28 = -1;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x1C0;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = ourGlobals.zBufferNear;
    B3D_Link2DDrawPrim(0x6BE);
}

/* from ovl/fmap/work/port/func_0051AEB8.c */
/* Removes the event scene's pause screen overlay (2D prim 0x6BE) while the scene is paused. */
void func_0051AEB8(void)
{
    if (D_005777D0 != 0) {
        B3D_UnLink2DDrawPrim(0x6BE);
    }
}

/* from ovl/fmap/work/port/func_0051AEE0.c */
/* Builds a rotation matrix from a quaternion given as (w, x, y, z). */
void func_0051AEE0(f32 m[4][4], f32 q[4])
{
    f32 w;
    f32 x;
    f32 y;
    f32 z;

    w = q[0];
    x = q[1];
    y = q[2];
    z = q[3];
    m[0][0] = w * w + x * x - y * y - z * z;
    m[1][0] = 2.0f * (x * y + w * z);
    m[2][0] = 2.0f * (x * z - w * y);
    m[3][0] = 0.0f;
    m[0][1] = 2.0f * (x * y - w * z);
    m[1][1] = w * w - x * x + y * y - z * z;
    m[2][1] = 2.0f * (y * z + w * x);
    m[3][1] = 0.0f;
    m[0][2] = 2.0f * (x * z + w * y);
    m[1][2] = 2.0f * (y * z - w * x);
    m[2][2] = w * w - x * x - y * y + z * z;
    m[3][2] = 0.0f;
    m[0][3] = 0.0f;
    m[1][3] = 0.0f;
    m[2][3] = 0.0f;
    m[3][3] = 1.0f;
}

/* from ovl/fmap/work/port/func_0051AFB8.c */
/* Rotates the vector D_0058DB90 by the quaternion q (w, x, y, z) into out. */
void func_0051AFB8(f32 out[4], f32 q[4])
{
    f32 m[4][4];

    func_0051AEE0(m, q);
    sceVu0ApplyMatrix(out, m, D_0057EC10);
}

/* from ovl/fmap/work/port/func_0051AFF8.c */
/* Converts a quaternion (x, y, z, w) into Euler angles; each output pointer may be NULL. */
void func_0051AFF8(f32 *outX, f32 *outY, f32 *outZ, f32 qx, f32 qy, f32 qz, f32 qw)
{
    f32 sinA;
    f32 cosA;
    f32 sinB;
    f32 cosB;
    f32 sinC;
    f32 cosC;
    f32 asinA;
    f32 asinB;
    f32 asinC;
    f32 angleA;
    f32 angleB;
    f32 angleC;
    s32 quadrant;

    sinA = (qz * qw + qx * qy) * -2.0f;
    if (1.0 - sinA * sinA >= 0.0) {
        cosA = sqrt(1.0 - sinA * sinA);
    } else {
        cosA = 0.0f;
    }
    if (0.0 - cos(1.5707963) < cosA && cosA < cos(1.5707963)) {
        if (cosA >= 0.0f) {
            cosA = cos(1.5707963);
        } else {
            cosA = 0.0 - cos(1.5707963);
        }
    }

    sinB = 2.0f * (qy * qw - qx * qz) / cosA;
    cosB = (qx * qx - qy * qy - qz * qz + qw * qw) / cosA;
    sinC = 2.0f * (qy * qz - qx * qw) / cosA;
    cosC = (qx * qx - qy * qy + qz * qz - qw * qw) / cosA;

    if (sinA > 1.0f) {
        sinA = 1.0f;
    }
    if (sinA < -1.0f) {
        sinA = -1.0f;
    }
    if (cosA > 1.0f) {
        cosA = 1.0f;
    }
    if (cosA < -1.0f) {
        cosA = -1.0f;
    }
    if (sinB > 1.0f) {
        sinB = 1.0f;
    }
    if (sinB < -1.0f) {
        sinB = -1.0f;
    }
    if (cosB > 1.0f) {
        cosB = 1.0f;
    }
    if (cosB < -1.0f) {
        cosB = -1.0f;
    }
    if (sinC > 1.0f) {
        sinC = 1.0f;
    }
    if (sinC < -1.0f) {
        sinC = -1.0f;
    }
    if (cosC > 1.0f) {
        cosC = 1.0f;
    }
    if (cosC < -1.0f) {
        cosC = -1.0f;
    }

    asinA = asin(sinA);
    asinB = asin(sinB);
    asinC = asin(sinC);

    quadrant = 0;
    if (sinA < 0.0f) {
        quadrant = 1;
    }
    if (cosA < 0.0f) {
        quadrant |= 2;
    }
    switch (quadrant) {
    case 0:
        angleA = asinA;
        break;
    case 1:
        angleA = asinA;
        break;
    case 2:
        angleA = 3.1415927f - asinA;
        break;
    case 3:
        angleA = -3.1415927f - asinA;
        break;
    }

    quadrant = 0;
    if (sinB < 0.0f) {
        quadrant = 1;
    }
    if (cosB < 0.0f) {
        quadrant |= 2;
    }
    switch (quadrant) {
    case 0:
        angleB = asinB;
        break;
    case 1:
        angleB = asinB;
        break;
    case 2:
        angleB = 3.1415927f - asinB;
        break;
    case 3:
        angleB = -3.1415927f - asinB;
        break;
    }

    quadrant = 0;
    if (sinC < 0.0f) {
        quadrant = 1;
    }
    if (cosC < 0.0f) {
        quadrant |= 2;
    }
    switch (quadrant) {
    case 0:
        angleC = asinC;
        break;
    case 1:
        angleC = asinC;
        break;
    case 2:
        angleC = 3.1415927f - asinC;
        break;
    case 3:
        angleC = -3.1415927f - asinC;
        break;
    }

    if (outX != NULL) {
        *outX = -angleC;
    }
    if (outY != NULL) {
        *outY = angleB;
    }
    if (outZ != NULL) {
        *outZ = angleA;
    }
}

/* from ovl/fmap/work/port/func_0051B568.c */
/* Returns 1 when the two strings are equal, else 0. */
s32 func_0051B568(u8 *a, u8 *b)
{
    u8 c;

    do {
        c = *a++;
        if (c != *b) {
            return 0;
        }
        b++;
    } while (c != 0);
    return 1;
}

/* from ovl/fmap/work/port/FMAP_PlayerWorkGet.c */
/* Returns the field map player work. */
FmapPlayerWork *FMAP_PlayerWorkGet(void)
{
    return &FMAP_glb_player;
}

/* from ovl/fmap/work/port/FMAP_PlayerSet.c */
/* Places the player at a position (and optionally sets its number). */
void FMAP_PlayerSet(s16 no, f32 x, f32 y, f32 z)
{
    FmapPlayerWork *player = &FMAP_glb_player;

    player->pos[0] = x;
    player->pos[1] = y;
    player->pos[2] = z;
    player->pos[3] = 1.0f;
    player->unk6 = -1;
    if (no >= 0) {
        player->unk4 = no;
    }
    player->unk8 = -1;
}

/* from ovl/fmap/work/port/FMAP_ChengSet.c */
/* Applies a map change record to the player work and frees the old map's MS. */
void FMAP_ChengSet(FmapChengInfo *info)
{
    if (info->unk4 == -1) {
        FMAP_glb_player.pos[0] = info->pos[0];
        FMAP_glb_player.pos[1] = info->pos[1];
        FMAP_glb_player.pos[2] = info->pos[2];
        FMAP_glb_player.pos[3] = 1.0f;
        FMAP_glb_player.rot[0] = info->rot[0];
        FMAP_glb_player.rot[1] = info->rot[1];
        FMAP_glb_player.rot[2] = info->rot[2];
        FMAP_glb_player.rot[3] = 1.0f;
        FMAP_glb_player.unk6 = info->unk4;
    } else {
        FMAP_glb_player.unk6 = info->unk4;
    }
    if (info->unk2 >= 0) {
        FMAP_glb_player.unk4 = info->unk2;
    }
    FMAP_glb_player.unk8 = -1;
    FMAP_mapMsFree(info);
}

/* from ovl/fmap/work/port/FMAP_ChengGet.c */
/* Fills a map change record from the current player work. */
void FMAP_ChengGet(FmapChengInfo *info)
{
    info->unk2 = FMAP_glb_player.unk4;
    info->unk4 = -1;
    info->pos[0] = FMAP_glb_player.pos[0];
    info->pos[1] = FMAP_glb_player.pos[1];
    info->pos[2] = FMAP_glb_player.pos[2];
    info->rot[0] = FMAP_glb_player.rot[0];
    info->rot[1] = FMAP_glb_player.rot[1];
    info->rot[2] = FMAP_glb_player.rot[2];
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_PlayerMode);

/* from ovl/fmap/work/port/FMAP_TaskModeSet.c */
/* Sets mode bits in the field map task's state. */
void FMAP_TaskModeSet(s16 mode)
{
    if (FMAP_glb_task_info != NULL) {
        FMAP_glb_task_info->state[1] |= mode;
    }
}

/* from ovl/fmap/work/port/FMAP_TaskModeReset.c */
/* Clears mode bits in the field map task's state. */
void FMAP_TaskModeReset(s16 mode)
{
    if (FMAP_glb_task_info != NULL) {
        FMAP_glb_task_info->state[1] &= ~mode;
    }
}

/* from ovl/fmap/work/port/FMAP_TaskOpen.c */
/* Starts the field map task (once) and initialises its work and globals; returns the task status. */
s32 FMAP_TaskOpen(void)
{
    Task *task;
    FmapTaskWork *work;
    s16 i;

    if (FMAP_glb_task_info == NULL) {
        for (i = 0; i < 6; i++) {
            FMAP_glb_customMsReload[i] = 0;
            FMAP_glb_customMsModel[i].unk0 = 0;
            FMAP_glb_customMsEye[i] = -1;
        }
        task = SYS_RgstTask(func_0052D2C8, sizeof(FmapTaskWork), 0x18);
        if (task == NULL) {
            return 0;
        }
        work = (FmapTaskWork *)task->state;
        work->state = 1;
        work->flags = 0;
        work->unk6 = 1;
        work->unk8 = 0;
        work->unkC = 0;
        work->unk10 = 0;
        work->unk68 = 0;
        work->unk18 = 0;
        work->unk1C = -1;
        work->unk6C = 0;
        work->unk70 = 10.0f;
        work->unk74 = 0;
        work->unk78 = 0;
        work->unk7C = 0;
        work->unk80 = 0;
        work->unk84 = 0;
        work->unk88 = 0;
        work->unkF5 = 0;
        work->unkF6 = -1;
        work->unk104 = -1;
        for (i = 0; i < 4; i++) {
            work->unk40[i] = -1;
        }
        for (i = 0; i < 3; i++) {
            work->unk5C[i] = -1;
        }
        for (i = 0; i < 1; i++) {
            work->camera[i] = -1;
        }
        for (i = 0; i < 1; i++) {
            work->unk58[i] = -1;
        }
        FMAP_glb_encount.unkC = -1;
        FMAP_glb_encount.unk1B = -1;
        FMAP_glb_encount.unkE = -1;
        FMAP_glb_encount.unk1A = 1;
        for (i = 0; i < 5; i++) {
            FMAP_glb_encount.unk2[i] = 0xFFFF;
            FMAP_glb_encount.unk10[i] = -1;
        }
        FMAP_glb_task_info = task;
        func_0052F810(0x80000, 0x80);
        for (i = 0; i < 10; i++) {
            work->unkA2[i] = 0;
            work->unkB6[i] = 0;
        }
        for (i = 0; i < 10; i++) {
            work->unkCA[i] = -2;
            work->unkDE[i] = -1;
        }
        for (i = 0; i < 24; i++) {
            FMAP_get_faceHandl[i] = 0;
        }
        func_00534968();
    }
    return FMAP_TaskStatusChk();
}

/* from ovl/fmap/work/port/FMAP_TaskClose.c */
/* Requests the field map task to close and returns its status. */
s32 FMAP_TaskClose(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        switch (work->state) {
        case 9:
            work->state = 10;
            break;
        case 10:
        case 11:
        case 12:
            break;
        default:
            work->flags |= 4;
            break;
        }
    }
    return FMAP_TaskStatusChk();
}

/* from ovl/fmap/work/port/FMAP_TaskReset.c */
/* Releases the field map resources and deletes its task at once. */
void FMAP_TaskReset(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        func_0052B968(0);
        func_005308A8();
        func_0052EC30();
        func_0052F9B8(work->unk6);
        func_0052F8B0();
        work->state = 0xFF;
        SYS_DelTask(FMAP_glb_task_info);
        FMAP_glb_task_info = NULL;
    }
}

/* from ovl/fmap/work/port/FMAP_TaskStatusChk.c */
/* Returns the field map task status: 0 none, 1 starting up, 2 running, 3 suspended. */
s32 FMAP_TaskStatusChk(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        switch (work->state) {
        case 1 ... 7:
            return 1;
        default:
            if (work->flags & 1) {
                return 3;
            }
            return 2;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/FMAP_TaskSuspend.c */
/* Suspends the field map task and returns its status. */
s32 FMAP_TaskSuspend(void)
{
    if (FMAP_glb_task_info != NULL) {
        ((FmapTaskWork *)FMAP_glb_task_info->state)->flags |= 1;
    }
    return FMAP_TaskStatusChk();
}

/* from ovl/fmap/work/port/FMAP_TaskSleep.c */
/* Removes the fade task and its resources. */
void FMAP_TaskSleep(void)
{
    FMAP_TaskStatusChk();
}

/* from ovl/fmap/work/port/FMAP_TaskWakeup.c */
/* Resumes a suspended field map task and returns its status. */
s32 FMAP_TaskWakeup(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        if (work->flags & 1) {
            work->flags &= ~1;
        }
    }
    return FMAP_TaskStatusChk();
}

/* from ovl/fmap/work/port/FMAP_TaskDispOff.c */
/* Hides the field map: camera, effects, and remembers the saved display settings. */
void FMAP_TaskDispOff(void)
{
    FmapTaskWork *work;
    s16 i;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        ((B3dCamera *)B3D_GetCamera(work->camera[0]))->unk11 = -1;
        FMAP_effect_DispOff();
        for (i = 0; i < 6; i++) {
            work->unk10C[i] = GLB_DATA->unkB89[i];
        }
        work->flags |= 8;
    }
}

/* from ovl/fmap/work/port/FMAP_TaskDispOn.c */
/* Shows the field map again: camera and effects. */
void FMAP_TaskDispOn(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        ((B3dCamera *)B3D_GetCamera(work->camera[0]))->unk11 = work->unk58[D_0057EBC0];
        FMAP_effect_DispOn();
        work->flags &= ~8;
    }
}

/* from ovl/fmap/work/port/FMAP_CameraMode.c */
/* Sets the field camera mode and restarts its movement. */
void FMAP_CameraMode(s32 mode)
{
    FMAP_glb_camera.mode = mode;
    FMAP_glb_camera.moved = 0;
}

/* from ovl/fmap/work/port/FMAP_CameraAngle.c */
/* Sets the field camera distance, angle and speed with the default field of view. */
void FMAP_CameraAngle(s16 dist, s16 angle, s16 speed)
{
    FMAP_CameraAngle2(dist, angle, speed, 10);
}

/* from ovl/fmap/work/port/FMAP_CameraAngle2.c */
/* Sets the field camera distance, angle, speed (percent) and field of view; negative values keep the old setting. */
void FMAP_CameraAngle2(s16 dist, s16 angle, s16 speed, s16 fov)
{
    f32 fovf;

    if (dist >= 0) {
        FMAP_glb_camera.dist = dist;
    }
    if (angle >= 0) {
        FMAP_glb_camera.angle = angle;
        FMAP_glb_camera.moved = 0;
    }
    if (speed > 0) {
        FMAP_glb_camera.speed = 1.0f / (speed / 100.0f);
    }
    fovf = fov;
    FMAP_glb_camera.fov = fovf / 100.0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MsReload);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051C0C0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkMsReloadIsEnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MsFree);

/* from ovl/fmap/work/port/FMAP_TaskPad.c */
/* Returns the pad value the field map task works with (0 while the task is not running). */
s32 FMAP_TaskPad(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info == NULL) {
        return 0;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    return work->unkC;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskTrg);

/* from ovl/fmap/work/port/FMAP_TaskInit.c */
/* Clears the info window task pointer. */
void FMAP_TaskInit(void)
{
    FMAP_glb_task_info = NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_Encount);

/* from ovl/fmap/work/port/FMAP_EncountTeam.c */
/* Finds the encounter area the player stands in and copies enemy team `teamNo` from it; returns 1 if found. */
s32 FMAP_EncountTeam(s16 teamNo, FmapEncountTeam *team)
{
    FmapTaskWork *work;
    FmapEncArea *area;
    u16 *src;
    s32 handle;
    s16 zokusei;
    s16 i;
    u8 *data;

    zokusei = FMAP_GetTikeiZokusei(FMAP_glb_player.pos);
    if (zokusei < 0) {
        zokusei = 1;
    }
    if (zokusei != -1) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        if (func_0052FD00(work->unk68)) {
            return 0;
        }
        handle = FMAP_maddress(work->unk68)->unk90;
        while (!func_0052FD00(handle)) {
            area = func_0052FCC0(handle);
            if (area->tag == 0x434E45 &&
                FMAP_glb_player.pos[1] <= area->yMax && area->yMin <= FMAP_glb_player.pos[1] &&
                area->x <= FMAP_glb_player.pos[0] && FMAP_glb_player.pos[0] < area->x + area->width &&
                area->z <= FMAP_glb_player.pos[2] && FMAP_glb_player.pos[2] < area->z + area->depth) {
                /* skip the area's variable-size tables (2-byte aligned) to its team list */
                data = (u8 *)(((((u32)area + area->unk38 * area->unk3A * 0x18 + 0x6D) & ~1) + area->unk1A * 0x14 + 1) & ~1);
                team->unk0 = func_0051F248(zokusei);
                src = (u16 *)(data + 2);
                for (i = 0; i < 5; i++) {
                    team->unk2[i] = src[teamNo * 6 + i];
                }
                team->unkC = 0;
                return 1;
            }
            handle = func_0052FD08(handle);
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_EncountChk);

/* from ovl/fmap/work/port/FMAP_EncountHendou.c */
/* Sets the encounter rate modifiers in the game data (count 0 restores the defaults). */
void FMAP_EncountHendou(s16 arg0, s16 arg1, s16 count, s16 flags)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work != NULL) {
        work->unk74 = 0;
    }
    if (count == 0) {
        GLB_DATA->unk22D20 = 0;
        GLB_DATA->unk22D1E = 100;
        GLB_DATA->unk22D1C = 0;
        GLB_DATA->unk22D1A = 100;
    } else {
        GLB_DATA->unk22D1E = arg0;
        GLB_DATA->unk22D1A = arg1;
        GLB_DATA->unk22D1C = count;
        GLB_DATA->unk22D20 = flags & 0x7F;
    }
}

/* from ovl/fmap/work/port/FMAP_EncountRitsu.c */
/* Returns the field map's current encounter rate (0 without a field map work). */
f32 FMAP_EncountRitsu(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work == NULL) {
        return 0.0f;
    }
    return work->unk88;
}

/* from ovl/fmap/work/port/func_0051C898.c */
/* Returns a random number in [0, range). */
s32 func_0051C898(s32 range)
{
    if (range <= 0x100) {
        return ((RND_Godo0() >> 8) * range) >> 24;
    }
    return (s32)((RND_Godo0() >> 16) * range) >> 16;
}

/* from ovl/fmap/work/port/func_0051C8F0.c */
/* Turns on the slot operation guide display. */
void func_0051C8F0(void)
{
    D_006463B2 = 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051C900);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051C940);

/* from ovl/fmap/work/port/func_0051D4A8.c */
/* Returns 1 when the party's best level reaches the strongest pending enemy's level plus the signed 7-bit level offset at 0x01FFFD20. */
s32 func_0051D4A8(void)
{
    s16 enemyLevel;
    s32 partyLevel;
    s32 level;
    s16 i;
    s32 offset;

    if (*(s16 *)0x01FFFD1C <= 0 || (*(u8 *)0x01FFFD20 & 0x7F) == 0) {
        return 0;
    }
    enemyLevel = 0;
    for (i = 0; i < 5; i++) {
        if (FMAP_glb_encount.unk10[i] != -1) {
            if (enemyLevel < (s8)enemyCharaLevel[GLB_DATA->unk12FB0[FMAP_glb_encount.unk10[i]].unk4]) {
                enemyLevel = (s8)enemyCharaLevel[GLB_DATA->unk12FB0[FMAP_glb_encount.unk10[i]].unk4];
            }
        }
    }
    partyLevel = 0;
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
            level = GLB_DATA->unk1880[GLB_DATA->unkB90[i].unk0].unkE;
            if (partyLevel < level) {
                partyLevel = level;
            }
        }
    }
    offset = *(u8 *)0x01FFFD20 & 0x7F;
    if ((s8)offset & 0x40) {
        offset |= ~0x7F;
    }
    return partyLevel >= enemyLevel + offset;
}

/* from ovl/fmap/work/port/func_0051D5D8.c */
/* Returns 1 when a circle of obj's radius at (x, y, z) touches another active solid object of the current map. */
s32 func_0051D5D8(void *selfObj, f32 x, f32 y, f32 z)
{
    FmapNpcEntry *self = selfObj;
    FmapTaskWork *work;
    FmapMapData *map;
    FmapNpcBlock *block;
    FmapNpcEntry *obj;
    s32 handle;
    s16 i;
    f32 radius;
    f32 tolerance;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 objY;

    if (self != NULL) {
        switch (self->type) {
        case 0:
        case 1:
        case 2:
            radius = self->unkC;
            break;
        }
    } else {
        radius = 0.0f;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68)) {
        return 0;
    }
    map = FMAP_maddress(work->unk68);
    for (handle = map->unk88; !func_0052FD00(handle); handle = func_0052FD08(handle)) {
        block = func_0052FCC0(handle);
        if (!func_0052DF10(block->cond)) {
            continue;
        }
        obj = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (obj->type) {
            case 0:
            case 1:
                if (func_0052DF10(&obj->cond) && (self == NULL || obj != self) && obj->unkC > 0.0) {
                    objY = obj->pos[1];
                    tolerance = 5.0f;
                    if (map->type == 1) {
                        tolerance = 1.0f;
                    }
                    if (!(objY < y - tolerance) && !(y + tolerance < objY)) {
                        dx = obj->pos[0] + obj->ofs[0] - x;
                        dz = obj->pos[2] + obj->ofs[2] - z;
                        dist = obj->unkC + radius;
                        if (dx * dx + dz * dz <= dist * dist) {
                            return 1;
                        }
                    }
                }
                break;
            case 2:
                break;
            }
            switch (obj->type) {
            case 0:
            case 1:
            case 2:
                obj = (FmapNpcEntry *)((u8 *)obj + 0xAC);
                break;
            case 3:
                obj = (FmapNpcEntry *)((u8 *)obj + 8);
                break;
            }
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_0051D818.c */
/* Returns the height of the face's plane (plane: a*x + b*y + c*z + d = 0) at the x/z of pos. */
f32 func_0051D818(f32 *pos, FmapHitFace *face)
{
    return (-face->plane[0] * pos[0] - face->plane[2] * pos[2] - face->plane[3]) / face->plane[1];
}

/* from ovl/fmap/work/port/func_0051D850.c */
/* Returns 1 when the x/z of pos lies inside the face's triangle (on the inner side of all three edges). */
s32 func_0051D850(f32 *pos, FmapHitFace *face)
{
    FmapHitTri *tri = (FmapHitTri *)face;
    f32 x = pos[0];
    f32 z = pos[2];
    s16 i;
    s16 next;

    next = 1;
    for (i = 0; i < 3; i++) {
        if (-(tri->vtx[next].z - tri->vtx[i].z) * (x - tri->vtx[i].x)
            + (tri->vtx[next].x - tri->vtx[i].x) * (z - tri->vtx[i].z) > 0.0) {
            return 0;
        }
        if (++next >= 3) {
            next = 0;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0051D948.c */
/* Finds the ground height under a position from the map's collision polygons; returns whether ground was found. */
s32 func_0051D948(f32 *in, void *obj, f32 *outY, u8 flags)
{
    f32 pos[3];
    FmapMapData *map;
    FmapHitBlock *block;
    FmapHitFace *face;
    s32 handle;
    s32 i;
    s32 found;
    s32 result;
    s16 ix;
    s16 iz;
    f32 h;
    f32 best;
    FmapTaskWork *work;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    pos[0] = in[0];
    pos[1] = in[1];
    pos[2] = in[2];
    if (map->type == 0) {
        while (D_0061EC20 < pos[0]) {
            pos[0] -= D_0061EC20;
        }
        while (pos[0] < 0.0) {
            pos[0] += D_0061EC20;
        }
        while (pos[2] > D_0061EC24) {
            pos[2] -= D_0061EC24;
        }
        while (pos[2] < 0.0) {
            pos[2] += D_0061EC24;
        }
    }
    if (outY != NULL) {
        *outY = pos[1];
    }
    result = 0;
    best = -999999.0f;
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68) == 0) {
        if (flags & 2) {
            found = 1;
            handle = FMAP_maddress(work->unk68)->hitList;
            ix = pos[0];
            iz = pos[2];
            for (; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
                block = func_0052FCC0(handle);
                if (func_0052DF10(block->cond) == 0) continue;
                if (pos[0] < block->x || block->x + block->w < pos[0]) continue;
                if (pos[2] < block->z || block->z + block->d < pos[2]) continue;
                if (block->yMax < pos[1] || pos[1] < block->yMin) continue;
                for (i = 0; i < block->faceNum; i++) {
                    face = &block->face[i];
                    if (face->kind == 0) {
                        switch (face->type) {
                        case 1:
                            if (ix >= face->xMin && ix <= face->xMax && iz >= face->zMin && iz <= face->zMax
                                && func_0051D850(pos, face)) {
                                h = func_0051D818(pos, face);
                                if (h - pos[1] <= 2.0 && best < h) {
                                    best = h;
                                }
                            }
                            break;
                        case 2:
                            if (ix >= face->xMin && ix <= face->xMax && iz >= face->zMin && iz <= face->zMax
                                && func_0051D850(pos, face)) {
                                h = func_0051D818(pos, face);
                                if (h - pos[1] <= 2.0 && h - pos[1] >= -2.0 && !(h - pos[1] < best)) {
                                    found = 0;
                                }
                            }
                            break;
                        }
                        if (!found) break;
                    }
                }
                if (!found) break;
            }
            if (found && best != -999999.0f) {
                result = 1;
            }
        }
        if (flags & 4) {
            found = 1;
            work = (FmapTaskWork *)FMAP_glb_task_info->state;
            handle = FMAP_maddress(work->unk68)->hitList;
            ix = pos[0];
            iz = pos[2];
            for (; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
                block = func_0052FCC0(handle);
                if (func_0052DF10(block->cond) == 0) continue;
                if (pos[0] < block->x || block->x + block->w < pos[0]) continue;
                if (pos[2] < block->z || block->z + block->d < pos[2]) continue;
                if (block->yMax < pos[1] || pos[1] < block->yMin) continue;
                for (i = 0; i < block->faceNum; i++) {
                    face = &block->face[i];
                    if (face->kind == 2) {
                        switch (face->type) {
                        case 1:
                            if (ix >= face->xMin && ix <= face->xMax && iz >= face->zMin && iz <= face->zMax
                                && func_0051D850(pos, face)) {
                                h = func_0051D818(pos, face);
                                if (best < h) {
                                    best = h;
                                }
                            }
                            break;
                        case 2:
                            if (ix >= face->xMin && ix <= face->xMax && iz >= face->zMin && iz <= face->zMax
                                && func_0051D850(pos, face)) {
                                func_0051D818(pos, face);
                                found = 0;
                            }
                            break;
                        }
                        if (!found) break;
                    }
                }
                if (!found) break;
            }
            if (found && best != -999999.0f) {
                result = 1;
            }
        }
        if (flags & 8) {
            work = (FmapTaskWork *)FMAP_glb_task_info->state;
            handle = FMAP_maddress(work->unk68)->hitList;
            ix = pos[0];
            iz = pos[2];
            for (; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
                block = func_0052FCC0(handle);
                if (func_0052DF10(block->cond) == 0) continue;
                if (pos[0] < block->x || block->x + block->w < pos[0]) continue;
                if (pos[2] < block->z || block->z + block->d < pos[2]) continue;
                if (block->yMax < pos[1] || pos[1] < block->yMin) continue;
                for (i = 0; i < block->faceNum; i++) {
                    face = &block->face[i];
                    if (face->kind == 1 && ix >= face->xMin && ix <= face->xMax && iz >= face->zMin
                        && iz <= face->zMax && func_0051D850(pos, face)) {
                        h = func_0051D818(pos, face);
                        if (best < h) {
                            best = h;
                        }
                    }
                }
            }
            if (best != -999999.0f) {
                result = 1;
            }
        }
        if ((flags & 0xE) == 0) {
            result = 1;
            work = (FmapTaskWork *)FMAP_glb_task_info->state;
            handle = FMAP_maddress(work->unk68)->hitList;
            ix = pos[0];
            iz = pos[2];
            for (; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
                block = func_0052FCC0(handle);
                if (func_0052DF10(block->cond) == 0) continue;
                if (pos[0] < block->x || block->x + block->w < pos[0]) continue;
                if (pos[2] < block->z || block->z + block->d < pos[2]) continue;
                if (block->yMax < pos[1] || pos[1] < block->yMin) continue;
                for (i = 0; i < block->faceNum; i++) {
                    face = &block->face[i];
                    if (face->type == 1 && ix >= face->xMin && ix <= face->xMax && iz >= face->zMin
                        && iz <= face->zMax && func_0051D850(pos, face)) {
                        h = func_0051D818(pos, face);
                        if (h - pos[1] <= 2.0 && best < h) {
                            best = h;
                        }
                    }
                }
            }
        }
    }
    if (best == -999999.0f) {
        best = pos[1];
    }
    if (flags & 1) {
        if (func_0051D5D8(obj, pos[0], best, pos[2])) {
            result = 0;
        }
    }
    if (outY != NULL) {
        *outY = best;
    }
    return result;
}

/* from ovl/fmap/work/port/func_0051E490.c */
/* Moves a position against the map collision with mode 0 (wrapper of func_005227E8). */
s32 func_0051E490(f32 *pos, void *obj, f32 *move, f32 *out, u8 flags)
{
    return func_0051E4B0(pos, obj, move, out, flags, 0);
}

/* from ovl/fmap/work/port/func_0051E4B0.c */
/* Moves pos by move against the map's ground; when blocked, finds the last free point and slides sideways (out = result, returns 1 when blocked). */
s32 func_0051E4B0(f32 *out, f32 *move, f32 *pos, void *obj, u8 flags, s8 retry)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapMapData *map;
    s16 lo[2];
    s16 hi[2];
    s16 state[2];
    f32 sideY[2];
    f32 mid[4];
    f32 ok[4];
    f32 ng[4];
    f32 center[4];
    f32 rot[4][4];
    f32 y;
    s16 i;
    s16 k;
    s16 angle;

    map = FMAP_maddress(work->unk68);
    if ((flags & 1) && retry == 0 && func_0051D5D8(obj, pos[0], pos[1], pos[2])) {
        flags &= 0xFE;
    }
    ng[0] = pos[0] + move[0];
    ng[1] = pos[1] + move[1];
    ng[2] = pos[2] + move[2];
    ng[3] = 1.0f;
    if (func_0051D948(ng, obj, &y, flags)) {
        out[0] = ng[0];
        out[1] = y;
        out[2] = ng[2];
        out[3] = 1.0f;
        if (map->type == 0) {
            while (D_0061EC20 < out[0]) {
                out[0] -= D_0061EC20;
            }
            while (out[0] < 0.0) {
                out[0] += D_0061EC20;
            }
            while (D_0061EC24 < out[2]) {
                out[2] -= D_0061EC24;
            }
            while (out[2] < 0.0) {
                out[2] += D_0061EC24;
            }
        }
        return 0;
    }

    ok[0] = pos[0];
    ok[1] = pos[1];
    ok[2] = pos[2];
    ok[3] = 1.0f;
    for (i = 0; i < 4; i++) {
        mid[0] = (ok[0] + ng[0]) * 0.5f;
        mid[1] = (ok[1] + ng[1]) * 0.5f;
        mid[2] = (ok[2] + ng[2]) * 0.5f;
        mid[3] = 1.0f;
        if (func_0051D948(mid, obj, &y, flags)) {
            ok[0] = mid[0];
            ok[1] = mid[1];
            ok[2] = mid[2];
            ok[3] = 1.0f;
        } else {
            ng[0] = mid[0];
            ng[1] = mid[1];
            ng[2] = mid[2];
            ng[3] = 1.0f;
        }
    }

    ng[0] = (pos[0] + move[0] - ok[0]) * 0.5f;
    ng[1] = (pos[1] + move[1] - ok[1]) * 0.5f;
    ng[2] = (pos[2] + move[2] - ok[2]) * 0.5f;
    ng[3] = 1.0f;
    {
        register f32 endX __asm__("$f9");
        register f32 endY __asm__("$f10");
        endX = ((pos[0] + move[0]) * 0.9f);
        endY = ((pos[1] + move[1]) * 0.9f);
        center[0] = (endX + (ok[0] * 1.1f)) * 0.5f;
        center[1] = (endY + (ok[1] * 1.1f)) * 0.5f;
        center[2] = (((pos[2] + move[2]) * 0.9f) + (ok[2] * 1.1f)) * 0.5f;
    }
    center[3] = 1.0f;
    lo[0] = lo[1] = 0;
    hi[0] = hi[1] = 15;
    state[0] = state[1] = 0;
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 2; k++) {
            if (state[k] == 2) {
                continue;
            }
            angle = (lo[k] + hi[k]) / 2;
            sceVu0UnitMatrix(rot);
            if (k == 0) {
                rot[2][0] = proj_matrix[angle][1];
                rot[0][0] = proj_matrix[angle][0];
                rot[2][2] = proj_matrix[angle][0];
                rot[0][2] = -proj_matrix[angle][1];
            } else {
                rot[0][2] = proj_matrix[angle][1];
                rot[0][0] = proj_matrix[angle][0];
                rot[2][2] = proj_matrix[angle][0];
                rot[2][0] = -proj_matrix[angle][1];
            }
            sceVu0ApplyMatrix(mid, rot, ng);
            sceVu0AddVector(mid, mid, center);
            if (func_0051D948(mid, obj, &y, flags)) {
                state[k] = 1;
                hi[k] = angle;
                sideY[k] = y;
            } else {
                lo[k] = angle;
            }
        }
        if (state[0] == 1 && state[1] == 1) {
            state[1] = 0;
            state[0] = 0;
        } else {
            if (state[0] == 1) {
                state[1] = 2;
            }
            if (state[1] == 1) {
                state[0] = 2;
            }
        }
    }

    if (state[0] == 1) {
        sceVu0UnitMatrix(rot);
        rot[2][0] = proj_matrix[hi[0]][1];
        rot[0][0] = proj_matrix[hi[0]][0];
rot[2][2] = proj_matrix[hi[0]][0];
        rot[0][2] = -proj_matrix[hi[0]][1];
        sceVu0ApplyMatrix(mid, rot, ng);
        sceVu0AddVector(ok, mid, center);
        ok[1] = sideY[0];
        ok[3] = 1.0f;
    } else if (state[1] == 1) {
        sceVu0UnitMatrix(rot);
        rot[0][2] = proj_matrix[hi[1]][1];
        rot[0][0] = proj_matrix[hi[1]][0];
rot[2][2] = proj_matrix[hi[1]][0];
        rot[2][0] = -proj_matrix[hi[1]][1];
        sceVu0ApplyMatrix(mid, rot, ng);
        sceVu0AddVector(ok, mid, center);
        ok[1] = sideY[1];
        ok[3] = 1.0f;
    } else {
        ok[3] = 1.0f;
    }

    if (retry == 1 && ok[0] == pos[0] && ok[1] == pos[1] && ok[2] == pos[2]) {
        ng[0] = move[0] * 0.5f;
        ng[1] = move[1] * 0.5f;
        ng[2] = move[2] * 0.5f;
        return func_0051E4B0(out, move, pos, obj, 0, 0);
    }
    out[0] = ok[0];
    out[1] = ok[1];
    out[2] = ok[2];
    out[3] = ok[3];
    if (map->type == 0) {
        while (D_0061EC20 < out[0]) {
            out[0] -= D_0061EC20;
        }
        while (out[0] < 0.0) {
            out[0] += D_0061EC20;
        }
        while (D_0061EC24 < out[2]) {
            out[2] -= D_0061EC24;
        }
        while (out[2] < 0.0) {
            out[2] += D_0061EC24;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_GetTikeiZokusei.c */
/* Returns the attribute of the highest hit face under pos (at most 2 above it), 0xFFFF when none. */
u16 FMAP_GetTikeiZokusei(f32 *pos)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapHitBlock *block;
    FmapHitFace *face;
    s32 handle;
    s32 i;
    s16 ix;
    s16 iz;
    f32 height;
    f32 best;
    u16 zokusei;

    if (func_0052FD00(work->unk68)) {
        return 0;
    }
    best = -999999.0f;
    zokusei = 0xFFFF;
    handle = FMAP_maddress(work->unk68)->hitList;
    ix = (s32)pos[0];
    iz = (s32)pos[2];
    for (; !func_0052FD00(handle); handle = func_0052FD08(handle)) {
        block = func_0052FCC0(handle);
        if (func_0052DF10(block->cond) == 0) {
            continue;
        }
        if (block->x > pos[0] || block->x + block->w < pos[0]) {
            continue;
        }
        if (block->z > pos[2] || block->z + block->d < pos[2]) {
            continue;
        }
        if (block->yMax < pos[1] || pos[1] < block->yMin) {
            continue;
        }
        for (i = 0; i < block->faceNum; i++) {
            face = &block->face[i];
            if (face->type != 1) {
                continue;
            }
            if (ix < face->xMin || face->xMax < ix || iz < face->zMin || face->zMax < iz) {
                continue;
            }
            if (func_0051D850(pos, face) == 0) {
                continue;
            }
            height = func_0051D818(pos, face);
            if (height - pos[1] <= 2.0 && best < height) {
                zokusei = face->zokusei;
                best = height;
            }
        }
    }
    return zokusei;
}

/* from ovl/fmap/work/port/func_0051EFB8.c */
/* Returns the highest floor face under pos (at most 2 above it) and its height, NULL when none. */
FmapHitFace *func_0051EFB8(f32 *pos, f32 *outHeight)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapHitBlock *block;
    FmapHitFace *face;
    s32 handle;
    s32 i;
    s16 ix;
    s16 iz;
    f32 height;
    f32 best;
    FmapHitFace *found;

    if (func_0052FD00(work->unk68)) {
        return NULL;
    }
    best = -999999.0f;
    found = NULL;
    handle = FMAP_maddress(work->unk68)->hitList;
    ix = (s32)pos[0];
    iz = (s32)pos[2];
    for (; !func_0052FD00(handle); handle = func_0052FD08(handle)) {
        block = func_0052FCC0(handle);
        if (func_0052DF10(block->cond) == 0) {
            continue;
        }
        if (block->x > pos[0] || block->x + block->w < pos[0]) {
            continue;
        }
        if (block->z > pos[2] || block->z + block->d < pos[2]) {
            continue;
        }
        if (block->yMax < pos[1] || pos[1] < block->yMin) {
            continue;
        }
        for (i = 0; i < block->faceNum; i++) {
            face = &block->face[i];
            if (face->kind != 0) {
                continue;
            }
            if (face->type != 1) {
                continue;
            }
            if (ix < face->xMin || face->xMax < ix || iz < face->zMin || face->zMax < iz) {
                continue;
            }
            if (func_0051D850(pos, face) == 0) {
                continue;
            }
            height = func_0051D818(pos, face);
            if (height - pos[1] <= 2.0 && best < height) {
                found = face;
                best = height;
            }
        }
    }
    if (outHeight != NULL) {
        *outHeight = best;
    }
    return found;
}

/* from ovl/fmap/work/port/func_0051F248.c */
/* Maps a terrain attribute to its terrain kind (table for the first 12, attribute - 4 otherwise). */
u16 func_0051F248(u8 zokusei)
{
    if (zokusei >= 12) {
        return zokusei - 4;
    }
    return D_0057EC20[zokusei];
}

/* from ovl/fmap/work/port/FMAP_GetPlayerTikei.c */
/* Returns the terrain kind under the player (attribute 1 when none was found). */
u16 FMAP_GetPlayerTikei(void)
{
    s16 zokusei = FMAP_GetTikeiZokusei(FMAP_glb_player.pos);

    if (zokusei < 0) {
        zokusei = 1;
    }
    return func_0051F248(zokusei);
}

/* from ovl/fmap/work/port/FMAP_GetPlayerIriguchiPosition.c */
/* Looks up the entrance with the given id in the current map and returns its position (1 = found). */
s32 FMAP_GetPlayerIriguchiPosition(s16 id, f32 *x, f32 *y, f32 *z)
{
    FmapMapData *map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    FmapMapObj *obj = (FmapMapObj *)(((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC);
    s16 i;

    for (i = 0; i < map->objNum; i++, obj++) {
        if (obj->id != id || (obj->flags & 2)) {
            continue;
        }
        if (x != NULL) {
            *x = obj->pos[0];
        }
        if (y != NULL) {
            *y = obj->pos[1];
        }
        if (z != NULL) {
            *z = obj->pos[2];
        }
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/FMAP_GetSavePointPosition.c */
/* Finds the save point of the current map and returns its position (1 = found). */
s32 FMAP_GetSavePointPosition(s16 id, f32 *x, f32 *y, f32 *z)
{
    FmapMapData *map;
    FmapPointBlock *block;
    FmapPoint *point;
    s32 handle;
    s16 i;
    s32 type;
    register s32 limit __asm__("$22") = 3;
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);

    for (handle = map->unk88; !func_0052FD00(handle); handle = func_0052FD08(handle)) {
        block = (FmapPointBlock *)func_0052FCC0(handle);
        func_0052DF10(block->cond);
        point = block->point;
        for (i = 0; i < block->pointNum; i++) {
            __asm__ ("" : : "r"(limit));
            type = point->type;
            if (type >= 0) {
                if (type < 3 && (u32)(point->id - 0xA8C) < 0x4E) {
                    *x = point->pos[0];
                    *y = point->pos[1];
                    *z = point->pos[2];
                    return 1;
                }
            }
        }
        {
            register s32 pointType = point->type;
            register s32 supported __asm__("$2");
            /* The retail loop repeats this type check before advancing the block handle. */
            __asm__ volatile (
                ".set push\n\t"
                ".set noreorder\n\t"
                "bgezl %1, 1f\n\t"
                "slti %0, %1, 3\n"
                "1:\n\t"
                ".set pop"
                : "=&r"(supported) : "r"(pointType));
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_0051F4E8.c */
/* Resets the field map task's pending entries and reads the special faces (kinds 4, 8, 0x20) under the player. */
void func_0051F4E8(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapHitBlock *block;
    FmapHitFace *face;
    s32 handle;
    s32 i;
    s16 ix;
    s16 iz;
    f32 height;
    s32 id4;
    s32 id20;
    s32 id8;
    s16 *last;

    work->unk1C = -1;
    work->unk18 = 0;
    for (i = 0; i < 1; i++) {
        work->unk40[i] = -1;
        work->unk40[i + 2] = -1;
    }
    for (i = 0; i < 4; i++) {
        work->unk48[i] = -1;
    }
    if (func_0052FD00(work->unk68)) {
        return;
    }
    id8 = -1;
    id20 = -1;
    id4 = -1;
    handle = FMAP_maddress(work->unk68)->hitList;
    ix = (s32)FMAP_glb_player.pos[0];
    iz = (s32)FMAP_glb_player.pos[2];
    for (; !func_0052FD00(handle); handle = func_0052FD08(handle)) {
        block = func_0052FCC0(handle);
        if (func_0052DF10(block->cond) == 0) {
            continue;
        }
        if (block->x > FMAP_glb_player.pos[0] || block->x + block->w < FMAP_glb_player.pos[0]) {
            continue;
        }
        if (block->z > FMAP_glb_player.pos[2] || block->z + block->d < FMAP_glb_player.pos[2]) {
            continue;
        }
        if (block->yMax < FMAP_glb_player.pos[1] || FMAP_glb_player.pos[1] < block->yMin) {
            continue;
        }
        for (i = 0; i < block->faceNum; i++) {
            face = &block->face[i];
            if (ix < face->xMin || face->xMax < ix || iz < face->zMin || face->zMax < iz) {
                continue;
            }
            if (func_0051D850(FMAP_glb_player.pos, face) == 0) {
                continue;
            }
            height = func_0051D818(FMAP_glb_player.pos, face);
            if (height - FMAP_glb_player.pos[1] > 2.0) {
                continue;
            }
            if (height - FMAP_glb_player.pos[1] < -2.0) {
                continue;
            }
            switch (face->type) {
            case 4:
                id4 = (s16)face->zokusei;
                break;
            case 0x20:
                id20 = (s16)face->zokusei;
                break;
            case 8:
                id8 = (s16)face->zokusei;
                break;
            case 0x10:
                break;
            }
        }
    }
    work->unk98 = id4;
    if (id20 != -1) {
        work->unk90 = id20;
        work->unk94 = FMAP_glb_player.rot[1];
    } else if (FMAP_ChkID(FMAP_glb_player.unk6) == 2) {
        work->unk90 = FMAP_glb_player.unk6;
        work->unk94 = FMAP_glb_player.rot[1];
    } else {
        work->unk90 = id20;
        work->unk94 = -4.0f;
    }
    work->unk8C = id8;
    last = work->unk9A;
    for (i = 0; i < 1; i++) {
        last[i] = -1;
    }
    last[1] = -1;
}

/* from ovl/fmap/work/port/func_0051F8C0.c */
/* Clears the field map task's pending entries (unk18/unk1C and the unk40/unk48 slots). */
void func_0051F8C0(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s32 i;

    work->unk1C = -1;
    work->unk18 = 0;
    for (i = 0; i < 1; i++) {
        work->unk40[i] = -1;
        work->unk40[i + 2] = -1;
    }
    for (i = 3; i >= 0; i--) {
        work->unk48[i] = -1;
    }
}

/* from ovl/fmap/work/port/func_0051F930.c */
/* Per-frame check of the hit faces under the player: map changes, gates, warps and area sounds. */
void func_0051F930(s16 mode)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapHitBlock *block;
    FmapHitFace *face;
    FmapMapSound *sound;
    FmapGatePoint *point;
    s32 handle;
    s32 busy;
    s32 talk;
    s32 i;
    s16 px;
    s16 pz;
    s16 event;
    s16 gate;
    s16 warp;
    s16 snd;
    f32 height;
    f32 best;
    f32 diff;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68) != 0) {
        return;
    }
    if (work->flags & 0x10) {
        return;
    }
    if (work->unk18 != 0) {
        return;
    }
    if (work->unk104 >= 0 && mode != 1) {
        if (work->unk104 <= 0) {
            work->unk18 |= 2;
            work->unk48[0] = 0x128D;
            return;
        }
        work->unk104--;
    }
    busy = func_00520288();
    talk = func_00520930();
    if (busy != 0) {
        return;
    }
    if (talk != 0) {
        return;
    }
    snd = -1;
    warp = -1;
    gate = -1;
    map = FMAP_maddress(work->unk68);
    best = -9999999.0f;
    /* the sound table follows the grid, the object table and the event table, each 4-aligned */
    sound = (FmapMapSound *)((((((((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC)
                                 + map->objNum * 0x20 + 3) & 0xFFFFFFFC)
                               + map->eventNum * sizeof(FmapMapEvent) + 3) & 0xFFFFFFFC));
    event = -1;
    handle = map->hitList;
    px = FMAP_glb_player.pos[0];
    pz = FMAP_glb_player.pos[2];
    for (; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
        block = func_0052FCC0(handle);
        if (func_0052DF10(block->cond) == 0) {
            continue;
        }
        if (block->x > FMAP_glb_player.pos[0] || block->x + block->w < FMAP_glb_player.pos[0]) {
            continue;
        }
        if (block->z > FMAP_glb_player.pos[2] || block->z + block->d < FMAP_glb_player.pos[2]) {
            continue;
        }
        if (block->yMax < FMAP_glb_player.pos[1] || FMAP_glb_player.pos[1] < block->yMin) {
            continue;
        }
        for (i = 0; i < block->faceNum; i++) {
            face = &block->face[i];
            if (px < face->xMin || face->xMax < px || pz < face->zMin || face->zMax < pz) {
                continue;
            }
            if (func_0051D850(FMAP_glb_player.pos, face) == 0) {
                continue;
            }
            height = func_0051D818(FMAP_glb_player.pos, face);
            if (height - FMAP_glb_player.pos[1] > 2.0 || height - FMAP_glb_player.pos[1] < -2.0) {
                continue;
            }
            switch (face->type) {
            case 4:
                if (best < height) {
                    best = height;
                    event = face->zokusei;
                }
                break;
            case 8:
                warp = face->zokusei;
                break;
            case 0x10:
                snd = face->zokusei;
                break;
            case 0x20:
                gate = face->zokusei;
                break;
            }
        }
    }

    if (event != -1) {
        if (work->unk98 != event) {
            work->unk98 = event;
            if (FMAP_ChkID(event) == 0xD) {
                work->unk18 = 8;
                work->unk40[2] = event;
            } else {
                work->unk18 = 2;
                work->unk48[0] = event;
            }
            return;
        }
    } else {
        work->unk98 = event;
    }

    if (gate != -1) {
        if (gate < 0xD7C) {
            if (gate >= 0xD7A) {
                /* elevator gate: start it once */
                if (work->unk90 != gate) {
                    FMAP_setNpcMoveAUTO(FMAP_getNpcData(-1, -1, 1));
                    work->unk90 = gate;
                    work->unk94 = -4.0f;
                    func_00520180(gate);
                    func_00526AF0(gate, 1);
                    work->flags |= 0x10;
                }
                goto check_warp;
            }
        }
        if (func_0051FF80(gate, (FmapChengInfo *)&work->unk1C) != 0) {
            point = func_00526080(map->unk88, gate, -1);
            if (point != NULL) {
                diff = func_00523BD8(FMAP_glb_player.rot[1], point->rotY);
                if (diff >= -3.141592653589793 && diff <= 3.141592653589793) {
                    goto check_warp;
                }
            }
            if (D_003C98C0 & 0x40) {
                return;
            }
            if (work->unk90 == gate) {
                return;
            }
            work->unk48[0] = gate;
            work->unk18 |= 2;
            return;
        }
    } else if (work->unk94 == -4.0f) {
        work->unk90 = gate;
    }

check_warp:
    if (warp != -1) {
        if (work->unk8C != warp && func_0051FF80(warp, (FmapChengInfo *)&work->unk1C) != 0) {
            work->unk48[0] = warp;
            work->unk18 |= 1;
            return;
        }
    } else {
        work->unk8C = warp;
    }

    if (work->unk8E != snd) {
        for (i = 0; i < map->soundNum; i++) {
            if (sound[i].id == snd) {
                func_005305E8(sound[i].soundNo + 0x43CB, 2);
            }
        }
        work->unk8E = snd;
    }
}

/* from ovl/fmap/work/port/func_0051FF80.c */
/* Fills a map change record from the current map's event entry with the given id; returns 1 if found. */
s32 func_0051FF80(s16 id, FmapChengInfo *info)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMapEvent *event;
    s32 i;
    s32 file;

    info->unk4 = info->unk2 = -1;
    if (id < 0) {
        return 0;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68) != 0) {
        return 0;
    }
    map = FMAP_maddress(work->unk68);
    /* the event table follows the grid and the object table, each 4-aligned */
    event = (FmapMapEvent *)((((((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC)
                               + map->objNum * 0x20 + 3) & 0xFFFFFFFC));
    for (i = 0; i < map->eventNum; i++) {
        if (event[i].id != id) {
            continue;
        }
        for (file = 0; file < 0x311; file++) {
            if (FMAP_glb_map2fileId[file] == event[i].fileNo + 0x43CB) {
                info->unk2 = file;
                break;
            }
        }
        info->unk20 = id;
        info->unk4 = event[i].unk6;
        if (event[i].flags & 1) {
            info->rot[0] = FMAP_glb_player.rot[0];
            info->rot[1] = FMAP_glb_player.rot[1];
            info->rot[2] = FMAP_glb_player.rot[2];
        } else if (event[i].flags & 4) { /* same as the default (kept: it shapes the code) */
            info->rot[0] = event[i].rot[0];
            info->rot[1] = event[i].rot[1];
            info->rot[2] = event[i].rot[2];
        } else {
            info->rot[0] = event[i].rot[0];
            info->rot[1] = event[i].rot[1];
            info->rot[2] = event[i].rot[2];
        }
        if (event[i].flags & 2) {
            info->pos[0] = FMAP_glb_player.pos[0];
            info->pos[1] = FMAP_glb_player.pos[1];
            info->pos[2] = FMAP_glb_player.pos[2];
        } else {
            info->pos[0] = event[i].pos[0];
            info->pos[1] = event[i].pos[1];
            info->pos[2] = event[i].pos[2];
        }
        if (info->unk2 < 2) {
            info->unk0 = 0;
        } else if (info->unk2 < 0xEB) {
            info->unk0 = 1;
        } else {
            info->unk0 = 2;
        }
        info->unk20 = id;
        info->unk22 = FMAP_glb_player.unk4;
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/func_00520180.c */
/* Starts every sound entry of the current map whose id equals the given one. */
void func_00520180(s16 id)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMapSound *sound;
    s32 i;

    if (id < 0) {
        return;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68) != 0) {
        return;
    }
    map = FMAP_maddress(work->unk68);
    /* the sound table follows the grid, the object table and the event table, each 4-aligned */
    sound = (FmapMapSound *)((((((((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC)
                                 + map->objNum * 0x20 + 3) & 0xFFFFFFFC)
                               + map->eventNum * sizeof(FmapMapEvent) + 3) & 0xFFFFFFFC));
    for (i = 0; i < map->soundNum; i++) {
        if (sound[i].id == id) {
            func_005305E8(sound[i].soundNo + 0x43CB, 2);
        }
    }
}

/* from ovl/fmap/work/port/func_00520288.c */
/* Finds the nearest NPC inside the player's 120-degree front cone and in reach, and stores its id as the talk target. */
s32 func_00520288(void)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    FmapNpcEntry *self;
    f32 left[4];
    f32 right[4];
    f32 rot[4][4];
    f32 nearDist[1];
    s16 nearId[1];
    f32 angle;
    f32 dx;
    f32 dz;
    f32 dy;
    f32 dist;
    f32 sideL;
    f32 sideR;
    f32 reach;
    f32 selfRadius;
    s32 handle;
    s16 count;
    s16 i;
    s16 j;
    s16 k;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68) != 0) {
        return 0;
    }
    if (!(work->unk10 & 0x40)) {
        return 0;
    }

    /* the two edges of the cone, 60 degrees to each side of the facing */
    angle = FMAP_glb_player.rot[1] - 1.0471975511965976 + 1.5707963267948966;
    while (angle < -3.141592653589793) {
        angle = angle + 6.283185307179586;
    }
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixY(rot, rot, angle);
    sceVu0ApplyMatrix(left, rot, D_005787F0);
    angle = FMAP_glb_player.rot[1] + 1.0471975511965976 + 1.5707963267948966;
    while (angle > 3.141592653589793) {
        angle = angle - 6.283185307179586;
    }
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixY(rot, rot, angle);
    sceVu0ApplyMatrix(right, rot, D_005787F0);

    map = FMAP_maddress(work->unk68);
    self = (FmapNpcEntry *)func_00525F38(map->unk88, -1, FMAP_glb_player.unk10, -1, -1);
    if (self != NULL) {
        switch (self->type) {
        case 0:
        case 1:
        case 2:
            selfRadius = self->unkC;
            break;
        }
    } else {
        selfRadius = 0.0f;
    }

    count = 0;
    for (handle = map->unk88; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
        block = (FmapNpcBlock *)func_0052FCC0(handle);
        if (func_0052DF10(block->cond) == 0) {
            continue;
        }
        npc = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
                if (func_0052DF10(&npc->cond) == 0) {
                    break;
                }
                if (FMAP_ChkID(npc->id) == 3 && FMAP_chkNpcAnimeIsEnd(npc) == 0) {
                    break;
                }
                if (self != NULL && npc == self) {
                    break;
                }
                dx = npc->pos[0] - FMAP_glb_player.pos[0];
                dz = npc->pos[2] - FMAP_glb_player.pos[2];
                dy = npc->pos[1] - FMAP_glb_player.pos[1];
                sideL = dx * left[0] + dz * left[2];
                sideR = dx * right[0] + dz * right[2];
                if (!(sideL > 0.0f) || !(sideR < 0.0f)) {
                    break;
                }
                if (map->type == 1) {
                    if (dy < -1.5 || dy > 1.5) {
                        break;
                    }
                } else {
                    if (dy < -5.0f || dy > 5.0f) {
                        break;
                    }
                }
                reach = npc->radius + selfRadius;
                dist = dx * dx + dz * dz;
                if (reach * reach < dist) {
                    break;
                }
                for (j = 0; j < count; j++) {
                    if (dist < nearDist[j]) {
                        break;
                    }
                }
                if (j < 1) {
                    /* make room at j (dead with a single slot, kept as the original wrote it) */
                    for (k = 0; k > j; k--) {
                        nearDist[k - 1] = nearDist[k];
                        nearId[k - 1] = nearId[k];
                    }
                    nearDist[j] = dist;
                    nearId[j] = npc->id;
                    if (count < 1) {
                        count++;
                    }
                }
                break;
            case 2:
            case 3:
                break;
            }
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                npc = (FmapNpcEntry *)((u8 *)npc + 0xAC);
                break;
            case 3:
                npc = (FmapNpcEntry *)((u8 *)npc + 8);
                break;
            }
        }
    }

    if (count > 0) {
        work->unk18 |= 4;
        for (i = 0; i < 1; i++) {
            if (work->unk40[i] == -1) {
                break;
            }
        }
        for (j = 0; j < count && i + j < 1; j++) {
            work->unk40[i + j] = nearId[j];
        }
        return 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00520930);

/* from ovl/fmap/work/port/FMAP_IventChk.c */
/* Copies the field map's pending event info into *info; returns whether an event is pending. */
s32 FMAP_IventChk(FmapIventInfo *info)
{
    FmapIventInfo *ivent = (FmapIventInfo *)(FMAP_glb_task_info->state + 0x18);

    *info = *ivent;
    return ivent->active != 0;
}

/* from ovl/fmap/work/port/FMAP_ChkID.c */
/* Returns the field map area group of a map id (-1 when the id is in no known range). */
s32 FMAP_ChkID(s16 id)
{
    if (id >= 1200 && id < 1239) {
        return 12;
    }
    if (id >= 740 && id < 742) {
        return 10;
    }
    if (id >= 314 && id < 744) {
        return 4;
    }
    if (id >= 1 && id < 750) {
        return 0;
    }
    if (id >= 1107 && id < 1180) {
        return 8;
    }
    if (id >= 750 && id < 1106) {
        return 1;
    }
    if (id >= 1300 && id < 1983) {
        return 5;
    }
    if (id >= 2000 && id < 2690) {
        return 3;
    }
    if (id >= 2800 && id < 3346) {
        return 2;
    }
    if (id >= 4753 && id < 4793) {
        return 6;
    }
    if (id >= 2700 && id < 2778) {
        return 9;
    }
    if (id >= 5000 && id < 11049) {
        return 7;
    }
    if (id >= 4793 && id < 4797) {
        return 11;
    }
    if (id >= 1250 && id < 1261) {
        return 13;
    }
    return -1;
}

/* from ovl/fmap/work/port/FMAP_getMapAreaNo.c */
/* Splits a map number into its field map number, area number and map kind using the area start table. */
void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind)
{
    s16 i;
    s16 no;
    s16 area;
    s16 type;

    for (i = 1; mapNo >= D_0057EC30[i]; i++) {
    }
    no = i;
    area = mapNo - D_0057EC30[no - 1] + 1;
    if (no < 3) {
        area = 1;
        type = 0;
    } else if (no < 17) {
        no -= 2;
        type = 1;
    } else {
        no -= 16;
        type = 2;
    }
    if (fmapNo != NULL) {
        *fmapNo = no;
    }
    if (areaNo != NULL) {
        *areaNo = area;
    }
    if (kind != NULL) {
        *kind = type;
    }
}

/* from ovl/fmap/work/port/FMAP_getFmapNo.c */
/* Inverse of FMAP_getMapAreaNo: builds the map number of an area of a field map of the given kind. */
s16 FMAP_getFmapNo(s16 fmapNo, s16 areaNo, s16 kind)
{
    s16 index = fmapNo - 1;
    s16 start;

    switch (kind) {
    case 0:
        start = D_0057EC30[index];
        areaNo = 1;
        break;
    case 1:
        start = D_0057EC30[index + 2];
        break;
    case 2:
        start = D_0057EC30[index + 16];
        break;
    }
    return start + areaNo - 1;
}

/* from ovl/fmap/work/port/func_005213C0.c */
/* Starts sound 0x10D unless it is already playing. */
void func_005213C0(void)
{
    switch (SNDDRV_GetStat(0x10D)) {
    case 0:
    case 3:
    case 4:
    case 5:
        SNDDRV_StartSound(0x10D);
        break;
    }
}

/* from ovl/fmap/work/port/func_00521408.c */
/* Stops sound 0x10D if it is playing. */
void func_00521408(void)
{
    switch (SNDDRV_GetStat(0x10D)) {
    case 0:
    case 3:
    case 4:
    case 5:
        break;
    default:
        SNDDRV_StopSound(0x10D);
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_IventOpenDoor.c */
/* Starts the opening animation and sound of door model `id` in the current map, then applies the map change `info`. */
s32 FMAP_IventOpenDoor(s16 id, FmapChengInfo *info)
{
    FmapMapData *map;
    u8 *mdl;
    s16 i;

    if ((u32)(id - 0xAF0) >= 0x222) {
        return 0;
    }
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        func_0052A4E8(mdl + 0x4C, id, 1, 4.0f, 0.0f);
    }
    for (i = 0; D_00578870[i].id != -1; i++) {
        if (D_00578870[i].id == id) {
            SNDDRV_StartSound(D_00578870[i].soundNo);
            break;
        }
    }
    if (D_00578870[i].id == -1) {
        switch (map->type) {
        case 1:
            switch (id) {
            case 0xB49:
            case 0xB4D:
                SNDDRV_StartSound(0x108);
                break;
            case 0xB4E:
            case 0xB4F:
            case 0xB50:
            case 0xB51:
                SNDDRV_StartSound(0x109);
                break;
            default:
                SNDDRV_StartSound(0x107);
                break;
            }
            break;
        case 0:
        case 2:
            SNDDRV_StartSound(0x108);
            break;
        }
    }
    if (info != NULL) {
        func_0051FF80(id, info);
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_IventCloseDoor.c */
/* Starts the closing animation and sound of door model `id` in the current map. */
s32 FMAP_IventCloseDoor(s16 id)
{
    FmapMapData *map;
    u8 *mdl;
    s16 i;

    if ((u32)(id - 0xAF0) >= 0x222) {
        return 0;
    }
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        func_0052A4E8(mdl + 0x4C, id, 1, -4.0f, 0.0f);
    }
    for (i = 0; D_00578870[i].id != -1; i++) {
        if (D_00578870[i].id == id) {
            SNDDRV_StartSound(D_00578870[i].soundNo);
            break;
        }
    }
    if (D_00578870[i].id == -1) {
        switch (map->type) {
        case 1:
            switch (id) {
            case 0xB49:
            case 0xB4D:
                SNDDRV_StartSound(0x108);
                break;
            case 0xB4E:
            case 0xB4F:
            case 0xB50:
            case 0xB51:
                SNDDRV_StartSound(0x109);
                break;
            default:
                SNDDRV_StartSound(0x107);
                break;
            }
            break;
        case 0:
        case 2:
            SNDDRV_StartSound(0x108);
            break;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_IventOpenDoor2.c */
/* Opens door model `id` of the current map at once (fast animation, no sound). */
s32 FMAP_IventOpenDoor2(s16 id)
{
    u8 *mdl;

    if ((u32)(id - 0xAF0) >= 0x222) {
        return 0;
    }
    mdl = FMAP_MdlSerch(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList, -1, id, -1);
    if (mdl != NULL) {
        func_0052A4E8(mdl + 0x4C, id, 1, 1000.0f, 0.0f);
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_IventOpenBox.c */
/* Starts the opening animation and sound of treasure box `id` of the current map; *state is set to -1. */
s32 FMAP_IventOpenBox(s16 id, s16 *state)
{
    s32 box;
    u16 no = id - 0x7D0;

    if (no >= 0x2B2) {
        return 0;
    }
    *state = -1;
    box = func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, id, -1, -1);
    if (box != 0) {
        func_0052A4E8((void *)(box + 0x54), id, 1, 1.0f, 0.0f);
        if (no < 0x9B) {
            SNDDRV_StartSound(0x134);
        } else {
            SNDDRV_StartSound(0x10A);
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_IventCloseBox.c */
/* Plays the opening animation of treasure box `id` of the current map backwards (closes it). */
s32 FMAP_IventCloseBox(s16 id)
{
    s32 box;

    if ((u32)(id - 0x7D0) >= 0x2B2) {
        return 0;
    }
    box = func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, id, -1, -1);
    if (box != 0) {
        func_0052A4E8((void *)(box + 0x54), id, 1, -1.0f, 0.0f);
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventMoveElevator);

/* from ovl/fmap/work/port/FMAP_IventStatElevator.c */
/* Returns 1 while an elevator ride started by FMAP_IventMoveElevator is running. */
s32 FMAP_IventStatElevator(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work->flags & 0x10) {
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/func_00521B90.c */
/* Clears the player's stick latch once the left stick is released or turned away from the latched direction. */
void func_00521B90(void)
{
    s16 x, y, len;
    s16 latchLen;
    s16 dirX, dirY;
    s16 padX, padY;

    if (FMAP_glb_player.stickLatch == 0) {
        return;
    }
    if (FMAP_glb_player.stickLatch == 1) {
        x = (f32)sys_padL3X[0];
        y = (f32)sys_padL3Y[0];
        len = sqrt((f32)(x * x) + (f32)(y * y)) + 1.0;
        latchLen = sqrt((f32)(FMAP_glb_player.stickX * FMAP_glb_player.stickX)
                        + (f32)(FMAP_glb_player.stickY * FMAP_glb_player.stickY)) + 1.0;
        dirX = (x << 7) / len;
        dirY = (y << 7) / len;
        if (dirX * (s16)((FMAP_glb_player.stickX << 7) / latchLen)
            + dirY * (s16)((FMAP_glb_player.stickY << 7) / latchLen) < 0x376C) {
            FMAP_glb_player.stickLatch = 0;
            return;
        }
    }
    padX = sys_padL3X[0];
    padY = sys_padL3Y[0];
    if (padX == 0 && padY == 0) {
        FMAP_glb_player.stickLatch = 0;
    }
}

/* from ovl/fmap/work/port/FMAP_getHoukouKeyVector.c */
/* Reads the movement direction from the analog stick (or the d-pad) into `out`, scaled by the speed it returns. */
f32 FMAP_getHoukouKeyVector(s32 unused, f32 out[4], f32 walkSpeed, f32 runSpeed, f32 maxSpeed)
{
    f32 vec[4];
    f32 speed;
    s16 stickX;
    s16 stickY;
    u16 buttons;

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[2] = 0.0f;
    vec[3] = 1.0f;
    stickX = D_003C9890;
    stickY = D_003C9898;
    if (stickX != 0 || stickY != 0) {
        f32 tilt = (sqrt((f32)(stickX * stickX + stickY * stickY)) - 52.3259f) / 75.6741f;

        speed = walkSpeed + (maxSpeed - walkSpeed) * tilt * 1.4285715f;
        if (maxSpeed < speed) {
            speed = runSpeed;
        }
        vec[0] = stickX;
        vec[1] = 0.0f;
        vec[2] = stickY;
        sceVu0Normalize(vec, vec);
    } else {
        buttons = D_003C98A8;
        if (buttons & 0x8000) {
            vec[0] = -1.0f;
        }
        if (buttons & 0x2000) {
            vec[0] += 1.0f;
        }
        if (buttons & 0x1000) {
            vec[2] -= 1.0f;
        }
        if (buttons & 0x4000) {
            vec[2] += 1.0f;
        }
        if (vec[0] == 0.0f && vec[2] == 0.0f) {
            return 0.0f;
        }
        sceVu0Normalize(vec, vec);
        speed = runSpeed;
        if (!(buttons & 0x80)) {
            speed = walkSpeed;
        }
    }
    vec[0] *= speed;
    vec[1] *= speed;
    vec[2] *= speed;
    if (out) {
        sceVu0CopyVector(out, vec);
    }
    return speed;
}

/* from ovl/fmap/work/port/func_00521FC8.c */
/* Builds a rotation matrix (yaw, then pitch) that turns the +Z axis toward `dir`; returns 0 for a zero vector. */
s32 func_00521FC8(f32 m[4][4], f32 dir[4])
{
    f32 v[4];
    f32 n[4];
    f32 pitch[4][4];
    f32 yaw[4][4];

    if (dir[0] == 0.0 && dir[1] == 0.0 && dir[2] == 0.0f) {
        return 0;
    }
    sceVu0CopyVector(v, dir);
    sceVu0UnitMatrix(yaw);
    sceVu0UnitMatrix(pitch);
    if (v[0] != 0.0 || v[2] != 0.0) {
        n[0] = v[0];
        n[1] = 0.0f;
        n[2] = v[2];
        n[3] = 1.0f;
        sceVu0Normalize(n, n);
        yaw[0][0] = n[2];
        yaw[0][2] = n[0];
        yaw[2][0] = -n[0];
        yaw[2][2] = n[2];
        sceVu0ApplyMatrix(v, yaw, v);
        yaw[2][0] = n[0];
        yaw[0][2] = -n[0];
    }
    if (v[2] != 0.0 || v[1] != 0.0) {
        n[0] = 0.0f;
        n[1] = v[1];
        n[2] = v[2];
        n[3] = 1.0f;
        sceVu0Normalize(n, n);
        pitch[1][1] = n[2];
        pitch[1][2] = -n[1];
        pitch[2][1] = n[1];
        pitch[2][2] = n[2];
    }
    sceVu0MulMatrix(m, yaw, pitch);
    return 1;
}

/* from ovl/fmap/work/port/func_005221B8.c */
/* Builds in `m` the rotation (yaw, then pitch) that turns the +Z axis toward `dir`; returns 0 for a zero vector. */
s32 func_005221B8(f32 m[4][4], f32 dir[4])
{
    f32 v[4];
    f32 n[4];
    f32 pitch[4][4];

    if (dir[0] == 0.0 && dir[1] == 0.0 && dir[2] == 0.0f) {
        return 0;
    }
    sceVu0CopyVector(v, dir);
    sceVu0UnitMatrix(m);
    if (v[0] != 0.0 || v[2] != 0.0) {
        n[0] = v[0];
        n[1] = 0.0f;
        n[2] = v[2];
        n[3] = 1.0f;
        sceVu0Normalize(n, n);
        m[0][0] = n[2];
        m[0][2] = n[0];
        m[2][0] = -n[0];
        m[2][2] = n[2];
        sceVu0ApplyMatrix(v, m, v);
        m[2][0] = n[0];
        m[0][2] = -n[0];
    }
    if (v[2] != 0.0 || v[1] != 0.0) {
        sceVu0UnitMatrix(pitch);
        n[0] = 0.0f;
        n[1] = v[1];
        n[2] = v[2];
        n[3] = 1.0f;
        sceVu0Normalize(n, n);
        pitch[1][1] = n[2];
        pitch[1][2] = -n[1];
        pitch[2][1] = n[1];
        pitch[2][2] = n[2];
        sceVu0MulMatrix(m, m, pitch);
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_MoveVectorCamera_calc.c */
/* Builds the camera's movement matrix from its horizontal view direction and latches the analog stick. */
void FMAP_MoveVectorCamera_calc(void)
{
    f32 dir[4];

    dir[0] = FMAP_glb_camera.unk20[0] - FMAP_glb_camera.unk30[0];
    dir[1] = 0.0f;
    dir[2] = FMAP_glb_camera.unk20[2] - FMAP_glb_camera.unk30[2];
    dir[3] = 1.0f;
    func_00521FC8(FMAP_glb_camera.moveMatrix, dir);
    FMAP_glb_player.stickX = D_003C9890;
    FMAP_glb_player.stickY = D_003C9898;
}

/* from ovl/fmap/work/port/FMAP_MoveVectorCamera.c */
/* Turns a stick/key vector into camera-relative space; returns 1 if the camera matrix was used. */
s32 FMAP_MoveVectorCamera(f32 dst[4], f32 src[4])
{
    s32 rotated;

    if (FMAP_glb_camera.moved) {
        sceVu0ApplyMatrix(dst, FMAP_glb_camera.moveMatrix, src);
        rotated = 1;
    } else {
        sceVu0CopyVector(dst, src);
        rotated = 0;
    }
    return rotated;
}

/* from ovl/fmap/work/port/func_00522458.c */
/* Advances the sway of map object `id` (0x2E4/0x2E5): eases the amplitude toward its target and returns the sine offset. */
f32 func_00522458(s16 id)
{
    s16 i = id - 0x2E4;

    D_0057ED98[i] += 1.0f;
    while (D_0057ED90[i] < D_0057ED98[i]) {
        D_0057ED98[i] -= D_0057ED90[i];
    }
    if (D_0057ED80[i] < D_0057ED88[i]) {
        D_0057ED80[i] = D_0057ED80[i] + 0.02;
        if (D_0057ED88[i] < D_0057ED80[i]) {
            D_0057ED80[i] = D_0057ED88[i];
        }
    }
    if (D_0057ED80[i] > D_0057ED88[i]) {
        D_0057ED80[i] = D_0057ED80[i] - 0.1;
        if (D_0057ED80[i] < D_0057ED88[i]) {
            D_0057ED80[i] = D_0057ED88[i];
        }
    }
    return (D_0057ED80[i] != 0.0) ? sinf(D_0057ED98[i] * 6.283185307179586 / D_0057ED90[i]) * D_0057ED80[i] : 0.0f;
}

/* from ovl/fmap/work/port/func_005226B0.c */
/* Sets the target sway amplitude of the swaying map object 0x2E4 or 0x2E5. */
void func_005226B0(s16 id)
{
    switch (id) {
    case 0x2E4:
        D_0057ED88[0] = 0.5f;
        break;
    case 0x2E5:
        D_0057ED88[1] = 1.0f;
        break;
    }
}

/* from ovl/fmap/work/port/func_005226F8.c */
/* Clears the target sway amplitude of swaying map object `id` (0x2E4 or 0x2E5). */
void func_005226F8(s16 id)
{
    D_0057ED88[(s16)(id - 0x2E4)] = 0.0f;
}

/* from ovl/fmap/work/port/func_00522720.c */
/* Per-frame player movement on the field map: walking with the stick, climbing/landing states and syncing the MS object. */
void func_00522720(s16 mode)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMsObj *obj;
    s16 msNo;
    f32 vec[4];
    f32 groundY;
    f32 oldX, oldY, oldZ;
    f32 speed;
    f32 len;
    f32 angle;
    f32 dx, dz;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work == NULL) {
        return;
    }
    map = FMAP_maddress(work->unk68);
    if (map == NULL) {
        return;
    }
    work->moveDistance = 0.0f;
    msNo = func_00533B28();
    obj = (FmapMsObj *)func_00525F38(map->unk88, -1, msNo, -1, -1);
    if (obj != NULL && (obj->flags & 0x20E)) {
        FMAP_glb_player.pos[0] = obj->pos[0];
        FMAP_glb_player.pos[1] = obj->pos[1];
        FMAP_glb_player.pos[2] = obj->pos[2];
        FMAP_glb_player.rot[0] = obj->rot[0];
        FMAP_glb_player.rot[1] = obj->rot[1];
        FMAP_glb_player.rot[2] = obj->rot[2];
        obj->flags &= ~0x200;
        return;
    }
    if (D_00578FAF & 2) {
        return;
    }

    switch ((s16)FMAP_glb_player.movementState) {
    case 1:
        if (func_0051D948(FMAP_glb_player.pos, obj, &groundY, 4) != 0) {
            if (FMAP_glb_player.pos[1] < groundY) {
                FMAP_glb_player.pos[1] += 1.0f;
                if (groundY < FMAP_glb_player.pos[1]) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            } else if (groundY < FMAP_glb_player.pos[1]) {
                FMAP_glb_player.pos[1] -= 1.0f;
                if (FMAP_glb_player.pos[1] < groundY) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            }
            if (FMAP_glb_player.pos[1] == groundY) {
                func_005226B0(msNo);
                FMAP_glb_player.movementState = 2;
            }
        }
        break;
    case 2:
        if (func_0051D948(FMAP_glb_player.pos, obj, &groundY, 4) != 0) {
            FMAP_glb_player.pos[1] = groundY;
        }
        func_005226B0(msNo);
        oldY = FMAP_glb_player.pos[1];
        oldX = FMAP_glb_player.pos[0];
        oldZ = FMAP_glb_player.pos[2];
        if (mode != 1) {
            __asm__ volatile ("" : : : "memory");
            if (msNo < 0x2E6) {
                if (msNo >= 0x2E4) {
                    speed = 2.9622855f;
                }
            }
            len = FMAP_getHoukouKeyVector(0, vec, 1.4811428f, speed, speed);
            if (len > 0.0) {
                if (FMAP_glb_player.stickLatch != 1) {
                    FMAP_MoveVectorCamera_calc();
                }
                FMAP_MoveVectorCamera(vec, vec);
                func_0051E490(FMAP_glb_player.pos, vec, FMAP_glb_player.pos, (f32 *)obj, 4);
                angle = func_00523AB0(D_005787F0, vec);
                FMAP_glb_player.rot[1] = func_00523CD8(FMAP_glb_player.rot[1], angle, len / speed * 0.25f * 3.141592653589793);
            }
            if (*(s8 *)&work->unkF5 != 0 && FMAP_glb_player.unk4 == 0) {
                dx = FMAP_glb_player.pos[0] - work->unkF8;
                dz = FMAP_glb_player.pos[2] - work->unkFC;
                if (work->unk100 * work->unk100 < dx * dx + dz * dz) {
                    FMAP_glb_player.pos[1] = oldY;
                    FMAP_glb_player.pos[0] = oldX;
                    FMAP_glb_player.pos[2] = oldZ;
                    work->unk48[0] = 0x1287;
                    work->unk18 |= 2;
                }
            }
        }
        oldX = FMAP_glb_player.pos[0] - oldX;
        oldZ = FMAP_glb_player.pos[2] - oldZ;
        work->moveDistance = sqrt(oldX * oldX + oldZ * oldZ);
        if (work->moveDistance < 0.001) {
            work->moveDistance = 0.0f;
        }
        if (sys_padTrig[0] & 0x40) {
            work->unk18 |= 4;
            switch (GLB_DATA->unkB8F & 0x7F) {
            case 2:
                work->unk40[0] = 0x12BB;
                break;
            case 1:
                work->unk48[0] = 0x12BC;
                break;
            }
        }
        if (sys_padTrig[0] & 0x20) {
            work->unk18 |= 4;
            if (func_0051D948(FMAP_glb_player.pos, obj, &groundY, 8) != 0) {
                work->unk40[0] = 0x12B9;
            } else {
                work->unk48[0] = 0x12BA;
            }
        }
        break;
    case 3:
        func_005226F8(msNo);
        FMAP_glb_player.rot[1] = func_00523CD8(FMAP_glb_player.rot[1], 0.0f, 0.083f);
        if (func_0051D948(FMAP_glb_player.pos, obj, &groundY, 10) != 0) {
            if (FMAP_glb_player.pos[1] < groundY) {
                FMAP_glb_player.pos[1] += 1.0f;
                if (groundY < FMAP_glb_player.pos[1]) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            } else if (groundY < FMAP_glb_player.pos[1]) {
                FMAP_glb_player.pos[1] -= 1.0f;
                if (FMAP_glb_player.pos[1] < groundY) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            }
            if (mode != 1 && (sys_padTrig[0] & 0x40)) {
                FMAP_glb_player.movementState = 2;
            }
            if (func_0052B9E8() != 0 && FMAP_glb_player.pos[1] == groundY) {
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[0] = FMAP_glb_player.pos[0];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[1] = FMAP_glb_player.pos[1];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[2] = FMAP_glb_player.pos[2];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[0] = FMAP_glb_player.rot[0];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[1] = FMAP_glb_player.rot[1];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[2] = FMAP_glb_player.rot[2];
                FMAP_glb_player.movementState = 4;
            }
        }
        break;
    case 4:
        func_005226F8(msNo);
        if (func_0051D948(FMAP_glb_player.pos, obj, &groundY, 10) != 0) {
            if (FMAP_glb_player.pos[1] < groundY) {
                FMAP_glb_player.pos[1] += 1.0f;
                if (groundY < FMAP_glb_player.pos[1]) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            } else if (groundY < FMAP_glb_player.pos[1]) {
                FMAP_glb_player.pos[1] -= 1.0f;
                if (FMAP_glb_player.pos[1] < groundY) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            }
            if (mode != 1 && (sys_padTrig[0] & 0x40)) {
                FMAP_glb_player.movementState = 1;
            }
        }
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[0] = FMAP_glb_player.pos[0];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[1] = FMAP_glb_player.pos[1];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[2] = FMAP_glb_player.pos[2];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[0] = FMAP_glb_player.rot[0];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[1] = FMAP_glb_player.rot[1];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[2] = FMAP_glb_player.rot[2];
        break;
    case 5:
        FMAP_glb_player.rot[0] = func_00523CD8(FMAP_glb_player.rot[0], -0.785f, 0.008f);
        FMAP_glb_player.rot[1] = func_00523CD8(FMAP_glb_player.rot[1], 1.57f, 0.083f);
        FMAP_glb_player.pos[1] += 0.1f;
        FMAP_glb_player.pos[0] += 0.5f;
        if (FMAP_glb_player.pos[1] >= 45.0f) {
            FMAP_CameraMode(-1);
            FMAP_glb_player.movementState = 6;
        }
        break;
    case 6:
        FMAP_glb_player.rot[0] = func_00523CD8(FMAP_glb_player.rot[0], -0.785f, 0.008f);
        FMAP_glb_player.rot[1] = func_00523CD8(FMAP_glb_player.rot[1], 1.57f, 0.083f);
        FMAP_glb_player.pos[0] += 1.0f;
        FMAP_glb_player.pos[1] += 1.0f;
        if (FMAP_glb_player.pos[1] >= 100.0f) {
            FMAP_glb_player.movementState = 6;
        }
        break;
    }

    if (obj != NULL) {
        obj->pos[0] = FMAP_glb_player.pos[0];
        obj->pos[1] = FMAP_glb_player.pos[1];
        obj->pos[2] = FMAP_glb_player.pos[2];
        obj->rot[0] = FMAP_glb_player.rot[0];
        obj->rot[1] = FMAP_glb_player.rot[1];
        obj->rot[2] = FMAP_glb_player.rot[2];
    }
}

/* from ovl/fmap/work/port/func_00522F98.c */
/* Per-frame player movement on the field map in MS form: walking with the stick, then picking the idle/walk/run animation of the player's MS object. */
void func_00522F98(s16 mode)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMsObj *obj;
    s16 msNo;
    s32 motion;
    s16 anim;
    s16 handle;
    s16 tmp;
    f32 vec[4];
    f32 oldX, oldY, oldZ;
    f32 rate, speedMax, runSpeed, walkAnimSpeed, runAnimSpeed;
    f32 len;
    f32 angle;
    f32 diff;
    f32 dx, dz;
    void *motionData;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work == NULL) {
        return;
    }
    map = FMAP_maddress(work->unk68);
    if (map == NULL) {
        return;
    }
    switch (map->type) {
    case 0:
        if (GLB_DATA->unkB8F & 0x80) {
            func_00522720(mode);
            return;
        }
        msNo = 0x44C;
        break;
    case 1:
        msNo = 1;
        break;
    case 2:
        msNo = 0x44C;
        break;
    }
    work->moveDistance = 0.0f;
    obj = (FmapMsObj *)func_00525F38(map->unk88, -1, msNo, -1, -1);
    if (obj != NULL && (obj->flags & 0x20E)) {
        FMAP_glb_player.pos[0] = obj->pos[0];
        FMAP_glb_player.pos[1] = obj->pos[1];
        FMAP_glb_player.pos[2] = obj->pos[2];
        FMAP_glb_player.rot[0] = obj->rot[0];
        FMAP_glb_player.rot[1] = obj->rot[1];
        FMAP_glb_player.rot[2] = obj->rot[2];
        obj->flags &= ~0x200;
        return;
    }
    if (D_00578FAF & 2) {
        return;
    }

    len = 0.0f;
    oldY = FMAP_glb_player.pos[1];
    oldX = FMAP_glb_player.pos[0];
    oldZ = FMAP_glb_player.pos[2];
    if (mode != 1) {
        if (msNo != 1) {
            if (msNo == 0x44C) {
                rate = 0.14634146f;
                speedMax = 1.4811428f;
                runSpeed = 0.54678184f;
                walkAnimSpeed = 6.8f;
                runAnimSpeed = 22.0f;
            }
        } else {
            rate = 0.06967742f;
            speedMax = 0.18f;
            runSpeed = 0.12483871f;
            walkAnimSpeed = 1.9f;
            runAnimSpeed = 3.0f;
        }
        if (work->unk90 != -1 && work->unk94 != -4.0f) {
            diff = FMAP_glb_player.rot[1] - work->unk94;
            while (diff > 3.141592653589793) {
                diff -= 6.283185307179586;
            }
            while (diff < -3.141592653589793) {
                diff += 6.283185307179586;
            }
            if (diff < 0.0) {
                diff = -diff;
            }
            if (diff >= 2.792526803190927) {
                work->unk90 = -1;
                work->unk94 = -4.0f;
            }
        }
        len = FMAP_getHoukouKeyVector(0, vec, rate, speedMax, runSpeed);
        if (len > 0.0) {
            if (FMAP_glb_player.stickLatch != 1) {
                FMAP_MoveVectorCamera_calc();
            }
            FMAP_MoveVectorCamera(vec, vec);
            func_0051E490(FMAP_glb_player.pos, vec, FMAP_glb_player.pos, (f32 *)obj, 3);
            angle = func_00523AB0(D_005787F0, vec);
            FMAP_glb_player.rot[1] = func_00523CD8(FMAP_glb_player.rot[1], angle, len / speedMax * 0.25f * 3.141592653589793);
        }
        if (*(s8 *)&work->unkF5 != 0 && FMAP_glb_player.unk4 == 0) {
            dx = FMAP_glb_player.pos[0] - work->unkF8;
            dz = FMAP_glb_player.pos[2] - work->unkFC;
            if (work->unk100 * work->unk100 < dx * dx + dz * dz) {
                FMAP_glb_player.pos[1] = oldY;
                FMAP_glb_player.pos[0] = oldX;
                FMAP_glb_player.pos[2] = oldZ;
                work->unk48[0] = 0x1287;
                len = 0.0f;
                work->unk18 |= 2;
            }
        }
    }
    /* distance walked this frame (the old position variables are reused for the delta) */
    oldX = FMAP_glb_player.pos[0] - oldX;
    oldZ = FMAP_glb_player.pos[2] - oldZ;
    work->moveDistance = sqrt(oldX * oldX + oldZ * oldZ);
    if (work->moveDistance < 0.001) {
        work->moveDistance = 0.0f;
    }
    if (obj == NULL) {
        return;
    }
    obj->pos[0] = FMAP_glb_player.pos[0];
    obj->pos[1] = FMAP_glb_player.pos[1];
    obj->pos[2] = FMAP_glb_player.pos[2];
    obj->rot[0] = FMAP_glb_player.rot[0];
    obj->rot[1] = FMAP_glb_player.rot[1];
    obj->rot[2] = FMAP_glb_player.rot[2];

    if (runSpeed < len) {
        motion = 2;
    } else if (len > 0.0f) {
        motion = 1;
    } else {
        motion = 0;
    }
    if (FMAP_glb_player.unk8 != (s16)motion) {
        anim = -1;
        switch (FMAP_ChkID(obj->id)) {
        case 0:
            switch (motion) {
            case 0:
                motionData = NULL;
                anim = func_00529F08(obj->id, 2);
                break;
            case 1:
                anim = func_00529F08(obj->id, 8);
                motionData = D_00578800;
                break;
            case 2:
                anim = func_00529F08(obj->id, 9);
                motionData = D_00578818;
                break;
            }
            break;
        case 1:
            switch (motion) {
            case 0:
                if (obj->unk3E != -1) {
                    anim = obj->unk3E;
                } else {
                    anim = func_00529F08(obj->id, 1);
                }
                func_00521408();
                motionData = NULL;
                break;
            case 1:
                anim = func_00529F08(obj->id, 9);
                func_00521408();
                motionData = D_00578830;
                break;
            case 2:
                switch (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[0]].unk0].unk52[5]) {
                case 0x31:
                case 0x37:
                case 0x3D:
                case 0x3E:
                case 0x3F:
                    motionData = NULL;
                    anim = func_00529F08(obj->id, 0xB);
                    func_005213C0();
                    break;
                default:
                    anim = func_00529F08(obj->id, 0xA);
                    motionData = D_00578848;
                    break;
                }
                break;
            }
            break;
        }
        if (anim != -1) {
            handle = FMAP_AnHandleSerch(anim);
            if (handle != -1) {
                if (obj->unk56 != -1 && obj->unk5A != -1 && obj->unk56 == anim) {
                    /* going back to the previous animation: swap the two blend slots */
                    obj->unk7C = motionData;
                    obj->unk56 = obj->unk5A;
                    obj->unk5A = anim;
                    tmp = obj->unk58;
                    obj->unk58 = obj->unk5C;
                    obj->unk5C = tmp;
                    tmp = obj->unk64;
                    obj->unk64 = obj->unk6C;
                    obj->unk6C = tmp;
                    tmp = obj->unk68;
                    obj->unk68 = obj->unk70;
                    obj->unk70 = tmp;
                    obj->unk74 = 0.2f;
                    obj->unk78 = 0.2f - obj->unk78;
                } else {
                    obj->unk5C = handle;
                    obj->unk7C = motionData;
                    obj->unk5A = anim;
                    obj->unk70 = 1.0f;
                    obj->unk6C = 0.0f;
                    switch (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[0]].unk0].unk52[5]) {
                    case 0x31:
                    case 0x37:
                    case 0x3D:
                    case 0x3E:
                    case 0x3F:
                        break;
                    default:
                        if (obj->unk58 != -1) {
                            obj->unk6C = B3D_GetAnimationDuration(obj->unk5C & 0x7FFF) * obj->unk64
                                         / B3D_GetAnimationDuration(obj->unk58 & 0x7FFF);
                            while (B3D_GetAnimationDuration(obj->unk5C & 0x7FFF) < obj->unk6C) {
                                obj->unk6C -= B3D_GetAnimationDuration(obj->unk5C & 0x7FFF);
                            }
                        }
                        break;
                    }
                    obj->unk78 = 0.0f;
                    obj->unk74 = 0.2f;
                }
            }
        }
    }
    FMAP_glb_player.unk8 = motion;
    if (len > 0.0f) {
        if (obj->unk5C != -1) {
            switch (FMAP_glb_player.unk8) {
            case 0:
                obj->unk70 = 1.0f;
                break;
            case 1:
                obj->unk70 = len * 30.0f * B3D_GetAnimationDuration(obj->unk5C & 0x7FFF) / walkAnimSpeed;
                break;
            case 2:
                obj->unk70 = len * 30.0f * B3D_GetAnimationDuration(obj->unk5C & 0x7FFF) / runAnimSpeed;
                break;
            }
        } else if (obj->unk58 != -1) {
            switch (FMAP_glb_player.unk8) {
            case 0:
                obj->unk68 = 1.0f;
                break;
            case 1:
                obj->unk68 = len * 30.0f * B3D_GetAnimationDuration(obj->unk58 & 0x7FFF) / walkAnimSpeed;
                break;
            case 2:
                obj->unk68 = len * 30.0f * B3D_GetAnimationDuration(obj->unk58 & 0x7FFF) / runAnimSpeed;
                break;
            }
        }
    }
}

/* from ovl/fmap/work/port/func_00523AB0.c */
/* Signed angle on the XZ plane from vector a to vector b (radians). */
f32 func_00523AB0(B3dV3d *a, B3dV3d *b)
{
    f32 angle;

    angle = acos((f32)((a->x * b->x + a->z * b->z)
                       / (sqrt(a->x * a->x + a->z * a->z) * sqrt(b->x * b->x + b->z * b->z))));
    if (a->z * b->x + -a->x * b->z < 0.0) {
        return -angle;
    }
    return angle;
}

/* from ovl/fmap/work/port/func_00523BD8.c */
/* Difference of two angles wrapped into [-pi, pi]. */
f32 func_00523BD8(f32 from, f32 to)
{
    f32 diff;

    diff = from - to;
    if (diff > 3.141592653589793) {
        diff = diff - 3.141592653589793 + -3.141592653589793;
    } else if (diff <= -3.141592653589793) {
        diff = diff + 3.141592653589793 + 3.141592653589793;
    }
    return diff;
}

/* from ovl/fmap/work/port/func_00523CD8.c */
/* Turns angle cur toward target by at most step, result wrapped into [-pi, pi). */
f32 func_00523CD8(f32 cur, f32 target, f32 step)
{
    f32 diff;

    diff = func_00523BD8(cur, target);
    if (-step < diff && diff < step) {
        cur = target;
    } else if (diff > 0.0) {
        cur -= step;
    } else {
        cur += step;
    }
    if (cur >= 3.141592653589793) {
        cur = cur - 3.141592653589793 + -3.141592653589793;
    } else if (cur <= -3.141592653589793) {
        cur = cur + 3.141592653589793 + 3.141592653589793;
    }
    return cur;
}

/* from ovl/fmap/work/port/func_00523E48.c */
/* Per-frame update of one field NPC: turning, walking and moving toward targets, ground following, animation, face animation and syncing its models. */
void func_00523E48(s16 mapNo, FmapNpc *npc, s32 active)
{
    FmapMapData *map;
    FmapMdlObj *mdl;
    FmapNpc *other;
    B3dModel *model;
    HFaceAnimBuf *buf;
    u8 *data;
    u8 *tbl;
    f32 vec[4];
    f32 pos[4];
    f32 groundY;
    f32 oldRot;
    f32 angle;
    f32 len;
    f32 walkMax;
    f32 walkDiv;
    f32 runDiv;
    s32 handle;
    s32 anim;
    s16 slot;
    s16 val;
    s16 i;
    s32 mode;
    s32 n;

    if (active == 0 || func_0052DF10(npc->cond) == 0 || npc->model == -1) {
        if (npc->unk82 >= 0) {
            for (slot = 0; slot < npc->unk83; slot++) {
                func_0052B448(npc->unk82 + slot, -1);
            }
            npc->unk82 = -1;
        }
        return;
    }
    if (npc->model != FMAP_NPC_ANIM(npc)->model) {
        if (npc->unk82 >= 0) {
            for (slot = 0; slot < npc->unk83; slot++) {
                func_0052B448(npc->unk82 + slot, -1);
            }
            npc->unk82 = -1;
        }
        FMAP_NPC_ANIM(npc)->cur = -1;
        FMAP_NPC_ANIM(npc)->no = -1;
        FMAP_NPC_ANIM(npc)->req = -1;
        FMAP_NPC_ANIM(npc)->next = -1;
        FMAP_NPC_ANIM(npc)->model = npc->model;
    }
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = (FmapMdlObj *)FMAP_MdlSerch(map->mdlList, -1, npc->model, -1);
    if ((D_00578FAF & 2) && mdl != NULL && mdl->model != -1) {
        model = B3D_GetModel(mdl->model);
        if (model->matrix != NULL) {
            npc->pos[0] = model->matrix->pos.x;
            npc->pos[1] = model->matrix->pos.y;
            npc->pos[2] = model->matrix->pos.z;
        }
    }

    /* turn toward the look-at target (the original tests the flags with a 32-bit load) */
    if ((*(u32 *)&npc->flags & 6) == 2) {
        anim = -1;
        oldRot = npc->rot[1];
        npc->flags |= 0x200;
        switch (npc->linkNo) {
        case -1:
            vec[0] = npc->target[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->target[2] - npc->pos[2];
            vec[3] = 1.0f;
            angle = func_00523AB0((B3dV3d *)D_005787F0, (B3dV3d *)vec);
            break;
        case -2:
            angle = npc->target[1];
            break;
        default:
            other = (FmapNpc *)func_00525F38(map->unk88, -1, npc->linkNo, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                angle = func_00523AB0((B3dV3d *)D_005787F0, (B3dV3d *)vec);
            }
            break;
        }
        npc->rot[1] = func_00523CD8(npc->rot[1], angle, npc->turnSpeed);
        if (oldRot == npc->rot[1]) {
            npc->flags &= ~2;
        }
        angle = func_00523BD8(npc->rot[1], angle);
        if (angle > -0.3490658503988659 && angle < 0.3490658503988659) {
            switch (FMAP_ChkID(npc->model)) {
            case 0:
                if (npc->animeIdle != -1) {
                    anim = npc->animeIdle;
                } else if (npc->anime != -1) {
                    anim = npc->anime;
                } else {
                    anim = func_00529F08(other->model, 2);
                }
                tbl = NULL;
                break;
            case 1:
                if (npc->animeIdle == -1) {
                    anim = func_00529F08(npc->model, 1);
                } else {
                    anim = npc->animeIdle;
                }
                tbl = NULL;
                break;
            }
        } else {
            switch (FMAP_ChkID(npc->model)) {
            case 0:
                tbl = NULL;
                anim = func_00529F08(npc->model, 8);
                break;
            case 1:
                tbl = NULL;
                anim = func_00529F08(npc->model, 9);
                break;
            }
        }
        if (anim != -1) {
            if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                func_0052A4E8(npc->animWork, anim, 0, 1.0f, 0.2f);
                FMAP_NPC_ANIM(npc)->se = tbl;
            }
        }
        if (FMAP_NPC_ANIM(npc)->next != -1) {
            FMAP_NPC_ANIM(npc)->nextSpeed = 1.0f;
        } else if (FMAP_NPC_ANIM(npc)->no != -1) {
            FMAP_NPC_ANIM(npc)->speed = 1.0f;
        }
    }

    /* walk toward the move target */
    if (npc->flags & 4) {
        npc->flags |= 0x200;
        if (mdl != NULL) {
            if (npc->moveLink != -1) {
                other = (FmapNpc *)func_00525F38(map->unk88, -1, npc->moveLink, -1, -1);
                if (other != NULL) {
                    vec[0] = other->pos[0] - npc->pos[0];
                    vec[1] = 0.0f;
                    vec[2] = other->pos[2] - npc->pos[2];
                    vec[3] = 1.0f;
                    npc->rot[1] = func_00523CD8(npc->rot[1], func_00523AB0((B3dV3d *)D_005787F0, (B3dV3d *)vec), 0.4f);
                }
            } else {
                vec[0] = npc->movePos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = npc->movePos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00523CD8(npc->rot[1], func_00523AB0((B3dV3d *)D_005787F0, (B3dV3d *)vec), 0.4f);
            }
            if (npc->moveLink != -1) {
                other = (FmapNpc *)func_00525F38(map->unk88, -1, npc->moveLink, -1, -1);
                if (other != NULL) {
                    vec[0] = other->pos[0] - npc->pos[0];
                    vec[1] = 0.0f;
                    vec[2] = other->pos[2] - npc->pos[2];
                    vec[3] = 1.0f;
                    len = vec[0] * vec[0] + vec[2] * vec[2] - (other->radius * other->radius + npc->radius * npc->radius);
                } else {
                    vec[0] = 0.0f;
                    vec[1] = 0.0f;
                    vec[2] = 0.0f;
                    vec[3] = 1.0f;
                    len = vec[0];
                }
                if (npc->moveSpeed * npc->moveSpeed < len) {
                    sceVu0Normalize(vec, vec);
                    vec[0] *= npc->moveSpeed;
                    vec[2] *= npc->moveSpeed;
                    pos[0] = npc->pos[0];
                    pos[1] = npc->pos[1];
                    pos[2] = npc->pos[2];
                    if (npc->flags & 0x100) {
                        func_0051E490(vec, vec, pos, (f32 *)npc, 0);
                    } else {
                        func_0051E490(vec, vec, pos, (f32 *)npc, 1);
                    }
                    npc->pos[0] = vec[0];
                    npc->pos[1] = vec[1];
                    npc->pos[2] = vec[2];
                    angle = npc->moveSpeed;
                } else {
                    angle = 0.0f;
                    npc->flags &= ~0x104;
                }
            } else {
                vec[0] = npc->movePos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = npc->movePos[2] - npc->pos[2];
                vec[3] = 1.0f;
                len = vec[0] * vec[0] + vec[2] * vec[2];
                if (npc->moveSpeed * npc->moveSpeed < len) {
                    sceVu0Normalize(vec, vec);
                    vec[0] *= npc->moveSpeed;
                    vec[2] *= npc->moveSpeed;
                    pos[0] = npc->pos[0];
                    pos[1] = npc->pos[1];
                    pos[2] = npc->pos[2];
                    if (npc->flags & 0x100) {
                        func_0051E490(vec, vec, pos, (f32 *)npc, 0);
                    } else {
                        func_0051E490(vec, vec, pos, (f32 *)npc, 1);
                    }
                    npc->pos[0] = vec[0];
                    npc->pos[1] = vec[1];
                    npc->pos[2] = vec[2];
                    angle = npc->moveSpeed;
                } else {
                    npc->pos[0] = npc->movePos[0];
                    npc->pos[2] = npc->movePos[2];
                    npc->flags &= ~0x104;
                    angle = vec[1];
                }
            }
            switch (FMAP_ChkID(npc->model)) {
            case 1:
            case 10:
                walkMax = 0.54678184f;
                walkDiv = 6.8f;
                runDiv = 22.0f;
                break;
            case 0:
                walkMax = 0.12483871f;
                walkDiv = 1.9f;
                runDiv = 3.0f;
                break;
            }
            if (angle > walkMax) {
                mode = 2;
            } else if (angle > 0.0f) {
                mode = 1;
            } else {
                mode = 0;
            }
            switch (FMAP_ChkID(npc->model)) {
            case 0:
                switch (mode) {
                case 0:
                    anim = npc->anime;
                    if (anim == -1) {
                        anim = npc->animeIdle;
                    }
                    tbl = NULL;
                    break;
                case 1:
                    tbl = NULL;
                    anim = func_00529F08(npc->model, 8);
                    break;
                case 2:
                    tbl = NULL;
                    anim = func_00529F08(npc->model, 9);
                    break;
                }
                if (npc->model >= 1 && npc->model < 60) {
                    switch (mode) {
                    case 0:
                        tbl = NULL;
                        break;
                    case 1:
                        tbl = D_00578800;
                        break;
                    case 2:
                        tbl = D_00578818;
                        break;
                    }
                }
                break;
            case 1:
                switch (mode) {
                case 0:
                    if (npc->animeIdle != -1) {
                    anim = npc->animeIdle;
                } else {
                    anim = func_00529F08(npc->model, 1);
                }
                    tbl = NULL;
                    func_00521408();
                    break;
                case 1:
                    anim = func_00529F08(npc->model, 9);
                    tbl = D_00578830;
                    break;
                case 2:
                    anim = func_00529F08(npc->model, 10);
                    tbl = D_00578848;
                    break;
                }
                break;
            }
            if (anim != -1) {
                if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                    func_0052A4E8(npc->animWork, anim, 0, 1.0f, 0.2f);
                    FMAP_NPC_ANIM(npc)->se = tbl;
                }
            }
            if (angle > 0.0f) {
                if (FMAP_NPC_ANIM(npc)->next != -1) {
                    switch (mode) {
                    case 0:
                        FMAP_NPC_ANIM(npc)->nextSpeed = 1.0f;
                        break;
                    case 1:
                        FMAP_NPC_ANIM(npc)->nextSpeed = angle * 30.0f * B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF) / walkDiv;
                        break;
                    case 2:
                        FMAP_NPC_ANIM(npc)->nextSpeed = angle * 30.0f * B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF) / runDiv;
                        break;
                    }
                } else if (FMAP_NPC_ANIM(npc)->no != -1) {
                    switch (mode) {
                    case 0:
                        FMAP_NPC_ANIM(npc)->speed = 1.0f;
                        break;
                    case 1:
                        FMAP_NPC_ANIM(npc)->speed = angle * 30.0f * B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF) / walkDiv;
                        break;
                    case 2:
                        FMAP_NPC_ANIM(npc)->speed = angle * 30.0f * B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF) / runDiv;
                        break;
                    }
                }
            }
        }
    }

    /* fly toward the move target (with collision) */
    if (npc->flags & 8) {
        npc->flags |= 0x200;
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_00525F38(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00523CD8(npc->rot[1], func_00523AB0((B3dV3d *)D_005787F0, (B3dV3d *)vec), 0.4f);
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            npc->rot[1] = func_00523CD8(npc->rot[1], func_00523AB0((B3dV3d *)D_005787F0, (B3dV3d *)vec), 0.4f);
        }
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_00525F38(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                len = vec[0] * vec[0] + vec[2] * vec[2] - (other->radius * other->radius + npc->radius * npc->radius);
            } else {
                vec[0] = 0.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                len = vec[0];
            }
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                func_0051E490(vec, vec, pos, (f32 *)npc, 1);
                npc->pos[0] = vec[0];
                npc->pos[1] = vec[1];
                npc->pos[2] = vec[2];
            } else {
                npc->flags &= ~8;
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            len = vec[0] * vec[0] + vec[2] * vec[2];
            if (npc->moveSpeed * npc->moveSpeed <= len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                func_0051E490(vec, vec, pos, (f32 *)npc, 1);
                npc->pos[0] = vec[0];
                npc->pos[1] = vec[1];
                npc->pos[2] = vec[2];
            } else {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                func_0051E490(vec, vec, pos, (f32 *)npc, 1);
                npc->pos[0] = vec[0];
                npc->pos[1] = vec[1];
                npc->pos[2] = vec[2];
                npc->flags &= ~8;
            }
        }
        anim = npc->anime;
        if (anim == -1) {
            anim = npc->animeIdle;
            if (anim == -1) {
                switch (FMAP_ChkID(npc->model)) {
                case 0:
                    tbl = NULL;
                    anim = func_00529F08(npc->model, 2);
                    break;
                case 1:
                    tbl = NULL;
                    anim = func_00529F08(npc->model, 1);
                    break;
                }
            }
        }
        if (anim != -1) {
            if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                func_0052A4E8(npc->animWork, anim, 0, 1.0f, 0.2f);
                FMAP_NPC_ANIM(npc)->se = tbl;
                FMAP_NPC_ANIM(npc)->nextSpeed = 1.0f;
            }
        }
    }

    /* move straight toward the move target in 3D (no collision) */
    if (npc->flags & 0x10) {
        npc->flags |= 0x200;
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_00525F38(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = other->pos[1] - npc->pos[1];
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                len = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2] - (other->radius * other->radius + npc->radius * npc->radius);
            } else {
                vec[0] = 0.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                len = vec[0];
            }
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[1] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                npc->pos[0] += vec[0];
                npc->pos[1] += vec[1];
                npc->pos[2] += vec[2];
            } else {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[1] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                npc->pos[0] += vec[0];
                npc->pos[1] += vec[1];
                npc->pos[2] += vec[2];
                npc->flags &= ~0x10;
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = npc->movePos[1] - npc->pos[1];
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            len = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[1] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                npc->pos[0] += vec[0];
                npc->pos[1] += vec[1];
                npc->pos[2] += vec[2];
            } else {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[1] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                npc->pos[0] += vec[0];
                npc->pos[1] += vec[1];
                npc->pos[2] += vec[2];
                npc->flags &= ~0x10;
            }
        }
    }

    /* slide toward the move target on the ground */
    if (npc->flags & 0x20) {
        npc->flags |= 0x200;
        func_005226B0(npc->model);
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_00525F38(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00523CD8(npc->rot[1], func_00523AB0((B3dV3d *)D_005787F0, (B3dV3d *)vec), 0.4f);
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            npc->rot[1] = func_00523CD8(npc->rot[1], func_00523AB0((B3dV3d *)D_005787F0, (B3dV3d *)vec), 0.4f);
        }
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_00525F38(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                len = vec[0] * vec[0] + vec[2] * vec[2] - (other->radius * other->radius + npc->radius * npc->radius);
            } else {
                vec[0] = 0.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                len = vec[0];
            }
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                if (npc->flags & 0x100) {
                    func_0051E490(vec, vec, pos, (f32 *)npc, 4);
                } else {
                    func_0051E490(vec, vec, pos, (f32 *)npc, 5);
                }
                npc->pos[0] = vec[0];
                npc->pos[2] = vec[2];
            } else {
                npc->flags &= ~0x120;
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            len = vec[0] * vec[0] + vec[2] * vec[2];
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                if (npc->flags & 0x100) {
                    func_0051E490(vec, vec, pos, (f32 *)npc, 4);
                } else {
                    func_0051E490(vec, vec, pos, (f32 *)npc, 5);
                }
                npc->pos[0] = vec[0];
                npc->pos[2] = vec[2];
            } else {
                npc->pos[0] = npc->movePos[0];
                npc->pos[2] = npc->movePos[2];
                npc->flags &= ~0x120;
            }
        }
    }

    /* settle onto the ground (lift up) */
    if (npc->flags & 0x40) {
        npc->flags |= 0x200;
        func_005226F8(npc->model);
        pos[0] = npc->pos[0];
        pos[1] = npc->pos[1];
        pos[2] = npc->pos[2];
        if (func_0051D948(pos, npc, &groundY, 4) != 0) {
            if (pos[1] < groundY) {
                pos[1] += 1.0f;
                if (groundY < pos[1]) {
                    pos[1] = groundY;
                }
            } else if (groundY < pos[1]) {
                pos[1] -= 1.0f;
                if (pos[1] < groundY) {
                    pos[1] = groundY;
                }
            }
            if (pos[1] == groundY) {
                npc->flags &= ~0x140;
            }
        } else {
            func_005226B0(npc->model);
            npc->flags &= ~0x140;
        }
        npc->pos[1] = pos[1];
    }

    /* settle onto the ground */
    if (npc->flags & 0x80) {
        npc->flags |= 0x200;
        func_005226F8(npc->model);
        pos[0] = npc->pos[0];
        pos[1] = npc->pos[1];
        pos[2] = npc->pos[2];
        if (func_0051D948(pos, npc, &groundY, 10) != 0) {
            if (pos[1] < groundY) {
                pos[1] += 1.0f;
                if (groundY < pos[1]) {
                    pos[1] = groundY;
                }
            } else if (groundY < pos[1]) {
                pos[1] -= 1.0f;
                if (pos[1] < groundY) {
                    pos[1] = groundY;
                }
            }
            if (pos[1] == groundY) {
                npc->flags &= ~0x180;
            }
        } else {
            npc->flags &= ~0x180;
        }
        npc->pos[1] = pos[1];
    }

    /* allocate the NPC's map objects once its model is not on the map */
    if (npc->model != -1 && npc->unk82 == -1
        && FMAP_MdlSerch(map->mdlList, -1, npc->model, -1) == NULL) {
        slot = func_0052ADE8(1);
        if (slot != -1) {
            npc->unk83 = 1;
            switch (FMAP_ChkID(npc->model)) {
            case 0:
            case 4:
                func_0052B448(slot, D_0058AAC0[npc->model - 1]);
                break;
            case 12:
                func_0052B418(slot, 0x637C, npc->model);
                break;
            case 10:
                func_0052B448(slot, D_0058AA78[npc->model - 0x2E4]);
                break;
            case 1:
                func_0052B470(slot, npc->model);
                break;
            case 5:
                func_0052B418(slot, 0x4ED3, npc->model);
                break;
            case 9:
                func_0052B418(slot, 0x4EDF, npc->model);
                break;
            case 3:
                val = -1;
                for (i = 0; D_00577A98[i].id != -1; i++) {
                    if (D_00577A98[i].id == npc->model) {
                        val = D_00577A98[i].no;
                        break;
                    }
                }
                if (val == -1) {
                    val = npc->model > 0x86A;
                }
                func_0052B418(slot, D_0058AFA0[val], npc->model);
                break;
            case 8:
                if (D_0058AFB0[FMAP_getCokpitID(npc->model)].face1 != -1) {
                    slot = func_0052ADE8(2);
                    if (slot >= 0) {
                        func_0052B418(slot, D_0058AFB0[FMAP_getCokpitID(npc->model)].face0, npc->model);
                        func_0052B418(slot + 1, D_0058AFB0[FMAP_getCokpitID(npc->model)].face1, npc->model + 0x16);
                        npc->unk83 = 2;
                    }
                } else {
                    func_0052B418(slot, D_0058AFB0[FMAP_getCokpitID(npc->model)].face0, npc->model);
                }
                break;
            default:
                slot = -1;
                break;
            }
            FMAP_NPC_ANIM(npc)->cur = -1;
            FMAP_NPC_ANIM(npc)->no = -1;
            FMAP_NPC_ANIM(npc)->req = -1;
            FMAP_NPC_ANIM(npc)->next = -1;
            npc->unk82 = slot;
        }
    }

    /* animation requests */
    if (npc->anime != npc->animeNext) {
        func_0052A4E8(npc->animWork, npc->anime, 0, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
        npc->animeNext = npc->anime;
    }
    if (npc->animeIdle != -1 && FMAP_chkNpcAnimeIsEnd(npc) != 0
        && FMAP_NPC_ANIM(npc)->cur != npc->animeIdle && !(FMAP_NPC_ANIM(npc)->no & 0x8000)) {
        func_0052A4E8(npc->animWork, npc->animeIdle, 1, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
        npc->animeNext = npc->anime = npc->animeIdle;
    }
    func_00529FD0(npc->animWork);

    /* copy the state into the NPC's models */
    if (FMAP_ChkID(npc->model) == 8) {
        mdl = (FmapMdlObj *)FMAP_MdlSerch(map->mdlList, -1, npc->model, -1);
        if (mdl != NULL) {
            mdl->pos[0] = npc->pos[0];
            mdl->pos[1] = npc->pos[1];
            mdl->pos[2] = npc->pos[2];
            mdl->rot[0] = npc->rot[0];
            mdl->rot[1] = npc->rot[1];
            mdl->rot[2] = npc->rot[2];
            mdl->anim = FMAP_NPC_ANIM(npc)->no;
            mdl->animTime = FMAP_NPC_ANIM(npc)->time;
            mdl->animFlag = 0;
            mdl->animNext = FMAP_NPC_ANIM(npc)->next;
            mdl->animNextTime = FMAP_NPC_ANIM(npc)->nextTime;
            mdl->animNextFlag = 0;
            mdl->animBlend = FMAP_NPC_ANIM(npc)->blend;
            mdl->animBlendSpeed = FMAP_NPC_ANIM(npc)->blendSpeed;
        }
        mdl = (FmapMdlObj *)FMAP_MdlSerch(map->mdlList, -1, npc->model + 0x16, -1);
        if (mdl != NULL) {
            mdl->pos[0] = npc->pos[0];
            mdl->pos[1] = npc->pos[1];
            mdl->pos[2] = npc->pos[2];
            mdl->rot[0] = npc->rot[0];
            mdl->rot[1] = npc->rot[1];
            mdl->rot[2] = npc->rot[2];
        }
    } else {
        mdl = (FmapMdlObj *)map->mdlList;
        while ((mdl = (FmapMdlObj *)FMAP_MdlSerch((s32)mdl, -1, npc->model, npc->unk82)) != NULL) {
            /* face animation (NAC data) */
            if (D_00614C20[0] == 'N' && D_00614C20[1] == 'A' && D_00614C20[2] == 'C') {
                handle = EVPF_PachiGetHandle(npc->model);
                if (handle != -1) {
                    if (npc->faceAnimeHandle == -1) {
                        for (n = 0; n < 24 && FMAP_get_faceHandl[n] != 0; n++) {
                        }
                        FMAP_get_faceHandl[n] = 1;
                        npc->faceAnimeHandle = n;
                    }
                    buf = HFaceAnimGetBuf(npc->faceAnimeHandle);
                    buf->handle = handle;
                    if (npc->faceAnime != -1) {
                        if (npc->faceAnime != npc->faceAnimeCur) {
                            data = D_00614C20 + ((s32 *)(D_00614C20 + 12))[npc->faceAnime];
                            buf->anim = data;
                            buf->duration = HFaceAnimGetAnimDuration(data);
                            buf->flags = 0x50100000;
                            buf->time = 0.0f;
                            npc->faceAnimeCur = npc->faceAnime;
                        }
                        if (buf->time >= buf->duration) {
                            buf->flags = 0;
                            npc->faceAnime = npc->faceAnimeCur = -1;
                        }
                    }
                    if (npc->faceAnime == -1 && npc->faceAnimeIdle != -1
                        && npc->faceAnimeIdle != npc->faceAnimeCur) {
                        data = D_00614C20 + ((s32 *)(D_00614C20 + 12))[npc->faceAnimeIdle];
                        buf = HFaceAnimGetBuf(npc->faceAnimeHandle);
                        buf->anim = data;
                        buf->duration = HFaceAnimGetAnimDuration(data);
                        buf->flags = 0x50100000;
                        buf->handle = handle;
                        buf->time = 0.0f;
                        npc->faceAnimeCur = npc->faceAnimeIdle;
                    }
                }
            }
            /* face texture (FAC data) */
            if (D_0061C420[0] == 'F' && D_0061C420[1] == 'A' && D_0061C420[2] == 'C'
                && EVPF_PachiGetHandle(npc->model) != -1) {
                if (npc->faceHandle == -1) {
                    for (n = 0; n < 24 && FMAP_get_faceHandl[n] != 0; n++) {
                    }
                    FMAP_get_faceHandl[n] = 1;
                    npc->faceHandle = n;
                }
                if (npc->face != npc->faceCur) {
                    EVPF_PachiCharaFaceStart(npc->model, npc->faceHandle, D_0061C420 + ((s32 *)(D_0061C420 + 12))[npc->face], npc->face);
                    npc->faceCur = npc->face;
                }
            }
            mdl->pos[0] = npc->pos[0];
            mdl->pos[1] = npc->pos[1];
            mdl->pos[2] = npc->pos[2];
            mdl->rot[0] = npc->rot[0];
            mdl->rot[1] = npc->rot[1];
            mdl->rot[2] = npc->rot[2];
            mdl->anim = FMAP_NPC_ANIM(npc)->no;
            mdl->animTime = FMAP_NPC_ANIM(npc)->time;
            mdl->animFlag = 0;
            mdl->animNext = FMAP_NPC_ANIM(npc)->next;
            mdl->animNextTime = FMAP_NPC_ANIM(npc)->nextTime;
            mdl->animNextFlag = 0;
            mdl->animBlend = FMAP_NPC_ANIM(npc)->blend;
            mdl->animBlendSpeed = FMAP_NPC_ANIM(npc)->blendSpeed;
            if ((s16)mdl->flags != -1) {
                if (npc->flags & 0x10) {
                    mdl->flags |= 0x4000;
                } else {
                    mdl->flags &= ~0x4000;
                }
            }
            mdl = (FmapMdlObj *)func_0052FD08((s32)mdl);
        }
    }
}

/* from ovl/fmap/work/port/func_00525C60.c */
/* Calls func_00528180(mode, npc, list condition) for every NPC of the current map. */
void func_00525C60(s16 mode)
{
    FmapTaskWork *work;
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    s32 handle;
    s32 active;
    s16 i;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68)) {
        return;
    }
    for (handle = FMAP_maddress(work->unk68)->unk88; !func_0052FD00(handle); handle = func_0052FD08(handle)) {
        block = func_0052FCC0(handle);
        npc = block->entry;
        active = func_0052DF10(block->cond);
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                func_00523E48(mode, npc, active);
                break;
            case 3:
                break;
            }
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                npc = (FmapNpcEntry *)((u8 *)npc + 0xAC);
                break;
            case 3:
                npc = (FmapNpcEntry *)((u8 *)npc + 8);
                break;
            }
        }
    }
}

/* from ovl/fmap/work/port/FMAP_NpcDelete.c */
/* Releases the objects and face animations of every NPC of a list. */
void FMAP_NpcDelete(FmapNpcBlock *block)
{
    FmapNpcEntry *npc;
    s16 i;
    s16 j;

    npc = block->entry;
    for (i = 0; i < block->entryNum; i++) {
        switch (npc->type) {
        case 0:
        case 1:
        case 2:
            if (npc->objStart != -1) {
                for (j = 0; j < npc->objNum; j++) {
                    func_0052B448(j + npc->objStart, -1);
                }
                {
                    register s32 emptySlot __asm__("$2") = -1;
                    __asm__ ("" : "+r"(emptySlot));
                    npc->objStart = emptySlot;
                }
            }
            if (npc->obj0 != -1) {
                func_0052B448(npc->obj0, -1);
            }
            if (npc->obj1 != -1) {
                func_0052B448(npc->obj1, -1);
            }
            if (npc->face0 != -1) {
                HFaceAnimGetBuf(npc->face0)->flags = 0;
                FMAP_get_faceHandl[npc->face0] = 0;
                npc->face0 = -1;
            }
            if (npc->face1 != -1) {
                HFaceAnimGetBuf(npc->face1)->flags = 0;
                FMAP_get_faceHandl[npc->face1] = 0;
                npc->face1 = -1;
            }
            break;
        }
        switch (npc->type) {
        case 0:
        case 1:
        case 2:
            npc = (FmapNpcEntry *)((u8 *)npc + 0xAC);
            break;
        case 3:
            npc = (FmapNpcEntry *)((u8 *)npc + 8);
            break;
        }
    }
}

/* from ovl/fmap/work/port/func_00525F38.c */
/* Searches the NPC lists from `handle` on for an NPC matching flags/msNo/id/objStart (-1 = any); returns it or 0. */
s32 func_00525F38(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart)
{
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    s16 i;

    for (; !func_0052FD00(handle); handle = func_0052FD08(handle)) {
        block = func_0052FCC0(handle);
        npc = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                if ((flags == -1 || (npc->flags & ~0x8000) == flags)
                    && (msNo == -1 || npc->msNo == msNo)
                    && (id == -1 || npc->id == id)
                    && (objStart == -1 || npc->objStart == objStart)) {
                    return (s32)npc;
                }
                break;
            case 3:
                break;
            }
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                npc = (FmapNpcEntry *)((u8 *)npc + 0xAC);
                break;
            case 3:
                npc = (FmapNpcEntry *)((u8 *)npc + 8);
                break;
            }
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_00526080.c */
/* Searches the gate points (stored after the NPCs of each list) for one matching gate/id (-1 = any). */
FmapGatePoint *func_00526080(s32 handle, s32 gate, s32 id)
{
    FmapNpcBlock *block;
    FmapGatePoint *gates;
    s16 i;

    for (; !func_0052FD00(handle); handle = func_0052FD08(handle)) {
        block = func_0052FCC0(handle);
        gates = (FmapGatePoint *)&block->entry[block->entryNum];
        for (i = 0; i < block->gateNum; i++) {
            if ((gate == -1 || gates[i].gate == gate) && (id == -1 || gates[i].id == id)) {
                return &gates[i];
            }
        }
    }
    return NULL;
}

/* from ovl/fmap/work/port/FMAP_getNpcData.c */
/* Returns the NPC of the current map matching flags/msNo/id (-1 = any), or 0 when no map is active. */
void *FMAP_getNpcData(s16 flags, s16 msNo, s16 id)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info == NULL) {
        return NULL;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68)) {
        return NULL;
    }
    return (void *)func_00525F38(FMAP_maddress(work->unk68)->unk88, flags, msNo, id, -1);
}

/* from ovl/fmap/work/port/FMAP_setNpcDisp.c */
/* Shows (disp != 0) or hides an NPC (flag 0x8000 = hidden); returns whether it was hidden before. */
s32 FMAP_setNpcDisp(FmapNpcEntry *npc, s32 disp)
{
    s32 wasHidden;

    if (npc == NULL) {
        return 0;
    }
    switch (npc->type) {
    case 0:
    case 1:
    case 2:
        if (npc->flags & 0x8000) {
            wasHidden = 1;
        } else {
            wasHidden = 0;
        }
        if (disp) {
            npc->flags &= 0x7FFF;
        } else {
            npc->flags |= 0x8000;
        }
        break;
    case 3:
        break;
    }
    return wasHidden;
}

/* from ovl/fmap/work/port/FMAP_setNpcLink.c */
/* Shows (disp != 0) or hides an NPC (flag 0x8000 = hidden); returns whether it was hidden before. */
s32 FMAP_setNpcLink(FmapNpcEntry *npc, s32 disp)
{
    s32 wasHidden;

    if (npc == NULL) {
        return 0;
    }
    switch (npc->type) {
    case 0:
    case 1:
    case 2:
        if (npc->flags & 0x8000) {
            wasHidden = 1;
        } else {
            wasHidden = 0;
        }
        if (disp) {
            npc->flags &= 0x7FFF;
        } else {
            npc->flags |= 0x8000;
        }
        break;
    case 3:
        break;
    }
    return wasHidden;
}

/* from ovl/fmap/work/port/FMAP_setNpcXYZ.c */
/* Moves an NPC to (x, y, z) and marks its position as changed (flag 0x200). */
void FMAP_setNpcXYZ(FmapNpcEntry *npc, f32 x, f32 y, f32 z)
{
    if (npc == NULL) {
        return;
    }
    switch (npc->type) {
    case 0:
    case 1:
    case 2:
        npc->pos[0] = x;
        npc->flags2 |= 0x200;
        npc->pos[1] = y;
        npc->pos[2] = z;
        break;
    case 3:
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_setNpcXZ.c */
/* Moves an NPC to (x, z) keeping its height and marks its position as changed (flag 0x200). */
void FMAP_setNpcXZ(FmapNpcEntry *npc, f32 x, f32 z)
{
    if (npc == NULL) {
        return;
    }
    switch (npc->type) {
    case 0:
    case 1:
    case 2:
        npc->pos[0] = x;
        npc->flags2 |= 0x200;
        npc->pos[2] = z;
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_setNpcY.c */
/* Sets the height (y) of an NPC. */
void FMAP_setNpcY(FmapNpc *npc, f32 y)
{
    if (npc != NULL) {
        s32 type = npc->type;
        if (type < 3) {
            if (type >= 0) {
                npc->pos[1] = y;
            }
        }
    }
}

/* from ovl/fmap/work/port/FMAP_setNpcZmode.c */
/* Turns the NPC's z mode flag (bit 0 of flags) on or off. */
s32 FMAP_setNpcZmode(FmapNpc *npc, s32 on)
{
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            if (on) {
                npc->flags |= 1;
            } else {
                npc->flags &= ~1;
            }
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_getNpcXYZ.c */
/* Reads the NPC's position into the given pointers (each may be NULL). */
s32 FMAP_getNpcXYZ(FmapNpc *npc, f32 *x, f32 *y, f32 *z)
{
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            if (x != NULL) {
                *x = npc->pos[0];
            }
            if (y != NULL) {
                *y = npc->pos[1];
            }
            if (z != NULL) {
                *z = npc->pos[2];
            }
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_setNpcRoteto.c */
/* Sets the NPC's rotation angles. */
void FMAP_setNpcRoteto(FmapNpc *npc, f32 rx, f32 ry, f32 rz)
{
    if (npc != NULL) {
        s32 type = npc->type;
        if (type < 3) {
            if (type >= 0) {
                npc->rot[0] = rx;
                npc->rot[1] = ry;
                npc->rot[2] = rz;
            }
        }
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcRotetoY);

/* from ovl/fmap/work/port/FMAP_calcNpcRotetoYV.c */
/* Turns the NPC's y rotation a step (rate) towards a point; returns 0 once it faces it. */
s32 FMAP_calcNpcRotetoYV(FmapNpc *npc, f32 rate, f32 *point)
{
    s32 type;
    f32 dir[4];
    f32 rotY;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            dir[0] = point[0] - npc->pos[0];
            dir[1] = point[1] - npc->pos[1];
            dir[2] = point[2] - npc->pos[2];
            dir[3] = 1.0f;
            rotY = func_00523CD8(npc->rot[1], func_00523AB0(D_005787F0, dir), rate);
            if (npc->rot[1] != rotY) {
                npc->rot[1] = rotY;
                return 1;
            }
            return 0;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_calcNpcRotetoYR.c */
/* Turns the NPC's y rotation a step (rate) towards an angle; returns 0 once it is reached. */
s32 FMAP_calcNpcRotetoYR(FmapNpc *npc, f32 angle, f32 rate)
{
    s32 type;
    f32 rotY;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            rotY = func_00523CD8(npc->rot[1], angle, rate);
            if (npc->rot[1] != rotY) {
                npc->rot[1] = rotY;
                return 1;
            }
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getNpcRoteto);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getNpcRoteto2);

/* from ovl/fmap/work/port/FMAP_setNpcAnime.c */
/* Starts an animation on the NPC and returns the one that was playing. */
s32 FMAP_setNpcAnime(FmapNpc *npc, s16 anime, s32 mode, f32 speed, f32 start)
{
    s32 type;
    s32 prev;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            prev = npc->animWork[3];
            if (prev == -1) {
                prev = npc->animWork[1];
            }
            npc->anime = anime;
            func_0052A4E8(npc->animWork, anime, mode, speed, start);
            npc->animeNext = anime;
        }
    }
    return prev;
}

/* from ovl/fmap/work/port/FMAP_getNpcAnime.c */
/* Returns the NPC's queued animation number, or its current one when none is queued. */
s16 FMAP_getNpcAnime(FmapNpc *npc)
{
    s16 anime;
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            anime = npc->animWork[3];
            if (anime == -1) {
                anime = npc->animWork[1];
            }
        }
    }
    return anime;
}

/* from ovl/fmap/work/port/FMAP_chkNpcAnimeIsEnd.c */
/* Returns whether the NPC's current animation has finished. */
s32 FMAP_chkNpcAnimeIsEnd(FmapNpc *npc)
{
    s32 isEnd;
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 2) {
        if (type >= 0) {
            isEnd = npc->animWork[0] & 1;
        }
    }
    return isEnd;
}

/* from ovl/fmap/work/port/FMAP_setNpcModel.c */
/* Sets the NPC's model number; returns the previous one. */
s16 FMAP_setNpcModel(FmapNpc *npc, s16 model)
{
    s16 old;
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            old = npc->model;
            npc->model = model;
        }
    }
    return old;
}

/* from ovl/fmap/work/port/FMAP_getNpcModel.c */
/* Returns the NPC's model number. */
s16 FMAP_getNpcModel(FmapNpc *npc)
{
    s16 model;
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            model = npc->model;
        }
    }
    return model;
}

/* from ovl/fmap/work/port/FMAP_chkNpcLoadIsEnd.c */
/* Returns whether the NPC's model has been loaded into the current map. */
s32 FMAP_chkNpcLoadIsEnd(FmapNpc *npc)
{
    FmapTaskWork *work;
    FmapMapData *map;
    s32 type;

    if (npc == NULL) {
        return 0;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            return FMAP_MdlSerch(map->mdlList, -1, npc->model, npc->unk82) != NULL;
        }
        return 0;
    }
    return 0;
}

/* from ovl/fmap/work/port/FMAP_chkNpcAtari.c */
/* Checks the point (x, y, z) against the NPC's collision; returns whether it hits. */
s32 FMAP_chkNpcAtari(FmapNpc *npc, f32 *outY, f32 x, f32 y, f32 z)
{
    f32 pos[4];

    if (npc == NULL) {
        return 0;
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
    return func_0051D948(pos, npc, outY, 3) != 0;
}

/* from ovl/fmap/work/port/func_00526988.c */
/* Steps over one command of a map event stream (0x14, 0xC, 4 or 8 bytes); returns the next command. */
u16 *func_00526988(u16 *cmd)
{
    switch (*cmd) {
    case 0x40:
    case 0x50:
    case 0x53:
    case 0x56:
    case 0x60:
        cmd += 10;
        break;
    case 0x10:
    case 0x64:
        cmd += 6;
        break;
    case 0x0:
    case 0x20:
    case 0x30:
    case 0x70:
    case 0xE0:
    case 0xE1:
    case 0xE2:
    case 0xE3:
    case 0xE6:
    case 0xF0:
    case 0xF1:
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
        cmd += 2;
        break;
    case 0x41:
    case 0x42:
    case 0x51:
    case 0x52:
    case 0x54:
    case 0x55:
    case 0x57:
    case 0x58:
    case 0x61:
    case 0xE4:
    case 0xE5:
        cmd += 4;
        break;
    }
    return cmd;
}

/* from ovl/fmap/work/port/func_005269D8.c */
/* Clears (sets to -1) the value of every command 0x10 in the map's event lists that matches id and value (-1 = any). */
void func_005269D8(s16 id, s16 value)
{
    FmapTaskWork *work;
    s32 handle;
    u16 *cmd;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68) != 0) {
        return;
    }
    for (handle = FMAP_maddress(work->unk68)->unk8C; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
        cmd = (u16 *)((u8 *)func_0052FCC0(handle) + 0x18);
        while (1) {
            while (*cmd != 0x10 && *cmd != 0) {
                cmd = func_00526988(cmd);
            }
            if (*cmd == 0) {
                break;
            }
            if ((id == -1 || (s16)cmd[1] == id) && (value == -1 || (s16)cmd[2] == value)) {
                ((s16 *)cmd)[2] = -1;
            }
            cmd += 6;
        }
    }
}

/* from ovl/fmap/work/port/func_00526AF0.c */
/* Attaches NPC npcId to the map event script (command 0x10) with the given id, detaching it from the others; returns 1 if found. */
s32 func_00526AF0(s16 id, s16 npcId)
{
    FmapTaskWork *work;
    FmapEvBlock *block;
    FmapEvCmd *cmd;
    s32 handle;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_0052FD00(work->unk68) != 0) {
        return 0;
    }
    for (handle = FMAP_maddress(work->unk68)->unk8C; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
        block = (FmapEvBlock *)func_0052FCC0(handle);
        cmd = block->cmd;
        while (1) {
            while (cmd->type != 0x10 && cmd->type != 0) {
                cmd = (FmapEvCmd *)func_00526988((u16 *)cmd);
            }
            if (cmd->type == 0) {
                break;
            }
            if (cmd->id == id) {
                func_005269D8(-1, npcId);
                cmd->wait = 0;
                cmd->npcId = npcId;
                cmd->pc = 0;
                func_00527460(npcId);
                return 1;
            }
            cmd++;
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00526C20);

/* from ovl/fmap/work/port/func_00527460.c */
/* Preloads the animation objects (op 0x20) of every map event script (command 0x10) run by NPC npcId (-1: all). */
void func_00527460(s16 npcId)
{
    FmapTaskWork *work;
    FmapEvBlock *block;
    FmapEvCmd *cmd;
    s32 handle;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work->flags & 0x40) {
        return;
    }
    if (func_0052FD00(work->unk68) != 0) {
        return;
    }
    for (handle = FMAP_maddress(work->unk68)->unk8C; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
        block = (FmapEvBlock *)func_0052FCC0(handle);
        cmd = block->cmd;
        while (cmd->type != 0) {
            if (cmd->type == 0x10 && (npcId == -1 || cmd->npcId == npcId)) {
                do {
                    cmd = (FmapEvCmd *)func_00526988((u16 *)cmd);
                    if (cmd->type == 0x20) {
                        FMAP_PreloadObj(cmd->id, 2);
                    }
                } while (cmd->type != 0 && cmd->type != 0x10 && cmd->type != 0xF0);
            } else {
                cmd = (FmapEvCmd *)func_00526988((u16 *)cmd);
            }
        }
    }
}

/* from ovl/fmap/work/port/FMAP_chkNpcIdoHosei.c */
/* Corrects an NPC's move towards dest against the map collision (result written back into the NPC). */
s32 FMAP_chkNpcIdoHosei(FmapNpc *npc, f32 *dest, f32 *hit)
{
    f32 pos[3];
    f32 move[3];

    if (npc == NULL) {
        return 0;
    }
    pos[0] = npc->pos[0];
    pos[1] = npc->pos[1];
    pos[2] = npc->pos[2];
    move[0] = dest[0] - pos[0];
    move[1] = dest[1] - pos[1];
    move[2] = dest[2] - pos[2];
    return func_0051E490(hit, move, pos, (f32 *)npc, 3);
}

/* from ovl/fmap/work/port/FMAP_setNpcLookAtNpc.c */
/* Starts turning the NPC towards the NPC targetId at the given rate; returns 0 if that NPC does not exist. */
s32 FMAP_setNpcLookAtNpc(FmapNpc *npc, s16 targetId, f32 rate)
{
    FmapMapData *map;
    FmapNpc *target;
    f32 vec[4];
    f32 angle;

    if (npc == NULL) {
        return 0;
    }
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    if (func_00525F38(map->unk88, -1, -1, targetId, -1) == 0) {
        return 0;
    }
    npc->turnSpeed = rate;
    npc->linkNo = targetId;
    npc->flags |= 0x802;
    target = (FmapNpc *)func_00525F38(map->unk88, -1, targetId, -1, -1);
    if (target != NULL) {
        vec[0] = target->pos[0] - npc->pos[0];
        vec[1] = 0.0f;
        vec[2] = target->pos[2] - npc->pos[2];
        vec[3] = 1.0f;
        angle = func_00523BD8(npc->rot[1], func_00523AB0(D_005787F0, vec));
        if (angle > -0.017453292519943295 && angle < 0.017453292519943295) {
            npc->flags &= ~2;
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcLookAtNpc2);

/* from ovl/fmap/work/port/FMAP_setNpcLookAtPos.c */
/* Starts turning the NPC towards the point (x, y, z) at the given rate. */
s32 FMAP_setNpcLookAtPos(FmapNpc *npc, f32 x, f32 y, f32 z, f32 rate)
{
    f32 vec[4];
    f32 rotY;

    if (npc == NULL) {
        return 0;
    }
    FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc->target[0] = x;
    npc->target[1] = y;
    npc->turnSpeed = rate;
    npc->target[2] = z;
    npc->flags |= 0xA02;
    npc->linkNo = -1;
    rotY = npc->rot[1];
    vec[0] = x - npc->pos[0];
    vec[1] = 0.0f;
    vec[2] = z - npc->pos[2];
    vec[3] = 1.0f;
    if (rotY == func_00523CD8(npc->rot[1], func_00523AB0(D_005787F0, vec), npc->turnSpeed)) {
        npc->flags &= ~2;
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_setNpcLook.c */
/* Starts turning the NPC to the Y angle rotY at the given rate. */
s32 FMAP_setNpcLook(FmapNpc *npc, f32 rotY, f32 rate)
{
    f32 cur;

    if (npc == NULL) {
        return 0;
    }
    FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    cur = npc->rot[1];
    npc->target[0] = 0.0f;
    npc->target[1] = rotY;
    npc->target[2] = 0.0f;
    npc->turnSpeed = rate;
    npc->flags |= 0x802;
    npc->linkNo = -2;
    if (cur == func_00523CD8(cur, rotY, rate)) {
        npc->flags &= ~2;
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_chkNpcLookAtIsEnd.c */
/* Returns 1 when the NPC has finished turning. */
s32 FMAP_chkNpcLookAtIsEnd(FmapNpc *npc)
{
    if (npc->flags & 2) {
        return 0;
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_setNpcMoveXZ.c */
/* Starts walking the NPC to (x, z) at the given speed, keeping its height. */
s32 FMAP_setNpcMoveXZ(FmapNpc *npc, f32 x, f32 z, f32 speed)
{
    if (npc == NULL) {
        return 0;
    }
    npc->moveLink = -1;
    npc->movePos[1] = npc->pos[1];
    npc->moveSpeed = speed;
    npc->flags |= 0x804;
    npc->movePos[0] = x;
    npc->movePos[2] = z;
    if (npc->pos[0] == x && npc->pos[2] == z) {
        npc->flags &= ~4;
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_setNpcSlidXZ.c */
/* Starts sliding the NPC to (x, z) at the given speed; done at once if it is already closer than one step. */
s32 FMAP_setNpcSlidXZ(FmapNpc *npc, f32 x, f32 z, f32 speed)
{
    f32 dx;
    f32 dz;

    if (npc == NULL) {
        return 0;
    }
    npc->moveLink = -1;
    npc->movePos[1] = npc->pos[1];
    npc->flags |= 0x808;
    npc->movePos[0] = x;
    npc->movePos[2] = z;
    npc->moveSpeed = speed;
    dx = npc->pos[0] - x;
    dz = npc->pos[2] - z;
    if (dx * dx + dz * dz < speed * speed) {
        npc->flags &= ~8;
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_setNpcShiftXYZ.c */
/* Starts shifting the NPC to (x, y, z) at the given speed and marks its map model as moving. */
s32 FMAP_setNpcShiftXYZ(FmapNpc *npc, f32 x, f32 y, f32 z, f32 speed)
{
    f32 dx;
    f32 dy;
    f32 dz;
    u8 *mdl;

    if (npc == NULL) {
        return 0;
    }
    npc->moveLink = -1;
    npc->flags |= 0x810;
    npc->movePos[0] = x;
    npc->movePos[1] = y;
    npc->movePos[2] = z;
    npc->moveSpeed = speed;
    dx = npc->pos[0] - x;
    dy = npc->pos[1] - y;
    dz = npc->pos[2] - z;
    if (dx * dx + dy * dy + dz * dz < speed * speed) {
        npc->flags &= ~0x10;
    }
    if (npc->pos[0] == npc->movePos[0] && npc->pos[1] == npc->movePos[1] && npc->pos[2] == npc->movePos[2]) {
        npc->flags &= ~0x10;
    }
    mdl = FMAP_MdlSerch(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList, -1, npc->model, -1);
    if (mdl != NULL) {
        *(u16 *)(mdl + 0x26) |= 0x4000;
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_setNpcMoveNPC.c */
/* Starts walking the NPC towards the NPC targetId at the given speed. */
s32 FMAP_setNpcMoveNPC(FmapNpc *npc, s16 targetId, f32 speed)
{
    if (npc == NULL) {
        return 0;
    }
    npc->moveSpeed = speed;
    npc->moveLink = targetId;
    npc->flags |= 0x804;
    return 1;
}

/* from ovl/fmap/work/port/FMAP_setNpcStop.c */
/* Stops the NPC's current move (clears the moving flag). */
s32 FMAP_setNpcStop(FmapNpc *npc)
{
    if (npc == NULL) {
        return 0;
    }
    npc->flags &= ~4;
    return 1;
}

/* from ovl/fmap/work/port/FMAP_chkNpcMoveIsEnd.c */
/* Returns 1 when the NPC has no move or turn in progress. */
s32 FMAP_chkNpcMoveIsEnd(FmapNpc *npc)
{
    return (npc->flags & 0xFC) == 0;
}

/* from ovl/fmap/work/port/FMAP_setNpcMoveOFF.c */
/* Ends the NPC's scripted move: blends it back to its standing animation and clears the move/turn flags. */
s32 FMAP_setNpcMoveOFF(void *npcPtr)
{
    FmapNpc *npc = npcPtr;
    s16 anim;
    s16 handle;

    if (npc == NULL) {
        return 0;
    }
    switch (FMAP_ChkID(npc->model)) {
    case 0:
        anim = npc->anime;
        if (npc->anime == -1) {
            anim = npc->animeIdle;
        }
        break;
    case 1:
        if (npc->animeIdle != -1) {
            anim = npc->animeIdle;
        } else {
            anim = func_00529F08(npc->model, 1);
        }
        break;
    case 10:
        anim = -1;
        break;
    }
    if (anim != -1) {
        handle = FMAP_AnHandleSerch(anim);
        ((FmapAnimBlend *)npc->animWork)->next = anim;
        ((FmapAnimBlend *)npc->animWork)->nextSpeed = 1.0f;
        ((FmapAnimBlend *)npc->animWork)->unk28 = NULL;
        ((FmapAnimBlend *)npc->animWork)->nextSub = handle;
        ((FmapAnimBlend *)npc->animWork)->nextTime = 0.0f;
        if (handle != -1 && ((FmapAnimBlend *)npc->animWork)->curSub != -1) {
            ((FmapAnimBlend *)npc->animWork)->nextTime = B3D_GetAnimationDuration(((FmapAnimBlend *)npc->animWork)->nextSub & 0x7FFF) * ((FmapAnimBlend *)npc->animWork)->curTime
                              / B3D_GetAnimationDuration(((FmapAnimBlend *)npc->animWork)->curSub & 0x7FFF);
            while (B3D_GetAnimationDuration(((FmapAnimBlend *)npc->animWork)->nextSub & 0x7FFF) < ((FmapAnimBlend *)npc->animWork)->nextTime) {
                ((FmapAnimBlend *)npc->animWork)->nextTime -= B3D_GetAnimationDuration(((FmapAnimBlend *)npc->animWork)->nextSub & 0x7FFF);
            }
        }
        ((FmapAnimBlend *)npc->animWork)->blend = 0.0f;
        ((FmapAnimBlend *)npc->animWork)->blendTime = 0.2f;
    }
    npc->flags = (npc->flags & ~6) | 0x800;
    return 1;
}

/* from ovl/fmap/work/port/FMAP_setNpcMoveAUTO.c */
/* Gives the NPC back to its automatic movement (clears the scripted-move flag). */
s32 FMAP_setNpcMoveAUTO(FmapNpc *npc)
{
    if (npc == NULL) {
        return 0;
    }
    npc->flags &= ~0x800;
    return 1;
}

/* from ovl/fmap/work/port/FMAP_getCokpitID.c */
/* Returns the cockpit number for a character/MS id: party characters look up the cockpit of their MS. */
s32 FMAP_getCokpitID(s16 id)
{
    s16 key;
    s16 i;

    switch (id) {
    case 0x47F:
        return 4;
    case 0x480:
        return 5;
    }
    if ((u16)(id - 0x453) < 11) {
        key = GLB_DATA->unk1DA8[id - 0x453].unk52[0];
        for (i = 0; D_0057EDB0[i].msNo != -1 && D_0057EDB0[i].msNo != key; i++) {
        }
        {
            register s32 rank __asm__("$5");
            register s32 base __asm__("$3");
            register s32 cockpit __asm__("$2");

            rank = D_0057EDA0[id - 0x453];
            base = D_0057EDB0[i].cokpit;
            __asm__ ("" : "+r"(rank), "+r"(base));
            cockpit = base + rank * 2;
            return cockpit;
        }
    }
    if ((u16)(id - 0x45E) < 29) {
        key = GLB_DATA->unk1DA8[id - 0x45E].unk52[0];
        for (i = 0; D_0057EDB0[i].msNo != -1 && D_0057EDB0[i].msNo != key; i++) {
        }
        {
            register s32 rank __asm__("$5");
            register s32 base __asm__("$3");
            register s32 cockpit __asm__("$2");

            rank = D_0057EDA0[id - 0x453];
            base = D_0057EDB0[i].cokpit;
            __asm__ ("" : "+r"(rank), "+r"(base));
            cockpit = base + rank * 2;
            __asm__ ("" : "+r"(cockpit));
            return cockpit + 10;
        }
    }
    return (s16)(id - 0x47B);
}

/* from ovl/fmap/work/port/func_00528120.c */
/* Sets up a map model object from its data block (animation, textures, then the model, particle or scene) and attaches its shadow model. */
void func_00528120(FmapModelObj *obj, u8 *data)
{
    FmapTaskWork *work;
    s16 no;
    s16 tex;
    s32 kage;
    s16 i;
    u32 type;
    B3dParticle *particle;
    B3dMatrix *m;
    B3dV3d *v;
    B3dModel *model;
    f32 mat[4][4];

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    obj->animHandle = -1;
    if (obj->animSize != 0) {
        if (obj->animNo != -1) {
            no = obj->animNo;
            obj->animNo = -1;
            obj->animHandle = FMAP_AnHandleSerch(no);
            obj->animNo = no;
        }
        if (obj->animHandle == -1) {
            obj->animHandle = FMAP_B3D_SetAnimation(data + 0x84, -1);
        }
    }
    obj->texHandle = -1;
    if (obj->texSize != 0) {
        if (obj->texNo != -1) {
            no = obj->texNo;
            obj->texNo = -1;
            obj->texHandle = FMAP_TxHandleSerch(no);
            obj->texNo = no;
        }
        if (obj->texHandle == -1) {
            obj->texHandle = func_0052F250(data + (obj->animSize + 0x84), -1);
        }
    }
    obj->handle = -1;
    if (obj->visible == 0) {
        return;
    }
    tex = FMAP_TxHandleSerch(obj->mdlTexNo);
    if (tex == -1) {
        tex = obj->texHandle;
    }
    if (obj->type == 2) {
        obj->handle = func_0052F068(data + (obj->animSize + obj->texSize + 0x84), tex, -1);
        particle = B3D_GetParticle(obj->handle);
        m = &particle->clump->frame->modelling;
        particle->unk1C = -1;
        particle->unk1E = -1;
        ((FmapB3dParticleAnim *)particle)->unk20 = 0.0f;
        ((FmapB3dParticleAnim *)particle)->unk24 = 0.0f;
        ((FmapB3dParticleAnim *)particle)->unk28 = 0.0f;
        ((FmapB3dParticleAnim *)particle)->speed = 1.0f;
        if (obj->rot[3] <= -1.5f) {
            sceVu0UnitMatrix(mat);
            sceVu0RotMatrixZ(mat, mat, obj->rot[2]);
            sceVu0RotMatrixX(mat, mat, obj->rot[0]);
            sceVu0RotMatrixY(mat, mat, obj->rot[1]);
            v = &m->right;
            v->x = mat[0][0];
            v->y = mat[0][1];
            v->z = mat[0][2];
            v = &m->up;
            v->x = mat[1][0];
            v->y = mat[1][1];
            v->z = mat[1][2];
            v = &m->at;
            v->x = mat[2][0];
            v->y = mat[2][1];
            v->z = mat[2][2];
        } else {
            B3D_QuatConvertToMatrix(m, obj->rot[0], obj->rot[1], obj->rot[2], obj->rot[3]);
        }
        v = &m->pos;
        v->x = obj->pos[0];
        v->y = obj->pos[1];
        v->z = obj->pos[2];
        B3D_MatrixUpdate(m);
        return;
    }
    B3D_StreamGetType((B3dStreamData *)(data + (obj->animSize + obj->texSize + 0x84)), &type);
    switch (type) {
    case 16:
        obj->type = 0;
        break;
    case 11:
        obj->type = 1;
        break;
    }
    if (obj->type == 1) {
        B3D_DelScene(work->unk58[0]);
        work->unk58[0] = B3D_SetScene((B3dSceneFile *)(data + (obj->animSize + obj->texSize + 0x84)), tex, work->unk58[0]);
        obj->handle = -2;
        return;
    }
    no = obj->id;
    obj->id = -1;
    kage = FMAP_MlHandleSerch(no);
    obj->id = no;
    if (kage == -1) {
        obj->handle = func_0052ED78(data + (obj->animSize + obj->texSize + 0x84), tex, -1);
    } else {
        obj->handle = func_0052EEB8(kage, -1);
    }
    model = B3D_GetModel(obj->handle);
    model->unk8 = work->unk58[0];
    model->unkE = 0;
    model->unk28 = -1;
    model->unk2A = -1;
    ((FmapB3dModelAnim *)model)->time = 0.0f;
    ((FmapB3dModelAnim *)model)->unk30 = 0.0f;
    ((FmapB3dModelAnim *)model)->unk34 = 0.0f;
    ((FmapB3dModelAnim *)model)->speed = 1.0f;
    func_0052A4E8((FmapAnimBlend *)&obj->animWork, obj->animeInit, 1, 1.0f, ((FmapB3dModelAnim *)model)->time);

    /* shadow model: a per-id table entry first, else by character kind */
    for (i = 0; D_00578668[i].id != -1; i++) {
        if (D_00578668[i].id == obj->id) {
            break;
        }
    }
    if (D_00578668[i].id == -1) {
        switch (FMAP_ChkID(obj->id)) {
        case 0:
            kage = FMAP_MlHandleSerch(0x3016);
            obj->node = 0x8001;
            obj->yOfs = 0.02f;
            break;
        case 1:
            kage = FMAP_MlHandleSerch(0x3015);
            if ((u16)obj->id >= 0x2EE && (u16)obj->id < 0x3FD) {
                obj->node = -1;
                obj->yOfs = 0.1f;
            } else {
                obj->node = 0x8001;
                obj->yOfs = 0.1f;
            }
            break;
        case 10:
            kage = FMAP_MlHandleSerch(0x30C8);
            obj->node = -1;
            obj->yOfs = 52.1f;
            break;
        default:
            kage = -1;
            break;
        }
        if (kage != -1) {
            obj->kage = func_0052EEB8(kage, -1);
            switch (FMAP_ChkID(obj->id)) {
            case 0:
            case 1:
            case 10:
                B3D_ModelSetNodeZMask(obj->kage, -1, 1);
                break;
            }
            model = B3D_GetModel(obj->kage);
            model->unkE &= ~1;
            model->unk8 = work->unk58[0];
            model->unkE = 0;
            model->unk28 = -1;
            model->unk2A = -1;
            ((FmapB3dModelAnim *)model)->speed = 1.0f;
            ((FmapB3dModelAnim *)model)->time = 0.0f;
            ((FmapB3dModelAnim *)model)->unk30 = 0.0f;
            ((FmapB3dModelAnim *)model)->unk34 = 0.0f;
            model->matrix->pos.y = -999999.0f;
            if (FMAP_ChkID(obj->id) == 10) {
                model->matrix->pos.y = 1.3f;
                model->matrix->pos.y += obj->yOfs;
            }
        } else {
            obj->kage = kage;
            obj->node = kage;
            obj->yOfs = 0.0f;
        }
    } else {
        switch (D_00578668[i].type) {
        case 0:
            kage = FMAP_MlHandleSerch(0x3016);
            obj->yOfs = 0.0f;
            break;
        case 1:
            kage = FMAP_MlHandleSerch(0x3015);
            obj->yOfs = 0.0f;
            break;
        default:
            kage = -1;
            break;
        }
        if (kage != -1) {
            obj->kage = func_0052EEB8(kage, -1);
            obj->node = D_00578668[i].node;
            model = B3D_GetModel(obj->kage);
            model->unkE &= ~1;
            model->unk8 = work->unk58[0];
            model->unkE = 0;
            model->unk28 = -1;
            model->unk2A = -1;
            ((FmapB3dModelAnim *)model)->speed = 1.0f;
            ((FmapB3dModelAnim *)model)->time = 0.0f;
            ((FmapB3dModelAnim *)model)->unk30 = 0.0f;
            ((FmapB3dModelAnim *)model)->unk34 = 0.0f;
            model->matrix->pos.y = -999999.0f;
        } else {
            obj->kage = kage;
            obj->node = kage;
            obj->yOfs = 0.0f;
        }
    }
}

/* from ovl/fmap/work/port/func_00528790.c */
/* Updates a map model object: places its model/particle/effect at the object's position (wrapping on loop maps), its shadow and its animation. */
void func_00528790(FmapModelObj *obj, u8 noAnim)
{
    f32 m[4][4];
    f32 rotX[4][4];
    f32 rotZ[4][4];
    f32 pos[4];
    f32 vec[4];
    B3dAlignedMatrix ltm;
    B3dV3d scale;
    f32 height;
    FmapTaskWork *work;
    FmapMapData *map;
    B3dMatrix *frameMtx;
    B3dMatrix *mtx;
    B3dV3d *v;
    FmapB3dModel *model;
    FmapEffectWork *eff;
    FmapEffectWork *smoke;
    FmapHitFace *face;
    FmapHitFace *alt;
    FmapHitFace *face2;
    f32 x;
    f32 z;
    f32 d;
    s16 i;
    u16 id;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    if (obj->type == 1) {
        return;
    }
    if (obj->type == 2) {
        B3dFrame *frame = B3D_GetParticle(obj->handle)->clump->frame;
        frameMtx = &frame->modelling;
        if (D_00578FAF & 2) {
            return;
        }
        if (obj->rot[3] <= -1.5f) {
            sceVu0UnitMatrix(m);
            sceVu0RotMatrixZ(m, m, obj->rot[2]);
            sceVu0RotMatrixX(m, m, obj->rot[0]);
            sceVu0RotMatrixY(m, m, obj->rot[1]);
            v = &frameMtx->right;
            v->x = m[0][0];
            v->y = m[0][1];
            v->z = m[0][2];
            v = &frameMtx->up;
            v->x = m[1][0];
            v->y = m[1][1];
            v->z = m[1][2];
            v = &frameMtx->at;
            v->x = m[2][0];
            v->y = m[2][1];
            v->z = m[2][2];
        } else {
            B3D_QuatConvertToMatrix(frameMtx, obj->rot[0], obj->rot[1], obj->rot[2], obj->rot[3]);
        }
        v = &frameMtx->pos;
        switch (map->unk11) {
        case 0:
            if (obj->pos[0] - FMAP_glb_player.pos[0] > D_0061EC28) {
                v->x = obj->pos[0] - D_0061EC20;
            } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_0061EC28) {
                v->x = D_0061EC20 + obj->pos[0];
            } else {
                v->x = obj->pos[0];
            }
            v->y = obj->pos[1];
            if (obj->pos[2] - FMAP_glb_player.pos[2] > D_0061EC2C) {
                v->z = obj->pos[2] - D_0061EC24;
            } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_0061EC2C) {
                v->z = D_0061EC24 + obj->pos[2];
            } else {
                v->z = obj->pos[2];
            }
            break;
        case 1:
            v->x = obj->pos[0];
            v->y = obj->pos[1];
            v->z = obj->pos[2];
            break;
        }
        B3D_MatrixUpdate(frameMtx);
        return;
    }

    switch ((s8)FMAP_ChkID(obj->id)) {
    case 5:
        if ((FMAP_glb_player.unk0 & 1) && obj->id >= 0x779) {
            goto common;
        }
        if (obj->handle == -2) {
            break;
        }
        if (func_0052DF10(obj->cond)) {
            if (obj->handle == -1) {
                id = obj->id;
                if (obj->id >= 0x779) {
                    obj->handle = -2;
                    break;
                }
                for (i = 0; D_00578078[i].id != -1 && D_00578078[i].id != (s16)id; i++) {
                }
                if ((u16)(D_00578078[i].param + 1) < 2) {
                    obj->handle = -2;
                    break;
                }
                switch (work->unkB6[3]) {
                case 0:
                    MEFFECT_SozaiRegist(3);
                    work->unkB6[3] = 1;
                case 1:
                    if (!MEFFECT_SozaiGetStat(3)) {
                        break;
                    }
                    work->unkB6[3] = 2;
                case 2:
                    work->unkA2[3]++;
                    obj->handle = MEFFECT_EffectStart(3);
                    eff = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
                    eff->unk1 = D_00578078[i].param - 1;
                    eff->unk2 = work->unk58[0];
                    eff->unk3 = 3;
                    break;
                }
            }
            if (obj->handle >= 0) {
                eff = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
                eff->pos[0] = obj->pos[0];
                eff->pos[1] = obj->pos[1];
                eff->pos[2] = obj->pos[2];
            }
        } else {
            if (obj->handle >= 0) {
                MEFFECT_EffectGetWork(obj->handle)->unk0 = 0xFE;
                for (i = 0; work->unkCA[i] != -2; i++) {
                }
                work->unkCA[i] = obj->handle;
                work->unkDE[i] = 3;
            }
            obj->handle = -1;
        }
        break;
    case 9:
        if (func_0052DF10(obj->cond)) {
            if (obj->handle == -1) {
                switch (work->unkB6[4]) {
                case 0:
                    MEFFECT_SozaiRegist(4);
                    work->unkB6[4] = 1;
                case 1:
                    if (!MEFFECT_SozaiGetStat(4)) {
                        break;
                    }
                    work->unkB6[4] = 2;
                case 2:
                    work->unkA2[4]++;
                    for (i = 0; D_00578590[i].id != -1 && D_00578590[i].id != obj->id; i++) {
                    }
                    obj->handle = MEFFECT_EffectStart(4);
                    smoke = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
                    smoke->unk14 = D_00578590[i].param;
                    smoke->unk1 = work->unk58[0];
                    break;
                }
                if (obj->handle == -1) {
                    break;
                }
            }
            smoke = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
            smoke->pos[0] = obj->pos[0];
            smoke->pos[1] = obj->pos[1];
            smoke->pos[2] = obj->pos[2];
        } else {
            if (obj->handle != -1) {
                MEFFECT_EffectGetWork(obj->handle)->unk0 = 0xFE;
            }
            for (i = 0; work->unkCA[i] != -2; i++) {
            }
            work->unkCA[i] = obj->handle;
            work->unkDE[i] = 4;
            obj->handle = -1;
        }
        break;
    case 1:
        if (work->flags & 8) {
            break;
        }
    case -1:
    case 10:
    default:
    common:
        if (obj->visible == 0) {
            break;
        }
        if (obj->kage != -1) {
            FmapB3dModel *kage = (FmapB3dModel *)B3D_GetModel(obj->kage & 0x7FFF);

            if (obj->handle != -1 && !(obj->kage & 0x8000) && func_0052DF10(obj->cond)
                && (B3D_GetModel(obj->handle)->unkE & 1)) {
                if (obj->node != -1) {
                    B3D_ModelGetLTM(obj->handle, obj->node & 0x3FFF, &ltm);
                    kage->matrix->pos.x = ltm.m.pos.x;
                    kage->matrix->pos.z = ltm.m.pos.z;
                    height = ltm.m.pos.y;
                    if (obj->node & 0x8000) {
                        kage->matrix->pos.y = obj->pos[1];
                        kage->matrix->pos.y += obj->yOfs;
                    } else {
                        kage->matrix->pos.y = height;
                    }
                } else {
                    kage->matrix->pos.x = obj->pos[0];
                    kage->matrix->pos.z = obj->pos[2];
                    height = obj->pos[1];
                }
                if (map->unk11 == 0) {
                    while (kage->matrix->pos.x - obj->pos[0] > D_0061EC20) {
                        kage->matrix->pos.x -= D_0061EC20;
                    }
                    while (kage->matrix->pos.x - obj->pos[0] < -D_0061EC20) {
                        kage->matrix->pos.x += D_0061EC20;
                    }
                    while (kage->matrix->pos.z - obj->pos[2] > D_0061EC24) {
                        kage->matrix->pos.z -= D_0061EC24;
                    }
                    while (kage->matrix->pos.z - obj->pos[2] < -D_0061EC24) {
                        kage->matrix->pos.z += D_0061EC24;
                    }
                }
                sceVu0UnitMatrix(m);
                if (obj->node == -1 || !(obj->node & 0x4000)) {
                    pos[0] = kage->matrix->pos.x;
                    pos[1] = height;
                    alt = NULL;
                    pos[2] = kage->matrix->pos.z;
                    face = func_0051EFB8(pos, &height);
                    if (face == NULL) {
                        pos[0] = obj->pos[0];
                        pos[1] = obj->pos[1];
                        pos[2] = obj->pos[2];
                        face = alt = func_0051EFB8(pos, &height);
                        if (face == NULL) {
                            goto noFloor;
                        }
                    }
                    if (height - obj->pos[1] > 1.0) {
                        alt = NULL;
                        face = NULL;
                    }
                    if (face != NULL) {
                        kage->matrix->pos.y = height;
                        kage->matrix->pos.y += obj->yOfs;
                    }
                noFloor:
                    x = kage->matrix->pos.x - obj->pos[0];
                    z = kage->matrix->pos.y - obj->pos[2];
                    if (x * x + z * z < 0.1 * 0.1) {
                        if (alt == NULL) {
                            pos[0] = obj->pos[0];
                            pos[1] = obj->pos[1];
                            pos[2] = obj->pos[2];
                            face2 = func_0051EFB8(pos, NULL);
                            if (face2 != NULL) {
                                face = face2;
                            }
                        } else {
                            face = alt;
                        }
                    }
                    if (face != NULL) {
                        pos[0] = face->plane[0];
                        pos[1] = face->plane[1];
                        pos[2] = face->plane[2];
                        sceVu0UnitMatrix(rotX);
                        sceVu0UnitMatrix(rotZ);
                        if (pos[0] != 0.0 || pos[1] != 0.0) {
                            vec[0] = pos[0];
                            vec[1] = pos[1];
                            vec[3] = 1.0f;
                            vec[2] = 0.0f;
                            sceVu0Normalize(vec, vec);
                            rotZ[0][1] = vec[0];
                            rotZ[1][1] = rotZ[0][0] = vec[1];
                            rotZ[1][0] = -vec[0];
                            sceVu0ApplyMatrix(pos, rotZ, pos);
                        }
                        if (pos[1] != 0.0 || pos[2] != 0.0) {
                            vec[1] = pos[1];
                            vec[2] = pos[2];
                            vec[3] = 1.0f;
                            vec[0] = 0.0f;
                            sceVu0Normalize(vec, vec);
                            rotX[2][1] = vec[2];
                            rotX[2][2] = rotX[1][1] = vec[1];
                            rotX[1][2] = -vec[2];
                        }
                        sceVu0MulMatrix(m, rotZ, rotX);
                    }
                }
                kage->matrix->right.x = m[0][0];
                kage->matrix->right.y = m[1][0];
                kage->matrix->right.z = m[2][0];
                kage->matrix->up.x = m[0][1];
                kage->matrix->up.y = m[1][1];
                kage->matrix->up.z = m[2][1];
                kage->matrix->at.x = m[0][2];
                kage->matrix->at.y = m[1][2];
                kage->matrix->at.z = m[2][2];
                B3D_MatrixUpdate(kage->matrix);
                if (FMAP_ChkID(obj->id) == 10) {
                    scale.y = 1.0f;
                    scale.x = scale.z = (38.0f - (obj->pos[1] - kage->matrix->pos.y)) / 38.0f;
                    B3D_ScaleObject(kage->matrix, &scale, 0);
                }
                if (map->unk11 == 0) {
                    if (obj->pos[0] - FMAP_glb_player.pos[0] > D_0061EC28) {
                        kage->matrix->pos.x = kage->matrix->pos.x - D_0061EC20;
                    } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_0061EC28) {
                        kage->matrix->pos.x = kage->matrix->pos.x + D_0061EC20;
                    }
                    if (obj->pos[2] - FMAP_glb_player.pos[2] > D_0061EC2C) {
                        kage->matrix->pos.z = kage->matrix->pos.z - D_0061EC24;
                    } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_0061EC2C) {
                        kage->matrix->pos.z = kage->matrix->pos.z + D_0061EC24;
                    }
                }
                B3D_MatrixUpdate(kage->matrix);
                d = (kage->matrix->pos.y - obj->yOfs) - obj->pos[1];
                if (d < 0.0f) {
                    d = -d;
                }
                if (d < 30.0f) {
                    B3D_ModelSetNodeZMask(obj->kage, -1, 1);
                } else {
                    B3D_ModelSetNodeZMask(obj->kage, -1, 3);
                }
                d = kage->matrix->pos.y - obj->yOfs;
                if (obj->pos[1] - d > -2.0) {
                    kage->flags |= 1;
                } else {
                    kage->flags &= ~1;
                }
            } else {
                kage->flags &= ~1;
            }
        }
        if (D_00578FAF & 2) {
            if (!(noAnim & 1) && obj->handle != -1
                && ((u16)obj->id - 0x491 < 10U || (u16)obj->id - 0x469 < 11U)) {
                model = (FmapB3dModel *)B3D_GetModel(obj->handle);
                func_00529FD0(&obj->animWork);
                if (obj->anime != -1 && obj->animeNext != -1) {
                    model->flags |= 2;
                    model->anime = obj->anime & 0x7FFF;
                    model->animeNext = obj->animeNext & 0x7FFF;
                    model->unk2C = obj->animeTime;
                    model->unk30 = obj->animeEnd;
                    model->unk34 = obj->animeLen / obj->animeDiv;
                    model->unk38 = 1.0f;
                } else if (obj->anime != -1 && obj->anime != obj->animeNext) {
                    model->flags |= 2;
                    model->anime = obj->anime & 0x7FFF;
                    model->animeNext = -1;
                    model->unk2C = 0.0f;
                    model->unk30 = B3D_GetAnimationDuration(model->anime);
                    model->unk34 = obj->animeTime;
                    model->unk38 = 1.0f;
                } else if (obj->animeNext != -1) {
                    model->flags |= 2;
                    model->anime = obj->animeNext & 0x7FFF;
                    model->animeNext = -1;
                    model->unk2C = 0.0f;
                    model->unk30 = B3D_GetAnimationDuration(model->anime);
                    model->unk34 = obj->animeEnd;
                    model->unk38 = 1.0f;
                } else {
                    model->animeNext = model->anime = -1;
                }
            }
        } else {
            model = (FmapB3dModel *)B3D_GetModel(obj->handle);
            if (func_0052DF10(obj->cond)) {
                if (!(noAnim & 1)) {
                    func_00529FD0(&obj->animWork);
                }
                if (obj->rot[3] <= -1.5f) {
                    sceVu0UnitMatrix(m);
                    sceVu0RotMatrixZ(m, m, obj->rot[2]);
                    sceVu0RotMatrixX(m, m, obj->rot[0]);
                    sceVu0RotMatrixY(m, m, obj->rot[1]);
                    v = &model->matrix->right;
                    v->x = m[0][0];
                    v->y = m[0][1];
                    v->z = m[0][2];
                    v = &model->matrix->up;
                    v->x = m[1][0];
                    v->y = m[1][1];
                    v->z = m[1][2];
                    v = &model->matrix->at;
                    v->x = m[2][0];
                    v->y = m[2][1];
                    v->z = m[2][2];
                } else {
                    B3D_QuatConvertToMatrix(model->matrix, obj->rot[0], obj->rot[1], obj->rot[2], obj->rot[3]);
                }
                mtx = model->matrix;
                v = &mtx->pos;
                switch (map->unk11) {
                case 0:
                    if (model->unk8 == work->unk58[0]) {
                        if (obj->pos[0] - FMAP_glb_player.pos[0] > D_0061EC28) {
                            v->x = obj->pos[0] - D_0061EC20;
                        } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_0061EC28) {
                            v->x = D_0061EC20 + obj->pos[0];
                        } else {
                            v->x = obj->pos[0];
                        }
                        v->y = obj->pos[1];
                        switch (obj->id) {
                        case 0x2E4:
                        case 0x2E5:
                            v->y += func_00522458(obj->id);
                            break;
                        }
                        if (obj->pos[2] - FMAP_glb_player.pos[2] > D_0061EC2C) {
                            v->z = obj->pos[2] - D_0061EC24;
                        } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_0061EC2C) {
                            v->z = D_0061EC24 + obj->pos[2];
                        } else {
                            v->z = obj->pos[2];
                        }
                    } else {
                        v->x = obj->pos[0];
                        v->y = obj->pos[1];
                        v->z = obj->pos[2];
                    }
                    break;
                case 1:
                    v->x = obj->pos[0];
                    v->y = obj->pos[1];
                    v->z = obj->pos[2];
                    break;
                }
                B3D_MatrixUpdate(model->matrix);
                if (obj->anime != -1 && obj->animeNext != -1) {
                    model->flags |= 2;
                    model->anime = obj->anime & 0x7FFF;
                    model->animeNext = obj->animeNext & 0x7FFF;
                    model->unk2C = obj->animeTime;
                    model->unk30 = obj->animeEnd;
                    model->unk34 = obj->animeLen / obj->animeDiv;
                    model->unk38 = 1.0f;
                } else if (obj->anime != -1 && obj->anime != obj->animeNext) {
                    model->flags |= 2;
                    model->anime = obj->anime & 0x7FFF;
                    model->animeNext = -1;
                    model->unk2C = 0.0f;
                    model->unk30 = B3D_GetAnimationDuration(model->anime);
                    model->unk34 = obj->animeTime;
                    model->unk38 = 1.0f;
                } else if (obj->animeNext != -1) {
                    model->flags |= 2;
                    model->anime = obj->animeNext & 0x7FFF;
                    model->animeNext = -1;
                    model->unk2C = 0.0f;
                    model->unk30 = B3D_GetAnimationDuration(model->anime);
                    model->unk34 = obj->animeEnd;
                    model->unk38 = 1.0f;
                } else {
                    model->animeNext = model->anime = -1;
                }
                model->flags |= 1;
            } else {
                model->flags &= ~1;
            }
        }
        break;
    }
}

/* from ovl/fmap/work/port/func_00529A30.c */
/* Updates every model object of the current map (func_0052CAC8 with animation), unless the map has no model list. */
void func_00529A30(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s32 handle;

    if (func_0052FD00(work->unk68) == 0) {
        handle = FMAP_maddress(work->unk68)->mdlList;
        while (func_0052FD00(handle) == 0) {
            func_00528790(func_0052FCC0(handle), 0);
            handle = func_0052FD08(handle);
        }
    }
}

/* from ovl/fmap/work/port/func_00529AA8.c */
/* Releases the map's finished effects and their unused sozai; returns whether any effect slot was in use. */
s32 func_00529AA8(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    register s16 unused;
    register s32 material;
    s8 used = 0;
    s8 i;

    for (i = 0; i < 10; i++) {
        if (work->unkCA[i] == -2) {
            continue;
        }
        used++;
        if (work->unkCA[i] != -1) {
            if (MEFFECT_EffectGetWork(work->unkCA[i])->unk0 == 0xFF) {
                work->unkA2[work->unkDE[i]]--;
                MEFFECT_EffectDel(work->unkCA[i]);
                work->unkCA[i] = -1;
            }
            if (work->unkCA[i] != -1) {
                continue;
            }
        }
        if (work->unkA2[work->unkDE[i]] <= 0) {
            switch (work->unkB6[work->unkDE[i]]) {
            case 1:
                if (MEFFECT_SozaiGetStat(work->unkDE[i]) == 0) {
                    MEFFECT_SozaiRegistCancel(work->unkDE[i]);
                    break;
                }
                /* fall through */
            case 2:
                MEFFECT_SozaiDel(work->unkDE[i]);
                break;
            case 0:
                break;
            }
            unused = -2;
            __asm__ ("" : "+r"(unused));
            material = work->unkDE[i];
            work->unkB6[material] = 0;
            work->unkCA[i] = unused;
        }
    }
    return used != 0;
}

/* from ovl/fmap/work/port/func_00529C58.c */
/* Releases a map model object: hands its effect to the map's effect list or deletes its model/scene, shadow, texture and animation. */
void func_00529C58(FmapModelObj *obj)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s16 n;
    s16 no;

    switch ((s8)FMAP_ChkID(obj->id)) {
    case 5:
        if ((FMAP_glb_player.unk0 & 1) && obj->id >= 0x779) {
            goto common;
        }
        if (obj->handle != -2) {
            if (obj->handle != -1) {
                MEFFECT_EffectGetWork(obj->handle)->unk0 = 0xFE;
                for (n = 0; work->unkCA[n] != -2; n++) {
                }
                work->unkCA[n] = obj->handle;
                work->unkDE[n] = 3;
            }
        }
        obj->handle = -1;
        break;
    case 9:
        if (obj->handle != -1) {
            MEFFECT_EffectGetWork(obj->handle)->unk0 = 0xFE;
        }
        for (n = 0; work->unkCA[n] != -2; n++) {
        }
        work->unkCA[n] = obj->handle;
        work->unkDE[n] = 4;
        obj->handle = -1;
        break;
    case -1:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    case 10:
    case 12:
    common:
        if (obj->handle != -1) {
            if (obj->type == 1) {
                B3D_DelScene(work->unk58[0]);
                work->unk58[0] = B3D_MakeSceneSpace(&D_00579088[0], &D_00579088[1], work->unk58[0]);
            } else if (obj->type == 2) {
                func_0052F228(obj->handle);
            } else {
                func_0052EFE8(obj->handle);
            }
            obj->handle = -1;
        }
        if (obj->kage != -1) {
            func_0052EFE8(obj->kage & 0x7FFF);
            obj->kage = -1;
        }
        if (obj->texHandle != -1) {
            no = obj->texNo;
            obj->texNo = -1;
            if (no == -1 || FMAP_TxHandleSerch(no) == -1) {
                func_0052F380(obj->texHandle);
            }
            obj->texNo = no;
            obj->texHandle = -1;
        }
        if (obj->animHandle != -1) {
            no = obj->animNo;
            obj->animNo = -1;
            if (no == -1 || FMAP_AnHandleSerch(no) == -1) {
                FMAP_B3D_DelAnimation(obj->animHandle);
            }
            obj->animNo = no;
            obj->animHandle = -1;
        }
        break;
    }
}

/* from ovl/fmap/work/port/func_00529F08.c */
/* Returns the animation number of animation kind `kind` for map model id `id` (-1 when the id has no animations). */
s16 func_00529F08(s16 id, s16 kind)
{
    switch (FMAP_ChkID(id)) {
    case 1:
        return kind + 5000;
    case 0:
    case 4:
        if (id >= 60) {
            return D_00577958[id - 1] * 86 + (s16)(kind + 5020);
        }
        return D_0058AA80[id - 1] * 86 + kind + 5794;
    default:
        return -1;
    }
}

/* from ovl/fmap/work/port/func_00529FD0.c */
/* Advances an animation blend slot by one frame: finishes the blend into the next animation, resolves animation handles, plays sound cues and wraps or clamps the animation times. */
void func_00529FD0(FmapAnimBlend *anim)
{
    s16 handle;
    s16 slot;
    s16 i;
    f32 end;
    f32 dur;

    if (anim->next != -1) {
        anim->blend += 1.0f / 30.0f;
        if (anim->blend >= anim->blendTime || (anim->cur == -1 && anim->curSub == -1)) {
            anim->cur = anim->next;
            anim->curSub = anim->nextSub;
            anim->curTime = anim->nextTime;
            anim->curSpeed = anim->nextSpeed;
            anim->curExt = anim->nextExt;
            anim->next = -1;
            anim->nextSub = -1;
            anim->nextExt = -1;
            anim->nextTime = 0.0f;
            anim->nextSpeed = 0.0f;
        } else {
            if (anim->nextSub == -1) {
                handle = FMAP_AnHandleSerch(anim->next);
                if (handle != -1) {
                    anim->nextSub = handle;
                    if (anim->nextSpeed < 0.0f) {
                        anim->nextTime = B3D_GetAnimationDuration(handle & 0x7FFF);
                    }
                } else if (anim->nextExt == -1) {
                    slot = func_0052ADE8(1);
                    if (slot != -1) {
                        func_0052B448(slot, D_0058B018[anim->next - 5000]);
                        anim->nextExt = slot;
                    }
                }
            }
            end = anim->nextTime + anim->nextSpeed / 30.0f;
            if (anim->unk28 != NULL) {
                for (i = 0; anim->unk28[i].time != -1.0f; i++) {
                    if (anim->nextTime <= anim->unk28[i].time && anim->unk28[i].time <= end) {
                        SNDDRV_StartSound(anim->unk28[i].sound);
                    }
                }
            }
            anim->nextTime = end;
            if (anim->nextSub != -1) {
                dur = B3D_GetAnimationDuration(anim->nextSub & 0x7FFF);
                if (anim->nextSpeed >= 0.0f) {
                    if (anim->nextTime >= dur) {
                        if (anim->nextSub & 0x8000) {
                            do {
                                anim->nextTime -= dur;
                            } while (anim->nextTime >= dur);
                        } else {
                            anim->nextTime = dur;
                        }
                    }
                } else {
                    dur = B3D_GetAnimationDuration(anim->nextSub & 0x7FFF);
                    if (anim->nextTime < 0.0f) {
                        if (anim->nextSub & 0x8000) {
                            do {
                                anim->nextTime += dur;
                            } while (anim->nextTime < 0.0f);
                        } else {
                            anim->nextTime = 0.0f;
                        }
                    }
                }
            }
        }
    }

    if (anim->cur != -1) {
        if (anim->curSub == -1) {
            handle = FMAP_AnHandleSerch(anim->cur);
            if (handle != -1) {
                anim->curSub = handle;
                if (anim->curSpeed < 0.0f) {
                    anim->curTime = B3D_GetAnimationDuration(handle & 0x7FFF);
                }
            } else if (anim->curExt == -1) {
                slot = func_0052ADE8(1);
                if (slot != -1) {
                    func_0052B448(slot, D_0058B018[anim->cur - 5000]);
                    anim->curExt = slot;
                }
            }
        }
        end = anim->curTime + anim->curSpeed / 30.0f;
        if (anim->next == -1 && anim->unk28 != NULL) {
            for (i = 0; anim->unk28[i].time != -1.0f; i++) {
                if (anim->curTime <= anim->unk28[i].time && anim->unk28[i].time <= end) {
                    SNDDRV_StartSound(anim->unk28[i].sound);
                }
            }
        }
        anim->curTime = end;
        if (anim->curSub != -1) {
            dur = B3D_GetAnimationDuration(anim->curSub & 0x7FFF);
            if (anim->curSpeed >= 0.0) {
                if (anim->curTime >= dur) {
                    if (anim->curSub & 0x8000) {
                        do {
                            anim->curTime -= dur;
                        } while (anim->curTime >= dur);
                    } else {
                        anim->curTime = dur;
                    }
                    if (anim->nextSub == -1) {
                        anim->flags |= 1;
                    }
                }
            } else if (anim->curTime < 0.0f) {
                if (anim->curSub & 0x8000) {
                    do {
                        anim->curTime += dur;
                    } while (anim->curTime < 0.0f);
                } else {
                    anim->curTime = 0.0f;
                }
                if (anim->nextSub == -1) {
                    anim->flags |= 1;
                }
            }
        }
    }
}

/* from ovl/fmap/work/port/func_0052A4E8.c */
/* Requests animation `id` on an animation blend slot: mode 1 forces a restart, a blend time of 999 means "use the table default", short blends switch at once; returns the current animation. */
s32 func_0052A4E8(FmapAnimBlend *anim, s32 id, s32 mode, f32 speed, f32 blendTime)
{
    id = (s16)id;

    if (mode != 1) {
        if (anim->next != -1) {
            if (anim->next == id) {
                if (speed >= 0.0) {
                    anim->nextSpeed = speed;
                }
                anim->flags &= ~1;
                return anim->next;
            }
        } else if (anim->cur != anim->next && anim->cur == id) {
            if (speed >= 0.0) {
                anim->curSpeed = speed;
            }
            anim->flags &= ~1;
            return anim->cur;
        }
    }
    if (blendTime == 999.0) {
        if ((u16)(id - 5020) < 5590) {
            blendTime = D_00577800[(id - 5020) % 86];
        } else {
            blendTime = 0.1f;
        }
    }
    if (blendTime < 1.0f / 60.0f) {
        anim->cur = anim->next;
        anim->curSub = anim->nextSub;
        anim->curSpeed = anim->nextSpeed;
        anim->curTime = anim->nextTime;
        anim->curExt = anim->nextExt;
        anim->next = id;
        anim->nextSpeed = speed;
        anim->nextExt = anim->nextSub = -1;
        anim->nextTime = 0.0f;
        anim->blend = 0.0f;
        anim->blendTime = 0.0f;
        anim->unk28 = NULL;
    } else {
        if (anim->next != -1) {
            anim->cur = anim->next;
            anim->curSub = anim->nextSub;
            anim->curSpeed = anim->nextSpeed;
            anim->curTime = anim->nextTime;
            anim->curExt = anim->nextExt;
        }
        anim->next = id;
        anim->nextSpeed = speed;
        anim->nextExt = anim->nextSub = -1;
        anim->blendTime = blendTime;
        anim->nextTime = 0.0f;
        anim->blend = 0.0f;
        anim->unk28 = NULL;
    }
    if (anim->cur == -1) {
        anim->cur = anim->next;
        anim->curSub = anim->nextSub;
        anim->curSpeed = anim->nextSpeed;
        anim->curTime = anim->nextTime;
        anim->curExt = anim->nextExt;
        anim->nextSpeed = 1.0f;
        anim->next = -1;
        anim->nextExt = anim->nextSub = -1;
        anim->nextTime = 0.0f;
    }
    anim->flags &= ~1;
    return anim->cur;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052A738);

/* from ovl/fmap/work/port/func_0052ADE8.c */
/* Finds the first run of `num` free split-model slots (from slot 6 on); returns its first slot or -1. */
s16 func_0052ADE8(s16 num)
{
    s16 i;
    s16 j;

    for (i = 6; i < 64; i++) {
        if (FMAP_glb_bunkatsu[i].state == 0) {
            for (j = 1; j < num; j++) {
                if (i + j >= 64 || FMAP_glb_bunkatsu[i + j].state != 0) {
                    break;
                }
            }
            if (j >= num) {
                return i;
            }
        }
    }
    return -1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052AEC8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052B3C0);

/* from ovl/fmap/work/port/func_0052B418.c */
/* Sets split-load slot `no` to file `fileNo` (no MS model). */
void func_0052B418(s16 no, s32 fileNo, s16 arg2)
{
    func_0052B4A0(no, fileNo, -1, arg2);
}

/* from ovl/fmap/work/port/func_0052B448.c */
/* Sets split-load slot `no` to file `fileNo` (no MS model, no extra parameter). */
void func_0052B448(s16 no, s32 fileNo)
{
    func_0052B4A0(no, fileNo, -1, -1);
}

/* from ovl/fmap/work/port/func_0052B470.c */
/* Sets split-load slot `no` to MS model `msNo` (no file). */
void func_0052B470(s16 no, s16 msNo)
{
    func_0052B4A0(no, -1, msNo, -1);
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052B4A0);

/* from ovl/fmap/work/port/func_0052B968.c */
/* Releases split-load slots 63 down to 0 (mode 0) or down to 1 (mode 1). */
void func_0052B968(u8 mode)
{
    s32 i;
    s32 last;

    switch (mode) {
    case 0:
        last = 0;
        break;
    case 1:
        last = 1;
        break;
    }
    for (i = 63; i >= last; i--) {
        func_0052B448(i, -1);
    }
}

/* from ovl/fmap/work/port/func_0052B9E8.c */
/* Returns 1 when no split load is busy (every slot idle, loaded or finished). */
s32 func_0052B9E8(void)
{
    u32 i;

    if (D_00578FAE) {
        return 0;
    }
    for (i = 0; i < 64; i++) {
        switch (FMAP_glb_bunkatsu[i].state) {
        case 0:
        case 4:
        case 8:
            break;
        default:
            return 0;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0052BA58.c */
/* Resets the 64 map-division (bunkatsu) slots: numbered, idle, no map loaded. */
void func_0052BA58(void)
{
    FmapBunkatsu *slot = FMAP_glb_bunkatsu;
    u32 i;

    for (i = 0; i < 64; i++) {
        slot->group = i;
        slot->state = 0;
        slot->fileNo = -1;
        slot++;
    }
}

/* from ovl/fmap/work/port/func_0052BA90.c */
/* Finds the 2x2 map blocks around the player (wrapping at the map edge), unloads the buffered blocks no
 * longer needed and loads the missing ones into free buffer slots. */
void func_0052BA90(s16 mapNo)
{
    FmapMapData *map;
    f32 baseX;
    f32 baseZ;
    f32 x;
    f32 z;
    s16 nearId[4];
    s16 id;
    s16 i;
    s16 j;
    s16 emptyId;

    baseX = FMAP_glb_player.pos[0];
    baseZ = FMAP_glb_player.pos[2] - 100.0f;
    map = FMAP_maddress(mapNo);
    if (map->unk11 != 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            x = baseX - (f32)((map->cellW - 100) / 2) + (f32)((map->cellW - 100) * j);
            z = baseZ - (f32)((map->cellH - 100) / 2) + (f32)((map->cellH - 100) * i);
            while (x > D_0061EC20) {
                x -= D_0061EC20;
            }
            while (x < 0.0f) {
                x += D_0061EC20;
            }
            while (z > D_0061EC24) {
                z -= D_0061EC24;
            }
            while (z < 0.0f) {
                z += D_0061EC24;
            }
            if (x >= 0.0f && x < (f32)(map->cellW * map->width) && z >= 0.0f && z < (f32)(map->cellH * map->height)) {
                id = map->grid[(s16)(z / map->cellH) * map->width + (s16)(x / map->cellW)];
            } else {
                id = -1;
            }
            nearId[i * 2 + j] = id;
        }
    }
    emptyId = -1;   /* kept in its own register by the original code */
    for (i = 0; i < 4; i++) {
        id = FMAP_glb_MapBuff[i];
        if (id != emptyId) {
            for (j = 0; j < 4; j++) {
                if (nearId[j] == id) {
                    break;
                }
            }
            if (j >= 4) {
                func_0052B448(i + 2, -1);
                FMAP_glb_MapBuff[i] = -1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        id = nearId[i];
        if (id == -1) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (FMAP_glb_MapBuff[j] == id) {
                break;
            }
        }
        if (j < 4) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (FMAP_glb_MapBuff[j] == -1) {
                FMAP_glb_MapBuff[j] = id;
                func_0052B448(j + 2, id + 0x43CB);
                break;
            }
        }
    }
}

/* from ovl/fmap/work/port/func_0052BF20.c */
/* Per-frame camera update of the field map: runs the camera mode's handler once the map is ready. */
void func_0052BF20(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s8 mode;
    s32 unused[4];   /* unused local of the original: gives the 0x30 stack frame */

    if (func_0052FD00(work->unk68) != 0) {
        return;
    }
    if (work->flags & 8) {
        return;
    }
    FMAP_maddress(work->unk68);
    mode = FMAP_glb_camera.mode;
    if (mode == -1) {
        return;
    }
    if (mode == 0) {
        func_0052BFA8();
    } else {
        func_0052CC08();
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052BFA8);

/* from ovl/fmap/work/port/func_0052CC08.c */
/* Event camera of the field map: places the camera around the target NPC/gate from a preset table and updates the B3D camera. */
void func_0052CC08(void)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapNpc *npc;
    FmapGatePoint *gate;
    FmapMdlObj *mdl;
    FmapCamPreset *preset;
    B3dCamera *camera;
    B3dV3d *vec;
    f32 pos[4];
    f32 ofs[4];
    f32 rot[4][4];
    f32 quatRot[4][4];
    B3dV3d target;
    B3dAlignedMatrix ltm;
    f32 scale;
    f32 rotY;
    f32 baseX;
    f32 baseY;
    f32 baseZ;
    s32 type;
    s32 zone;
    s32 step;
    s32 sector;

    switch (FMAP_ChkID(FMAP_glb_camera.dist)) {
    case 1:
    case 10:
        scale = 5.0f;
        type = 0;
        break;
    case 0:
        scale = 1.0f;
        switch (FMAP_getModelTaikei(FMAP_glb_camera.dist)) {
        case 0:
            type = 4;
            break;
        case 1:
            type = 5;
            break;
        case 3:
            type = 1;
            break;
        case 4:
            type = 0;
            break;
        case 5:
            type = 2;
            break;
        case 6:
            type = 3;
            break;
        case 7:
            type = 7;
            break;
        case 8:
            type = 8;
            break;
        default:
            type = 6;
            break;
        }
        break;
    default:
        scale = 1.0f;
        type = 6;
        break;
    }

    zone = FMAP_glb_camera.angle / 96;
    sector = FMAP_glb_camera.angle % 96 / 8;
    step = FMAP_glb_camera.angle % 96 % 8;
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    preset = &D_0057EED8[type][sector];
    if (func_0052FD00(work->unk68) != 0) {
        return;
    }
    map = FMAP_maddress(work->unk68);

    if (FMAP_glb_camera.moved == 0) {
        npc = FMAP_getNpcData(-1, -1, FMAP_glb_camera.dist);
        if (npc == NULL) {
            gate = func_00526080(map->unk88, FMAP_glb_camera.dist, -1);
            if (gate == NULL) {
                return;
            }
            pos[0] = gate->pos[0];
            pos[1] = gate->pos[1];
            pos[2] = gate->pos[2];
            baseX = gate->pos[0];
            baseY = gate->pos[1];
            baseZ = gate->pos[2];
            rotY = gate->rotY;
        } else {
            switch (FMAP_ChkID(npc->model)) {
            case 2:
            case 6:
            case 8:
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                break;
            default:
                mdl = (FmapMdlObj *)FMAP_MdlSerch(map->mdlList, -1, npc->model, npc->unk82);
                if (mdl == NULL) {
                    return;
                }
                if (mdl->model == -1) {
                    return;
                }
                B3D_ModelGetLTM(mdl->model, 1, &ltm);
                vec = &ltm.m.pos;
                pos[0] = vec->x;
                pos[1] = vec->y;
                pos[2] = vec->z;
                break;
            }
            baseX = npc->pos[0];
            baseY = npc->pos[1];
            baseZ = npc->pos[2];
            rotY = npc->rot[1];
        }

        pos[0] -= baseX;
        pos[1] -= baseY;
        pos[2] -= baseZ;
        ofs[0] = 0.0f;
        ofs[1] = 0.0f;
        ofs[2] = FMAP_glb_camera.fov;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, rotY);
        sceVu0ApplyMatrix(ofs, rot, ofs);
        pos[0] += ofs[0];
        pos[1] += ofs[1];
        pos[2] += ofs[2];
        ofs[0] = preset->ofs[0];
        ofs[1] = preset->ofs[1];
        ofs[2] = preset->ofs[2];
        sceVu0RotMatrixY(rot, rot, D_0057EE90[step]);
        sceVu0ApplyMatrix(ofs, rot, ofs);
        pos[0] += ofs[0];
        pos[1] += ofs[1];
        pos[2] += ofs[2];
        FMAP_glb_camera.unk60[0] = pos[0] * scale;
        FMAP_glb_camera.unk60[1] = pos[1] * scale;
        FMAP_glb_camera.unk60[2] = pos[2] * scale;
        B3D_QuatConvertToMatrix((B3dMatrix *)&ltm, preset->quat[0], preset->quat[1], preset->quat[2], preset->quat[3]);
        sceVu0UnitMatrix(quatRot);
        vec = &ltm.m.right;
        quatRot[0][0] = vec->x;
        quatRot[0][1] = vec->y;
        quatRot[0][2] = vec->z;
        vec = &ltm.m.up;
        quatRot[1][0] = vec->x;
        quatRot[1][1] = vec->y;
        quatRot[1][2] = vec->z;
        vec = &ltm.m.at;
        quatRot[2][0] = vec->x;
        quatRot[2][1] = vec->y;
        quatRot[2][2] = vec->z;
        sceVu0ApplyMatrix(pos, quatRot, D_0057EE70);
        sceVu0ApplyMatrix(pos, rot, pos);
        FMAP_glb_camera.moved = 1;
        FMAP_glb_camera.unk70[0] = FMAP_glb_camera.unk60[0] + pos[0];
        FMAP_glb_camera.unk70[1] = FMAP_glb_camera.unk60[1] + pos[1];
        FMAP_glb_camera.unk70[2] = FMAP_glb_camera.unk60[2] + pos[2];
    }

    if (FMAP_glb_camera.moved != 1) {
        return;
    }
    npc = FMAP_getNpcData(-1, -1, FMAP_glb_camera.dist);
    if (npc == NULL) {
        gate = func_00526080(map->unk88, FMAP_glb_camera.dist, -1);
        if (gate == NULL) {
            FMAP_glb_camera.moved = 0;
            return;
        }
        baseX = gate->pos[0];
        baseY = gate->pos[1];
        baseZ = gate->pos[2];
    } else {
        baseX = npc->pos[0];
        baseY = npc->pos[1];
        baseZ = npc->pos[2];
    }
    FMAP_glb_camera.unk20[0] = baseX + FMAP_glb_camera.unk60[0];
    FMAP_glb_camera.unk20[1] = baseY + FMAP_glb_camera.unk60[1];
    FMAP_glb_camera.unk20[2] = baseZ + FMAP_glb_camera.unk60[2];
    FMAP_glb_camera.unk30[0] = baseX + FMAP_glb_camera.unk70[0];
    FMAP_glb_camera.unk30[1] = baseY + FMAP_glb_camera.unk70[1];
    FMAP_glb_camera.unk30[2] = baseZ + FMAP_glb_camera.unk70[2];
    if (work->camera[0] == -1) {
        return;
    }
    camera = B3D_GetCamera(work->camera[0]);
    camera->unk34 = D_0057EEB0[zone][0];
    camera->unk38 = D_0057EEB0[zone][1];
    if (camera->unk38 <= camera->unk54) {
        camera->unk54 = camera->unk38 - 1.0f;
    }
    camera->unk3C = tan(preset->fov * 3.1415927f / 180.0f * 0.5f) * FMAP_glb_camera.speed;
    camera->unk40 = camera->unk3C * 0.75f;
    vec = &camera->matrix->pos;
    vec->x = FMAP_glb_camera.unk20[0];
    vec->y = FMAP_glb_camera.unk20[1];
    vec->z = FMAP_glb_camera.unk20[2];
    target.x = FMAP_glb_camera.unk30[0];
    target.y = FMAP_glb_camera.unk30[1];
    target.z = FMAP_glb_camera.unk30[2];
    B3D_SetMatrixLookAt(camera->matrix, &target, &D_0057EE80);
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052D2C8);

/* from ovl/fmap/work/port/func_0052DF10.c */
/* Evaluates a map condition (flag id in cond[0], bit 15 = negate; cond[1] bit 15 = never): 1 if it holds. */
s32 func_0052DF10(u16 *cond)
{
    u32 id;
    s32 state;

    if (cond[1] & 0x8000) {
        return 0;
    }
    id = cond[0] & 0x7FFF;
    if (id != 0) {
        if ((u16)(id - 0x514) < 0x2AB) {
            /* event flag bytes */
            id = (u16)(id - 0x514);
            if (!(cond[0] & 0x8000)) {
                if (GLB_DATA->unk22880[id] == 0) {
                    return 0;
                }
            } else {
                if (GLB_DATA->unk22880[id] != 0) {
                    return 0;
                }
            }
            return 1;
        } else if ((u16)(id - 0x7D0) < 0x2B2) {
            /* event arrays 0x60..0x62, 0x100 entries each */
            id = (u16)(id - 0x7D0);
            if (id < 0x100) {
                state = EvtGetHairetsu(0x60, id);
            } else if (id < 0x200) {
                state = EvtGetHairetsu(0x61, id - 0x100);
            } else {
                state = EvtGetHairetsu(0x62, id - 0x200);
            }
            id = state != 3;
            if (!(cond[0] & 0x8000)) {
                return id;
            }
            return id ^ 1;
        } else if (id == 0x30C6) {
            id = EvtGetHensu(0x54) != 0;
            if (!(cond[0] & 0x8000)) {
                return id;
            }
            return id ^ 1;
        } else if (id == 0x30C7) {
            id = EvtGetHensu(0x53) != 0;
            if (!(cond[0] & 0x8000)) {
                return id;
            }
            return id ^ 1;
        } else if ((u16)(id - 0x44C) < 6) {
            /* character slots of the fixed game data, 0xFF = empty */
            if (GLB_DATA->unkB89[id - 0x44C] == 0xFF) {
                return 0;
            }
        } else if ((u16)(id - 0x446) < 6) {
            if (GLB_DATA->unkB89[id - 0x446] == 0xFF) {
                return 0;
            }
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0052E0C8.c */
/* Returns the handle of the first model in the list whose number (cond[1] without bit 15) is no, or 0. */
s32 func_0052E0C8(s32 handle, s32 no)
{
    FmapModelObj *obj;

    for (; func_0052FD00(handle) == 0; handle = func_0052FD08(handle)) {
        obj = func_0052FCC0(handle);
        if ((obj->cond[1] & ~0x8000) == no) {
            return handle;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/FMAP_MdlSerch.c */
/* Finds the model in the list matching number, model id and kind (-1 = any); NULL if none. */
u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind)
{
    FmapModelObj *obj;

    for (; func_0052FD00(list) == 0; list = func_0052FD08(list)) {
        obj = func_0052FCC0(list);
        if ((no == -1 || (obj->cond[1] & ~0x8000) == no) && (id == -1 || obj->id == id)
            && (kind == -1 || (s16)obj->cond[2] == kind)) {
            return (u8 *)obj;
        }
    }
    return NULL;
}

/* from ovl/fmap/work/port/FMAP_AnHandleSerch.c */
/* Returns the animation handle (with the anim's bit 15) of the current map's model using animation anim, or -1. */
s16 FMAP_AnHandleSerch(s16 anim)
{
    s32 list;
    FmapModelObj *obj;

    if (anim == -1) {
        return -1;
    }
    anim &= 0x7FFF;
    list = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList;
    for (; func_0052FD00(list) == 0; list = func_0052FD08(list)) {
        obj = func_0052FCC0(list);
        if ((obj->animNo & 0x7FFF) == anim) {
            return obj->animHandle | (obj->animNo & 0x8000);
        }
    }
    return -1;
}

/* from ovl/fmap/work/port/FMAP_TxHandleSerch.c */
/* Returns the texture handle of the current map's model using texture tex, or -1. */
s16 FMAP_TxHandleSerch(s16 tex)
{
    s32 list;
    FmapModelObj *obj;

    if (tex == -1) {
        return -1;
    }
    list = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList;
    for (; func_0052FD00(list) == 0; list = func_0052FD08(list)) {
        obj = func_0052FCC0(list);
        if (obj->texNo == tex) {
            return obj->texHandle;
        }
    }
    return -1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MlHandleSerch);

/* from ovl/fmap/work/port/FMAP_getModelTaikei.c */
/* Returns the body type (taikei) of model id, or -1 when the id is not a plain model id. */
s32 FMAP_getModelTaikei(s16 id)
{
    if (FMAP_ChkID(id) != 0) {
        return -1;
    }
    return D_00577958[id - 1];
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052E418);

/* from ovl/fmap/work/port/func_0052EC30.c */
/* Deletes the field map's lights (3 on maps 0x298-0x2CC, else 2), its camera and its scene. */
s32 func_0052EC30(void)
{
    FmapTaskWork *work;
    s16 lightCount;
    s16 i;

    lightCount = 2;
    if (D_00578FB4 >= 0x298 && D_00578FB4 <= 0x2CC) {
        lightCount = 3;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    for (i = 0; i < lightCount; i++) {
        if (work->unk5C[i] != -1) {
            B3D_DelLight(work->unk5C[i]);
            work->unk5C[i] = -1;
        }
    }
    for (i = 0; i < 1; i++) {
        if (work->camera[i] != -1) {
            B3D_DelCamera(work->camera[i]);
            work->camera[i] = -1;
        }
    }
    for (i = 0; i < 1; i++) {
        if (work->unk58[i] != -1) {
            B3D_DelScene(work->unk58[i]);
            work->unk58[i] = -1;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0052ED78.c */
/* Registers a model in a B3D model slot: the given slot, or (slot == -1) the first free one of the slot bitmap; marks the slot used and counts it. */
s32 func_0052ED78(B3dChunkHeader *data, s32 texDicHandle, s32 slot)
{
    s16 i;
    s16 bit;

    if (slot == -1) {
        for (i = 0; i < 16; i++) {
            if (D_0061ECB0[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0061ECB0[i] >> bit) & 1)) {
                        break;
                    }
                }
                if (bit < 8) {
                    slot = i * 8 + bit;
                    break;
                }
            }
        }
    } else {
        slot -= 0x1A;
    }
    D_00578EE0[slot]++;
    D_0061ECB0[(s16)(slot / 8)] |= 1 << (slot % 8);
    return B3D_SetModel(data, texDicHandle, slot + 0x1A);
}

/* from ovl/fmap/work/port/func_0052EEB8.c */
/* Clones model id into a free (or the given) model handle from the 0x1A.. pool and returns the result. */
s32 func_0052EEB8(s32 id, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 16; i++) {
            if (D_0061ECB0[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0061ECB0[i] >> bit) & 1)) {
                        break;
                    }
                }
                if (bit < 8) {
                    handle = i * 8 + bit;
                    break;
                }
            }
        }
    } else {
        handle -= 0x1A;
    }
    D_00578EE0[handle]++;
    D_0061ECB0[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_CloneModel(id, handle + 0x1A);
}

/* from ovl/fmap/work/port/func_0052EFE8.c */
/* Frees a model handle of the 0x1A.. pool (clears its bitmap bit, drops its use count) and deletes the model. */
s32 func_0052EFE8(s32 handle)
{
    handle -= 0x1A;
    D_0061ECB0[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_00578EE0[handle]--;
    return B3D_DelModel(handle + 0x1A);
}

/* from ovl/fmap/work/port/func_0052F068.c */
/* Sets up a particle under a free (or the given) handle from the 0xC.. pool, resets its frame and returns the handle. */
s32 func_0052F068(B3dChunkHeader *data, s32 texDicHandle, s32 handle)
{
    s16 i;
    s16 bit;
    B3dParticle *particle;
    B3dMatrix *matrix;

    if (handle == -1) {
        for (i = 0; i < 1; i++) {
            if (D_0061ECC0[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0061ECC0[i] >> bit) & 1)) {
                        break;
                    }
                }
                if (bit < 8) {
                    handle = i * 8 + bit;
                    break;
                }
            }
        }
    } else {
        handle -= 0xC;
    }
    D_0061ECC0[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    handle += 0xC;
    B3D_SetParticle(data, texDicHandle, handle);
    particle = B3D_GetParticle(handle);
    particle->unkC = ((FmapTaskWork *)FMAP_glb_task_info->state)->unk58[D_0057EBC0];
    particle->unkA |= 0x11;
    matrix = &particle->clump->frame->modelling;
    matrix->right.x = 1.0f;
    matrix->right.y = 0.0f;
    matrix->right.z = 0.0f;
    matrix->up.x = 0.0f;
    matrix->up.y = 1.0f;
    matrix->up.z = 0.0f;
    matrix->at.x = 0.0f;
    matrix->at.y = 0.0f;
    matrix->at.z = 1.0f;
    matrix->pos.x = 0.0f;
    matrix->pos.y = 0.0f;
    matrix->pos.z = 0.0f;
    RwFrameUpdateObjects((B3dRwFrame *)particle->clump->frame);
    return handle;
}

/* from ovl/fmap/work/port/func_0052F228.c */
/* Deletes a particle and returns its handle. */
s32 func_0052F228(s32 handle)
{
    B3D_DelParticle(handle);
    return handle;
}

/* from ovl/fmap/work/port/func_0052F250.c */
/* Registers a texture dictionary under a free (or the given) handle from the 0x42.. pool. */
s32 func_0052F250(B3dChunkHeader *data, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 5; i++) {
            if (D_0061ECC8[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0061ECC8[i] >> bit) & 1)) {
                        break;
                    }
                }
                if (bit < 8) {
                    handle = i * 8 + bit;
                    break;
                }
            }
        }
    } else {
        handle -= 0x42;
    }
    D_00578EA0[handle]++;
    D_0061ECC8[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_SetTextureDictionary(data, handle + 0x42);
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052F380);

/* from ovl/fmap/work/port/FMAP_B3D_SetAnimation.c */
/* Registers an animation under a free (or the given) handle from the 0x17.. pool. */
s32 FMAP_B3D_SetAnimation(B3dChunkHeader *chunk, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 8; i++) {
            if (D_0061ECD0[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0061ECD0[i] >> bit) & 1)) {
                        break;
                    }
                }
                if (bit < 8) {
                    handle = i * 8 + bit;
                    break;
                }
            }
        }
    } else {
        handle -= 0x17;
    }
    D_00578F60[handle]++;
    D_0061ECD0[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_SetAnimation(chunk, handle + 0x17);
}

/* from ovl/fmap/work/port/FMAP_B3D_DelAnimation.c */
/* Frees an animation handle of the 0x17.. pool and deletes the animation. */
s32 FMAP_B3D_DelAnimation(s32 handle)
{
    handle &= 0x7FFF;
    handle -= 0x17;
    D_0061ECD0[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_00578F60[handle]--;
    return B3D_DelAnimation(handle + 0x17);
}

/* from ovl/fmap/work/port/FMAP_LDMS_SetModel.c */
/* Loads model modelId into field model slot no (removing a finished one first) and caches its parameters. */
s32 FMAP_LDMS_SetModel(u8 no, u16 modelId, u8 mode, u8 flags)
{
    s32 stat;
    s32 result;

    stat = LDMS_GetMSStat(no);
    switch (stat) {
    case 3:
        FMAP_LDMS_RemoveModel(no);
    case 0:
    case 1:
    case 2:
        break;
    }
    result = LDMS_SetModel(no, modelId, mode, flags);
    D_0057FC58[no] = result;
    D_0057FC68[no] = modelId;
    D_0057FC70[no] = flags;
    D_0057FC78[no] = 0xFF;
    return result;
}

/* from ovl/fmap/work/port/FMAP_LDMS_RemoveModel.c */
/* Removes field model slot no and resets its cached flags, light id and light mode. */
void FMAP_LDMS_RemoveModel(u8 no)
{
    LDMS_RemoveModel(no, D_0057FC70[no]);
    D_0057FC70[no] = 7;
    D_0057FC68[no] = 0xFF;
    D_0057FC78[no] = 0xFF;
}

/* from ovl/fmap/work/port/FMAP_LDMS_LightModelDisp.c */
/* Maps an MS number to its light-model id and shows the light model of slot no when id or mode changed. */
void FMAP_LDMS_LightModelDisp(s16 no, s16 msNo, s16 disp, s16 mode)
{
    s16 lightNo;

    if ((u16)(msNo - 0x44C) < 6) {
        lightNo = msNo - 0x44C;
    } else if ((u16)(msNo - 0x446) < 6) {
        lightNo = msNo - 0x446;
    } else if (msNo >= 0x401 && msNo < 0x40C) {
        lightNo = msNo - 0x3FB;
    } else if (msNo >= 0x40C && msNo < 0x417) {
        lightNo = msNo - 0x406;
    } else if (msNo >= 0x41A && msNo < 0x447) {
        lightNo = msNo - 0x400;
    } else if (msNo >= 0x2EE && msNo < 0x3FD) {
        lightNo = msNo - 0x2A7;
    }
    if (D_0057FC68[no] != lightNo || D_0057FC78[no] != mode) {
        LDMS_LightModelDisp(no, lightNo, disp, mode);
        D_0057FC78[no] = mode;
    }
}

/* from ovl/fmap/work/port/func_0052F810.c */
/* Initialises the field memory pool: handle table of handleNum entries, then one free block and an end marker. */
void func_0052F810(s32 size, s16 handleNum)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    s32 *table = D_00594BF0;
    FmapMemBlock *block;
    FmapMemBlock *last;
    s16 i;

    work->handleNum = handleNum;
    for (i = 0; i < work->handleNum; i++) {
        table[i] = -1;
    }
    table += work->handleNum;
    block = (FmapMemBlock *)table;
    block->prev = -1;
    block->next = size - work->handleNum * 4 - 12;
    block->handle = -1;
    last = (FmapMemBlock *)((u8 *)block + block->next);
    last->handle = handleNum;
    last->next = -1;
    last->prev = 0;
}

void func_0052F8B0(void) {
}

/* from ovl/fmap/work/port/func_0052F8B8.c */
/* Allocates size bytes from the field memory pool (first fit, splitting the free block) and returns its handle; hangs when full. */
u16 func_0052F8B8(u32 size, s16 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap = (u8 *)&D_00594BF0[work->handleNum];
    FmapMemBlock *block;
    FmapMemBlock *newBlock;
    s32 offset = 0;
    s32 splitOffset;
    u32 freeSize;
    s32 owner;

    size = (size + 15) & 0xFFFFFFFC;
    block = (FmapMemBlock *)heap;
    while (block->next != -1) {
        owner = block->handle;
        if (owner == -1) {
            freeSize = block->next - offset;
            if (size + sizeof(FmapMemBlock) < freeSize) {
                splitOffset = offset + size;
                newBlock = (FmapMemBlock *)(heap + splitOffset);
                newBlock->prev = offset;
                newBlock->next = block->next;
                newBlock->handle = owner;
                ((FmapMemBlock *)(heap + newBlock->next))->prev = splitOffset;
                block->next = splitOffset;
                block->handle = func_0052FBE0(offset, handle);
                return block->handle;
            }
            if (freeSize == size) {
                block->handle = func_0052FBE0(offset, handle);
                return block->handle;
            }
        }
        offset = block->next;
        block = (FmapMemBlock *)(heap + offset);
    }
    while (1) {
    }
}

/* from ovl/fmap/work/port/func_0052F9B8.c */
/* Frees a field memory block given by handle or by data address, merging it with free neighbours; returns 0 if unused. */
s32 func_0052F9B8(s32 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap;
    FmapMemBlock *block;
    FmapMemBlock *next;
    FmapMemBlock *prev;
    s32 offset;
    s32 i;

    if (handle > 0x100000) {
        for (i = 0; i < work->handleNum; i++) {
            if ((s32)FMAP_maddress(i) == handle) {
                handle = i;
                break;
            }
        }
    }
    work = (FmapMemWork *)FMAP_glb_task_info->state;
    heap = (u8 *)D_00594BF0;
    offset = ((s32 *)heap)[handle];
    if (offset == -1) {
        return 0;
    }
    ((s32 *)heap)[handle] = -1;
    heap += work->handleNum * 4; /* the pool starts after the handle table */
    block = (FmapMemBlock *)(heap + offset);
    block->handle = -1;
    next = (FmapMemBlock *)(heap + block->next);
    if (next->handle == -1) {
        block->next = next->next;
        next = (FmapMemBlock *)(heap + next->next);
        next->prev = offset;
    }
    if (block->prev != -1) {
        prev = (FmapMemBlock *)(heap + block->prev);
        if (prev->handle == -1) {
            prev->next = block->next;
            next->prev = block->prev;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0052FAE0.c */
/* Compacts the field memory pool by one step: moves the first used block that follows a free block down into it. */
void func_0052FAE0(void)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap;
    FmapMemBlock *block;
    FmapMemBlock *used;
    u8 *src;
    u8 *dst;
    s32 offset;
    s32 usedOffset;
    s32 afterOffset;
    s32 prevOffset;
    FmapMemBlock *after;
    s32 len;
    s32 n;

    heap = (u8 *)&D_00594BF0[work->handleNum];
    offset = 0;
    block = (FmapMemBlock *)heap;
    while (block->next != -1) {
        usedOffset = block->next;
        if (block->handle == -1) {
            used = (FmapMemBlock *)(heap + usedOffset);
            afterOffset = used->next;
            if (afterOffset != -1) {
                len = afterOffset - usedOffset;
                src = (u8 *)used;
                prevOffset = block->prev;
                dst = (u8 *)block;
                after = (FmapMemBlock *)(heap + afterOffset);
                for (n = 0; n < len; n++) {
                    *dst++ = *src++;
                }
                block->next = offset + len;
                block->prev = prevOffset;
                D_00594BF0[block->handle] = offset;
                /* the space left behind becomes a free block (merged with a following free one) */
                used = (FmapMemBlock *)(heap + block->next);
                used->prev = offset;
                used->next = afterOffset;
                used->handle = -1;
                if (after->handle == -1) {
                    used->next = after->next;
                }
                used = (FmapMemBlock *)(heap + used->next);
                used->prev = block->next;
                return;
            }
        }
        offset = usedOffset;
        block = (FmapMemBlock *)(heap + offset);
    }
}

/* from ovl/fmap/work/port/func_0052FBE0.c */
/* Stores a block offset in the field memory handle table; handle -1 takes the first free handle from 1 on. */
u16 func_0052FBE0(s32 offset, s16 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    s32 *table = D_00594BF0;
    s16 i;

    if (handle == -1) {
        for (i = 1; i < work->handleNum; i++) {
            if (table[i] == -1) {
                break;
            }
        }
        handle = i;
    }
    table[handle] = offset;
    return handle;
}

/* from ovl/fmap/work/port/FMAP_maddress.c */
/* Returns the data address of field memory handle no (just after its block header), or -1 if unused. */
FmapMapData *FMAP_maddress(s16 no)
{
    s32 *table = D_00594BF0;
    s32 offset = table[no];
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap;

    if (offset == -1) {
        return (FmapMapData *)offset;
    }
    heap = (u8 *)&table[work->handleNum];
    return (FmapMapData *)(heap + offset + sizeof(FmapMemBlock));
}

/* from ovl/fmap/work/port/func_0052FCC0.c */
/* Resolves a list handle: a small number is a map number (looked up), anything else is already a pointer. */
void *func_0052FCC0(s32 handle)
{
    if ((u32)(handle - 1) < 0xFFFFF) {
        return FMAP_maddress(handle);
    }
    return (void *)handle;
}

/* from ovl/fmap/work/port/func_0052FD00.c */
/* Returns 1 if a list handle is the end of the list (0). */
s32 func_0052FD00(s32 handle)
{
    return handle == 0;
}

/* from ovl/fmap/work/port/func_0052FD08.c */
/* Returns the handle of the next element after `handle`. */
s32 func_0052FD08(s32 handle)
{
    return ((FmapListNode *)func_0052FCC0(handle))->next;
}

/* from ovl/fmap/work/port/func_0052FD28.c */
/* Inserts element `handle` at the head of the doubly linked list `*list`. */
void func_0052FD28(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_0052FCC0(handle);
    if (*list != 0) {
        ((FmapListNode *)func_0052FCC0(*list))->prev = handle;
    }
    node->prev = 0;
    node->next = *list;
    *list = handle;
}

/* from ovl/fmap/work/port/func_0052FD90.c */
/* Unlinks element `handle` from the doubly linked list `*list`. */
void func_0052FD90(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_0052FCC0(handle);
    if (node->prev != 0) {
        ((FmapListNode *)func_0052FCC0(node->prev))->next = node->next;
    } else {
        *list = node->next;
    }
    if (node->next != 0) {
        ((FmapListNode *)func_0052FCC0(node->next))->prev = node->prev;
    }
}

/* from ovl/fmap/work/port/FMAP_DISC_RegistReadFile.c */
/* Starts reading file `fileId` unless a read or cancel of the same file is still pending (then returns -1). */
s8 FMAP_DISC_RegistReadFile(u16 fileId, u8 type, u32 arg2)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if ((D_00614BF0[i] != -1 || D_00614C00[i] != -1) && fileId == D_00614C10[i]) {
            return -1;
        }
    }
    return _DISC_RegistReadFile(fileId, type, arg2);
}

/* from ovl/fmap/work/port/func_0052FEA0.c */
/* Clears the table of pending read cancels. */
void func_0052FEA0(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        D_00614BF0[i] = -1;
        D_00614C00[i] = -1;
    }
}

/* from ovl/fmap/work/port/func_0052FEF0.c */
/* Advances the pending read cancels: issues cancels that the disc accepted, and drops the ones that have finished. */
void func_0052FEF0(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if (D_00614BF0[i] != -1 && DISC_ReadCancel(D_00614BF0[i]) != -2) {
            D_00614C00[i] = D_00614BF0[i];
            D_00614BF0[i] = -1;
        }
        if (D_00614C00[i] != -1) {
            if ((s16)DISC_CancelChk(D_00614C00[i]) != 0) {
                D_00614C00[i] = -1;
            }
        }
    }
}

/* from ovl/fmap/work/port/FMAP_DISC_ReadCancelIsEnd.c */
/* Returns 1 when no cancelled disc read is still pending in either cancel list. */
s32 FMAP_DISC_ReadCancelIsEnd(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if (D_00614BF0[i] != -1 || D_00614C00[i] != D_00614BF0[i]) {
            return 0;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_DISC_ReadCancel.c */
/* Cancels a disc read; if the cancel is deferred, remembers the read id and file in a free slot. */
void FMAP_DISC_ReadCancel(s16 readId, s16 fileNo)
{
    s16 i;

    switch (DISC_ReadCancel(readId)) {
    case -1:
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (D_00614BF0[i] == -1 && D_00614C00[i] == -1) {
                D_00614C00[i] = readId;
                D_00614C10[i] = fileNo;
                return;
            }
        }
        break;
    case -2:
        for (i = 0; i < 8; i++) {
            if (D_00614BF0[i] == -1 && D_00614C00[i] == -1) {
                D_00614BF0[i] = readId;
                D_00614C10[i] = fileNo;
                return;
            }
        }
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_sakiyomi_open.c */
/* Starts the preload ("sakiyomi") task and clears its request tables. */
void FMAP_sakiyomi_open(void)
{
    Task *task;

    task = SYS_RgstTask(func_005304D8, 0x90, 0x18);
    task->state[0] = 0;
    FMAP_glb_task_saki_info = (s32)task;
    func_0052FEA0();
    func_00530230();
}

/* from ovl/fmap/work/port/FMAP_sakiyomi_close.c */
/* Stops the preload task: deletes it now if no cancelled read is pending, else asks it to finish. */
void FMAP_sakiyomi_close(void)
{
    u8 *state;

    state = ((Task *)FMAP_glb_task_saki_info)->state;
    func_005308A8();
    if (FMAP_DISC_ReadCancelIsEnd()) {
        *state = 0xFF;
        SYS_DelTask((Task *)FMAP_glb_task_saki_info);
        FMAP_glb_task_saki_info = 0;
    } else {
        *state = 0xFE;
    }
}

/* from ovl/fmap/work/port/FMAP_sakiyomi_closeIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 FMAP_sakiyomi_closeIsEnd(void)
{
    return FMAP_glb_task_saki_info == 0;
}

/* from ovl/fmap/work/port/func_00530230.c */
/* Empties the preload task's request list. */
void func_00530230(void)
{
    FmapSakiWork *work;
    s16 i;

    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        work->fileNo[i] = -1;
        work->readId[i] = -1;
    }
    work->cur = 0;
}

/* from ovl/fmap/work/port/func_00530288.c */
/* Advances one preload request: starts its disc read, then opens/expands the file once loaded. */
void func_00530288(s16 no)
{
    FmapSakiWork *work;
    s16 slot;
    s16 readId;

    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    slot = work->readId[no];
    if (slot == -1) {
        switch (work->mode[no]) {
        case 0:
            if (FIFO_CheckID(DISC_GetFifoId(work->fileNo[no]), 0) == 1) {
                work->fileNo[no] = slot;
            } else if ((readId = FMAP_DISC_RegistReadFile(work->fileNo[no], 4, 0xFFFFFFFF)) >= 0 || readId < -2) {
                work->readId[no] = readId;
            }
            break;
        case 1:
            if (FIFO_CheckID(DISC_GetFifoId(work->fileNo[no]), 0) == 1) {
                work->fileNo[no] = slot;
            } else if ((readId = FMAP_DISC_RegistReadFile(work->fileNo[no], 4, 0xFFFFFFFF)) >= 0 || readId < -2) {
                work->readId[no] = readId;
            }
            break;
        case 2:
            if (FIFO_CheckID(work->fileNo[no], 0) == 1) {
                work->fileNo[no] = slot;
            } else if ((readId = FMAP_DISC_RegistReadFile(work->fileNo[no], 2, 0xFFFFFFFF)) >= 0 || readId < -2) {
                work->readId[no] = readId;
            }
            break;
        case 3:
            if (FIFO_CheckID(work->fileNo[no], 0) == 1) {
                work->fileNo[no] = slot;
            } else if ((readId = FMAP_DISC_RegistReadFile(work->fileNo[no], 2, 0xFFFFFFFF)) >= 0 || readId < -2) {
                work->readId[no] = readId;
            }
            break;
        }
    }
    if (work->readId[no] >= 0 && DISC_ReadEndChk(work->readId[no]) == 1) {
        switch (work->mode[no]) {
        case 0:
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->fileNo[no])));
            work->fileNo[no] = -1;
            work->readId[no] = -1;
            break;
        case 1:
            work->readId[no] = -2;
            break;
        case 2:
            DISC_RegistTenkai(work->fileNo[no], 1, 0);
            work->fileNo[no] = -1;
            work->readId[no] = -1;
            break;
        case 3:
            work->readId[no] = -2;
            break;
        }
    }
}

/* from ovl/fmap/work/port/func_005304D8.c */
/* Preload task: services the next pending request round-robin and handles the close request. */
void func_005304D8(Task *task)
{
    FmapSakiWork *work;
    s16 i;

    func_0052FEF0();
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        s16 cur = work->cur;

        if (work->fileNo[cur] != -1 && work->readId[cur] != -2) {
            func_00530288(cur);
            break;
        }
        work->cur++;
        if (work->cur >= 20) {
            work->cur = 0;
        }
    }
    switch (work->state) {
    case 0xFE:
        func_005308A8();
        if (!FMAP_DISC_ReadCancelIsEnd()) {
            break;
        }
        work->state = 0xFF;
    case 0xFF:
        SYS_DelTask((Task *)FMAP_glb_task_saki_info);
        FMAP_glb_task_saki_info = 0;
        break;
    }
}

/* from ovl/fmap/work/port/func_005305E8.c */
/* Queues a file for preloading unless it is already loaded/split or already queued. */
void func_005305E8(s16 fileNo, s16 mode)
{
    FmapSakiWork *work;
    s16 i;
    s16 slot;

    if (FMAP_glb_task_saki_info == 0) {
        return;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 64; i++) {
        if (FMAP_glb_bunkatsu[i].fileNo == fileNo) {
            return;
        }
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] == fileNo) {
            return;
        }
    }
    slot = work->cur;
    for (i = 0; i < 20; i++) {
        if (work->fileNo[slot] == -1) {
            work->fileNo[slot] = fileNo;
            work->readId[slot] = -1;
            work->mode[slot] = mode;
            break;
        }
        slot++;
        if (slot >= 20) {
            slot = 0;
        }
    }
}

/* from ovl/fmap/work/port/func_00530700.c */
/* Removes a file from the preload list, finishing (open/expand) or cancelling its disc read. */
void func_00530700(s16 fileNo)
{
    FmapSakiWork *work;
    s16 i;
    s16 readId;
    register s32 sentinel __asm__("$2");

    if (FMAP_glb_task_saki_info == 0) {
        return;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] != fileNo) {
            continue;
        }
        readId = work->readId[i];
        if (readId == -2) {
            switch (work->mode[i]) {
            case 0:
                break;
            case 1:
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->fileNo[i])));
                break;
            case 2:
                break;
            case 3:
                DISC_RegistTenkai(work->fileNo[i], 1, 0);
                break;
            }
        } else if (readId != ({
            sentinel = -1;
            __asm__ ("" : "+r"(sentinel));
            sentinel;
        })) {
            if (DISC_ReadEndChk(work->readId[i]) != 1) {
                FMAP_DISC_ReadCancel(work->readId[i], work->fileNo[i]);
            } else {
                switch (work->mode[i]) {
                case 0:
                case 1:
                    FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->fileNo[i])));
                    break;
                case 2:
                case 3:
                    DISC_RegistTenkai(work->fileNo[i], 1, 0);
                    break;
                }
            }
        }
        work->readId[i] = -1;
        work->fileNo[i] = -1;
    }
}

/* from ovl/fmap/work/port/func_005308A8.c */
/* Removes every file from the preload list. */
void func_005308A8(void)
{
    FmapSakiWork *work;
    s16 i;

    if (FMAP_glb_task_saki_info == 0) {
        return;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] != -1) {
            func_00530700(work->fileNo[i]);
        }
    }
}

/* from ovl/fmap/work/port/func_00530930.c */
/* Returns 1 while a file of the preload list is still loading; finishes and frees a loaded entry. */
s32 func_00530930(s16 fileNo)
{
    FmapSakiWork *work;
    s16 i;
    s16 readId;

    if (FMAP_glb_task_saki_info == 0) {
        return 0;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return 0;
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] != fileNo) {
            continue;
        }
        readId = work->readId[i];
        if (readId == -1) {
            work->fileNo[i] = -1;
            return 0;
        }
        switch (work->mode[i]) {
        case 0:
            break;
        case 1:
            if (readId != -2) {
                return 1;
            }
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->fileNo[i])));
            work->readId[i] = -1;
            work->fileNo[i] = -1;
            return 0;
        case 2:
            break;
        case 3:
            if (readId == -2) {
                DISC_RegistTenkai(work->fileNo[i], 1, 0);
                work->readId[i] = -1;
                work->fileNo[i] = -1;
                return 0;
            }
            break;
        }
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/func_00530A68.c */
/* Returns 1 when every request of the preload list has finished loading (or the list is empty). */
s32 func_00530A68(void)
{
    FmapSakiWork *work;
    s16 i;

    if (FMAP_glb_task_saki_info == 0) {
        return 1;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return 1;
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] != -1 && work->readId[i] != -2) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530AE0);

/* from ovl/fmap/work/port/func_00530C60.c */
/* Projects vec onto the direction of axis: out = normalize(axis) * dot(vec, normalize(axis)). */
void func_00530C60(f32 out[4], f32 vec[4], f32 axis[4])
{
    f32 dir[4];
    f32 dot;

    sceVu0Normalize(dir, axis);
    dot = sceVu0InnerProduct(vec, dir);
    out[0] = dir[0] * dot;
    out[1] = dir[1] * dot;
    out[2] = dir[2] * dot;
    out[3] = 1.0f;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530CD8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530F60);

/* from ovl/fmap/work/port/FMAP_MoveAutoOFF.c */
/* Turns automatic player movement off (sets flag 0x40 of the field map task). */
void FMAP_MoveAutoOFF(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->flags |= 0x40;
}

/* from ovl/fmap/work/port/FMAP_MoveAutoON.c */
/* Turns automatic player movement back on (clears flag 0x40 of the field map task). */
void FMAP_MoveAutoON(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->flags &= ~0x40;
}

/* from ovl/fmap/work/port/FMAP_PreloadObj.c */
/* Starts preloading the model file(s) of map object `id` (file chosen by the id's group). */
void FMAP_PreloadObj(s16 id, s8 mode)
{
    s16 no;
    s16 i;

    switch (FMAP_ChkID(id)) {
    case 0:
    case 4:
        func_005305E8(D_0058AAC0[id - 1], mode);
        break;
    case 12:
        func_005305E8(0x637C, mode);
        break;
    case 10:
        func_005305E8(D_0058AA78[id - 0x2E4], mode);
        break;
    case 5:
        func_005305E8(0x4ED3, mode);
        break;
    case 3:
        no = -1;
        for (i = 0; D_00577A98[i].id != -1; i++) {
            if (D_00577A98[i].id == id) {
                no = D_00577A98[i].no;
                break;
            }
        }
        if (no == -1) {
            no = 1;
            if (id <= 0x86A) {
                no = 0;
            }
        }
        func_005305E8(D_0058AFA0[no], mode);
        break;
    case 8:
        func_005305E8(D_0058AFB0[FMAP_getCokpitID(id)].face0, mode);
        if (D_0058AFB0[FMAP_getCokpitID(id)].face1 != -1) {
            func_005305E8(D_0058AFB0[FMAP_getCokpitID(id)].face1, mode);
        }
        break;
    case 7:
        func_005305E8(D_0058B018[id - 0x1388], mode);
        break;
    }
}

/* from ovl/fmap/work/port/func_005314A0.c */
/* Creates map object `id` on the loaded field map (an NPC from the template record, or a split model). */
void func_005314A0(s16 id)
{
    FmapMapData *map;
    FmapNpcEntry *npc;
    FmapObjTemplate *tmpl;
    s16 face;

    switch (FMAP_ChkID(id)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 8:
    case 10:
    case 12:
        map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
        if (func_00525F38(map->unk88, -1, -1, id, -1) == 0) {
            tmpl = &D_0057FC80;
            tmpl->unk3A = id;
            tmpl->unk3C = id;
            if ((u32)(id - 1) < 0x139) {
                face = func_00529F08(id, 2);
                tmpl->unk74 = face;
            } else {
                face = -1;
                tmpl->unk74 = face;
            }
            tmpl->unk72 = face;
            func_0052A738((u8 *)&D_0057FC80, 0xE0, -1, id);
        }
        if (FMAP_ChkID(id) == 10) {
            npc = (FmapNpcEntry *)func_00525F38(map->unk88, -1, -1, id, -1);
            if (npc != NULL) {
                switch (id) {
                case 0x2E4:
                    npc->unkC = 17.0f;
                    npc->radius = 18.0f;
                    break;
                case 0x2E5:
                    npc->unkC = 17.0f;
                    npc->radius = 18.0f;
                    break;
                }
            }
        }
        break;
    case 7:
        func_0052B448(func_0052ADE8(1), D_0058B018[id - 0x1388]);
        break;
    }
    D_00578FAE = 1;
}

/* from ovl/fmap/work/port/FMAP_CreateObj.c */
/* Creates map object `id` now if the field map is loaded, otherwise queues it for later creation. */
void FMAP_CreateObj(s16 id)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        if (work != NULL && FMAP_maddress(work->unk68) != NULL) {
            func_005314A0(id);
            return;
        }
    }
    D_0061EC30[D_00578FAC++] = id;
}

/* from ovl/fmap/work/port/FMAP_CreateObjStatAll.c */
/* Returns 1 once every requested map object has been created (nothing left loading). */
s32 FMAP_CreateObjStatAll(void)
{
    FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    return func_0052B9E8() == 0;
}

/* from ovl/fmap/work/port/func_005316F0.c */
/* Counts the blocks of every list of the current map (models, hits, NPCs, events, encounters) that use split-model slot `no`. */
s16 func_005316F0(s16 no)
{
    FmapMapData *map;
    FmapMdlBlock *block;
    FmapEncBlock *enc;
    s32 handle;
    s16 count;

    count = 0;
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    for (handle = map->mdlList; !func_0052FD00(handle);) {
        block = func_0052FCC0(handle);
        handle = func_0052FD08(handle);
        if (block->mapNo == no) {
            count++;
        }
    }
    for (handle = map->unk88; !func_0052FD00(handle);) {
        block = func_0052FCC0(handle);
        handle = func_0052FD08(handle);
        if (block->mapNo == no) {
            count++;
        }
    }
    for (handle = map->hitList; !func_0052FD00(handle);) {
        block = func_0052FCC0(handle);
        handle = func_0052FD08(handle);
        if (block->mapNo == no) {
            count++;
        }
    }
    for (handle = map->unk8C; !func_0052FD00(handle);) {
        block = func_0052FCC0(handle);
        handle = func_0052FD08(handle);
        if (block->mapNo == no) {
            count++;
        }
    }
    for (handle = map->unk90; !func_0052FD00(handle);) {
        enc = func_0052FCC0(handle);
        handle = func_0052FD08(handle);
        if (enc->mapNo == no) {
            count++;
        }
    }
    return count;
}

/* from ovl/fmap/work/port/FMAP_DeleteObj.c */
/* Deletes map object `id`: its NPC entry (or the whole NPC block), or the models that belong to it. */
void FMAP_DeleteObj(s16 id)
{
    FmapMapData *map;
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    FmapNpcEntry *found;
    s32 handle;
    s32 mdlHandle;
    s32 hit;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    switch (FMAP_ChkID(id)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 8:
    case 10:
    case 12:
        hit = 0;
        for (handle = map->unk88; !func_0052FD00(handle);) {
            block = func_0052FCC0(handle);
            handle = func_0052FD08(handle);
            npc = block->entry;
            for (i = 0; i < block->entryNum; i++) {
                switch (npc->type) {
                case 0:
                case 1:
                case 2:
                    found = npc;
                    if (npc->id == id) {
                        hit = 1;
                    }
                    break;
                }
                if (hit) {
                    /* entryNum and gateNum read as one word: a block with this single entry and no gates */
                    if (*(s32 *)&block->entryNum == 1) {
                        func_0052FD90(&map->unk88, (s32)block);
                        FMAP_NpcDelete(block);
                        func_0052F9B8((s32)block);
                    } else {
                        found->flags |= 0x8000;
                    }
                    break;
                }
                switch (npc->type) {
                case 0:
                case 1:
                case 2:
                    npc++;
                    break;
                }
            }
            if (hit) {
                break;
            }
        }
        break;
    case 7:
        /* the model list is walked with the same pointer variable (npc) as the NPC entries */
        for (mdlHandle = map->mdlList; !func_0052FD00(mdlHandle);) {
            npc = func_0052FCC0(mdlHandle);
            mdlHandle = func_0052FD08(mdlHandle);
            if ((((FmapMdlBlock *)npc)->unk16 & 0x7FFF) == id) {
                if (func_005316F0(((FmapMdlBlock *)npc)->mapNo) == 1) {
                    func_0052B448(((FmapMdlBlock *)npc)->mapNo, -1);
                } else {
                    func_0052FD90(&map->mdlList, (s32)npc);
                    func_00529C58((FmapModelObj *)npc);
                    func_0052F9B8((s32)npc);
                }
            }
        }
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_PreloadObjCancelAll.c */
/* Removes the fade task and its resources. */
void FMAP_PreloadObjCancelAll(void)
{
    func_005308A8();
}

/* from ovl/fmap/work/port/FMAP_setSceneModel.c */
/* Shows or hides (`disp`) model `id` of the current field map; map ids of group 8 also switch their companion model id + 0x16. */
void FMAP_setSceneModel(s16 id, s16 disp)
{
    FmapMapData *map;
    FmapModelObj *mdl;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        switch (mdl->type) {
        case 0:
            if (mdl->handle != -1) {
                B3D_GetModel(mdl->handle)->unk8 = disp;
            }
            if (mdl->kage != -1) {
                B3D_GetModel(mdl->kage & 0x7FFF)->unk8 = disp;
            }
            if (mdl->handle != -1 && FMAP_ChkID(id) == 1) {
                for (i = 0; i < 6; i++) {
                    if (mdl == (FmapModelObj *)&FMAP_glb_customMsModel[i]) {
                        break;
                    }
                }
                if (i < 6) {
                    LDMS_SceneSetModel(mdl->handle, disp);
                }
            }
            break;
        case 1:
            break;
        case 2:
            if (mdl->handle != -1) {
                B3D_GetParticle(mdl->handle)->unkC = disp;
            }
            break;
        }
        func_00528790(mdl, 1);
    }
    if (FMAP_ChkID(id) == 8) {
        mdl = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, id + 0x16, -1);
        if (mdl != NULL) {
            switch (mdl->type) {
            case 0:
                if (mdl->handle != -1) {
                    B3D_GetModel(mdl->handle)->unk8 = disp;
                }
                if (mdl->kage != -1) {
                    B3D_GetModel(mdl->kage & 0x7FFF)->unk8 = disp;
                }
                break;
            case 1:
                break;
            case 2:
                if (mdl->handle != -1) {
                    B3D_GetParticle(mdl->handle)->unkC = disp;
                }
                break;
            }
            func_00528790(mdl, 1);
        }
    }
}

/* from ovl/fmap/work/port/FMAP_setLocateModel.c */
/* Moves NPC/model `id` of the current field map onto the position and rotation of gate point `gate`. */
void FMAP_setLocateModel(s16 id, s16 gate)
{
    FmapMapData *map;
    FmapGatePoint *point;
    FmapNpc *npc;
    FmapModelObj *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    point = func_00526080(map->unk88, gate, -1);
    if (point == NULL) {
        return;
    }
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, id, -1, -1);
    if (npc != NULL) {
        npc->pos[0] = point->pos[0];
        npc->pos[1] = point->pos[1];
        npc->pos[2] = point->pos[2];
        npc->rot[0] = point->rotX;
        npc->rot[1] = point->rotY;
        npc->rot[2] = point->rotZ;
        npc->flags |= 0x200;
    }
    mdl = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        mdl->pos[0] = point->pos[0];
        mdl->pos[1] = point->pos[1];
        mdl->pos[2] = point->pos[2];
        mdl->rot[0] = point->rotX;
        mdl->rot[1] = point->rotY;
        mdl->rot[2] = point->rotZ;
        func_00528790(mdl, 1);
    }
}

/* from ovl/fmap/work/port/FMAP_setLocateModelXYZ.c */
/* Moves NPC/model `id` of the current field map to the position (x, y, z). */
void FMAP_setLocateModelXYZ(s16 id, f32 x, f32 y, f32 z)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapModelObj *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, id, -1, -1);
    if (npc != NULL) {
        npc->pos[0] = x;
        npc->pos[1] = y;
        npc->pos[2] = z;
        npc->flags |= 0x200;
    }
    mdl = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        mdl->pos[0] = x;
        mdl->pos[1] = y;
        mdl->pos[2] = z;
        func_00528790(mdl, 1);
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setRotetoModelXYZ);

/* from ovl/fmap/work/port/FMAP_setRotetoModelQut.c */
/* Sets the rotation of NPC/model `id` of the current field map from the quaternion (qx, qy, qz, qw). */
void FMAP_setRotetoModelQut(s16 id, f32 qx, f32 qy, f32 qz, f32 qw)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapModelObj *mdl;
    f32 rot[3];

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    func_0051AFF8(&rot[0], &rot[1], &rot[2], qx, qy, qz, qw);
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, id, -1, -1);
    if (npc != NULL) {
        npc->rot[0] = rot[0];
        npc->rot[1] = rot[1];
        npc->rot[2] = rot[2];
        npc->flags |= 0xA00;
    }
    mdl = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        mdl->rot[0] = rot[0];
        mdl->rot[1] = rot[1];
        mdl->rot[2] = rot[2];
        func_00528790(mdl, 1);
    }
}

/* from ovl/fmap/work/port/FMAP_setTurnModel1.c */
/* Turns NPC `id` towards NPC `target` (or gate point `target` when there is no such NPC) at turn rate `rate`. */
void FMAP_setTurnModel1(s16 id, s16 target, f32 rate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapNpc *other;
    FmapGatePoint *point;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, id, -1, -1);
    if (npc != NULL) {
        other = (FmapNpc *)func_00525F38(map->unk88, -1, target, -1, -1);
        if (other != NULL) {
            FMAP_setNpcLookAtPos(npc, other->pos[0], other->pos[1], other->pos[2], rate);
            npc->flags |= 0xA00;
        } else {
            point = func_00526080(map->unk88, target, -1);
            if (point != NULL) {
                FMAP_setNpcLookAtPos(npc, point->pos[0], point->pos[1], point->pos[2], rate);
                npc->flags |= 0xA00;
            }
        }
    }
}

/* from ovl/fmap/work/port/FMAP_setTurnModel2.c */
/* Turns NPC `id` to the facing of gate point `target` (or of NPC `target` when there is no such gate point). */
void FMAP_setTurnModel2(s16 id, s16 target, f32 rate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapNpc *other;
    FmapGatePoint *point;
    f32 rotY;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, id, -1, -1);
    point = func_00526080(map->unk88, target, -1);
    if (point != NULL) {
        rotY = point->rotY;
    } else {
        other = (FmapNpc *)func_00525F38(map->unk88, -1, target, -1, -1);
        if (other == NULL) {
            return;
        }
        rotY = other->rot[1];
    }
    FMAP_setNpcLook(npc, rotY, rate);
    npc->flags |= 0xA00;
}

/* from ovl/fmap/work/port/FMAP_setTurnModel3.c */
/* Turns NPC `id` to the absolute facing `deg` (degrees) at turn rate `rate`. */
void FMAP_setTurnModel3(s16 id, s16 deg, f32 rate)
{
    FmapMapData *map;
    FmapNpc *npc;
    f32 rotY;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, id, -1, -1);
    if (npc == NULL) {
        return;
    }
    /* The original tests the angle before it is computed (uninitialised). */
    if (rotY < 180.0f) {
        rotY = (f32)deg * 3.141592653589793 / 180.0;
    } else {
        rotY = (f32)(deg - 180) * -3.141592653589793 / 180.0;
    }
    FMAP_setNpcLook(npc, rotY, rate);
    npc->flags |= 0xA00;
}

/* from ovl/fmap/work/port/FMAP_setTurnModel4.c */
/* Turns NPC `id` by `deg` degrees relative to its current facing at turn rate `rate`. */
void FMAP_setTurnModel4(s16 id, s16 deg, f32 rate)
{
    FmapMapData *map;
    FmapNpc *npc;
    f32 rotY;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, id, -1, -1);
    if (npc == NULL) {
        return;
    }
    /* The original tests the angle before it is computed (uninitialised). */
    if (rotY < 180.0f) {
        rotY = (f32)deg * 3.141592653589793 / 180.0;
    } else {
        rotY = (f32)(deg - 180) * -3.141592653589793 / 180.0;
    }
    rotY += npc->rot[1];
    if (rotY > 3.1415927f) {
        rotY -= 6.2831855f;
    } else if (rotY < -3.1415927f) {
        rotY += 6.2831855f;
    }
    FMAP_setNpcLook(npc, rotY, rate);
    npc->flags |= 0xA00;
}

/* from ovl/fmap/work/port/FMAP_statTurnModel.c */
/* Returns 1 while model `model` of the current map is still turning, 0 when it is done or missing. */
s32 FMAP_statTurnModel(s16 model)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        return FMAP_chkNpcLookAtIsEnd(npc) == 0;
    }
    return 0;
}

/* from ovl/fmap/work/port/FMAP_playMotionModel.c */
/* Plays motion `motion` on model `model`: face motions (0x12C0..0x12E7) go to the neck/face, others start the body animation. */
void FMAP_playMotionModel(s16 model, s16 motion)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        if (motion >= 0x12C0 && motion < 0x12E8) {
            FMAP_playNeckModel(model, motion);
        } else {
            FMAP_setNpcAnime(npc, motion, 1, 1.0f, 999.0f);
            npc->flags |= 0x800;
        }
    }
}

/* from ovl/fmap/work/port/FMAP_playKihonMotionModel.c */
/* Puts model `model` back into its basic (standing) animation. */
void FMAP_playKihonMotionModel(s16 model)
{
    FmapNpc *npc;
    s16 anime;

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        switch (FMAP_ChkID(npc->model)) {
        case 0:
            anime = npc->animeIdle;
            if (anime == -1) {
                anime = func_00529F08(npc->model, 2);
            }
            break;
        case 1:
            anime = func_00529F08(npc->model, 1);
            break;
        }
        FMAP_setNpcAnime(npc, anime, 1, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
    }
}

/* from ovl/fmap/work/port/FMAP_seekMotionModel.c */
/* Moves the current animation time of model `model` by `delta`, wrapped into the animation's length. */
void FMAP_seekMotionModel(s16 model, f32 delta)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        if (FMAP_NPC_ANIM(npc)->next != -1) {
            FMAP_NPC_ANIM(npc)->nextTime += delta;
            while (FMAP_NPC_ANIM(npc)->nextTime < 0.0) {
                FMAP_NPC_ANIM(npc)->nextTime += B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF);
            }
            while (FMAP_NPC_ANIM(npc)->nextTime > B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF)) {
                FMAP_NPC_ANIM(npc)->nextTime -= B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF);
            }
        } else if (FMAP_NPC_ANIM(npc)->no != -1) {
            FMAP_NPC_ANIM(npc)->time += delta;
            while (FMAP_NPC_ANIM(npc)->time < 0.0) {
                FMAP_NPC_ANIM(npc)->time += B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF);
            }
            while (FMAP_NPC_ANIM(npc)->time > B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF)) {
                FMAP_NPC_ANIM(npc)->time -= B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF);
            }
        }
    }
}

/* from ovl/fmap/work/port/FMAP_cancelMotionModel.c */
/* Stops the motion of model `model` by switching it back to its idle animation. */
void FMAP_cancelMotionModel(s16 model)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        FMAP_setNpcAnime(npc, npc->animeIdle, 0, 1.0f, 999.0f);
    }
}

/* from ovl/fmap/work/port/FMAP_taikiMotionModel.c */
/* Sets the idle (waiting) motion of model `model`: a face motion (0x12C0..0x12E7) or the body idle animation. */
void FMAP_taikiMotionModel(s16 model, s16 motion)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        if (motion >= 0x12C0 && motion < 0x12E8) {
            npc->faceAnime = motion;
        } else {
            npc->animeIdle = motion;
            if (npc->anime == -1) {
                npc->anime = motion;
            }
        }
    }
}

/* from ovl/fmap/work/port/FMAP_statMotionModel.c */
/* Returns 1 while model `model` is still playing a motion, 0 when it is back in its idle animation or missing. */
s32 FMAP_statMotionModel(s16 model)
{
    FmapNpc *npc; /* animWork[1] = current animation, [2] = animation number (0x8000: one-shot), [3] = requested one */

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        if (npc->animeIdle != -1) {
            if (npc->animWork[3] != -1) {
                return 1;
            }
            if (npc->animWork[1] == -1 || npc->animeIdle == npc->animWork[1]) {
                return 0;
            }
            if (npc->animWork[2] != -1) {
                if (!(npc->animWork[2] & 0x8000)) {
                    return 1;
                }
                if (FMAP_chkNpcAnimeIsEnd(npc)) {
                    return 0;
                }
            }
        } else {
            if (FMAP_chkNpcAnimeIsEnd(npc)) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/FMAP_playNeckModel.c */
/* Plays face motion `motion` (0x12C0..0x12E7) on model `model`, allocating a face animation slot first if needed. */
void FMAP_playNeckModel(s16 model, s16 motion)
{
    FmapNpc *npc;
    s16 handle;
    s16 n;

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        if (npc->faceAnimeHandle == -1) {
            handle = EVPF_PachiGetHandle(npc->model);
            if (handle != -1) {
                for (n = 0; n < 24 && FMAP_get_faceHandl[n] != 0; n++) {
                }
                FMAP_get_faceHandl[n] = 1;
                npc->faceAnimeHandle = n;
            }
        }
        if (npc->faceAnimeHandle != -1 && (u16)(motion - 0x12C0) < 40) {
            if (npc->faceAnimeIdle != -1 && D_00578020[npc->faceAnimeIdle] != -1 && npc->faceAnime == -1) {
                npc->faceAnime = D_00578020[npc->faceAnimeIdle] - 0x12C0;
            }
            npc->faceAnimeIdle = motion - 0x12C0;
            npc->faceAnimeCur = -1;
        } else {
            npc->flags |= 0x800;
        }
    }
}

/* from ovl/fmap/work/port/FMAP_cancelNeckModel.c */
/* Looks up NPC `model` of the current map (the neck-turn cancel itself does nothing more). */
void FMAP_cancelNeckModel(s16 model)
{
    func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
}

/* from ovl/fmap/work/port/FMAP_statNeckModel.c */
/* Returns 1 while the face animation of NPC `model` is still changing or playing, else 0. */
s32 FMAP_statNeckModel(s16 model)
{
    FmapNpc *npc;
    HFaceAnimBuf *buf;

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc == NULL) {
        return 0;
    }
    if (npc->faceAnimeHandle == -1) {
        return 0;
    }
    if (npc->faceAnimeIdle != npc->faceAnimeCur) {
        return 1;
    }
    if (npc->faceAnime != -1) {
        return 1;
    }
    buf = HFaceAnimGetBuf(npc->faceAnimeHandle);
    if (buf == NULL) {
        return 0;
    }
    if (buf->time < buf->duration) {
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/FMAP_setWalkModel.c */
/* Makes NPC `model` walk to gate point `gate` at the walking speed of its area. */
void FMAP_setWalkModel(s16 model, s16 gate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapGatePoint *point;
    f32 speed;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, model, -1, -1);
    if (npc == NULL) {
        return;
    }
    point = func_00526080(map->unk88, gate, -1);
    if (point == NULL) {
        return;
    }
    switch (FMAP_ChkID(model)) {
    case 0:
        speed = 0.06967742f;
        break;
    case 1:
    case 10:
        speed = 0.146341458f;
        break;
    }
    FMAP_setNpcMoveXZ(npc, point->pos[0], point->pos[2], speed);
    npc->flags |= 0x300;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setRunModel);

/* from ovl/fmap/work/port/FMAP_setFlyModel.c */
/* Makes NPC `model` (-1 = the player's model) fly to gate point `gate` (or entrance `gate`) at its area's flying speed. */
void FMAP_setFlyModel(s16 model, s16 gate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapGatePoint *point;
    f32 speed;
    f32 x;
    f32 z;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    if (model == -1) {
        model = func_00533B28();
    }
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, model, -1, -1);
    if (npc == NULL) {
        return;
    }
    point = func_00526080(map->unk88, gate, -1);
    if (point != NULL) {
        npc->movePos[0] = point->pos[0];
        npc->movePos[1] = npc->pos[1];
        npc->movePos[2] = point->pos[2];
    } else if (FMAP_GetPlayerIriguchiPosition(gate, &x, NULL, &z)) {
        npc->movePos[0] = x;
        npc->movePos[1] = npc->pos[1];
        npc->movePos[2] = z;
    }
    switch (FMAP_ChkID(model)) {
    case 0:
        speed = 0.180000007f;
        break;
    case 1:
        speed = 1.48114276f;
        break;
    case 10:
        speed = 2.96228552f;
        break;
    }
    npc->moveLink = -1;
    npc->flags |= 0x820;
    npc->moveSpeed = speed;
    if (npc->pos[0] == npc->movePos[0] && npc->pos[2] == npc->movePos[2]) {
        npc->flags &= ~0x20;
    }
    npc->flags |= 0x300;
}

/* from ovl/fmap/work/port/FMAP_setFlyModel4.c */
/* Makes NPC `model` (-1 = the player's model) fly to (x, z) at its area's flying speed. */
void FMAP_setFlyModel4(s16 model, f32 x, f32 z)
{
    FmapMapData *map;
    FmapNpc *npc;
    f32 speed;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    if (model == -1) {
        model = func_00533B28();
    }
    npc = (FmapNpc *)func_00525F38(map->unk88, -1, model, -1, -1);
    if (npc == NULL) {
        return;
    }
    switch (FMAP_ChkID(model)) {
    case 0:
        speed = 0.180000007f;
        break;
    case 1:
        speed = 1.48114276f;
        break;
    case 10:
        speed = 2.96228552f;
        break;
    }
    npc->movePos[1] = npc->pos[1];
    npc->moveLink = -1;
    npc->flags |= 0x20;
    npc->movePos[0] = x;
    npc->movePos[2] = z;
    npc->moveSpeed = speed;
    if (npc->pos[0] == x && npc->pos[2] == z) {
        npc->flags &= ~0x20;
    }
    npc->flags |= 0x300;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_statMoveModel);

/* from ovl/fmap/work/port/FMAP_setFaceModel.c */
/* Sets the face of NPC `model` to face number `face` (stored relative to 0x1324). */
void FMAP_setFaceModel(s16 model, s16 face)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        npc->face = face - 0x1324;
    }
}

/* from ovl/fmap/work/port/FMAP_setKageModel.c */
/* Shows (on != 0) or hides the shadow of map model `id` and refreshes the model. */
void FMAP_setKageModel(s16 id, s32 on)
{
    FmapModelObj *mdl;

    mdl = (FmapModelObj *)FMAP_MdlSerch(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList, -1, id, -1);
    if (mdl != NULL) {
        if (mdl->kage != -1) {
            if (on != 0) {
                mdl->kage &= 0x7FFF;
            } else {
                mdl->kage |= 0x8000;
            }
        }
        func_00528790(mdl, 1);
    }
}

/* from ovl/fmap/work/port/FMAP_TaskSleepOn.c */
/* Requests that the victory pose be skipped. */
void FMAP_TaskSleepOn(void)
{
    D_00578FAF |= 2;
}

/* from ovl/fmap/work/port/FMAP_TaskSleepOff.c */
/* Clears the field map task's sleep flag (bit 1). */
void FMAP_TaskSleepOff(void)
{
    D_00578FAF &= ~2;
}

/* from ovl/fmap/work/port/FMAP_DisebleKorijyon.c */
/* Turns off the player's free movement: resets the move targets to the current state and takes over the start ids. */
void FMAP_DisebleKorijyon(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s16 i;

    work->unk98 = work->unk90 = work->unk8C = work->unk48[0];
    work->unk94 = -4.0f;
    if (FMAP_ChkID(work->unk40[2]) == 0xD) {
        work->unk98 = work->unk40[2];
    } else {
        for (i = 0; i < 1; i++) {
            work->unk9A[i] = work->unk40[2 + i];
        }
    }
}

/* from ovl/fmap/work/port/func_00533598.c */
/* Looks up the map object the world move limit points at and stores its x/z position (unkF5 = 1 when found). */
void func_00533598(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapMapData *map = FMAP_maddress(work->unk68);
    FmapMapObj *obj;
    s16 i;

    if (work->unkF6 >= 0) {
        obj = (FmapMapObj *)(((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC);
        for (i = 0; i < map->objNum; i++, obj++) {
            if (obj->id == work->unkF6) {
                if (!(obj->flags & 2)) {
                    work->unkF8 = obj->pos[0];
                    work->unkFC = obj->pos[2];
                }
                work->unkF5 = 1;
                return;
            }
        }
    }
    work->unkF5 = 0;
}

/* from ovl/fmap/work/port/FMAP_worldMoveLimit.c */
/* Limits the player's movement to `radius` around map object `id`. */
void FMAP_worldMoveLimit(s16 id, f32 radius)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    work->unkF6 = id;
    work->unk100 = radius;
    func_00533598();
}

/* from ovl/fmap/work/port/FMAP_worldMoveLimitCancel.c */
/* Removes the world move limit. */
void FMAP_worldMoveLimitCancel(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    work->unkF6 = -1;
    work->unkF5 = 0;
}

/* from ovl/fmap/work/port/FMAP_worldTimeLimit.c */
/* Sets a world time limit of `sec` seconds (stored in frames). */
void FMAP_worldTimeLimit(s16 sec)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    work->unk104 = sec * 60 / SYS_GetVsyncVal();
}

/* from ovl/fmap/work/port/FMAP_worldTimeLimitCancel.c */
/* Removes the world time limit. */
void FMAP_worldTimeLimitCancel(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->unk104 = -1;
}

/* from ovl/fmap/work/port/func_00533728.c */
/* Collects the ids of all NPCs of the current map whose id kind is 0 into `chara` (ids below 60 only) and `all`, each ended by -1. */
void func_00533728(s16 *chara, s16 *all)
{
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    s32 handle;
    s16 i;

    handle = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88;
    for (; !func_0052FD00(handle); handle = func_0052FD08(handle)) {
        block = func_0052FCC0(handle);
        npc = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                if (FMAP_ChkID(npc->id) == 0) {
                    if (chara != NULL && npc->id < 60) {
                        *chara++ = npc->id;
                    }
                    if (all != NULL) {
                        *all++ = npc->id;
                    }
                }
                break;
            }
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                npc = (FmapNpcEntry *)((u8 *)npc + 0xAC);
                break;
            case 3:
                npc = (FmapNpcEntry *)((u8 *)npc + 8);
                break;
            }
        }
    }
    if (chara != NULL) {
        *chara = -1;
    }
    if (all != NULL) {
        *all = -1;
    }
}

/* from ovl/fmap/work/port/FMAP_getCharaALL.c */
/* Collects the ids of all characters on the current map into `list` (ended by -1). */
void FMAP_getCharaALL(s16 *list)
{
    func_00533728(list, NULL);
}

/* from ovl/fmap/work/port/FMAP_getModelHandle.c */
/* Returns the B3D model handle of model `id` on the current field map, or -1 if it is not there. */
s32 FMAP_getModelHandle(s16 id)
{
    FmapMapData *map;
    FmapModelObj *obj;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    obj = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (obj == NULL) {
        return -1;
    }
    return obj->handle;
}

/* from ovl/fmap/work/port/FMAP_getModelHandle2.c */
/* Returns the shadow (kage) handle of model `id` on the current field map, or -1 if it is not there. */
s32 FMAP_getModelHandle2(s16 id)
{
    FmapMapData *map;
    FmapModelObj *obj;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    obj = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (obj == NULL) {
        return -1;
    }
    return obj->kage & 0x7FFF;
}

/* from ovl/fmap/work/port/FMAP_getAnimeHandle.c */
/* Returns the animation handle of animation `id` (without the flag bit). */
s32 FMAP_getAnimeHandle(s16 id)
{
    return FMAP_AnHandleSerch(id) & 0x7FFF;
}

/* from ovl/fmap/work/port/FMAP_CameraClearColor.c */
/* Sets the field camera's clear (background) color. */
void FMAP_CameraClearColor(u8 r, u8 g, u8 b)
{
    D_00578FA0 = r;
    D_00578FA1 = g;
    D_00578FA2 = b;
}

/* from ovl/fmap/work/port/FMAP_setIdoScriptModel.c */
/* Attaches model `id` to the move script `script` (-1 detaches it from every script). */
void FMAP_setIdoScriptModel(s16 id, s16 script)
{
    if (script == -1) {
        func_005269D8(-1, id);
    } else {
        func_00526AF0(script, id);
    }
}

/* from ovl/fmap/work/port/FMAP_setEyeLightModel.c */
/* Turns the eye light of MS model `msNo` on or off and remembers the state for custom MS slots. */
void FMAP_setEyeLightModel(s16 msNo, s16 on)
{
    FmapMapData *map;
    FmapModelObj *obj;
    s16 disp;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    obj = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, msNo, -1);
    if (obj->handle == -1) {
        return;
    }
    disp = B3D_GetModel(obj->handle)->unk8;
    FMAP_LDMS_LightModelDisp(obj->handle, obj->id, disp, on ? 2 : 1);
    for (i = 0; i < 6; i++) {
        if (obj == (FmapModelObj *)&FMAP_glb_customMsModel[i]) {
            FMAP_glb_customMsEye[i] = on != 0;
        }
    }
}

/* from ovl/fmap/work/port/FMAP_getSpeed.c */
/* Returns the field map's current movement speed (0 when no field map task runs). */
f32 FMAP_getSpeed(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info == NULL) {
        return 0.0f;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work == NULL) {
        return 0.0f;
    }
    return work->moveDistance;
}

/* from ovl/fmap/work/port/FMAP_setNomalCameraTarget.c */
/* Selects the battle background whose light colours SEB_DrawBg uses. */
void FMAP_setNomalCameraTarget(s16 bgNo)
{
    D_006463F8 = bgNo;
}

/* from ovl/fmap/work/port/func_00533B28.c */
/* Returns the message number for the current game mode in the save data (-1 for none). */
s16 func_00533B28(void)
{
    switch (GLB_DATA->unkB8F) {
    case 0:
        return -1;
    case 2:
    case 0x82:
        return 0x2E4;
    case 1:
    case 0x81:
        return 0x2E5;
    }
    return -1;
}

/* from ovl/fmap/work/port/FMAP_IventSetTyakuriku.c */
/* Landing event: hides the landing ship model `msNo` (default: the current ship), or flags state 3 in space. */
void FMAP_IventSetTyakuriku(s16 msNo)
{
    FmapNpc *npc;

    if (msNo == -1) {
        msNo = func_00533B28();
    }
    switch (GLB_DATA->unkB8F) {
    case 0x81:
    case 0x82:
        D_00578FB2 = 3;
        break;
    case 0:
    case 1:
    case 2:
    default:
        npc = (FmapNpc *)func_00525F38(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, msNo, -1, -1);
        if (npc != NULL) {
            npc->flags |= 0xA80;
        }
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_IventStatTyakuriku.c */
/* Returns 1 once the landing event started by FMAP_IventSetTyakuriku has finished. */
s32 FMAP_IventStatTyakuriku(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00533B28();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        if (func_0052B9E8() == 0) {
            return 0;
        }
        return FMAP_statMoveModel(msNo) == 0;
    case 0x81:
    case 0x82:
        return D_00578FB2 != 3;
    default:
        return 0;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventSetOriru);

/* from ovl/fmap/work/port/FMAP_IventStatOriru.c */
/* Returns 1 once the ship sent off by FMAP_IventSetOriru has stopped moving. */
s32 FMAP_IventStatOriru(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00533B28();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(0x44C) == 0;
    case 0x81:
    case 0x82:
        return 1;
    default:
        return 1;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventSetToujyo);

/* from ovl/fmap/work/port/FMAP_IventStatToujyo.c */
/* Returns 1 once the ship called by FMAP_IventSetToujyo has arrived (and removes the temporary ship model). */
s32 FMAP_IventStatToujyo(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00533B28();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        if (FMAP_statMoveModel(0x44C) != 0) {
            return 0;
        }
        FMAP_DeleteObj(0x44C);
        return 1;
    case 0x81:
    case 0x82:
        if (FMAP_statMoveModel(0x44C) != 0) {
            return 0;
        }
        FMAP_DeleteObj(0x44C);
        return 1;
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventSetRiriku);

/* from ovl/fmap/work/port/FMAP_IventStatRiriku.c */
/* Returns 1 once the take-off of ship `msNo` (default: the current ship) has finished. */
s32 FMAP_IventStatRiriku(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00533B28();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(msNo) == 0;
    case 0x81:
    case 0x82:
        return D_00578FB2 != 1;
    default:
        return 1;
    }
}

/* from ovl/fmap/work/port/FMAP_IventSetUtyuido.c */
/* Space-travel event: saves the position/direction of map object 0x12BD as the return point, then starts the warp (player state 5). */
void FMAP_IventSetUtyuido(s16 msNo)
{
    FmapMapData *map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    FmapMapObj *obj;
    s16 i;

    if (msNo != -1 && func_00533B28() != msNo) {
        return;
    }
    switch (FMAP_glb_player.unk4) {
    case 0:
    case 1:
        obj = (FmapMapObj *)(((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC);
        for (i = 0; i < map->objNum; i++, obj++) {
            if (obj->id != 0x12BD) {
                continue;
            }
            if (!(obj->flags & 1)) {
                /* both branches are the same in the original (the 0x4 test survives as a dead andi) */
                if (obj->flags & 4) {
                    FMAP_SAVE_WORK->playerRot[0] = obj->rot[0];
                    FMAP_SAVE_WORK->playerRot[1] = obj->rot[1];
                    FMAP_SAVE_WORK->playerRot[2] = obj->rot[2];
                } else {
                    FMAP_SAVE_WORK->playerRot[0] = obj->rot[0];
                    FMAP_SAVE_WORK->playerRot[1] = obj->rot[1];
                    FMAP_SAVE_WORK->playerRot[2] = obj->rot[2];
                }
            }
            if (!(obj->flags & 2)) {
                FMAP_SAVE_WORK->playerPos[0] = obj->pos[0];
                FMAP_SAVE_WORK->playerPos[1] = obj->pos[1];
                FMAP_SAVE_WORK->playerPos[2] = obj->pos[2];
            }
            break;
        }
        break;
    }
    FMAP_glb_player.movementState = 5;
}

/* from ovl/fmap/work/port/FMAP_IventStatUtyuido.c */
/* Event status check for the space-move event: returns 1 when the event may proceed. */
s32 FMAP_IventStatUtyuido(s16 model)
{
    if (model == -1) {
        model = func_00533B28();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(model) == 0;
    case 0x81:
    case 0x82:
        return D_00578FB2 != 5;
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_mapMsFree.c */
/* Before a map change: removes the loaded MS models of slots 1-3 unless the target map keeps them. */
void FMAP_mapMsFree(FmapChengInfo *info)
{
    s16 i;

    if (info->unk2 == -1) {
        return;
    }
    if ((u16)info->unk2 < 2) {
        return;
    }
    if ((u16)info->unk2 >= 0xEB && (u16)info->unk2 < 0x298) {
        return;
    }
    for (i = 1; i < 4; i++) {
        switch (LDMS_GetMSStat(i)) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            FMAP_LDMS_RemoveModel(i);
            break;
        }
    }
}

/* from ovl/fmap/work/port/FMAP_MS_close.c */
/* Removes the loaded model of MS slot 1 once it has finished loading. */
void FMAP_MS_close(void)
{
    s16 i;

    for (i = 1; i < 2; i++) {
        switch (LDMS_GetMSStat(i)) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            FMAP_LDMS_RemoveModel(i);
            break;
        }
    }
}

/* from ovl/fmap/work/port/FMAP_getTargetColor.c */
/* Looks up the target color of an id in the effect table (0 when it has none). */
s32 FMAP_getTargetColor(s16 id)
{
    s16 i;
    s16 color;

    for (i = 0; D_00578078[i].id != -1 && D_00578078[i].id != id; i++) {
    }
    color = D_00578078[i].param;
    if (color == -1) {
        return 0;
    }
    return color;
}

/* from ovl/fmap/work/port/func_005345B8.c */
/* Placement check for a character: only some characters go through CharaHaichiCheck, others are always placed. */
s32 func_005345B8(s32 chara, s32 arg1)
{
    switch (chara) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 19:
    case 24:
    case 25:
    case 26:
    case 49:
    case 50:
        return CharaHaichiCheck(chara, arg1);
    }
    return 1;
}

/* from ovl/fmap/work/port/FMAP_chkShagewki.c */
/* Returns 1 when the character of MS number msNo has a part of kind 1 (class 5-16) equipped. */
s32 FMAP_chkShagewki(s16 msNo)
{
    GlbRec1DA8 *unit;
    s16 charaNo;
    s16 i;

    if ((u16)(msNo - 0x44C) < 6) {
        charaNo = msNo - 0x44C;
    } else if ((u16)(msNo - 0x446) < 6) {
        charaNo = msNo - 0x446;
    } else if (msNo >= 0x401 && msNo < 0x40C) {
        charaNo = msNo - 0x3FB;
    } else if (msNo >= 0x40C && msNo < 0x417) {
        charaNo = msNo - 0x406;
    } else if (msNo >= 0x41A && msNo < 0x447) {
        charaNo = msNo - 0x400;
    } else if (msNo >= 0x2EE && msNo < 0x3FD) {
        charaNo = msNo - 0x2A7;
    }
    if (charaNo < 0x47) {
        if (charaNo < 0x1A) {
            if (charaNo < 6) {
                unit = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[charaNo]].unk0];
            } else if (charaNo < 0x1A) {
                unit = &GLB_DATA->unk1DA8[charaNo - 6];
            }
            for (i = 0; i < 6; i++) {
                if (unit->unk22[i].type != 0xFFFF) {
                    GlbEquipInfo *equip = &GLB_FIXED->equip[GLB_ITEM(unit->unk22[i].part)->infoNo];

                    if (equip->unkE == 1) {
                        switch (equip->unkF) {
                        case 5 ... 16:
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_00534798.c */
/* Creates the objects of all NPCs of the map whose model file is not split-loaded and has no animation handle yet. */
void func_00534798(void)
{
    s16 ids[32];
    s16 i;
    s16 j;
    s16 msNo;
    s16 fileNo;

    func_00533728(NULL, ids);
    for (i = 0; ids[i] != -1; i++) {
        if (FMAP_ChkID(ids[i]) == 0) {
            msNo = func_00529F08(ids[i], 8);
            fileNo = D_0058B018[msNo];
            for (j = 0; j < 64; j++) {
                if (FMAP_glb_bunkatsu[j].fileNo == fileNo) {
                    break;
                }
            }
            if (j >= 64 && FMAP_AnHandleSerch(msNo) == -1) {
                FMAP_CreateObj(msNo);
            }
        }
    }
}

/* from ovl/fmap/work/port/FMAP_setNpcFollowOnNpc.c */
/* Makes an NPC turn to follow the NPC targetId. */
void FMAP_setNpcFollowOnNpc(FmapNpc *npc, s16 targetId)
{
    func_00534A08(npc->model, targetId);
}

/* from ovl/fmap/work/port/FMAP_setNpcFollowOffNpc.c */
/* Ends the follow (look-at) behaviour of an NPC. */
void FMAP_setNpcFollowOffNpc(FmapNpcEntry *npc)
{
    func_00534AD0(npc->id);
}

/* from ovl/fmap/work/port/FMAP_chkNpcFollowIsEnd.c */
/* Returns 1 when the NPC's follow slot has finished turning (or there is none). */
s32 FMAP_chkNpcFollowIsEnd(FmapNpcEntry *npc)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_0061ECD8[i].npcId == npc->id) {
            if (D_0061ECD8[i].state < 3) {
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/func_00534968.c */
/* Clears all NPC follow slots. */
void func_00534968(void)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        D_0061ECD8[i].npcId = -1;
    }
}

/* from ovl/fmap/work/port/func_005349A8.c */
/* Returns 1 while the NPC has an active (not ended) follow slot. */
s32 func_005349A8(s16 npcId)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_0061ECD8[i].npcId == npcId) {
            if (D_0061ECD8[i].state == 4) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_00534A08.c */
/* Makes NPC npcId turn to follow targetId: retargets its slot (restarting the turn) or takes a free one. */
void func_00534A08(s16 npcId, s16 targetId)
{
    s16 i;

    if (npcId < 1 || npcId > 0x139) {
        return;
    }
    for (i = 0; (u16)i < 8; i++) {
        if (D_0061ECD8[i].npcId == npcId) {
            D_0061ECD8[i].targetId = targetId;
            switch (D_0061ECD8[i].state) {
            case 1:
                break;
            default:
                D_0061ECD8[i].neckAnim = -1;
                D_0061ECD8[i].state = 2;
                break;
            }
            return;
        }
    }
    for (i = 0; (u16)i < 8; i++) {
        if (D_0061ECD8[i].npcId == -1) {
            D_0061ECD8[i].npcId = npcId;
            D_0061ECD8[i].targetId = targetId;
            D_0061ECD8[i].neckAnim = -1;
            D_0061ECD8[i].state = 1;
            return;
        }
    }
}

/* from ovl/fmap/work/port/func_00534AD0.c */
/* Marks the follow slot of NPC npcId as ending (state 4). */
void func_00534AD0(s16 npcId)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_0061ECD8[i].npcId == npcId) {
            break;
        }
    }
    D_0061ECD8[i].state = 4;
}

/* from ovl/fmap/work/port/func_00534B40.c */
/* Per-frame update of the NPC follow slots: turns each NPC's head toward its target (bone tilt or neck motion).
   0.17453279f / 0.69813114f are 10 and 40 degrees computed with pi = 3.14159. */
void func_00534B40(void)
{
    FmapMapData *map;
    FmapNpcFollow *slot;
    FmapModelObj *self;
    FmapModelObj *target;
    FmapNpcEntry *npc;
    B3dModel *model;
    f32 vec[3];
    f32 angle;
    f32 diff;
    s16 motion;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    for (i = 0; (u16)i < 8; i++) {
        slot = &D_0061ECD8[i];
        if (slot->npcId == -1) {
            continue;
        }
        self = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, slot->npcId, -1);
        if (self == NULL) {
            slot->npcId = -1;
            continue;
        }
        if (self->handle == -1) {
            continue;
        }
        switch (slot->state) {
        case 1:
            slot->angle = 0.0f;
            slot->state = 2;
            /* fallthrough */
        case 2:
        case 3:
            npc = (FmapNpcEntry *)func_00525F38(map->unk88, -1, slot->npcId, -1, -1);
            target = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, slot->targetId, -1);
            if (npc == NULL || target == NULL) {
                break;
            }
            vec[0] = target->pos[0] - self->pos[0];
            vec[1] = 0.0f;
            vec[2] = target->pos[2] - self->pos[2];
            angle = func_00523AB0((B3dV3d *)D_005787F0, (B3dV3d *)vec);
            if (npc->face0 == -1) {
                diff = func_00523BD8(0.0f, angle - self->rot[1]);
                if (diff > -0.17453279f && diff < 0.17453279f) {
                    angle = func_00523CD8(slot->angle, 0.0f, 0.1f);
                } else {
                    angle = func_00523CD8(slot->angle, angle - self->rot[1], 0.1f);
                    if (angle < -0.69813114f) {
                        angle = -0.69813114f;
                    }
                    if (angle > 0.69813114f) {
                        angle = 0.69813114f;
                    }
                }
                if (slot->angle == angle) {
                    slot->state = 3;
                }
                slot->angle = angle;
                slot->model = self->handle;
                model = B3D_GetModel(self->handle);
                if (model->unk54 == 0) {
                    model->unk54 = (s32)func_00534F18;
                }
            } else {
                angle = func_00523BD8(0.0f, angle - self->rot[1]);
                motion = 0x12C0;
                if (angle > 0.17453279f) {
                    motion = 0x12C1;
                }
                if (angle < -0.17453279f) {
                    motion = 0x12C2;
                }
                if (motion != slot->neckAnim && FMAP_statNeckModel(slot->npcId) == 0) {
                    FMAP_playNeckModel(npc->id, motion);
                    slot->neckAnim = motion;
                }
                if (FMAP_statNeckModel(slot->npcId) == 0) {
                    slot->state = 3;
                }
            }
            break;
        case 4:
            npc = (FmapNpcEntry *)func_00525F38(map->unk88, -1, slot->npcId, -1, -1);
            if (npc->face0 == -1) {
                slot->angle = func_00523CD8(slot->angle, 0.0f, 0.1f);
                if (slot->angle == 0.0f) {
                    slot->npcId = -1;
                    slot->state = 5;
                    break;
                }
                slot->model = self->handle;
                model = B3D_GetModel(self->handle);
                if (model->unk54 == 0) {
                    model->unk54 = (s32)func_00534F18;
                }
            } else {
                if (slot->neckAnim != -1) {
                    FMAP_playNeckModel(npc->id, 0x12C0);
                    slot->neckAnim = -1;
                }
                if (FMAP_statNeckModel(slot->npcId) == 0) {
                    slot->npcId = -1;
                    slot->state = 5;
                }
            }
            break;
        }
    }
}

/* from ovl/fmap/work/port/func_00534F18.c */
/* Model callback of a following NPC: tilts its node 1 by the slot's angle and refreshes the skin matrices. */
void func_00534F18(s32 handle)
{
    B3dModel *model;
    FmapNpcFollow *slot;
    FmapRwFrame *frame;
    B3dAlignedMatrix *mat;
    B3dHAnimNodeInfo *node;
    f32 m[4][4];
    f32 rot[4][4];
    s32 index;
    s16 i;

    model = B3D_GetModel(handle);
    model->unk54 = 0;
    for (i = 0; (u16)i < 8; i++) {
        if (D_0061ECD8[i].model == handle) {
            slot = &D_0061ECD8[i];
            break;
        }
    }
    if ((u16)i >= 8) {
        return;
    }
    frame = (FmapRwFrame *)B3D_ModelGetFrame(handle, 1);
    mat = (B3dAlignedMatrix *)&frame->modelling;
    sceVu0UnitMatrix(m);
    m[0][0] = mat->m.right.x;
    m[0][1] = mat->m.right.y;
    m[0][2] = mat->m.right.z;
    m[1][0] = mat->m.up.x;
    m[1][1] = mat->m.up.y;
    m[1][2] = mat->m.up.z;
    m[2][0] = mat->m.at.x;
    m[2][1] = mat->m.at.y;
    m[2][2] = mat->m.at.z;
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixX(rot, rot, slot->angle);
    sceVu0MulMatrix(m, m, rot);
    mat->m.right.x = m[0][0];
    mat->m.right.y = m[0][1];
    mat->m.right.z = m[0][2];
    mat->m.up.x = m[1][0];
    mat->m.up.y = m[1][1];
    mat->m.up.z = m[1][2];
    mat->m.at.x = m[2][0];
    mat->m.at.y = m[2][1];
    mat->m.at.z = m[2][2];
    B3D_MatrixUpdate((B3dMatrix *)mat);
    RwFrameGetLTM(model->clump->frame);
    node = ((B3dHAnimNodeTable *)model->hierarchy[0])->nodeInfo;
    for (i = 0; i < model->hierarchy[0]->numNodes; i++) {
        frame = node->frame;
        index = RpHAnimIDGetIndex(model->hierarchy[0], node->nodeID);
        node++;
        mat = &((B3dAlignedMatrix *)((B3dHAnimNodeTable *)model->hierarchy[0])->matrixArray)[index];
        *mat = frame->ltm;
    }
}

/* from ovl/fmap/work/port/func_00535130.c */
/* Sets the alpha of the map's water models 0x3011..0x3014 to 200 and offsets their texture V by 0, 1/4, 1/2, 3/4. */
void func_00535130(void)
{
    FmapMapData *map;
    u8 *mdl;
    s32 alpha = 200;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3011, -1), !func_00538858(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3012, -1), !func_00538858(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.25f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3013, -1), !func_00538858(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.5f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3014, -1), !func_00538858(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.75f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005352D8);

/* from ovl/fmap/work/port/func_00535970.c */
/* Steps the map MS fade (mode 1 in, mode 2 out, 16 per frame) and applies the alpha to every model 0x44C. */
void func_00535970(void)
{
    FmapMapData *map;
    u8 *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    switch (D_0057FD62) {
    case 0:
        return;
    case 1:
        D_0057FD64 += 0x10;
        if (D_0057FD64 >= 0xFF) {
            D_0057FD62 = 0;
            D_0057FD64 = 0xFF;
        }
        break;
    case 2:
        D_0057FD64 -= 0x10;
        if (D_0057FD64 < 0) {
            D_0057FD64 = 0;
            D_0057FD62 = 0;
        }
        break;
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x44C, -1), !func_00538858(mdl)) {
        if (*(s16 *)(mdl + 0x22) != -1) {
            B3D_ModelSetMaterialAlpha(D_0057FD64, *(s16 *)(mdl + 0x22), -1);
        }
        if (*(s16 *)(mdl + 0x24) != -1) {
            B3D_ModelSetMaterialAlpha(D_0057FD64, *(s16 *)(mdl + 0x24), -1);
        }
        mdl = (u8 *)func_00538860(mdl);
    }
}

/* from ovl/fmap/work/port/FMAP_effect_woldMSalphaStart.c */
/* Starts the map MS fade: mode 1 fades in from alpha 0, mode 2 fades out from alpha 255. */
void FMAP_effect_woldMSalphaStart(s16 mode)
{
    D_0057FD62 = mode;
    switch (D_0057FD62) {
    case 1:
        D_0057FD64 = 0;
        break;
    case 2:
        D_0057FD64 = 0xFF;
        break;
    }
}

/* from ovl/fmap/work/port/func_00535AF0.c */
/* Fades the town-effect model 0x3017 in on certain terrain and keeps it spinning above the player. */
void func_00535AF0(void)
{
    FmapTaskWork *work;
    FmapModelObj *obj;
    s32 zokusei;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    obj = (FmapModelObj *)FMAP_MdlSerch(FMAP_maddress(work->unk68)->mdlList, -1, 0x3017, -1);
    if (func_00538858(obj) != 0) {
        return;
    }
    if (FMAP_glb_player.unk10 == 0x44C) {
        zokusei = FMAP_GetTikeiZokusei(FMAP_glb_player.pos);
        switch (zokusei) {
        case -1:
        case 0xFFFF:
            break;
        case 5:
        case 6:
        case 7:
        case 10:
        case 11:
            D_0057FD68 = 25.0f;
            break;
        default:
            D_0057FD68 = 0.0f;
            break;
        }
        if (D_0057FD68 >= 25.0) {
            D_0057FD66 += 16;
            if (D_0057FD66 > 128) {
                D_0057FD66 = 128;
            }
        } else {
            D_0057FD66 -= 32;
            if (D_0057FD66 < 0) {
                D_0057FD66 = 0;
            }
        }
        if (D_0057FD66 > 0) {
            obj->cond[0] = 0;
            obj->cond[1] = 0;
            obj->pos[0] = FMAP_glb_player.pos[0];
            obj->pos[1] = FMAP_glb_player.pos[1] + 12.5;
            obj->pos[2] = FMAP_glb_player.pos[2];
            obj->rot[1] -= 0.10471975511965977;
            while (obj->rot[1] < -3.141592653589793) {
                obj->rot[1] += 6.283185307179586;
            }
            B3D_ModelSetMaterialAlpha(D_0057FD66, obj->handle, 1);
            return;
        }
    }
    obj->cond[0] = 0;
    obj->cond[1] = 0x8000;
}

/* from ovl/fmap/work/port/func_00535D68.c */
/* Clears the town-event camera shake mode and its velocity, target and offset vectors. */
void func_00535D68(void)
{
    s16 i;

    D_0057FD6C = 0;
    for (i = 0; i < 3; i++) {
        D_0061ED80[i] = D_0061ED90[i] = D_0061EDA0[i] = 0.0f;
    }
}

/* from ovl/fmap/work/port/FMAP_effect_town_ev_camera_set.c */
/* Starts a town-event camera shake: sets the shake mode and its initial vertical velocity. */
void FMAP_effect_town_ev_camera_set(s32 mode)
{
    switch (mode) {
    case 1:
        D_0057FD6C = mode;
        D_0061ED80[0] = 0.0f;
        D_0061ED80[1] = -0.01f;
        D_0061ED80[2] = 0.0f;
        break;
    case 2:
        D_0057FD6C = 2;
        D_0061ED80[0] = 0.0f;
        D_0061ED80[1] = 0.002f;
        D_0061ED80[2] = 0.0f;
        break;
    case 3:
        D_0057FD6C = mode;
        D_0061ED80[0] = 0.0f;
        D_0061ED80[1] = 0.01f;
        D_0061ED80[2] = 0.0f;
        break;
    case 4:
        D_0057FD6C = 2;
        D_0061ED80[0] = 0.0f;
        D_0061ED80[1] = -0.002f;
        D_0061ED80[2] = 0.0f;
        break;
    }
}

/* from ovl/fmap/work/port/func_00535E90.c */
/* Steps the town-event camera shake spring and adds the shake offset to the field camera position. */
void func_00535E90(void)
{
    FmapTaskWork *work;
    B3dCamera *camera;
    B3dV3d *pos;
    s16 i;

    if (D_0057FD6C == 0) {
        return;
    }
    if (D_0057FD6C < 0) {
        return;
    }
    if (D_0057FD6C >= 5) {
        return;
    }
    for (i = 0; i < 3; i++) {
        D_0061EDA0[i] += D_0061ED80[i];
        D_0061ED80[i] += (D_0061ED90[i] - D_0061EDA0[i]) * 0.5f;
        D_0061ED80[i] *= 0.75;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work->camera[0] != -1) {
        camera = B3D_GetCamera(work->camera[0]);
        pos = &camera->matrix->pos;
        pos->x += D_0061EDA0[0];
        pos->y += D_0061EDA0[1];
        pos->z += D_0061EDA0[2];
        B3D_MatrixUpdate(camera->matrix);
    }
}

/* from ovl/fmap/work/port/func_00535FF0.c */
/* Sets up and links the full-screen gradient quad (2D prim 0x6A6) of the town effect. */
void func_00535FF0(void)
{
    B3d2DQuadPrim *prim;

    prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6A6);
    prim->unkF = 3;
    prim->colors[0].r = 0xDC;
    prim->unkE = 0;
    prim->unk8 = 0x4885;
    prim->colors[2].a = 0;
    prim->colors[0].g = 0xDC;
    prim->colors[0].b = 0xFF;
    prim->colors[0].a = 0x28;
    prim->colors[1].r = 0xDC;
    prim->unkD = 1;
    prim->colors[3].a = 0;
    prim->unkC = 3;
    prim->colors[1].g = 0xDC;
    prim->colors[1].b = 0xFF;
    prim->colors[2].r = 0xFF;
    prim->colors[2].g = 0xFF;
    prim->colors[2].b = 0xFF;
    prim->colors[3].r = 0xFF;
    prim->colors[3].g = 0xFF;
    prim->colors[1].a = 0x28;
    prim->colors[3].b = 0xFF;
    prim->x[0] = 0.0f;
    prim->q[0] = 65535.0f;
    prim->x[1] = 512.0f;
    prim->y[0] = 0.0f;
    prim->y[1] = 0.0f;
    prim->q[1] = 65535.0f;
    prim->unk98 = -1;
    prim->y[2] = 300.0f;
    prim->x[2] = 512.0f;
    prim->x[3] = 0.0f;
    prim->q[2] = 65535.0f;
    prim->y[3] = 300.0f;
    prim->q[3] = 65535.0f;
    B3D_Link2DDrawPrim(0x6A6);
}

/* from ovl/fmap/work/port/func_005360D8.c */
void func_005360D8(void) {
    B3D_UnLink2DDrawPrim(0x6A6);
}

/* from ovl/fmap/work/port/func_005360F8.c */
/* Shows the town-effect gradient quad (sets the draw bit of 2D prim 0x6A6). */
void func_005360F8(void)
{
    B3D_Get2DDrawPrim(0x6A6)->unk8 |= 1;
}

/* from ovl/fmap/work/port/func_00536120.c */
/* Hides the town-effect gradient quad (clears the draw bit of 2D prim 0x6A6). */
void func_00536120(void)
{
    B3D_Get2DDrawPrim(0x6A6)->unk8 &= ~1;
}

/* from ovl/fmap/work/port/func_00536148.c */
/* Per-frame map effects: scrolls the texture UVs of water/sky models of the current map and pulses the brightness of some models. */
void func_00536148(void)
{
    FmapMapData *map;
    u8 *mdl;
    B3dRwRGBA color;
    s32 level;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    switch ((s16)D_00578FB4) {
    case 0x4:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3003, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0025f);
        }
        break;
    case 0x19:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3004, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.008333334f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3005, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0016666667f, 0.0f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0016666667f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3063, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3064, -1);
        if (func_00538858(mdl) == 0) {
            while (D_0061ED7C > 140) {
                D_0061ED7C -= 140;
            }
            if (D_0061ED7C < 70) {
                level = D_0061ED7C * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            } else {
                level = (140 - D_0061ED7C) * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            }
            B3D_ModelSetMaterialColorInFrame((s32)&color, 0xF, *(s16 *)(mdl + 0x22), 4);
            D_0061ED7C++;
        }
        break;
    case 0x1A:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3006, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.008333334f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3007, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0016666667f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0f, -0.0016666667f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3069, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x306A, -1);
        if (func_00538858(mdl) == 0) {
            while (D_0061ED7C > 140) {
                D_0061ED7C -= 140;
            }
            if (D_0061ED7C < 70) {
                level = D_0061ED7C * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            } else {
                level = (140 - D_0061ED7C) * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            }
            B3D_ModelSetMaterialColorInFrame((s32)&color, 0xF, *(s16 *)(mdl + 0x22), 4);
            D_0061ED7C++;
        }
        break;
    case 0x1B:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3008, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0011111111f, 0.0f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0011111111f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x306D, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A3, -1);
        if (func_00538858(mdl) == 0) {
            while (D_0061ED7C > 140) {
                D_0061ED7C -= 140;
            }
            if (D_0061ED7C < 70) {
                level = D_0061ED7C * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            } else {
                level = (140 - D_0061ED7C) * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            }
            B3D_ModelSetMaterialColorInFrame((s32)&color, 0xF, *(s16 *)(mdl + 0x22), 4);
            D_0061ED7C++;
        }
        break;
    case 0x1C:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3009, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0016666667f, 0.0f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0016666667f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3070, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0001f, 0.0f);
        }
        break;
    case 0x2F:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300A, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0055555557f);
        }
        break;
    case 0x35:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3075, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.004166667f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3076, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.004166667f, 0.0f);
        }
        break;
    case 0x36:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3077, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.004166667f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3078, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.004166667f, 0.0f);
        }
        break;
    case 0x93:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300B, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0x94:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300C, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0x95:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300D, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0x96:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300E, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0xB2:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300F, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        break;
    case 0xB3:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3010, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.00033333333f);
        }
        break;
    case 0xE7:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A4, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0005f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A5, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0001724138f, 0.0f);
        }
        break;
    }
}

/* from ovl/fmap/work/port/func_00536AD0.c */
/* Per-frame texture scrolling and alpha pulsing of the current map's animated models (water, falls, lights). */
void func_00536AD0(void)
{
    FmapMapData *map;
    u8 *mdl;
    s32 alpha;
    u8 color[4]; /* filled with the pulse alpha but never used */

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    D_0057FD72++;
    if (D_0057FD72 >= 140) {
        D_0057FD72 = 0;
    }
    alpha = (u8)(D_0057FD72 < 70 ? D_0057FD72 * 127 / 70 : (140 - D_0057FD72) * 127 / 70) + 0x80;
    color[0] = color[1] = color[2] = color[3] = alpha;

    switch ((s16)D_00578FB4) {
    case 0x10F:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3034, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x110:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3035, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x111:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3036, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x112:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3037, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3038, -1);
        if (!func_00538858(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3039, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001724138f, 0.0f);
        }
        break;
    case 0x113:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303A, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303B, -1);
        if (!func_00538858(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), 2);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303C, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001724138f, 0.0f);
        }
        break;
    case 0x114:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303D, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303E, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0025f);
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303F, -1);
        if (!func_00538858(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3040, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 4, 0.0001724138f, 0.0f);
        }
        break;
    case 0x115:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3041, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x116:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3042, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3043, -1);
        if (!func_00538858(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3044, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001724138f, 0.0f);
        }
        break;
    case 0x13D:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A6, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x152:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A7, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x153:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A8, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x157:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A9, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x15E:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AA, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x166:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AB, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x167:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AC, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x168:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AD, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x169:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AE, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x16A:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AF, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x1D1:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B0, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B1, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.0025f);
        }
        break;
    case 0x240:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B2, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x241:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B3, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x242:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B4, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B5, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.0025f);
        }
        break;
    case 0x243:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B6, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x246:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B7, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B8, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.0025f);
        }
        break;
    case 0x24B:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B9, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BA, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0f, 0.0025f);
        }
        break;
    case 0x24C:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BB, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x250:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BC, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BD, -1);
        if (!func_00538858(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0f, 0.0025f);
        }
        break;
    }
}

/* from ovl/fmap/work/port/func_00537528.c */
/* Scrolls the texture V of one animated model of the current map (map 0xCF/0xD0/0xD1/0xD2) by 0.02 per call. */
void func_00537528(void)
{
    FmapMapData *map;
    u8 *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    switch ((s16)D_00578FB4) {
    case 0xCF:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3045, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.02f);
        }
        break;
    case 0xD0:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3047, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.02f);
        }
        break;
    case 0xD1:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x304C, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.02f);
        }
        break;
    case 0xD2:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x304D, -1);
        if (func_00538858(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.02f);
        }
        break;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005376A0);

/* from ovl/fmap/work/port/func_00537800.c */
/* On map 0xE3, eases the value at offset 0x60 of models 0x301B toward a target that changes every 300 frames, and turns on the eye light of model 0x401 once. */
void func_00537800(void)
{
    FmapMapData *map;
    u8 *mdl;

    if ((s16)D_00578FB4 != 0xE3) {
        return;
    }
    if (++D_0057FD78 >= 1800) {
        D_0057FD78 = 0;
    }
    switch (D_0057FD78) {
    case 0:
        D_0057FD7C = 0.2f;
        break;
    case 600:
        D_0057FD7C = 0.2f;
        break;
    case 300:
    case 900:
        D_0057FD7C = 0.1f;
        break;
    }
    D_0057FD80 = (D_0057FD80 * 7.0f + D_0057FD7C) * 0.125f;
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x301B, -1), !func_00538858(mdl)) {
        *(f32 *)(mdl + 0x60) = D_0057FD80;
        mdl = (u8 *)func_00538860(mdl);
    }
    if (D_0057FD74 == 0) {
        if (FMAP_MdlSerch(map->mdlList, -1, 0x401, -1) != NULL) {
            FMAP_setEyeLightModel(0x401, 0);
            D_0057FD74 = 1;
        }
    }
}

/* from ovl/fmap/work/port/func_005379A8.c */
/* Toggles eight blink timers (150 frames on, 450 off) and applies them as the emitter-enable flag of the particle models of maps 0xF9..0x101. */
void func_005379A8(void)
{
    FmapMapData *map;
    u8 *mdl;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    for (i = 0; i < 8; i++) {
        if (--D_0057FD88[i] > 300) {
            D_0057FD88[i] = 300;
        }
        if (D_0057FD88[i] <= 0) {
            if (D_0057FD98[i] != 0) {
                D_0057FD88[i] = 450;
                D_0057FD98[i] = 0;
            } else {
                D_0057FD88[i] = 150;
                D_0057FD98[i] = 1;
            }
        }
    }
    switch (FMAP_glb_player.unk4) {
    case 0xF9:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x301D, -1);
        if (func_00538858(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 4, 5, 6 };
            for (i = 0; i < 2; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0057FD98[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    case 0xFB:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3021, -1);
        if (func_00538858(mdl) == 0) {
            s16 nodes[8] = { 1, 2, 3, 5, 6, 7, 8, 9 };
            for (i = 0; i < 3; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0057FD98[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    case 0xFD:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3027, -1);
        if (func_00538858(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 4, 5, 6 };
            for (i = 0; i < 2; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0057FD98[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    case 0x100:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x302D, -1);
        if (func_00538858(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 3, 5, 6 };
            for (i = 0; i < 3; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0057FD98[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    case 0x101:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x302F, -1);
        if (func_00538858(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 3, 5, 6 };
            for (i = 0; i < 3; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0057FD98[i] != 0) {
                    flags |= 8;
                } else {
                    flags &= 0xFFFFFFF7;
                }
                B3D_ParticleSetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i], flags);
            }
        }
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_effect_task.c */
/* Per-frame map effects: runs the animated-model/particle effect routine that belongs to the current map. */
void FMAP_effect_task(void)
{
    switch ((s16)D_00578FB4) {
    case 0:
        func_005352D8();
        func_00535970();
        func_00535AF0();
        break;
    case 0xCE ... 0xD3:
        func_00537528();
        break;
    case 0x10F ... 0x116:
        func_00536AD0();
    case 0x160 ... 0x162:
        func_00538400();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11B:
    case 0x11D ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_005385E8();
        break;
    case 0xE3:
        func_00537800();
        break;
    case 0xF9 ... 0xFB:
    case 0xFD:
    case 0x100 ... 0x101:
        func_005379A8();
        break;
    default:
        func_00536148();
        func_00536AD0();
        func_00535E90();
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_effect_init.c */
/* Starts the field-map effects of the current map (effect handle reset, per-map effect setup). */
void FMAP_effect_init(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->unkF2 = -1;
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_00535FF0();
        func_00535130();
        break;
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_00538400();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_005385E8();
        break;
    case 0xE3:
        D_0057FD74 = 0;
        break;
    }
    func_00535D68();
}

/* from ovl/fmap/work/port/FMAP_effect_close.c */
/* Shuts down the field-map effects of the current map. */
void FMAP_effect_close(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_005360D8();
        break;
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_005384A0();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_005386D8();
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_effect_DispOff.c */
/* Hides the field-map effects of the current map. */
void FMAP_effect_DispOff(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_00536120();
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_00538560();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_00538798();
        break;
    }
}

/* from ovl/fmap/work/port/FMAP_effect_DispOn.c */
/* Shuts down the field-map effects of the current map. */
void FMAP_effect_DispOn(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_005360F8();
        break;
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_005385A8();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_005387D8();
        break;
    }
}

/* from ovl/fmap/work/port/func_00538400.c */
/* Loads effect material 1 and, once it is ready, starts effect 1 as the map's current effect. */
void func_00538400(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s32 handle;

    switch (work->unkB6[1]) {
    case 0:
        MEFFECT_SozaiRegist(1);
        work->unkB6[1] = 1;
    case 1:
        if (MEFFECT_SozaiGetStat(1) != 0) {
            handle = MEFFECT_EffectStart(1);
            work->unkB6[1] = 2;
            work->unkA2[1]++;
            work->unkF2 = handle;
            MEFFECT_EffectGetWork((s16)handle)->unk1 = 3;
        }
        break;
    case 2:
        break;
    }
}

/* from ovl/fmap/work/port/func_005384A0.c */
/* Ends the map's current effect and queues its handle in the first free slot of the effect lists. */
void func_005384A0(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    EvtSceneEffect *eff;
    s32 i;

    if (work->unkF2 != -1) {
        eff = MEFFECT_EffectGetWork(work->unkF2);
        if ((u8)(eff->unk0 + 2) >= 2) {
            eff->unk0 = 0xFE;
        }
    }
    for (i = 0; work->unkCA[i] != -2; i++) {
    }
    work->unkCA[i] = work->unkF2;
    work->unkDE[i] = 1;
    work->unkF2 = -1;
}

/* from ovl/fmap/work/port/func_00538560.c */
/* Hides the map's current effect. */
void func_00538560(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work->unkF2 != -1) {
        *(s8 *)&MEFFECT_EffectGetWork(work->unkF2)->unk1 = -1;
    }
}

/* from ovl/fmap/work/port/func_005385A8.c */
/* Shows the map's current effect again. */
void func_005385A8(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work->unkF2 != -1) {
        MEFFECT_EffectGetWork(work->unkF2)->unk1 = 3;
    }
}

/* from ovl/fmap/work/port/func_005385E8.c */
/* Loads effect material 2, starts effect 2 and keeps it placed 3.5 above the camera's target. */
void func_005385E8(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    EvtSceneEffect *eff;
    s32 handle;

    switch (work->unkB6[2]) {
    case 0:
        MEFFECT_SozaiRegist(2);
        work->unkB6[2] = 1;
    case 1:
        if (MEFFECT_SozaiGetStat(2) == 0) {
            break;
        }
        work->unkB6[2] = 2;
        work->unkA2[2]++;
        handle = MEFFECT_EffectStart(2);
        work->unkF2 = handle;
        MEFFECT_EffectGetWork((s16)handle)->unk1 = 0;
    case 2:
        eff = MEFFECT_EffectGetWork(work->unkF2);
        eff->quat[0] = FMAP_glb_camera.unk20[0];
        eff->quat[1] = FMAP_glb_camera.unk20[1] + 3.5f;
        eff->quat[2] = FMAP_glb_camera.unk20[2];
        eff->quat[3] = 1.0f;
        break;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005386D8);

/* from ovl/fmap/work/port/func_00538798.c */
void func_00538798(void)
{
    s16 handle = *(s16 *)(FMAP_glb_task_info->state + 0xF2);
    if (handle != -1) MEFFECT_EffectGetWork(handle)->unk1 = 0xff;
}

/* from ovl/fmap/work/port/func_005387D8.c */
/* Clears the flag byte of the field-map task's attached effect, if it has one. */
void func_005387D8(void)
{
    s16 handle = ((FmapTaskEffWork *)FMAP_glb_task_info->state)->effect;

    if (handle != -1) {
        MEFFECT_EffectGetWork(handle)->unk1 = 0;
    }
}

/* from ovl/fmap/work/port/func_00538818.c */
/* Resolves a list handle: a small number is a map number (looked up), anything else is already a pointer. */
void *func_00538818(s32 handle)
{
    if ((u32)(handle - 1) < 0xFFFFF) {
        return FMAP_maddress(handle);
    }
    return (void *)handle;
}

/* from ovl/fmap/work/port/func_00538858.c */
/* Returns 1 if a list handle is the end of the list (0). */
s32 func_00538858(s32 handle)
{
    return handle == 0;
}

/* from ovl/fmap/work/port/func_00538860.c */
/* Returns the handle of the next element after `handle`. */
s32 func_00538860(s32 handle)
{
    return ((FmapListNode *)func_00538818(handle))->next;
}

/* from ovl/fmap/work/port/func_00538880.c */
/* Inserts element `handle` at the head of the doubly linked list `*list`. */
void func_00538880(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_00538818(handle);
    if (*list != 0) {
        ((FmapListNode *)func_00538818(*list))->prev = handle;
    }
    node->prev = 0;
    node->next = *list;
    *list = handle;
}

/* from ovl/fmap/work/port/func_005388E8.c */
/* Unlinks element `handle` from the doubly linked list `*list`. */
void func_005388E8(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_00538818(handle);
    if (node->prev != 0) {
        ((FmapListNode *)func_00538818(node->prev))->next = node->next;
    } else {
        *list = node->next;
    }
    if (node->next != 0) {
        ((FmapListNode *)func_00538818(node->next))->prev = node->prev;
    }
}

/* from ovl/fmap/work/port/GLB_SetCharaUnitStatus.c */
/* Recomputes a unit's status values from its body parts, weapons and equipment. */
void GLB_SetCharaUnitStatus(GlbCharaUnit *unit)
{
    s16 cost;
    s16 hp;
    s16 atk;
    s16 def;
    s16 spd;
    s16 en;
    s32 i;
    GlbFixedData *equip;

    cost = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk4;
    if (unit->parts[1] != 0xFFFF) {
        cost += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unk4;
    }
    if (unit->parts[2] != 0xFFFF) {
        cost += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unk4;
    }
    cost += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unk4;
    cost += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unk4;
    cost += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unk4;
    for (i = 0; i < 4; i++) {
        if (unit->weapons[i] != 0xFFFF) {
            cost += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unk4;
        }
    }
    unit->unk15 = cost;

    hp = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk2;
    atk = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk6;
    def = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk8;
    spd = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unkA;
    en = GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unkC;
    if (unit->parts[1] != 0xFFFF) {
        hp += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unk2;
        atk += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unk6;
        def += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unk8;
        spd += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unkA;
        en += GLB_PARTS(GLB_ITEM(unit->parts[1])->infoNo).unkC;
    }
    if (unit->parts[2] != 0xFFFF) {
        hp += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unk2;
        atk += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unk6;
        def += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unk8;
        spd += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unkA;
        en += GLB_PARTS(GLB_ITEM(unit->parts[2])->infoNo).unkC;
    }
    hp += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unk2;
    atk += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unk6;
    def += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unk8;
    spd += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unkA;
    en += GLB_PARTS(GLB_ITEM(unit->parts[3])->infoNo).unkC;
    hp += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unk2;
    atk += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unk6;
    def += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unk8;
    spd += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unkA;
    en += GLB_PARTS(GLB_ITEM(unit->parts[4])->infoNo).unkC;
    hp += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unk2;
    atk += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unk6;
    def += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unk8;
    spd += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unkA;
    en += GLB_PARTS(GLB_ITEM(unit->parts[5])->infoNo).unkC;
    for (i = 0; i < 4; i++) {
        if (unit->weapons[i] != 0xFFFF) {
            hp += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unk2;
            atk += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unk6;
            def += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unk8;
            spd += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unkA;
            en += GLB_PARTS(GLB_ITEM(unit->weapons[i])->infoNo).unkC;
        }
    }
    unit->unk16 = hp;
    unit->unk18 = atk;
    unit->unk1A = def;
    unit->unk1C = spd;
    unit->unk1E = en;

    unit->unk16 += (GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk2 / 10 + 10) * unit->unk12;
    unit->unk18 += (GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk6 / 20 + 3) * unit->unk13;
    unit->unk1A += (GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unk8 / 20 + 3) * unit->unk13;
    unit->unk1E += ((s16)(GLB_PARTS(GLB_ITEM(unit->parts[0])->infoNo).unkC * 8 / 100) + 2) * unit->unk14;
    for (i = 0; i < 6; i++) {
        if (unit->sobi[i].ichi != 0xFFFF) {
            /* equip record, addressed as the fixed data moved by the record offset (as GLB_PARTS) */
            equip = (GlbFixedData *)((u8 *)GLB_GetFixedData() + GLB_ITEM(unit->sobi[i].itemNo)->infoNo * sizeof(GlbEquipInfo));
            unit->unk18 += equip->equip[0].unk8;
            unit->unk1C += equip->equip[0].unkA;
            unit->unk1E += equip->equip[0].unkC;
        }
    }
}

/* from ovl/fmap/work/port/GLB_SetCharaUnitSobiIchi.c */
/* Decides the mount position (sobi ichi) of the equipment in one slot of a unit. */
void GLB_SetCharaUnitSobiIchi(GlbCharaUnit *unit, s32 slot)
{
    u16 ichi;
    u16 equipNo;
    s32 i;

    if (unit->sobi[slot].itemNo == 0xFFFF) {
        unit->sobi[slot].ichi = 0xFFFF;
        return;
    }
    equipNo = GLB_ITEM(unit->sobi[slot].itemNo)->infoNo;
    switch (GLB_GetFixedData()->equip[equipNo].unkE) {
    case 0:
        ichi = 0;
        break;
    case 1:
        ichi = 1;
        break;
    case 2:
        ichi = 2;
        break;
    case 3:
        ichi = 4;
        for (i = 0; i < 6; i++) {
            if (unit->sobi[i].itemNo != 0xFFFF && unit->sobi[i].ichi == 4) {
                ichi = 3;
                break;
            }
        }
        break;
    case 4:
        ichi = 4;
        break;
    case 5:
        ichi = 5;
        if (GLB_GetFixedData()->equip[equipNo].unkF < 5 || GLB_GetFixedData()->equip[equipNo].unkF == 0x23) {
            ichi = 0;
        }
        if ((u8)(GLB_GetFixedData()->equip[equipNo].unkF - 0x1F) < 4) {
            if (GLB_PARTS(unit->parts[4]).unkE == unit->sobi[slot].itemNo) {
                if (GLB_PARTS(unit->parts[3]).unkE == unit->sobi[slot].itemNo) {
                    ichi = 4;
                    for (i = 0; i < 6; i++) {
                        if (unit->sobi[i].itemNo != 0xFFFF && unit->sobi[i].ichi == 4) {
                            ichi = 3;
                            break;
                        }
                    }
                } else {
                    ichi = 4;
                }
            } else if (GLB_PARTS(unit->parts[3]).unkE == unit->sobi[slot].itemNo) {
                ichi = 3;
            }
        }
        break;
    }
    unit->sobi[slot].ichi = ichi;
}

/* from ovl/fmap/work/port/GLB_SetCharaUnitExSobi.c */
/* Puts the extra equipment that comes with the unit's body parts (parts 3, 4 and 0) into its sub equipment slots. */
void GLB_SetCharaUnitExSobi(LdmsUnitModel *unit)
{
    s32 i;
    u16 exSobi;

    exSobi = GLB_PARTS_EXSOBI(GLB_ITEM_INFONO_OF(unit->parts[3]));
    if (exSobi != 0xFFFF) {
        if (exSobi == 0x260) {
            for (i = 0; i < 6 && !(unit->sub[i].kind == 0 && unit->sub[i].id < 0x261); i++) {
                if (unit->sub[i].kind == 0xFFFF || (u32)(unit->sub[i].id - 0x261) < 9) {
                    unit->sub[i].kind = 0;
                    unit->sub[i].id = exSobi;
                    break;
                }
            }
        } else {
            for (i = 0; i < 6 && unit->sub[i].kind != 3; i++) {
                if (unit->sub[i].kind == 0xFFFF) {
                    unit->sub[i].kind = 3;
                    unit->sub[i].id = exSobi;
                    break;
                }
            }
        }
    }
    exSobi = GLB_PARTS_EXSOBI(GLB_ITEM_INFONO_OF(unit->parts[4]));
    if (exSobi != 0xFFFF) {
        for (i = 0; i < 6 && unit->sub[i].kind != 4; i++) {
            if (unit->sub[i].kind == 0xFFFF) {
                unit->sub[i].kind = 4;
                unit->sub[i].id = exSobi;
                break;
            }
        }
    }
    exSobi = GLB_PARTS_EXSOBI(GLB_ITEM_INFONO_OF(unit->parts[0]));
    if (exSobi != 0xFFFF) {
        for (i = 0; i < 6; i++) {
            if (unit->sub[i].kind == 0xFFFF) {
                unit->sub[i].kind = 5;
                unit->sub[i].id = exSobi;
                break;
            }
        }
    }
}

/* from ovl/fmap/work/port/GLB_CheckItemAdd.c */
/* Returns 1 when the item may be added to the inventory (0 for ids 0x261-0x26A and equipment of joint type 5). */
s32 GLB_CheckItemAdd(s32 itemNo)
{
    GlbItemRow *item = GLB_ITEM_ROW(itemNo);

    if (GLB_ITEM_KIND(item) == 1) {
        if ((u32)(itemNo - 0x261) < 10) {
            return 0;
        }
        if (GLB_EQUIP_JOINT(GLB_ITEM_INFONO(item)) == 5) {
            return 0;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/GM_SetFGMap.c */
/* Sets up the field map: scenes, map cameras and the map/marker models from the map data file. */
void GM_SetFGMap(u8 *data)
{
    B3dV3d mapScale = { 1635.0f, 1.0f, 1435.0f };
    B3dV3d markerScale = { 1700.0f, 1.0f, 1435.0f };
    B3dV3d fcgScale = { 1624.3180f, 1.0f, 1402.7232f };
    B3dV3d otherScale = { 1537.3500f, 1.0f, 1361.2400f };
    B3dCameraParam *camera;
    B3dModel *model;
    B3dV3d *pos;
    FmapPlayerWork *player;
    s32 handle;
    s32 i;

    data += 4;
    if (strcmp((char *)data, "FCG") == 0) {
        D_0061EDC4 = 0;
    } else {
        D_0061EDC4 = 1;
    }
    B3D_MakeSceneSpace(&D_0057FDC0, &D_0057FDD0, 4);
    B3D_MakeSceneSpace(&D_0057FDC0, &D_0057FDD0, 6);
    B3D_MakeSceneSpace(&D_0057FDC0, &D_0057FDD0, 5);
    data += 4;
    for (i = 0; i < 3; i++) {
        handle = i + 0x13;
        B3D_CreateCamera(handle);
        camera = B3D_GetCamera(handle);
        camera->world = 4;
        camera->texture = -1;
        pos = &camera->matrix->pos;
        pos->x = 0.0f;
        pos->y = 80.0f;
        pos->z = 0.0f;
        camera->nearPlane = 1.0f;
        camera->farPlane = 2000.0f;
        camera->viewWindow.x = 1.0f;
        camera->viewWindow.y = 1.0f;
        camera->viewOffset.x = 0.0f;
        camera->viewOffset.y = 0.00699f;
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FDE0, 0.25f, 0);
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FE00, 0.5f, 0);
    }
    ((B3dCameraParam *)B3D_GetCamera(0x15))->world = 6;
    ((B3dCameraParam *)B3D_GetCamera(0x14))->world = 5;
    B3D_CreateCamera(0x16);
    camera = B3D_GetCamera(0x16);
    camera->flags |= 2;
    camera->world = -1;
    camera->texture = -1;
    camera->farPlane = 2000.0f;
    camera->nearPlane = 1.0f;
    camera->viewWindow.x = 1.0f;
    camera->viewWindow.y = 1.0f;
    camera->viewOffset.x = 0.0f;
    camera->viewOffset.y = 0.00699f;
    if (D_0061EDC4 == 0) {
        func_0053C190(data);
    } else {
        func_0053C878(data);
    }
    player = FMAP_PlayerWorkGet();

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 0), -1, 0x52);
    model = B3D_GetModel(0x52);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = player->pos[0];
    pos->y = 0.0f;
    pos->z = player->pos[2];

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 1), -1, 0x53);
    model = B3D_GetModel(0x53);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = SL_FIELD_POS->playerPos[0];
    pos->y = 0.0f;
    pos->z = SL_FIELD_POS->playerPos[2];

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 2), -1, 0x54);
    model = B3D_GetModel(0x54);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = SL_FIELD_POS->playerPos[0];
    pos->y = 0.0f;
    pos->z = SL_FIELD_POS->playerPos[2];

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 5), -1, 0x4A);
    model = B3D_GetModel(0x4A);
    pos = &model->matrix->pos;
    model->unk8 = 6;
    pos->x = 3590.0f;
    pos->y = 4.0f;
    pos->z = 2240.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &mapScale, 0);
    for (i = 1; i < 4; i++) {
        handle = i + 0x4A;
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 5)), -1, handle);
        model = B3D_GetModel(handle);
        pos = &model->matrix->pos;
        model->unk8 = 6;
        pos->x = 3590.0f;
        pos->y = 4.1f;
        pos->z = 2240.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &mapScale, 0);
    }
    for (i = 0; i < 2; i++) {
        handle = i + 0x4E;
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 9)), -1, handle);
        model = B3D_GetModel(handle);
        pos = &model->matrix->pos;
        model->unk8 = 5;
        pos->x = 3610.0f;
        pos->y = 2.0f;
        pos->z = 5000.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &markerScale, 0);
    }

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 0xB), -1, 0x50);
    model = B3D_GetModel(0x50);
    pos = &model->matrix->pos;
    model->unk8 = 4;
    pos->x = 3590.0f;
    pos->y = 4.0f;
    pos->z = 2290.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &mapScale, 0);

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 0xC), -1, 0x51);
    model = B3D_GetModel(0x51);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    if (D_0061EDC4 == 0) {
        pos->x = 3590.0f;
        pos->z = 2290.0f;
        pos->y = 0.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &fcgScale, 0);
    } else {
        pos->x = 3536.0f;
        pos->z = 2240.0f;
        pos->y = 0.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &otherScale, 0);
    }
}

/* from ovl/fmap/work/port/GM_EndFGMap.c */
/* Frees the field map's scenes, cameras and models. */
void GM_EndFGMap(void)
{
    s32 i;

    B3D_DelScene(4);
    B3D_DelScene(6);
    B3D_DelScene(5);
    B3D_DelCamera(0x13);
    B3D_DelCamera(0x15);
    B3D_DelCamera(0x14);
    B3D_DelCamera(0x16);
    if (D_0061EDC4 == 0) {
        func_0053C4B8();
    } else {
        func_0053CC28();
    }
    B3D_DelModel(0x52);
    B3D_DelModel(0x53);
    B3D_DelModel(0x54);
    for (i = 0; i < 4; i++) {
        B3D_DelModel(i + 0x4A);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x4E);
    }
    B3D_DelModel(0x50);
    B3D_DelModel(0x51);
}

/* from ovl/fmap/work/port/GM_OpenBigFGMap.c */
/* Starts the task that shows the big field map window. */
void GM_OpenBigFGMap(void)
{
    BigFGMapWork *work;

    D_0061EDB0 = SYS_RgstTask(func_0053CEF0, 0xC, 0xFF);
    work = (BigFGMapWork *)D_0061EDB0->state;
    work->isOtherMap = D_0061EDC4;
    work->state = 0;
    work->unk2 = 0;
    work->unk3 = 0;
}

/* from ovl/fmap/work/port/GM_CloseBigFGMap.c */
/* Closes the big field map window: frees its texture, hides its cameras and models and ends the task. */
void GM_CloseBigFGMap(void)
{
    B3dV3d scale = { 0.1f, 1.0f, 0.1f };
    B3dCameraParam *camera;
    B3dModel *model;
    s32 i;

    B3D_DelTexture(((BigFGMapWork *)D_0061EDB0->state)->texture);
    camera = B3D_GetCamera(0x13);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x15);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x14);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x16);
    camera->flags &= ~1;
    if (D_0061EDC4 == 0) {
        func_0053C570(1, 0, &scale);
    }
    model = B3D_GetModel(0x52);
    model->unkE = (u16)model->unkE & ~1;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
    model = B3D_GetModel(0x53);
    model->unkE = (u16)model->unkE & ~1;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
    model = B3D_GetModel(0x54);
    model->unkE = (u16)model->unkE & ~1;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
    B3D_UnLink2DDrawPrim(0x6B9);
    for (i = 0; i < 4; i++) {
        model = B3D_GetModel(i + 0x4A);
        model->unkE = (u16)model->unkE & ~1;
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x4E);
        model->unkE = (u16)model->unkE & ~1;
    }
    model = B3D_GetModel(0x50);
    model->unkE = (u16)model->unkE & ~1;
    func_0053C160();
    SYS_DelTask(D_0061EDB0);
    D_0061EDB0 = NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_GetJotaiBigFGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_SetPadBigFGMap);

/* from ovl/fmap/work/port/GM_OpenSmallFGMap.c */
/* Starts the task that shows the small field map window. */
void GM_OpenSmallFGMap(void)
{
    BigFGMapWork *work;

    D_0061EDB4 = SYS_RgstTask(func_0053D818, 0xC, 0xFF);
    work = (BigFGMapWork *)D_0061EDB4->state;
    work->state = 0;
    work->isOtherMap = D_0061EDC4;
    work->unk2 = 0;
}

/* from ovl/fmap/work/port/GM_CloseSmallFGMap.c */
/* Closes the small field map window: frees its texture, hides its camera and models and ends the task. */
void GM_CloseSmallFGMap(void)
{
    B3dV3d scale = { 0.5f, 1.0f, 0.5f };
    B3dModel *model;

    B3D_DelTexture(((BigFGMapWork *)D_0061EDB4->state)->texture);
    ((B3dCameraParam *)B3D_GetCamera(0x13))->flags &= ~1;
    if (D_0061EDC4 == 0) {
        func_0053C570(1, 1, &scale);
    } else {
        func_0053CCC0(1, 1, &scale);
    }
    model = B3D_GetModel(0x52);
    model->unkE = (u16)model->unkE & ~1;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
    model = B3D_GetModel(0x53);
    model->unkE = (u16)model->unkE & ~1;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
    model = B3D_GetModel(0x54);
    model->unkE = (u16)model->unkE & ~1;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
    B3D_UnLink2DDrawPrim(0x6B9);
    model = B3D_GetModel(0x51);
    model->unkE = (u16)model->unkE & ~1;
    SYS_DelTask(D_0061EDB4);
    D_0061EDB4 = NULL;
}

/* from ovl/fmap/work/port/GM_SetDGMap.c */
/* Sets up the dungeon map from a "DGM" chunk: scene spaces, map cameras 0x13-0x16, marker table and the map/grid models. */
void GM_SetDGMap(f32 *src, s32 mapId)
{
    B3dV3d planeScale = { 1585.0f, 1.0f, 1460.0f };
    B3dV3d lineXScale = { 0.5f, 1.0f, 5.0f };
    B3dV3d lineZScale = { 5.0f, 1.0f, 0.5f };
    B3dV3d frameScale = { 1750.0f, 1.0f, 1435.0f };
    B3dV3d baseScale = D_0058EE78;
    u8 *data;
    B3dCameraParam *camera;
    B3dModel *model;
    B3dV3d *pos;
    s32 mapIndex;
    s32 i;

    D_0061F128 = mapId;
    D_0061F12C = *(s16 *)0x01FFF874;
    mapIndex = func_00541FA0(mapId);
    src++; /* skip the "DGM" chunk tag */
    B3D_MakeSceneSpace(&D_0057FDC0, &D_0057FDD0, 4);
    B3D_MakeSceneSpace(&D_0057FDC0, &D_0057FDD0, 6);
    B3D_MakeSceneSpace(&D_0057FDC0, &D_0057FDD0, 5);

    B3D_CreateCamera(0x13);
    camera = B3D_GetCamera(0x13);
    camera->animHn = camera->texture = -1;
    camera->world = 4;
    pos = &camera->matrix->pos;
    pos->x = 0.0f;
    pos->z = 0.0f;
    pos->y = 80.0f;
    camera->nearPlane = 1.0f;
    camera->farPlane = 2000.0f;
    camera->viewWindow.x = 1.0f;
    camera->viewWindow.y = 1.0f;
    camera->viewOffset.x = 0.0f;
    camera->viewOffset.y = 0.0f;
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FDE0, 0.25f, 0);
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FE00, 0.5f, 0);

    for (i = 0; i < 2; i++) {
        B3D_CreateCamera(i + 0x14);
        camera = B3D_GetCamera(i + 0x14);
        camera->world = 5;
        camera->texture = -1;
        pos = &camera->matrix->pos;
        pos->x = 3600.0f;
        pos->y = 80.0f;
        pos->z = 2207.0f;
        camera->nearPlane = 1.0f;
        camera->farPlane = 2000.0f;
        camera->viewWindow.x = 53.6486f;
        camera->viewWindow.y = 43.5493f;
        camera->viewOffset.x = 0.0f;
        camera->viewOffset.y = 0.0f;
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FDE0, 0.25f, 0);
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FE00, 0.5f, 0);
    }
    ((B3dCameraParam *)B3D_GetCamera(0x15))->world = 6;

    B3D_CreateCamera(0x16);
    camera = B3D_GetCamera(0x16);
    camera->flags |= 2;
    camera->world = -1;
    camera->texture = -1;
    camera->nearPlane = 1.0f;
    camera->farPlane = 2000.0f;
    camera->viewWindow.x = 1.0f;
    camera->viewWindow.y = 1.0f;
    camera->viewOffset.x = 0.0f;
    camera->viewOffset.y = 0.0f;

    for (i = 0; i < 36 && D_005801E8[mapIndex][i] != -1; i++) {
        D_0061EDC8[i].unk0 = *src++;
        D_0061EDC8[i].unk4 = *src++;
        D_0061EDC8[i].unk8 = *src++;
        D_0061EDC8[i].unkC = *src++;
        D_0061EDC8[i].unk10 = *src++;
        D_0061EDC8[i].unk14 = *src++;
    }
    data = (u8 *)src;

    for (i = 0; i < 36 && D_005801E8[mapIndex][i] != -1; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 20)), -1, i + 0xAC);
        model = B3D_GetModel(i + 0xAC);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    for (i = 0; i < 5; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 15)), -1, i + 0xA7);
        model = B3D_GetModel(i + 0xA7);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 0), -1, 0x9C);
    B3D_GetModel(0x9C)->unk8 = 4;
    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 1), -1, 0x9D);
    B3D_GetModel(0x9D)->unk8 = 4;

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 2), -1, 0x4A);
    model = B3D_GetModel(0x4A);
    model->unk8 = 6;
    pos = &model->matrix->pos;
    pos->x = 3603.0f;
    pos->y = 5.0f;
    pos->z = 2202.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    for (i = 1; i < 4; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 2)), -1, i + 0x4A);
        model = B3D_GetModel(i + 0x4A);
        model->unk8 = 6;
        pos = &model->matrix->pos;
        pos->x = 3603.0f;
        pos->y = 6.0f;
        pos->z = 2190.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    }
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 6)), -1, i + 0x4E);
        model = B3D_GetModel(i + 0x4E);
        model->unk8 = 5;
        pos = &model->matrix->pos;
        pos->x = 3610.0f;
        pos->y = 0.0f;
        pos->z = 5000.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &frameScale, 0);
    }

    data = func_0053B9C0(src, 8);
    for (i = 0; i < D_00582238[mapIndex].countX; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x50);
        model = B3D_GetModel(i + 0x50);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_00582238[mapIndex].x0 + (f32)(i * 200);
        pos->y = 0.0f;
        pos->z = 0.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineXScale, 0);
    }
    data = func_0053B9C0(src, 9);
    for (i = 0; i < D_00582238[mapIndex].countZ; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x7D);
        model = B3D_GetModel(i + 0x7D);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = D_00582238[mapIndex].z0 + (f32)(i * 200);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineZScale, 0);
    }

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(src, 10), -1, 0x9B);
    model = B3D_GetModel(0x9B);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &baseScale, 0);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(src, (u8)(i + 11)), -1, i + 0x9E);
        B3D_GetModel(i + 0x9E)->unk8 = 4;
    }
    data = func_0053B9C0(src, 14);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA5);
        B3D_GetModel(i + 0xA5)->unk8 = 4;
    }
    data = func_0053B9C0(src, 13);
    for (i = 0; i < 3; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA0);
        B3D_GetModel(i + 0xA0)->unk8 = 4;
    }
    D_0057FDB8 = 1;
}

/* from ovl/fmap/work/port/GM_EndDGMap.c */
/* Frees the dungeon map's scenes, cameras and models. */
void GM_EndDGMap(void)
{
    s32 i;
    s32 floor;

    i = 0;
    floor = func_00541FA0(D_0061F128);
    B3D_DelScene(4);
    B3D_DelScene(6);
    B3D_DelScene(5);
    B3D_DelCamera(0x13);
    B3D_DelCamera(0x15);
    B3D_DelCamera(0x14);
    B3D_DelCamera(0x16);
    for (; i < 36 && D_005801E8[floor][i] != -1; i++) {
        B3D_DelModel(i + 0xAC);
    }
    for (i = 0; i < 5; i++) {
        B3D_DelModel(i + 0xA7);
    }
    B3D_DelModel(0x9C);
    B3D_DelModel(0x9D);
    for (i = 0; i < 4; i++) {
        B3D_DelModel(i + 0x4A);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x4E);
    }
    for (i = 0; i < (D_00582238 + floor)->countX; i++) {
        B3D_DelModel(i + 0x50);
    }
    for (i = 0; i < (D_00582238 + floor)->countZ; i++) {
        B3D_DelModel(i + 0x7D);
    }
    B3D_DelModel(0x9B);
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x9E);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0xA5);
    }
    for (i = 0; i < 3; i++) {
        B3D_DelModel(i + 0xA0);
    }
    D_0057FDB8 = 0;
}

/* from ovl/fmap/work/port/GM_OpenBigDGMap.c */
/* Starts the task that shows the big dungeon map; on multi-level maps the player's height picks the level shown. */
void GM_OpenBigDGMap(s32 mapNo)
{
    BigDGMapWork *work;
    FmapPlayerWork *player;

    if (D_0057FDB8 == 0) {
        return;
    }
    D_0061EDB0 = SYS_RgstTask(func_0053E148, 0x2C, 0xFF);
    work = (BigDGMapWork *)D_0061EDB0->state;
    work->mapNo = mapNo;
    work->state = 2;
    work->floor = func_00541FA0(mapNo);
    work->unk28 = func_00541FA0(mapNo);
    work->jotai = 0;
    work->unk2B = 0;
    player = FMAP_PlayerWorkGet();
    if (work->mapNo == 0x1E0) {
        if (player->pos[1] > 49.0423) {
            work->floor = 0x18;
            work->unk4 = 0x648F;
            work->unk8 = 0x648D;
            work->state = 0;
        } else if (player->pos[1] > 16.0179) {
            work->floor = 0x17;
            work->unk4 = 0x648E;
            work->unk8 = 0x648D;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E1) {
        if (player->pos[1] > 16.0179) {
            work->floor = 0x14;
            work->unk4 = 0x648C;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E2) {
        if (player->pos[1] > 16.0179) {
            work->floor = 0x14;
            work->unk4 = 0x648C;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E3) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x1B;
            work->unk4 = 0x6490;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E4) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x1B;
            work->unk4 = 0x6490;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E5) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x1B;
            work->unk4 = 0x6490;
            work->unk8 = 0x648B;
            work->state = 0;
        }
    } else if (work->mapNo == 0x1E6) {
        if (player->pos[1] > -15.3945) {
            work->floor = 0x17;
            work->unk4 = 0x648E;
            work->unk8 = 0x648D;
            work->state = 0;
        }
    } else if (work->mapNo == 0x25F) {
        if (player->pos[1] > 49.0423) {
            work->floor = 0x2B;
            work->unk4 = 0x6495;
            work->unk8 = 0x6493;
            work->state = 0;
        } else if (player->pos[1] > 16.0179) {
            work->floor = 0x2A;
            work->unk4 = 0x6494;
            work->unk8 = 0x6493;
            work->state = 0;
        }
    } else if (work->mapNo == 0x260) {
        if (player->pos[1] > 16.0179) {
            work->floor = 0x27;
            work->unk4 = 0x6492;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x261) {
        if (player->pos[1] > 16.0179) {
            work->floor = 0x27;
            work->unk4 = 0x6492;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x262) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x2E;
            work->unk4 = 0x6496;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x263) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x2E;
            work->unk4 = 0x6496;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x264) {
        if (player->pos[1] <= 16.0179) {
            work->floor = 0x2E;
            work->unk4 = 0x6496;
            work->unk8 = 0x6491;
            work->state = 0;
        }
    } else if (work->mapNo == 0x265) {
        if (player->pos[1] > -15.3945) {
            work->floor = 0x2A;
            work->unk4 = 0x6494;
            work->unk8 = 0x6493;
            work->state = 0;
        }
    }
}

/* from ovl/fmap/work/port/GM_CloseBigDGMap.c */
/* Closes the big dungeon map window: frees its texture, hides its cameras and models and ends the task. */
void GM_CloseBigDGMap(void)
{
    BigDGMapWork *work;
    B3dCameraParam *camera;
    B3dModel *model;
    s32 i;

    if (D_0057FDB8 == 0) {
        return;
    }
    i = 0;
    work = (BigDGMapWork *)D_0061EDB0->state;
    B3D_DelTexture(work->texture);
    camera = B3D_GetCamera(0x13);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x15);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x14);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x16);
    camera->flags &= ~1;
    for (; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
        model = B3D_GetModel(i + 0xAC);
        model->unkE = (u16)model->unkE & ~1;
        sceVu0UnitMatrix((void *)model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    model = B3D_GetModel(0x9C);
    model->unkE = (u16)model->unkE & ~1;
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x9E);
        model->unkE = (u16)model->unkE & ~1;
        sceVu0UnitMatrix((void *)model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0xA5);
        model->unkE = (u16)model->unkE & ~1;
        sceVu0UnitMatrix((void *)model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    for (i = 0; i < 3; i++) {
        model = B3D_GetModel(i + 0xA0);
        model->unkE = (u16)model->unkE & ~1;
        sceVu0UnitMatrix((void *)model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    model = B3D_GetModel(0x9D);
    model->unkE = (u16)model->unkE & ~1;
    sceVu0UnitMatrix((void *)model->matrix);
    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    B3D_UnLink2DDrawPrim(0x6B9);
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x4A);
        model->unkE = (u16)model->unkE & ~1;
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x4E);
        model->unkE = (u16)model->unkE & ~1;
    }
    for (i = 0; i < (D_00582238 + work->floor)->countX; i++) {
        model = B3D_GetModel(i + 0x50);
        model->unkE = (u16)model->unkE & ~1;
    }
    for (i = 0; i < (D_00582238 + work->floor)->countZ; i++) {
        model = B3D_GetModel(i + 0x7D);
        model->unkE = (u16)model->unkE & ~1;
    }
    func_0053C160();
    SYS_DelTask(D_0061EDB0);
    D_0061EDB0 = NULL;
}

/* from ovl/fmap/work/port/GM_GetJotaiBigDGMap.c */
/* Returns the big dungeon map's state, or 4 when no dungeon map is loaded. */
s32 GM_GetJotaiBigDGMap(void)
{
    if (D_0057FDB8 == 0) {
        return 4;
    }
    return ((BigDGMapWork *)D_0061EDB0->state)->jotai;
}

/* from ovl/fmap/work/port/GM_SetPadBigDGMap.c */
/* Tells the big dungeon map that a button was pressed (state 2: closing). */
void GM_SetPadBigDGMap(void)
{
    if (D_0057FDB8 != 0) {
        ((BigDGMapWork *)D_0061EDB0->state)->jotai = 2;
    }
}

/* from ovl/fmap/work/port/GM_OpenSmallDGMap.c */
/* Starts the task that shows the small dungeon map window. */
void GM_OpenSmallDGMap(s32 mapNo)
{
    SmallDGMapWork *work;

    if (D_0057FDB8 != 0) {
        D_0061EDB4 = SYS_RgstTask(func_00540A80, 0xC, 0xFF);
        work = (SmallDGMapWork *)D_0061EDB4->state;
        work->state = 0;
        work->mapNo = mapNo;
        work->floor = func_00541FA0(mapNo);
        work->unk1 = 0;
    }
}

/* from ovl/fmap/work/port/GM_CloseSmallDGMap.c */
/* Closes the small dungeon map window: frees its texture, hides its camera and models and ends its tasks. */
void GM_CloseSmallDGMap(void)
{
    SmallDGMapWork *work;
    B3dModel *model;
    s32 i;

    if (D_0057FDB8 == 0) {
        return;
    }
    work = (SmallDGMapWork *)D_0061EDB4->state;
    B3D_DelTexture(work->texture);
    ((B3dCameraParam *)B3D_GetCamera(0x13))->flags &= 0xFFFE;
    for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
        model = B3D_GetModel(i + 0xAC);
        model->unkE = (u16)model->unkE & 0xFFFE;
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    model = B3D_GetModel(0x9C);
    model->unkE = (u16)model->unkE & 0xFFFE;
    sceVu0UnitMatrix((f32 (*)[4])model->matrix);
    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x9E);
        model->unkE = (u16)model->unkE & 0xFFFE;
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0xA5);
        model->unkE = (u16)model->unkE & 0xFFFE;
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    for (i = 0; i < 3; i++) {
        model = B3D_GetModel(i + 0xA0);
        model->unkE = (u16)model->unkE & 0xFFFE;
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    }
    model = B3D_GetModel(0x9D);
    model->unkE = (u16)model->unkE & 0xFFFE;
    sceVu0UnitMatrix((f32 (*)[4])model->matrix);
    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
    B3D_UnLink2DDrawPrim(0x6B9);
    model = B3D_GetModel(0x9B);
    model->unkE = (u16)model->unkE & 0xFFFE;
    SYS_DelTask(D_0061EDB4);
    D_0061EDB4 = NULL;
    if (D_0061EDBC != NULL) {
        SYS_DelTask(D_0061EDBC);
        D_0061EDBC = NULL;
    }
}

/* from ovl/fmap/work/port/func_0053B8B8.c */
/* Sets up and links a map window 2D prim at (x, y) with the given size. */
void func_0053B8B8(s32 id, s32 layer, s16 x, s16 y, s16 width, s16 height)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(id);

    prim->unk8 = 0xF81;
    prim->unkC = layer;
    prim->unkD = 1;
    prim->unkE = 0;
    prim->unkF = 0;
    prim->color.r = 0;
    prim->color.g = 0x43;
    prim->color.b = 0x4C;
    prim->color.a = 0x80;
    prim->unk28 = -1;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = width;
    prim->unk30 = height;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = x;
    prim->y = y;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(id);
}

/* from ovl/fmap/work/port/func_0053B9C0.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_0053B9C0(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

/* from ovl/fmap/work/port/func_0053B9E0.c */
/* Converts a quaternion (x, y, z, w) into Euler angles; each output pointer may be NULL. */
void func_0053B9E0(f32 *outX, f32 *outY, f32 *outZ, f32 qx, f32 qy, f32 qz, f32 qw)
{
    f32 sinA;
    f32 cosA;
    f32 sinB;
    f32 cosB;
    f32 sinC;
    f32 cosC;
    f32 asinA;
    f32 asinB;
    f32 asinC;
    f32 angleA;
    f32 angleB;
    f32 angleC;
    s32 quadrant;

    sinA = (qz * qw + qx * qy) * -2.0f;
    if (1.0 - sinA * sinA >= 0.0) {
        cosA = sqrt(1.0 - sinA * sinA);
    } else {
        cosA = 0.0f;
    }
    if (0.0 - cos(1.5707963) < cosA && cosA < cos(1.5707963)) {
        if (cosA >= 0.0f) {
            cosA = cos(1.5707963);
        } else {
            cosA = 0.0 - cos(1.5707963);
        }
    }

    sinB = 2.0f * (qy * qw - qx * qz) / cosA;
    cosB = (qx * qx - qy * qy - qz * qz + qw * qw) / cosA;
    sinC = 2.0f * (qy * qz - qx * qw) / cosA;
    cosC = (qx * qx - qy * qy + qz * qz - qw * qw) / cosA;

    if (sinA > 1.0f) {
        sinA = 1.0f;
    }
    if (sinA < -1.0f) {
        sinA = -1.0f;
    }
    if (cosA > 1.0f) {
        cosA = 1.0f;
    }
    if (cosA < -1.0f) {
        cosA = -1.0f;
    }
    if (sinB > 1.0f) {
        sinB = 1.0f;
    }
    if (sinB < -1.0f) {
        sinB = -1.0f;
    }
    if (cosB > 1.0f) {
        cosB = 1.0f;
    }
    if (cosB < -1.0f) {
        cosB = -1.0f;
    }
    if (sinC > 1.0f) {
        sinC = 1.0f;
    }
    if (sinC < -1.0f) {
        sinC = -1.0f;
    }
    if (cosC > 1.0f) {
        cosC = 1.0f;
    }
    if (cosC < -1.0f) {
        cosC = -1.0f;
    }

    asinA = asin(sinA);
    asinB = asin(sinB);
    asinC = asin(sinC);

    quadrant = 0;
    if (sinA < 0.0f) {
        quadrant = 1;
    }
    if (cosA < 0.0f) {
        quadrant |= 2;
    }
    switch (quadrant) {
    case 0:
        angleA = asinA;
        break;
    case 1:
        angleA = asinA;
        break;
    case 2:
        angleA = 3.1415927f - asinA;
        break;
    case 3:
        angleA = -3.1415927f - asinA;
        break;
    }

    quadrant = 0;
    if (sinB < 0.0f) {
        quadrant = 1;
    }
    if (cosB < 0.0f) {
        quadrant |= 2;
    }
    switch (quadrant) {
    case 0:
        angleB = asinB;
        break;
    case 1:
        angleB = asinB;
        break;
    case 2:
        angleB = 3.1415927f - asinB;
        break;
    case 3:
        angleB = -3.1415927f - asinB;
        break;
    }

    quadrant = 0;
    if (sinC < 0.0f) {
        quadrant = 1;
    }
    if (cosC < 0.0f) {
        quadrant |= 2;
    }
    switch (quadrant) {
    case 0:
        angleC = asinC;
        break;
    case 1:
        angleC = asinC;
        break;
    case 2:
        angleC = 3.1415927f - asinC;
        break;
    case 3:
        angleC = -3.1415927f - asinC;
        break;
    }

    if (outX != NULL) {
        *outX = -angleC;
    }
    if (outY != NULL) {
        *outY = angleB;
    }
    if (outZ != NULL) {
        *outZ = angleA;
    }
}

/* from ovl/fmap/work/port/func_0053BF50.c */
/* Starts the fade task of the map overlay prim: fades out from black if fromBlack, else fades in. */
void func_0053BF50(s8 fromBlack)
{
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    D_0061EDB8 = SYS_RgstTask(func_0053C078, 0xC, 0xFF);
    work = (SlFadeWork *)D_0061EDB8->state;
    work->done = 0;
    ((B3dCameraParam *)B3D_GetCamera(0x16))->flags |= 1;
    prim = B3D_Get2DDrawPrim(0x6B8);
    prim->unk8 = 0x981;
    prim->unkC = 0x16;
    prim->unkD = 1;
    prim->unkE = 0xFF;
    prim->unkF = 3;
    prim->color.r = 0;
    prim->color.g = 0;
    prim->color.b = 0;
    prim->unk28 = -1;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x1C0;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x6B8);
    if (fromBlack == 0) {
        prim->color.a = 0;
        work->alpha = 0;
        work->mode = 0;
    } else {
        prim->color.a = 0xFF;
        work->alpha = 0xFF;
        work->mode = 1;
    }
}

/* from ovl/fmap/work/port/func_0053C078.c */
/* Task: fades the map overlay prim in (state 0) or out (state 1), then flags the fade as done. */
void func_0053C078(Task *task)
{
    SlFadeWork *work = (SlFadeWork *)task->state;
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(0x6B8);

    switch (work->mode) {
    case 0:
        work->alpha += 0x28;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->mode = 2;
            work->done = 1;
        }
        break;
    case 1:
        work->alpha -= 0x28;
        if (work->alpha <= 0) {
            work->done = 1;
            work->mode = 2;
            work->alpha = 0;
        }
        break;
    default:
        return;
    }
    prim->color.a = work->alpha;
}

/* from ovl/fmap/work/port/func_0053C118.c */
/* Returns 1 (and deletes the task) once the memory card check has finished. */
s32 func_0053C118(void)
{
    McCheckWork *work = (McCheckWork *)D_0061EDB8->state;

    if (work->isEnd == 1) {
        SYS_DelTask(D_0061EDB8);
        D_0061EDB8 = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/func_0053C160.c */
/* Hides the map fade camera and unlinks the fade overlay prim. */
void func_0053C160(void)
{
    ((B3dCameraParam *)B3D_GetCamera(0x16))->flags &= 0xFFFE;
    B3D_UnLink2DDrawPrim(0x6B8);
}

/* from ovl/fmap/work/port/func_0053C190.c */
/* Creates the field map grid models from the map data file: tiles with their border pieces, then the markers. */
void func_0053C190(u8 *data)
{
    B3dChunkHeader *clump;
    B3dModel *model;
    B3dV3d *pos;
    s32 i;
    s32 border;

    border = 0;
    for (i = 0; i < 57; i++) {
        clump = (B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 0xE));
        B3D_SetModel(clump, -1, i + 0x80);
        model = B3D_GetModel(i + 0x80);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0057FE50[i][0] * 600 + 300;
        pos->y = 0.0f;
        pos->z = D_0057FE50[i][1] * 600 + 300;
        if (D_0057FE50[i][0] == 0) {
            B3D_SetModel(clump, -1, border + 0xB9);
            model = B3D_GetModel(border + 0xB9);
            border++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = 8700.0f;
            pos->y = 0.0f;
            pos->z = D_0057FE50[i][1] * 600 + 300;
        }
        if (D_0057FE50[i][1] == 0) {
            B3D_SetModel(clump, -1, border + 0xB9);
            model = B3D_GetModel(border + 0xB9);
            border++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = D_0057FE50[i][0] * 600 + 300;
            pos->y = 0.0f;
            pos->z = 5100.0f;
        }
    }
    clump = (B3dChunkHeader *)func_0053B9C0(data, 3);
    for (i = 0; i < 14; i++) {
        B3D_SetModel(clump, -1, i + 0x55);
        model = B3D_GetModel(i + 0x55);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0057FEC8[i][0];
        pos->y = 0.0f;
        pos->z = D_0057FEC8[i][1];
    }
    clump = (B3dChunkHeader *)func_0053B9C0(data, 4);
    border = 0;
    for (i = 0; i < 27; i++) {
        B3D_SetModel(clump, -1, i + 0x63);
        model = B3D_GetModel(i + 0x63);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0057FF38[i][0];
        pos->y = 0.0f;
        pos->z = D_0057FF38[i][1];
        if (D_0057FF38[i][2] != -1.0f) {
            B3D_SetModel(clump, -1, border + 0x7E);
            model = B3D_GetModel(border + 0x7E);
            border++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = D_0057FF38[i][2];
            pos->y = 0.0f;
            pos->z = D_0057FF38[i][3];
        }
    }
}

/* from ovl/fmap/work/port/func_0053C4B8.c */
/* Deletes all models of the field map grid (tiles, borders, markers). */
void func_0053C4B8(void)
{
    s32 i;

    for (i = 0; i < 0x39; i++) {
        B3D_DelModel(i + 0x80);
    }
    for (i = 0; i < 0x10; i++) {
        B3D_DelModel(i + 0xB9);
    }
    for (i = 0; i < 0xE; i++) {
        B3D_DelModel(i + 0x55);
    }
    for (i = 0; i < 0x1B; i++) {
        B3D_DelModel(i + 0x63);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x7E);
    }
}

/* from ovl/fmap/work/port/func_0053C570.c */
/* Shows or hides the large field map's models (scaled to the map size), dimmed or not. */
void func_0053C570(s8 hide, s8 dim, B3dV3d *scale)
{
    s32 i;
    s32 sub;
    B3dModel *model;

    for (i = 0; i < 57; i++) {
        model = B3D_GetModel(i + 0x80);
        if (hide == 0) {
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x80, -1, 3);
            if (dim == 0) {
                B3D_ModelSetMaterialAlpha(0xFF, i + 0x80, -1);
            } else {
                B3D_ModelSetMaterialAlpha(0x50, i + 0x80, -1);
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
    }
    if (dim == 1) {
        for (i = 0; i < 16; i++) {
            model = B3D_GetModel(i + 0xB9);
            if (hide == 0) {
                model->unkE |= 1;
                B3D_ModelSetNodeBlend(i + 0xB9, -1, 3);
                B3D_ModelSetMaterialAlpha(0x50, i + 0xB9, -1);
            } else {
                *(u16 *)&model->unkE &= 0xFFFE;
            }
        }
    }
    for (i = 0; i < 14; i++) {
        model = B3D_GetModel(i + 0x55);
        B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
        if (hide == 0) {
            if ((*(s32 *)0x01FFFD28 >> i) & 1) {
                model->unkE |= 1;
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
    }
    sub = 0;
    for (i = 0; i < 27; i++) {
        model = B3D_GetModel(i + 0x63);
        B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
        if (hide == 0) {
            if (((*(s32 *)0x01FFFB30 >> i) & 1) && D_0057FF38[i][0] != -1.0f) {
                model->unkE |= 1;
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
        if (D_0057FF38[i][2] != -1.0f) {
            model = B3D_GetModel(sub + 0x7E);
            B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
            if (hide == 0) {
                if (((*(s32 *)0x01FFFB30 >> i) & 1) && D_0057FF38[i][0] != -1.0f) {
                    model->unkE |= 1;
                }
            } else {
                *(u16 *)&model->unkE &= 0xFFFE;
            }
            sub++;
        }
    }
}

/* from ovl/fmap/work/port/func_0053C878.c */
/* Creates the large field map's models from the map's model pack and places them on the grid. */
void func_0053C878(void *pack)
{
    s32 i;
    s32 edge;
    s32 handle;
    u8 *data;
    B3dModel *model;
    B3dV3d *pos;

    edge = 0;
    for (i = 0; i < 12; i++) {
        handle = i + 0x80;
        data = func_0053B9C0(pack, (u8)(i + 14));
        B3D_SetModel((B3dChunkHeader *)data, -1, handle);
        model = B3D_GetModel(handle);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_005800E8[i][0] * 600 + 300;
        pos->y = 0;
        pos->z = D_005800E8[i][1] * 600 + 300;
        if (D_005800E8[i][0] == 0) {
            B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
            model = B3D_GetModel(edge + 0x94);
            edge++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = 2700.0f;
            pos->y = 0;
            pos->z = D_005800E8[i][1] * 600 + 300;
        }
    }

    data = func_0053B9C0(pack, 14);
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 300.0f;
    pos->y = 0;
    pos->z = 2100.0f;
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 2700.0f;
    pos->y = 0;
    pos->z = 2100.0f;

    data = func_0053B9C0(pack, 25);
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = -300.0f;
    pos->y = 0;
    pos->z = 1500.0f;
    data = func_0053B9C0(pack, 25);
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 2100.0f;
    pos->y = 0;
    pos->z = -300.0f;

    data = func_0053B9C0(pack, 4);
    for (i = 0; i < 27; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x63);
        model = B3D_GetModel(i + 0x63);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_00580110[i][0];
        pos->y = 0;
        pos->z = D_00580110[i][1];
    }

    data = func_0053B9C0(pack, 13);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x55);
        model = B3D_GetModel(i + 0x55);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_00580100[i][0];
        pos->y = 0;
        pos->z = D_00580100[i][1];
    }
}

/* from ovl/fmap/work/port/func_0053CC28.c */
/* Frees the models of the large field map (unit, marker and icon model ranges). */
void func_0053CC28(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        B3D_DelModel(i + 0x80);
    }
    for (i = 0; i < 7; i++) {
        B3D_DelModel(i + 0x94);
    }
    for (i = 0; i < 27; i++) {
        B3D_DelModel(i + 0x63);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x55);
    }
}

/* from ovl/fmap/work/port/func_0053CCC0.c */
/* Shows or hides the small field map's models (scaled to the map size), dimmed or not. */
void func_0053CCC0(s8 hide, s8 dim, B3dV3d *scale)
{
    s32 i;
    B3dModel *model;

    for (i = 0; i < 12; i++) {
        model = B3D_GetModel(i + 0x80);
        if (hide == 0) {
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x80, -1, 3);
            if (dim == 0) {
                B3D_ModelSetMaterialAlpha(0xFF, i + 0x80, -1);
            } else {
                B3D_ModelSetMaterialAlpha(0x50, i + 0x80, -1);
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
    }
    if (dim == 1) {
        for (i = 0; i < 7; i++) {
            model = B3D_GetModel(i + 0x94);
            if (hide == 0) {
                model->unkE |= 1;
                B3D_ModelSetNodeBlend(i + 0x94, -1, 3);
                B3D_ModelSetMaterialAlpha(0x50, i + 0x94, -1);
            } else {
                *(u16 *)&model->unkE &= 0xFFFE;
            }
        }
    }
    for (i = 0; i < 27; i++) {
        model = B3D_GetModel(i + 0x63);
        B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
        if (hide == 0) {
            if (((*(s32 *)0x01FFFB30 >> i) & 1) && D_00580110[i][0] != -1.0f) {
                model->unkE |= 1;
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
    }
    for (i = 0; i < 2; i++) {
        model = B3D_GetModel(i + 0x55);
        B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
        if (hide == 0) {
            model->unkE |= 1;
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
    }
}

/* from ovl/fmap/work/port/func_0053CEF0.c */
/* Task of the big field map window: sets up cameras, player/ship markers and map models, then runs the open/scroll/close states. */
void func_0053CEF0(Task *task)
{
    B3dV3d scale = { 10.0f, 1.0f, 10.0f };
    f32 rot[4][4];
    BigFGMapWork *work;
    B3dCameraParam *camera;
    FmapPlayerWork *player;
    B3dModel *model;
    B3dV3d *pos;
    f32 angle;
    f32 x;
    f32 z;
    s32 i;
    s32 handle;
    s32 kind;

    work = (BigFGMapWork *)task->state;
    switch (work->state) {
    case 0:
        work->texture = B3D_MakeSubRaster(5, 5, 0x1F6, 0x1B6, 0xAF);
        for (i = 0; i < 3; i++) {
            camera = B3D_GetCamera(i + 0x13);
            camera->texture = work->texture;
            camera->flags |= 3;
            pos = &camera->matrix->pos;
            pos->x = 3600.0f;
            pos->y = 80.0f;
            pos->z = 2207.0f;
            camera->viewWindow.x = 53.6486f;
            camera->viewWindow.y = 43.5493f;
        }
        ((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos.y = 71.0f;
        if (D_0061EDC4 == 0) {
            func_0053C570(0, 0, &scale);
            player = FMAP_PlayerWorkGet();
            model = B3D_GetModel(0x52);
            if (!(GLB_DATA->unkB8F & 0x80)) {
                model->unkE |= 1;
            }
            pos = &model->matrix->pos;
            pos->x = player->pos[0];
            if (pos->x <= -600.0f) {
                pos->x += 8400.0f;
            } else if (pos->x >= 7800.0f) {
                pos->x -= 8400.0f;
            }
            if (pos->x <= -300.0f) {
                pos->x = -300.0f;
            } else if (pos->x >= 7500.0f) {
                pos->x = 7500.0f;
            }
            pos->z = player->pos[2];
            if (pos->z <= -550.0f) {
                pos->z = -550.0f;
            } else if (pos->z >= 4700.0f) {
                pos->z = 4700.0f;
            }
            sceVu0UnitMatrix(rot);
            if (player->rot[1] > 0.0f) {
                angle = player->rot[1] - 3.14;
            } else {
                angle = player->rot[1] + 3.14;
            }
            sceVu0RotMatrixY(rot, rot, angle);
            pos = &model->matrix->right;
            pos->x = rot[0][0];
            pos->y = rot[0][1];
            pos->z = rot[0][2];
            pos = &model->matrix->up;
            pos->x = rot[1][0];
            pos->y = rot[1][1];
            pos->z = rot[1][2];
            pos = &model->matrix->at;
            pos->x = rot[2][0];
            pos->y = rot[2][1];
            pos->z = rot[2][2];
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);

            model = NULL;
            kind = GLB_DATA->unkB8F & 0x7F;
            if (kind == 1) {
                model = B3D_GetModel(0x54);
            } else if (kind == 2) {
                model = B3D_GetModel(0x53);
            }
            if (model != NULL) {
                if (!(GLB_DATA->unkB8F & 0x80)) {
                    x = SL_PLAYER_POS->playerPos[0];
                    z = SL_PLAYER_POS->playerPos[2];
                } else {
                    x = player->pos[0];
                    z = player->pos[2];
                }
                model->unkE |= 1;
                pos = &model->matrix->pos;
                pos->x = x;
                if (x <= -600.0f) {
                    pos->x = x + 8400.0f;
                } else if (x >= 7800.0f) {
                    pos->x = x - 8400.0f;
                }
                if (pos->x <= -300.0f) {
                    pos->x = -300.0f;
                } else if (pos->x >= 7500.0f) {
                    pos->x = 7500.0f;
                }
                pos->z = z;
                if (z <= -550.0f) {
                    pos->z = -550.0f;
                } else if (z >= 4700.0f) {
                    pos->z = 4700.0f;
                }
                sceVu0UnitMatrix(rot);
                if (SL_PLAYER_POS->playerRot[1] > 0.0f) {
                    angle = SL_PLAYER_POS->playerRot[1] - 3.14;
                } else {
                    angle = SL_PLAYER_POS->playerRot[1] + 3.14;
                }
                sceVu0RotMatrixY(rot, rot, angle);
                pos = &model->matrix->right;
                pos->x = rot[0][0];
                pos->y = rot[0][1];
                pos->z = rot[0][2];
                pos = &model->matrix->up;
                pos->x = rot[1][0];
                pos->y = rot[1][1];
                pos->z = rot[1][2];
                pos = &model->matrix->at;
                pos->x = rot[2][0];
                pos->y = rot[2][1];
                pos->z = rot[2][2];
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
            }
        }
        func_0053B8B8(0x6B9, 0x13, 0, 0, 0x200, 0x1C0);
        model = B3D_GetModel(0x4A);
        model->unkE |= 1;
        if (D_0061EDC4 == 0) {
            model = B3D_GetModel(0x4B);
            model->unkE |= 1;
            kind = GLB_DATA->unkB8F & 0x7F;
            if (kind == 1) {
                model = B3D_GetModel(0x4D);
                model->unkE |= 1;
            } else if (kind == 2) {
                model = B3D_GetModel(0x4C);
                model->unkE |= 1;
            }
            model = B3D_GetModel(0x50);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(0x50, -1, 3);
            B3D_ModelSetMaterialAlpha(0x20, 0x50, -1);
        } else {
            model = B3D_GetModel(0x4B);
            model->unkE |= 1;
        }
        for (i = 0; i < 2; i++) {
            handle = i + 0x4E;
            model = B3D_GetModel(handle);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(handle, -1, 3);
            B3D_ModelSetMaterialAlpha(0xFA, handle, -1);
        }
        func_0053BF50(1);
        work->unk2 = 1;
        work->state = 1;
        break;
    case 1:
        if (work->isOtherMap == 1) {
            func_0053E0D8(work);
        }
        if (func_0053C118() == 1) {
            func_0053C160();
            work->state = 2;
        }
        break;
    case 2:
        if (work->isOtherMap == 1) {
            func_0053E0D8(work);
        }
        if (work->unk2 == 2) {
            work->state = 3;
        }
        break;
    case 3:
        if (D_003C98C0 & 0x20) {
            func_0053BF50(0);
            work->state = 4;
        }
        pos = &B3D_GetModel(0x4E)->matrix->pos;
        pos->z -= 10.0f;
        if (pos->z <= -1400.0f) {
            pos->z = 5000.0f;
        }
        pos = &B3D_GetModel(0x4F)->matrix->pos;
        pos->z -= 4.0f;
        if (pos->z <= -1400.0f) {
            pos->z = 5000.0f;
        }
        if (work->isOtherMap == 1) {
            func_0053E0D8(work);
        }
        break;
    case 4:
        if (work->isOtherMap == 1) {
            func_0053E0D8(work);
        }
        if (func_0053C118() == 1) {
            work->unk2 = 4;
            work->state = 5;
        }
        break;
    case 5:
        break;
    }
}

/* from ovl/fmap/work/port/func_0053D818.c */
/* Task of the small field map window: sets up the camera, the player/ship markers and the map models, then keeps them on the player. */
void func_0053D818(Task *task)
{
    B3dV3d scale = { 2.0f, 1.0f, 2.0f };
    f32 rot[4][4];
    BigFGMapWork *work;
    B3dCameraParam *camera;
    FmapPlayerWork *player;
    B3dModel *model;
    B3dV3d *pos;
    B3dV3d *row;
    f32 angle;
    f32 px;
    f32 x;
    f32 shipX;
    f32 shipZ;
    s32 kind;

    work = (BigFGMapWork *)task->state;
    switch (work->state) {
    case 0:
        work->texture = B3D_MakeSubRaster(0x147, 0x127, 0xA1, 0x81, 0xAF);
        player = FMAP_PlayerWorkGet();
        px = player->pos[0];
        if (px <= 0.0f) {
            x = px + 8400.0f;
        } else if (px >= 8400.0f) {
            x = px - 8400.0f;
        } else {
            x = px;
        }
        if (D_0061EDC4 == 0) {
            func_0053C570(0, 1, &scale);
        } else {
            func_0053CCC0(0, 1, &scale);
        }
        model = B3D_GetModel(0x52);
        if (!(GLB_DATA->unkB8F & 0x80)) {
            model->unkE |= 1;
        }
        pos = &model->matrix->pos;
        pos->x = x;
        pos->z = player->pos[2];
        sceVu0UnitMatrix(rot);
        if (player->rot[1] > 0.0f) {
            angle = player->rot[1] - 3.14;
        } else {
            angle = player->rot[1] + 3.14;
        }
        sceVu0RotMatrixY(rot, rot, angle);
        row = &model->matrix->right;
        row->x = rot[0][0];
        row->y = rot[0][1];
        row->z = rot[0][2];
        row = &model->matrix->up;
        row->x = rot[1][0];
        row->y = rot[1][1];
        row->z = rot[1][2];
        row = &model->matrix->at;
        row->x = rot[2][0];
        row->y = rot[2][1];
        row->z = rot[2][2];
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);

        model = NULL;
        kind = GLB_DATA->unkB8F & 0x7F;
        if (kind == 1) {
            model = B3D_GetModel(0x54);
        } else if (kind == 2) {
            model = B3D_GetModel(0x53);
        }
        if (model != NULL) {
            if (!(GLB_DATA->unkB8F & 0x80)) {
                px = SL_FIELD_POS->playerPos[0];
                if (px <= 0.0f) {
                    shipX = px + 8400.0f;
                } else if (px >= 8400.0f) {
                    shipX = px - 8400.0f;
                } else {
                    shipX = px;
                }
                shipZ = SL_FIELD_POS->playerPos[2];
                if (SL_FIELD_POS->playerRot[1] > 0.0f) {
                    angle = SL_FIELD_POS->playerRot[1] - 3.14;
                } else {
                    angle = SL_FIELD_POS->playerRot[1] + 3.14;
                }
            } else {
                shipZ = player->pos[2];
                shipX = x;
            }
            model->unkE |= 1;
            pos = &model->matrix->pos;
            pos->x = shipX;
            pos->z = shipZ;
            sceVu0UnitMatrix(rot);
            sceVu0RotMatrixY(rot, rot, angle);
            row = &model->matrix->right;
            row->x = rot[0][0];
            row->y = rot[0][1];
            row->z = rot[0][2];
            row = &model->matrix->up;
            row->x = rot[1][0];
            row->y = rot[1][1];
            row->z = rot[1][2];
            row = &model->matrix->at;
            row->x = rot[2][0];
            row->y = rot[2][1];
            row->z = rot[2][2];
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
        }
        camera = B3D_GetCamera(0x13);
        camera->texture = work->texture;
        camera->flags |= 3;
        pos = &camera->matrix->pos;
        if (!(GLB_DATA->unkB8F & 0x80)) {
            pos->x = x;
            pos->y = 100.0f;
            pos->z = player->pos[2];
        } else {
            pos->x = shipX;
            pos->y = 100.0f;
            pos->z = shipZ;
        }
        camera->viewWindow.x = 2.28426f;
        camera->viewWindow.y = 1.95569f;
        func_0053B8B8(0x6B9, 0x13, 0x147, 0x127, 0xA1, 0x81);
        model = B3D_GetModel(0x51);
        model->unkE |= 1;
        B3D_ModelSetNodeBlend(0x51, -1, 3);
        B3D_ModelSetMaterialAlpha(0x40, 0x51, -1);
        work->state = 1;
        break;
    case 1:
        player = FMAP_PlayerWorkGet();
        px = player->pos[0];
        if (px <= 0.0f) {
            x = px + 8400.0f;
        } else if (px >= 8400.0f) {
            x = px - 8400.0f;
        } else {
            x = px;
        }
        /* The single-pass loop is what the original build shows: the save-data base stays in a register after it. */
        do {
            if (!(GLB_DATA->unkB8F & 0x80)) {
                pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;
                pos->x = x;
                pos->y = 100.0f;
                pos->z = player->pos[2];
                model = B3D_GetModel(0x52);
                pos = &model->matrix->pos;
                pos->x = x;
                pos->z = player->pos[2];
                sceVu0UnitMatrix(rot);
                if (player->rot[1] > 0.0f) {
                    angle = player->rot[1] - 3.14;
                } else {
                    angle = player->rot[1] + 3.14;
                }
                sceVu0RotMatrixY(rot, rot, angle);
                row = &model->matrix->right;
                row->x = rot[0][0];
                row->y = rot[0][1];
                row->z = rot[0][2];
                row = &model->matrix->up;
                row->x = rot[1][0];
                row->y = rot[1][1];
                row->z = rot[1][2];
                row = &model->matrix->at;
                row->x = rot[2][0];
                row->y = rot[2][1];
                row->z = rot[2][2];
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
                return;
            }
            shipX = x;
        } while (0);
        shipZ = player->pos[2];
        pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;
        pos->x = shipX;
        pos->y = 100.0f;
        pos->z = shipZ;
        kind = GLB_DATA->unkB8F & 0x7F;
        if (kind == 1) {
            model = B3D_GetModel(0x54);
        } else if (kind == 2) {
            model = B3D_GetModel(0x53);
        }
        pos = &model->matrix->pos;
        pos->x = shipX;
        pos->z = shipZ;
        sceVu0UnitMatrix(rot);
        if (SL_FIELD_POS->playerRot[1] > 0.0f) {
            angle = SL_FIELD_POS->playerRot[1] - 3.14;
        } else {
            angle = SL_FIELD_POS->playerRot[1] + 3.14;
        }
        sceVu0RotMatrixY(rot, rot, angle);
        row = &model->matrix->right;
        row->x = rot[0][0];
        row->y = rot[0][1];
        row->z = rot[0][2];
        row = &model->matrix->up;
        row->x = rot[1][0];
        row->y = rot[1][1];
        row->z = rot[1][2];
        row = &model->matrix->at;
        row->x = rot[2][0];
        row->y = rot[2][1];
        row->z = rot[2][2];
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
        break;
    case 2:
        break;
    }
}

/* from ovl/fmap/work/port/func_0053E0D8.c */
/* Blinks the big field map's "other map" marker: visible for 10 of every 20 frames. */
void func_0053E0D8(BigFGMapWork *work)
{
    B3dModel *model = B3D_GetModel(0x4B);

    if ((s8)work->unk3 < 10) {
        model->unkE |= 1;
    } else {
        *(u16 *)&model->unkE &= 0xFFFE;
    }
    if ((s8)++work->unk3 >= 20) {
        work->unk3 = 0;
    }
}

/* from ovl/fmap/work/port/func_0053E148.c */
/* Task of the big dungeon map window: loads the floor, places the room, door, object and player markers, then runs the zoom/scroll/close states. */
void func_0053E148(Task *task)
{
    B3dV3d gridFarX = { 2.0f, 1.0f, 5.0f };
    B3dV3d gridMidX = { 1.0f, 1.0f, 5.0f };
    B3dV3d gridNearX = { 0.5f, 1.0f, 5.0f };
    B3dV3d gridFarZ = { 5.0f, 1.0f, 2.0f };
    B3dV3d gridMidZ = { 5.0f, 1.0f, 1.0f };
    B3dV3d gridNearZ = { 5.0f, 1.0f, 0.5f };
    s16 fmapNo;
    s16 areaNo;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    f32 entX;
    f32 entY;
    f32 entZ;
    BigDGMapWork *work;
    FmapPlayerWork *player;
    B3dCameraParam *camera;
    B3dModel *model;
    B3dV3d *pos;
    B3dV3d *src;
    f32 height;
    f32 step;
    f32 rate;
    f32 angle;
    s32 handle;
    s32 fifo;
    s32 ret;
    s32 count;
    s32 i;
    s32 j;

    work = (BigDGMapWork *)task->state;
    switch (work->state) {
    case 0:
        work->readId = _DISC_RegistReadFile(work->unk4, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 1;
        }
        break;
    case 1:
        ret = DISC_ReadEndChk(work->readId);
        if (ret != 1) {
            break;
        }
        GM_EndDGMap();
        fifo = FIFO_GetHandle(DISC_GetFifoId(work->unk4));
        FIFO_LockMemory(fifo);
        func_005420D8(FIFO_GetAddress(fifo), work->floor, work->mapNo);
        FIFO_UnLockMemory(fifo);
        FIFO_OpenMemory(fifo);
        work->unk2B = ret;
        work->state = 2;
    case 2:
        work->texture = B3D_MakeSubRaster(5, 5, 0x1F6, 0x1B6, 0xAF);
        D_00584228.x = 1.0f;
        D_00584228.y = 1.0f;
        D_00584228.z = 1.0f;
        work->xMin = D_00581C58[work->floor].xMin;
        work->xMax = D_00581C58[work->floor].xMax;
        work->zMin = D_00581C58[work->floor].zMin;
        work->zMax = D_00581C58[work->floor].zMax;
        player = FMAP_PlayerWorkGet();

        /* rooms already visited */
        for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
            FMAP_getMapAreaNo(D_005801E8[work->floor][i], &fmapNo, &areaNo, NULL);
            fmapNo--;
            areaNo--;
            /* visited-area bits of the save data (three words per field map at 0x01FFFB34) */
            if ((*(s32 *)(0x01FFFB34 + (areaNo / 32) * 4 + fmapNo * 12) >> areaNo) & 1) {
                handle = i + 0xAC;
                model = B3D_GetModel(handle);
                model->unkE |= 1;
                B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_0061EDC8[i].unk8, D_0061EDC8[i].unkC,
                                        D_0061EDC8[i].unk10, D_0061EDC8[i].unk14);
                pos = &model->matrix->pos;
                pos->x = D_0061EDC8[i].unk0;
                pos->y = 0.0f;
                pos->z = D_0061EDC8[i].unk4;
                B3D_ModelSetNodeZMask(handle, -1, 3);
                B3D_ModelSetNodeBlend(handle, -1, 3);
                B3D_ModelSetMaterialAlpha(0x50, handle, -1);
            }
        }

        /* player marker */
        for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
            if (D_005801E8[work->floor][i] == work->mapNo) {
                model = B3D_GetModel(0x9C);
                model->unkE |= 1;
                sceVu0UnitMatrix((f32 (*)[4])model->matrix);
                if (player->rot[1] > 0.0f) {
                    angle = player->rot[1] - 3.14;
                } else {
                    angle = player->rot[1] + 3.14;
                }
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, angle);
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                pos = &model->matrix->pos;
                pos->x = player->pos[0];
                pos->y = 0.0f;
                pos->z = player->pos[2];
                func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[i].unk14, D_0061EDC8[i].unk8, D_0061EDC8[i].unkC,
                              D_0061EDC8[i].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                pos->x += D_0061EDC8[i].unk0;
                pos->z += D_0061EDC8[i].unk4;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                break;
            }
        }

        /* map camera: centred on the player, zoomed in to the starting height */
        camera = B3D_GetCamera(0x13);
        camera->texture = work->texture;
        camera->flags |= 7;
        src = &B3D_GetModel(0x9C)->matrix->pos;
        pos = &camera->matrix->pos;
        pos->x = src->x;
        if (pos->x < work->xMin) {
            pos->x = work->xMin;
        } else if (pos->x > work->xMax) {
            pos->x = work->xMax;
        }
        step = (D_00581C58[work->floor].yMax - D_00581C58[work->floor].yMin) * 0.25f;
        pos->y = D_00581C58[work->floor].yMin;
        pos->z = src->z;
        if (pos->z < work->zMin) {
            pos->z = work->zMin;
        } else if (pos->z > work->zMax) {
            pos->z = work->zMax;
        }
        while (pos->y < D_00581C58[work->floor].yMax - step) {
            pos->y += 5.0f;
            if (pos->y > D_00581C58[work->floor].yMax) {
                pos->y = D_00581C58[work->floor].yMax;
            } else {
                D_00584228.x += 0.1;
                D_00584228.z += 0.1;
            }
            if (pos->y == D_00581C58[work->floor].yMax) {
                work->xMin = D_00581C58[work->floor].xNear;
                work->xMax = D_00581C58[work->floor].xNear;
                work->zMin = D_00581C58[work->floor].zNear;
                work->zMax = D_00581C58[work->floor].zNear;
            } else {
                rate = (pos->y - D_00581C58[work->floor].yMin) /
                       (D_00581C58[work->floor].yMax - D_00581C58[work->floor].yMin) * 100.0f;
                work->xMin = D_00581C58[work->floor].xMin +
                             (D_00581C58[work->floor].xNear - D_00581C58[work->floor].xMin) * rate / 100.0f;
                work->xMax = D_00581C58[work->floor].xMax -
                             (D_00581C58[work->floor].xMax - D_00581C58[work->floor].xNear) * rate / 100.0f;
                work->zMin = D_00581C58[work->floor].zMin +
                             (D_00581C58[work->floor].zNear - D_00581C58[work->floor].zMin) * rate / 100.0f;
                work->zMax = D_00581C58[work->floor].zMax -
                             (D_00581C58[work->floor].zMax - D_00581C58[work->floor].zNear) * rate / 100.0f;
            }
            if (pos->x < work->xMin) {
                pos->x = work->xMin;
            } else if (pos->x > work->xMax) {
                pos->x = work->xMax;
            }
            if (pos->z < work->zMin) {
                pos->z = work->zMin;
            } else if (pos->z > work->zMax) {
                pos->z = work->zMax;
            }
        }
        camera->viewWindow.x = tan(170.0 * 3.1415927f / 180.0 * 0.5);
        camera->viewWindow.y = camera->viewWindow.x / 1.3333334f;
        B3D_ScaleObject((B3dMatrix *)B3D_GetModel(0x9C)->matrix, &D_00584228, 0);
        for (i = 0; i < 2; i++) {
            camera = B3D_GetCamera(i + 0x14);
            camera->texture = work->texture;
            camera->flags |= 3;
        }
        func_0053B8B8(0x6B9, 0x13, 0, 0, 0x200, 0x1C0);
        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0x4E);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x4E, -1, 3);
            B3D_ModelSetMaterialAlpha(0xFA, i + 0x4E, -1);
        }

        /* grid lines */
        for (i = 0; i < D_00582238[work->floor].countX; i++) {
            model = B3D_GetModel(i + 0x50);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x50, -1, 3);
            B3D_ModelSetMaterialAlpha(0x20, i + 0x50, -1);
            model->matrix->right = D_0057FE20;
            model->matrix->up = D_0057FE30;
            model->matrix->at = D_0057FE40;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearX, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidX, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarX, 0);
            }
        }
        for (i = 0; i < D_00582238[work->floor].countZ; i++) {
            model = B3D_GetModel(i + 0x7D);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x7D, -1, 3);
            B3D_ModelSetMaterialAlpha(0x20, i + 0x7D, -1);
            model->matrix->right = D_0057FE20;
            model->matrix->up = D_0057FE30;
            model->matrix->at = D_0057FE40;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearX, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidX, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarX, 0);
            }
        }
        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0x9E);
            B3D_ModelSetMaterialAlpha(0x80, i + 0x9E, -1);
        }

        /* doors of the visited rooms */
        if (D_005829F8[work->floor].door[0].mapNo != -1) {
            for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
                if (D_005801E8[work->floor][i] == D_005829F8[work->floor].door[0].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0x9E);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_005829F8[work->floor].door[0].quat[0], D_005829F8[work->floor].door[0].quat[1],
                                                D_005829F8[work->floor].door[0].quat[2], D_005829F8[work->floor].door[0].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_005829F8[work->floor].door[0].x;
                        pos->y = 0.0f;
                        pos->z = D_005829F8[work->floor].door[0].z;
                    }
                    break;
                }
            }
        }
        if (D_005829F8[work->floor].door[1].mapNo != -1) {
            for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
                if (D_005801E8[work->floor][i] == D_005829F8[work->floor].door[1].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0x9F);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_005829F8[work->floor].door[1].quat[0], D_005829F8[work->floor].door[1].quat[1],
                                                D_005829F8[work->floor].door[1].quat[2], D_005829F8[work->floor].door[1].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_005829F8[work->floor].door[1].x;
                        pos->y = 0.0f;
                        pos->z = D_005829F8[work->floor].door[1].z;
                    }
                    break;
                }
            }
        }

        /* stairs of the visited rooms */
        if (D_00583440[work->floor].door[0].mapNo != -1) {
            for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
                if (D_005801E8[work->floor][i] == D_00583440[work->floor].door[0].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0xA5);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00583440[work->floor].door[0].quat[0], D_00583440[work->floor].door[0].quat[1],
                                                D_00583440[work->floor].door[0].quat[2], D_00583440[work->floor].door[0].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00583440[work->floor].door[0].x;
                        pos->y = 0.0f;
                        pos->z = D_00583440[work->floor].door[0].z;
                        B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00584228, 0);
                    }
                    break;
                }
            }
        }
        if (D_00583440[work->floor].door[1].mapNo != -1) {
            for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
                if (D_005801E8[work->floor][i] == D_00583440[work->floor].door[1].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0xA6);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00583440[work->floor].door[1].quat[0], D_00583440[work->floor].door[1].quat[1],
                                                D_00583440[work->floor].door[1].quat[2], D_00583440[work->floor].door[1].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00583440[work->floor].door[1].x;
                        pos->y = 0.0f;
                        pos->z = D_00583440[work->floor].door[1].z;
                        B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00584228, 0);
                    }
                    break;
                }
            }
        }

        /* objects in the visited rooms */
        count = 0;
        for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
            for (j = 0; D_00584000[j].mapNo != -1; j++) {
                if (D_005801E8[work->floor][i] == D_00584000[j].mapNo && (B3D_GetModel(i + 0xAC)->unkE & 1)) {
                    model = B3D_GetModel(count + 0xA0);
                    count++;
                    model->unkE |= 1;
                    pos = &model->matrix->pos;
                    pos->x = D_00584000[j].x;
                    pos->y = 0.0f;
                    pos->z = D_00584000[j].z;
                    func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[i].unk14, D_0061EDC8[i].unk8, D_0061EDC8[i].unkC,
                                  D_0061EDC8[i].unk10);
                    rotY = -rotY;
                    sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                    pos->x += D_0061EDC8[i].unk0;
                    pos->z += D_0061EDC8[i].unk4;
                    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                    model->matrix->right = D_0057FE20;
                    model->matrix->up = D_0057FE30;
                    model->matrix->at = D_0057FE40;
                    B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00584228, 0);
                }
            }
        }

        /* entrance marker */
        for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
            if (D_005801E8[work->floor][i] == work->mapNo) {
                model = B3D_GetModel(0x9D);
                model->unkE |= 1;
                if (D_0061F12C == 0x305C || D_0061F12C == 0x305E) {
                    if (D_00583440[work->floor].door[0].mapNo == work->mapNo) {
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00583440[work->floor].door[0].quat[0], D_00583440[work->floor].door[0].quat[1],
                                                D_00583440[work->floor].door[0].quat[2], D_00583440[work->floor].door[0].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00583440[work->floor].door[0].x;
                        pos->y = 0.0f;
                        pos->z = D_00583440[work->floor].door[0].z;
                    } else {
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00583440[work->floor].door[1].quat[0], D_00583440[work->floor].door[1].quat[1],
                                                D_00583440[work->floor].door[1].quat[2], D_00583440[work->floor].door[1].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00583440[work->floor].door[1].x;
                        pos->y = 0.0f;
                        pos->z = D_00583440[work->floor].door[1].z;
                    }
                } else {
                    FMAP_GetPlayerIriguchiPosition(D_0061F12C, &entX, &entY, &entZ);
                    pos = &model->matrix->pos;
                    pos->x = entX;
                    pos->y = 0.0f;
                    pos->z = entZ;
                    func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[i].unk14, D_0061EDC8[i].unk8, D_0061EDC8[i].unkC,
                                  D_0061EDC8[i].unk10);
                    rotY = -rotY;
                    sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                    pos->x += D_0061EDC8[i].unk0;
                    pos->z += D_0061EDC8[i].unk4;
                    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                }
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00584228, 0);
                break;
            }
        }

        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0x4A);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x4A, -1, 0);
            B3D_ModelSetMaterialAlpha(0xFF, i + 0x4A, -1);
        }
        for (i = 0; i < 3; i++) {
            if (B3D_GetModel(i + 0xA0)->unkE & 1) {
                model = B3D_GetModel(0x4C);
                model->unkE |= 1;
                B3D_ModelSetNodeBlend(i + 0x4E, -1, 3);
                B3D_ModelSetMaterialAlpha(0xFA, i + 0x4E, -1);
                break;
            }
        }
        for (i = 0; i < 3; i++) {
            if (B3D_GetModel(i + 0xA5)->unkE & 1) {
                model = B3D_GetModel(0x4D);
                model->unkE |= 1;
                break;
            }
        }
        func_0053BF50(1);
        work->jotai = 1;
        work->state = 3;
        break;
    case 3:
        func_00542000(work->floor);
        for (i = 0; i < D_00582238[work->floor].countX; i++) {
            model = B3D_GetModel(i + 0x50);
            model->matrix->right = D_0057FE20;
            model->matrix->up = D_0057FE30;
            model->matrix->at = D_0057FE40;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            height = ((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos.y;
            if (height < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearX, 0);
            } else if (height < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidX, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarX, 0);
            }
        }
        for (i = 0; i < D_00582238[work->floor].countZ; i++) {
            model = B3D_GetModel(i + 0x7D);
            model->matrix->right = D_0057FE20;
            model->matrix->up = D_0057FE30;
            model->matrix->at = D_0057FE40;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            height = ((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos.y;
            if (height < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearZ, 0);
            } else if (height < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidZ, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarZ, 0);
            }
        }
        if (func_0053C118() == 1) {
            func_0053C160();
            work->state = 4;
        }
        break;
    case 4:
        func_00542000(work->floor);
        if (work->jotai == 2) {
            work->state = 5;
        }
        break;
    case 5:
        if (sys_padTrig[0] & 0x20) {
            func_00542000(work->floor);
            func_0053BF50(0);
            if ((s8)work->unk2B == 1) {
                work->state = 6;
            } else {
                work->state = 7;
            }
            break;
        }
        pos = &((B3dCameraParam *)B3D_GetCamera(0x13))->matrix->pos;

        /* scroll */
        if (sys_pad[0] & 0x1000) {
            if (pos->y < 100.0f) {
                pos->z -= 30.0f;
            } else if (pos->y < 200.0f) {
                pos->z -= 20.0f;
            } else {
                pos->z -= 10.0f;
            }
            if (pos->z < work->zMin) {
                pos->z = work->zMin;
            }
        } else if (sys_pad[0] & 0x4000) {
            if (pos->y < 100.0f) {
                pos->z += 30.0f;
            } else if (pos->y < 200.0f) {
                pos->z += 20.0f;
            } else {
                pos->z += 10.0f;
            }
            if (pos->z > work->zMax) {
                pos->z = work->zMax;
            }
        }
        if (sys_pad[0] & 0x8000) {
            if (pos->y < 100.0f) {
                pos->x -= 30.0f;
            } else if (pos->y < 200.0f) {
                pos->x -= 20.0f;
            } else {
                pos->x -= 10.0f;
            }
            if (pos->x < work->xMin) {
                pos->x = work->xMin;
            }
        } else if (sys_pad[0] & 0x2000) {
            if (pos->y < 100.0f) {
                pos->x += 30.0f;
            } else if (pos->y < 200.0f) {
                pos->x += 20.0f;
            } else {
                pos->x += 10.0f;
            }
            if (pos->x > work->xMax) {
                pos->x = work->xMax;
            }
        }

        /* zoom */
        if (sys_pad[0] & 8) {
            pos->y -= 5.0f;
            if (pos->y < D_00581C58[work->floor].yMin) {
                pos->y = D_00581C58[work->floor].yMin;
            } else {
                D_00584228.x -= 0.1;
                D_00584228.z -= 0.1;
            }
            if (pos->y == D_00581C58[work->floor].yMin) {
                work->xMin = D_00581C58[work->floor].xMin;
                work->xMax = D_00581C58[work->floor].xMax;
                work->zMin = D_00581C58[work->floor].zMin;
                work->zMax = D_00581C58[work->floor].zMax;
            } else {
                rate = (pos->y - D_00581C58[work->floor].yMin) /
                       (D_00581C58[work->floor].yMax - D_00581C58[work->floor].yMin) * 100.0f;
                work->xMin = D_00581C58[work->floor].xMin +
                             (D_00581C58[work->floor].xNear - D_00581C58[work->floor].xMin) * rate / 100.0f;
                work->xMax = D_00581C58[work->floor].xMax -
                             (D_00581C58[work->floor].xMax - D_00581C58[work->floor].xNear) * rate / 100.0f;
                work->zMin = D_00581C58[work->floor].zMin +
                             (D_00581C58[work->floor].zNear - D_00581C58[work->floor].zMin) * rate / 100.0f;
                work->zMax = D_00581C58[work->floor].zMax -
                             (D_00581C58[work->floor].zMax - D_00581C58[work->floor].zNear) * rate / 100.0f;
            }
            if (pos->x < work->xMin) {
                pos->x = work->xMin;
            } else if (pos->x > work->xMax) {
                pos->x = work->xMax;
            }
            if (pos->z < work->zMin) {
                pos->z = work->zMin;
            } else if (pos->z > work->zMax) {
                pos->z = work->zMax;
            }
        } else if (sys_pad[0] & 4) {
            pos->y += 5.0f;
            if (pos->y > D_00581C58[work->floor].yMax) {
                pos->y = D_00581C58[work->floor].yMax;
            } else {
                D_00584228.x += 0.1;
                D_00584228.z += 0.1;
            }
            if (pos->y == D_00581C58[work->floor].yMax) {
                work->xMin = D_00581C58[work->floor].xNear;
                work->xMax = D_00581C58[work->floor].xNear;
                work->zMin = D_00581C58[work->floor].zNear;
                work->zMax = D_00581C58[work->floor].zNear;
            } else {
                rate = (pos->y - D_00581C58[work->floor].yMin) /
                       (D_00581C58[work->floor].yMax - D_00581C58[work->floor].yMin) * 100.0f;
                work->xMin = D_00581C58[work->floor].xMin +
                             (D_00581C58[work->floor].xNear - D_00581C58[work->floor].xMin) * rate / 100.0f;
                work->xMax = D_00581C58[work->floor].xMax -
                             (D_00581C58[work->floor].xMax - D_00581C58[work->floor].xNear) * rate / 100.0f;
                work->zMin = D_00581C58[work->floor].zMin +
                             (D_00581C58[work->floor].zNear - D_00581C58[work->floor].zMin) * rate / 100.0f;
                work->zMax = D_00581C58[work->floor].zMax -
                             (D_00581C58[work->floor].zMax - D_00581C58[work->floor].zNear) * rate / 100.0f;
            }
            if (pos->x < work->xMin) {
                pos->x = work->xMin;
            } else if (pos->x > work->xMax) {
                pos->x = work->xMax;
            }
            if (pos->z < work->zMin) {
                pos->z = work->zMin;
            } else if (pos->z > work->zMax) {
                pos->z = work->zMax;
            }
        }

        for (i = 0; i < D_00582238[work->floor].countX; i++) {
            model = B3D_GetModel(i + 0x50);
            model->matrix->right = D_0057FE20;
            model->matrix->up = D_0057FE30;
            model->matrix->at = D_0057FE40;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearX, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidX, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarX, 0);
            }
        }
        for (i = 0; i < D_00582238[work->floor].countZ; i++) {
            model = B3D_GetModel(i + 0x7D);
            model->matrix->right = D_0057FE20;
            model->matrix->up = D_0057FE30;
            model->matrix->at = D_0057FE40;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearZ, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidZ, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarZ, 0);
            }
        }

        for (i = 0; i < 36 && D_005801E8[work->floor][i] != -1; i++) {
            if (D_005801E8[work->floor][i] == work->mapNo) {
                player = FMAP_PlayerWorkGet();
                model = B3D_GetModel(0x9C);
                sceVu0UnitMatrix((f32 (*)[4])model->matrix);
                if (player->rot[1] > 0.0f) {
                    angle = player->rot[1] - 3.14;
                } else {
                    angle = player->rot[1] + 3.14;
                }
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, angle);
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                pos = &model->matrix->pos;
                pos->x = player->pos[0];
                pos->y = 0.0f;
                pos->z = player->pos[2];
                func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[i].unk14, D_0061EDC8[i].unk8, D_0061EDC8[i].unkC,
                              D_0061EDC8[i].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                pos->x += D_0061EDC8[i].unk0;
                pos->z += D_0061EDC8[i].unk4;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00584228, 0);
                break;
            }
        }
        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0xA5);
            if (model->unkE & 1) {
                model->matrix->right = D_0057FE20;
                model->matrix->up = D_0057FE30;
                model->matrix->at = D_0057FE40;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00584228, 0);
            }
        }
        for (i = 0; i < 3; i++) {
            model = B3D_GetModel(i + 0xA0);
            if (model->unkE & 1) {
                model->matrix->right = D_0057FE20;
                model->matrix->up = D_0057FE30;
                model->matrix->at = D_0057FE40;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00584228, 0);
            }
        }
        model = B3D_GetModel(0x9D);
        model->matrix->right = D_0057FE20;
        model->matrix->up = D_0057FE30;
        model->matrix->at = D_0057FE40;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00584228, 0);

        /* scrolling background */
        pos = &B3D_GetModel(0x4E)->matrix->pos;
        pos->z -= 10.0f;
        if (pos->z <= -1400.0f) {
            pos->z = 5000.0f;
        }
        pos = &B3D_GetModel(0x4F)->matrix->pos;
        pos->z -= 4.0f;
        if (pos->z <= -1400.0f) {
            pos->z = 5000.0f;
        }
        func_00542000(work->floor);
        break;
    case 6:
        func_00542000(work->floor);
        work->readId = _DISC_RegistReadFile(work->unk8, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 7;
        }
        break;
    case 7:
        func_00542000(work->floor);
        if (func_0053C118() == 1) {
            if ((s8)work->unk2B == 1) {
                func_00542A88(work->floor);
                work->state = 8;
            } else {
                work->jotai = 4;
                work->state = 9;
            }
        }
        break;
    case 8:
        if (DISC_ReadEndChk(work->readId) == 1) {
            work->floor = work->unk28;
            fifo = FIFO_GetHandle(DISC_GetFifoId(work->unk8));
            FIFO_LockMemory(fifo);
            func_005420D8(FIFO_GetAddress(fifo), work->floor, work->mapNo);
            FIFO_UnLockMemory(fifo);
            FIFO_OpenMemory(fifo);
            work->jotai = 4;
            work->state = 9;
        }
        break;
    case 9:
        func_00542000(work->floor);
        break;
    }
}

/* from ovl/fmap/work/port/func_00540A80.c */
/* Task of the small dungeon map window: places the floor, player, entrance and object markers, then follows the player. */
void func_00540A80(Task *task)
{
    B3dV3d objScale = D_0058EFA8;
    B3dV3d scale = D_0058EFB8;
    f32 rotX;
    f32 rotY;
    f32 rotZ;
    f32 entX;
    f32 entY;
    f32 entZ;
    SmallDGMapWork *work;
    FmapPlayerWork *player;
    B3dModel *model;
    B3dRwMatrix *matrix;
    B3dCameraParam *camera;
    B3dV3d *pos;
    B3dV3d *src;
    f32 angle;
    f32 dir;
    s32 handle;
    s32 i;
    s32 n;

    work = (SmallDGMapWork *)task->state;
    switch (work->state) {
    case 0:
        work->texture = B3D_MakeSubRaster(0x147, 0x127, 0xA1, 0x81, 0xAF);
        player = FMAP_PlayerWorkGet();
        for (i = 0; i < 36; i++) {
            if (D_005801E8[work->floor][i] == work->mapNo) {
                handle = i + 0xAC;
                model = B3D_GetModel(handle);
                model->unkE |= 1;
                B3D_ModelSetNodeZMask(handle, -1, 3);
                B3D_ModelSetNodeBlend(handle, -1, 3);
                B3D_ModelSetMaterialAlpha(0x50, handle, -1);
                B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_0061EDC8[i].unk8, D_0061EDC8[i].unkC,
                                        D_0061EDC8[i].unk10, D_0061EDC8[i].unk14);

                model = B3D_GetModel(0x9C);
                model->unkE |= 1;
                sceVu0UnitMatrix((f32 (*)[4])model->matrix);
                if (player->rot[1] > 0.0f) {
                    angle = player->rot[1] - 3.14;
                } else {
                    angle = player->rot[1] + 3.14;
                }
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, angle);
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                pos = &model->matrix->pos;
                pos->x = player->pos[0];
                pos->y = 0.0f;
                pos->z = player->pos[2];
                func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[i].unk14, D_0061EDC8[i].unk8, D_0061EDC8[i].unkC,
                              D_0061EDC8[i].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);

                model = B3D_GetModel(0x9D);
                model->unkE |= 1;
                if (D_0061F12C == 0x305C || D_0061F12C == 0x305E) {
                    if (work->mapNo == D_00583440[work->floor].door[0].mapNo) {
                        entY = 0.0f;
                        entX = D_00583E88[work->floor][0];
                        entZ = D_00583E88[work->floor][1];
                    } else {
                        entY = 0.0f;
                        entX = D_00583E88[work->floor][0];
                        entZ = D_00583E88[work->floor][1];
                    }
                } else {
                    FMAP_GetPlayerIriguchiPosition(D_0061F12C, &entX, &entY, &entZ);
                }
                pos = &model->matrix->pos;
                pos->x = entX;
                pos->y = 0.0f;
                pos->z = entZ;
                func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[i].unk14, D_0061EDC8[i].unk8, D_0061EDC8[i].unkC,
                              D_0061EDC8[i].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
                work->marker = i;
                break;
            }
        }

        if (work->mapNo == 0x1E0) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xAD, 0xA7, 0xA9);
            } else if (player->pos[1] <= 49.0423) {
                func_00542CA8(0xA7, 0xAD, 0xA9);
            } else {
                func_00542CA8(0xA9, 0xAD, 0xA7);
            }
        } else if (work->mapNo == 0x1E1) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xB0, 0xAA, -1);
            } else {
                func_00542CA8(0xAA, 0xB0, -1);
            }
        } else if (work->mapNo == 0x1E2) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xB1, 0xAB, -1);
            } else {
                func_00542CA8(0xAB, 0xB1, -1);
            }
        } else if (work->mapNo == 0x1E3) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xA7, 0xB2, -1);
            } else {
                func_00542CA8(0xB2, 0xA7, -1);
            }
        } else if (work->mapNo == 0x1E4) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xA8, 0xB3, -1);
            } else {
                func_00542CA8(0xB3, 0xA8, -1);
            }
        } else if (work->mapNo == 0x1E5) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xA9, 0xB4, -1);
            } else {
                func_00542CA8(0xB4, 0xA9, -1);
            }
        } else if (work->mapNo == 0x1E6) {
            if (player->pos[1] <= -15.3945) {
                func_00542CA8(0xAE, 0xA8, -1);
            } else {
                func_00542CA8(0xA8, 0xAE, -1);
            }
        } else if (work->mapNo == 0x25F) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xAD, 0xA7, 0xA9);
            } else if (player->pos[1] <= 49.0423) {
                func_00542CA8(0xA7, 0xAD, 0xA9);
            } else {
                func_00542CA8(0xA9, 0xAD, 0xA7);
            }
        } else if (work->mapNo == 0x260) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xB0, 0xAA, -1);
            } else {
                func_00542CA8(0xAA, 0xB0, -1);
            }
        } else if (work->mapNo == 0x261) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xB1, 0xAB, -1);
            } else {
                func_00542CA8(0xAB, 0xB1, -1);
            }
        } else if (work->mapNo == 0x262) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xA7, 0xB2, -1);
            } else {
                func_00542CA8(0xB2, 0xA7, -1);
            }
        } else if (work->mapNo == 0x263) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xA8, 0xB3, -1);
            } else {
                func_00542CA8(0xB3, 0xA8, -1);
            }
        } else if (work->mapNo == 0x264) {
            if (player->pos[1] <= 16.0179) {
                func_00542CA8(0xA9, 0xB4, -1);
            } else {
                func_00542CA8(0xB4, 0xA9, -1);
            }
        } else if (work->mapNo == 0x265) {
            if (player->pos[1] <= -15.3945) {
                func_00542CA8(0xAE, 0xA8, -1);
            } else {
                func_00542CA8(0xA8, 0xAE, -1);
            }
        }

        for (i = 0; i < 2; i++) {
            handle = i + 0x9E;
            B3D_GetModel(handle);
            B3D_ModelSetMaterialAlpha(0x80, handle, -1);
        }

        if (work->mapNo == D_005829F8[work->floor].door[0].mapNo) {
            model = B3D_GetModel(0x9E);
            model->unkE |= 1;
            B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_0061EDC8[work->marker].unk8, D_0061EDC8[work->marker].unkC,
                                    D_0061EDC8[work->marker].unk10, D_0061EDC8[work->marker].unk14);
        } else if (work->mapNo == D_005829F8[work->floor].door[1].mapNo) {
            model = B3D_GetModel(0x9F);
            model->unkE |= 1;
            B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_0061EDC8[work->marker].unk8, D_0061EDC8[work->marker].unkC,
                                    D_0061EDC8[work->marker].unk10, D_0061EDC8[work->marker].unk14);
        }

        if (work->mapNo == D_00583440[work->floor].door[0].mapNo) {
            model = B3D_GetModel(0xA5);
            model->unkE |= 1;
            dir = D_0061EDC8[work->marker].unkC;
            if (dir == -1.0f) {
                B3D_RotateObject(model->matrix, &D_0057FE10, &D_0057FDF0, 0.5f, 0);
            } else if (dir == -0.707107f) {
                B3D_RotateObject(model->matrix, &D_0057FE10, &D_0057FDF0, 0.25f, 0);
            } else if (dir == 0.707107f) {
                B3D_RotateObject(model->matrix, &D_0057FE10, &D_0057FDF0, -0.25f, 0);
            }
            pos = &model->matrix->pos;
            pos->x = D_00583E88[work->floor][0];
            pos->y = 0.0f;
            pos->z = D_00583E88[work->floor][1];
            func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[work->marker].unk14, D_0061EDC8[work->marker].unk8,
                          D_0061EDC8[work->marker].unkC, D_0061EDC8[work->marker].unk10);
            rotY = -rotY;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
            B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
        } else if (work->mapNo == D_00583440[work->floor].door[1].mapNo) {
            model = B3D_GetModel(0xA6);
            model->unkE |= 1;
            dir = D_0061EDC8[work->marker].unkC;
            if (dir == -1.0f) {
                B3D_RotateObject(model->matrix, &D_0057FE10, &D_0057FDF0, 0.5f, 0);
            } else if (dir == -0.707107f) {
                B3D_RotateObject(model->matrix, &D_0057FE10, &D_0057FDF0, 0.25f, 0);
            } else if (dir == 0.707107f) {
                B3D_RotateObject(model->matrix, &D_0057FE10, &D_0057FDF0, -0.25f, 0);
            }
            pos = &model->matrix->pos;
            pos->x = D_00583E88[work->floor][0];
            pos->y = 0.0f;
            pos->z = D_00583E88[work->floor][1];
            func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[work->marker].unk14, D_0061EDC8[work->marker].unk8,
                          D_0061EDC8[work->marker].unkC, D_0061EDC8[work->marker].unk10);
            rotY = -rotY;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
            B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
        }

        n = 0;
        for (i = 0; D_00584000[i].mapNo != -1; i++) {
            if (work->mapNo == D_00584000[i].mapNo) {
                model = B3D_GetModel(n + 0xA0);
                model->unkE |= 1;
                model->matrix->right = D_0057FE20;
                model->matrix->up = D_0057FE30;
                model->matrix->at = D_0057FE40;
                pos = &model->matrix->pos;
                pos->x = D_00584000[i].x;
                pos->y = 0.0f;
                pos->z = D_00584000[i].z;
                func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[work->marker].unk14, D_0061EDC8[work->marker].unk8,
                              D_0061EDC8[work->marker].unkC, D_0061EDC8[work->marker].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                model->matrix->right = D_0057FE20;
                model->matrix->up = D_0057FE30;
                model->matrix->at = D_0057FE40;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &objScale, 0);
                n++;
            }
        }

        src = &B3D_GetModel(0x9C)->matrix->pos;
        camera = B3D_GetCamera(0x13);
        camera->texture = work->texture;
        camera->flags = 3;
        pos = &camera->matrix->pos;
        pos->x = src->x;
        pos->y = 100.0f;
        pos->z = src->z;
        camera->viewWindow.x = 2.28426f;
        camera->viewWindow.y = 1.95569f;
        func_0053B8B8(0x6B9, 0x13, 0x147, 0x127, 0xA1, 0x81);
        model = B3D_GetModel(0x9B);
        model->unkE |= 1;
        B3D_ModelSetNodeBlend(0x9B, -1, 3);
        B3D_ModelSetMaterialAlpha(0x20, 0x9B, -1);
        D_0061EDBC = NULL;
        work->state = 1;
        break;

    case 1:
        player = FMAP_PlayerWorkGet();
        model = B3D_GetModel(0x9C);
        sceVu0UnitMatrix((f32 (*)[4])model->matrix);
        if (player->rot[1] > 0.0f) {
            angle = player->rot[1] - 3.14;
        } else {
            angle = player->rot[1] + 3.14;
        }
        sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, angle);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
        pos = &model->matrix->pos;
        pos->x = player->pos[0];
        pos->y = 0.0f;
        pos->z = player->pos[2];
        func_0053B9E0(&rotX, &rotY, &rotZ, D_0061EDC8[work->marker].unk14, D_0061EDC8[work->marker].unk8,
                      D_0061EDC8[work->marker].unkC, D_0061EDC8[work->marker].unk10);
        rotY = -rotY;
        sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
        B3D_MatrixUpdate((B3dMatrix *)model->matrix);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);

        src = &B3D_GetModel(0x9C)->matrix->pos;
        matrix = (B3dRwMatrix *)((B3dCameraParam *)B3D_GetCamera(0x13))->matrix;
        matrix->pos.x = src->x;
        matrix->pos.z = src->z;

        if (work->mapNo == 0x1E0) {
            if (player->pos[1] > 49.0423) {
                func_00542D78(0xA9, 0xA7);
            } else if (player->pos[1] > 16.0179) {
                if (!(B3D_GetModel(0xAD)->unkE & 1)) {
                    func_00542D78(0xA7, 0xA9);
                } else {
                    func_00542D78(0xA7, 0xAD);
                }
            }
        } else if (work->mapNo == 0x1E1) {
            if (player->pos[1] <= 16.0179) {
                func_00542D78(0xB0, 0xAA);
            } else {
                func_00542D78(0xAA, 0xB0);
            }
        } else if (work->mapNo == 0x1E4) {
            if (player->pos[1] <= 16.0179) {
                func_00542D78(0xA8, 0xB3);
            } else {
                func_00542D78(0xB3, 0xA8);
            }
        } else if (work->mapNo == 0x1E5) {
            if (player->pos[1] <= 16.0179) {
                func_00542D78(0xA9, 0xB4);
            } else {
                func_00542D78(0xB4, 0xA9);
            }
        } else if (work->mapNo == 0x1E6) {
            if (player->pos[1] <= -15.3945) {
                func_00542D78(0xAE, 0xA8);
            } else {
                func_00542D78(0xA8, 0xAE);
            }
        } else if (work->mapNo == 0x25F) {
            if (player->pos[1] > 49.0423) {
                func_00542D78(0xA9, 0xA7);
            } else if (player->pos[1] > 16.0179) {
                if (!(B3D_GetModel(0xAD)->unkE & 1)) {
                    func_00542D78(0xA7, 0xA9);
                } else {
                    func_00542D78(0xA7, 0xAD);
                }
            }
        } else if (work->mapNo == 0x260) {
            if (player->pos[1] <= 16.0179) {
                func_00542D78(0xB0, 0xAA);
            } else {
                func_00542D78(0xAA, 0xB0);
            }
        } else if (work->mapNo == 0x263) {
            if (player->pos[1] <= 16.0179) {
                func_00542D78(0xA8, 0xB3);
            } else {
                func_00542D78(0xB3, 0xA8);
            }
        } else if (work->mapNo == 0x264) {
            if (player->pos[1] <= 16.0179) {
                func_00542D78(0xA9, 0xB4);
            } else {
                func_00542D78(0xB4, 0xA9);
            }
        } else if (work->mapNo == 0x265) {
            if (player->pos[1] <= -15.3945) {
                func_00542D78(0xAE, 0xA8);
            } else {
                func_00542D78(0xA8, 0xAE);
            }
        }
        break;

    case 2:
        break;
    }
}

/* from ovl/fmap/work/port/func_00541FA0.c */
/* Returns the dungeon floor whose model list contains map id, or -1. */
s16 func_00541FA0(s16 mapId)
{
    s32 floor;
    s32 i;

    for (floor = 0; floor < 47; floor++) {
        for (i = 0; i < 36; i++) {
            if (D_005801E8[floor][i] == mapId) {
                return floor;
            }
        }
    }
    return -1;
}

/* from ovl/fmap/work/port/func_00542000.c */
/* Prints the dungeon floor's name centred at the bottom of the map screen. */
void func_00542000(s16 floor)
{
    s32 oldCamera;
    char *name;

    oldCamera = FSF_ChangeCamera(21);
    FSF_SetFont(1);
    FSF_SetDispArea(0, 0, 512, 448, 0);
    FSF_SetPriority(200);
    FSF_SetFontColor(255, 255, 255, 255);
    name = D_00582470[floor];
    FSF_MoveFocus(1, 130 - strlen(name) / 2 * 8, 409.0f);
    FSF_Print(name);
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/fmap/work/port/func_005420D8.c */
/* Sets up the dungeon map display for a given floor index: scene spaces, map cameras 0x13-0x16, markers and models. */
void func_005420D8(f32 *src, s16 floor, s16 mapNo)
{
    B3dV3d planeScale = { 1585.0f, 1.0f, 1460.0f };
    B3dV3d lineXScale = { 0.5f, 1.0f, 5.0f };
    B3dV3d lineZScale = { 5.0f, 1.0f, 0.5f };
    B3dV3d frameScale = { 1750.0f, 1.0f, 1435.0f };
    B3dV3d baseScale = D_0058EE78;
    u8 *data;
    B3dCameraParam *camera;
    B3dModel *model;
    B3dV3d *pos;
    s32 i;

    D_0061F12C = *(s16 *)0x01FFF874;
    src++;
    B3D_MakeSceneSpace(&D_0057FDC0, &D_0057FDD0, 4);
    B3D_MakeSceneSpace(&D_0057FDC0, &D_0057FDD0, 6);
    B3D_MakeSceneSpace(&D_0057FDC0, &D_0057FDD0, 5);

    B3D_CreateCamera(0x13);
    camera = B3D_GetCamera(0x13);
    camera->texture = -1;
    camera->animHn = -1;
    camera->world = 4;
    pos = &camera->matrix->pos;
    pos->x = 0.0f;
    pos->y = 80.0f;
    pos->z = 0.0f;
    camera->nearPlane = 1.0f;
    camera->farPlane = 2000.0f;
    camera->viewWindow.x = 1.0f;
    camera->viewWindow.y = 1.0f;
    camera->viewOffset.x = 0.0f;
    camera->viewOffset.y = 0.0f;
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FDE0, 0.25f, 0);
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FE00, 0.5f, 0);

    for (i = 0; i < 2; i++) {
        B3D_CreateCamera(i + 0x14);
        camera = B3D_GetCamera(i + 0x14);
        camera->world = 5;
        camera->texture = -1;
        pos = &camera->matrix->pos;
        pos->x = 3600.0f;
        pos->y = 80.0f;
        pos->z = 2207.0f;
        camera->nearPlane = 1.0f;
        camera->farPlane = 2000.0f;
        camera->viewWindow.x = 53.6486f;
        camera->viewWindow.y = 43.5493f;
        camera->viewOffset.x = 0.0f;
        camera->viewOffset.y = 0.0f;
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FDE0, 0.25f, 0);
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0057FE10, &D_0057FE00, 0.5f, 0);
    }
    ((B3dCameraParam *)B3D_GetCamera(0x15))->world = 6;

    B3D_CreateCamera(0x16);
    camera = B3D_GetCamera(0x16);
    camera->flags |= 2;
    camera->world = -1;
    camera->texture = -1;
    camera->nearPlane = 1.0f;
    camera->farPlane = 2000.0f;
    camera->viewWindow.x = 1.0f;
    camera->viewWindow.y = 1.0f;
    camera->viewOffset.x = 0.0f;
    camera->viewOffset.y = 0.0f;

    for (i = 0; i < 36 && D_005801E8[floor][i] != -1; i++) {
        D_0061EDC8[i].unk0 = *src++;
        D_0061EDC8[i].unk4 = *src++;
        D_0061EDC8[i].unk8 = *src++;
        D_0061EDC8[i].unkC = *src++;
        D_0061EDC8[i].unk10 = *src++;
        D_0061EDC8[i].unk14 = *src++;
    }
    data = (u8 *)src;

    for (i = 0; i < 36 && D_005801E8[floor][i] != -1; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 20)), -1, i + 0xAC);
        model = B3D_GetModel(i + 0xAC);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    for (i = 0; i < 5; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 15)), -1, i + 0xA7);
        model = B3D_GetModel(i + 0xA7);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 0), -1, 0x9C);
    B3D_GetModel(0x9C)->unk8 = 4;
    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 1), -1, 0x9D);
    B3D_GetModel(0x9D)->unk8 = 4;

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, 2), -1, 0x4A);
    model = B3D_GetModel(0x4A);
    model->unk8 = 6;
    pos = &model->matrix->pos;
    pos->x = 3603.0f;
    pos->y = 5.0f;
    pos->z = 2202.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    for (i = 1; i < 4; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 2)), -1, i + 0x4A);
        model = B3D_GetModel(i + 0x4A);
        model->unk8 = 6;
        pos = &model->matrix->pos;
        pos->x = 3603.0f;
        pos->y = 6.0f;
        pos->z = 2190.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    }
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(data, (u8)(i + 6)), -1, i + 0x4E);
        model = B3D_GetModel(i + 0x4E);
        model->unk8 = 5;
        pos = &model->matrix->pos;
        pos->x = 3610.0f;
        pos->y = 0.0f;
        pos->z = 5000.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &frameScale, 0);
    }

    data = func_0053B9C0(src, 8);
    for (i = 0; i < D_00582238[floor].countX; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x50);
        model = B3D_GetModel(i + 0x50);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_00582238[floor].x0 + (f32)(i * 200);
        pos->y = 0.0f;
        pos->z = 0.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineXScale, 0);
    }
    data = func_0053B9C0(src, 9);
    for (i = 0; i < D_00582238[floor].countZ; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x7D);
        model = B3D_GetModel(i + 0x7D);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = D_00582238[floor].z0 + (f32)(i * 200);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineZScale, 0);
    }

    B3D_SetModel((B3dChunkHeader *)func_0053B9C0(src, 10), -1, 0x9B);
    model = B3D_GetModel(0x9B);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &baseScale, 0);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_0053B9C0(src, (u8)(i + 11)), -1, i + 0x9E);
        B3D_GetModel(i + 0x9E)->unk8 = 4;
    }
    data = func_0053B9C0(src, 14);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA5);
        B3D_GetModel(i + 0xA5)->unk8 = 4;
    }
    data = func_0053B9C0(src, 13);
    for (i = 0; i < 3; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA0);
        B3D_GetModel(i + 0xA0)->unk8 = 4;
    }
    D_0057FDB8 = 1;
}

/* from ovl/fmap/work/port/func_00542A88.c */
/* Frees the scenes, cameras and models of the dungeon map of one floor. */
void func_00542A88(s16 floor)
{
    s32 i;

    i = 0;
    B3D_DelScene(4);
    B3D_DelScene(6);
    B3D_DelScene(5);
    B3D_DelCamera(0x13);
    B3D_DelCamera(0x15);
    B3D_DelCamera(0x14);
    B3D_DelCamera(0x16);
    for (; i < 36 && D_005801E8[floor][i] != -1; i++) {
        B3D_DelModel(i + 0xAC);
    }
    for (i = 0; i < 5; i++) {
        B3D_DelModel(i + 0xA7);
    }
    B3D_DelModel(0x9C);
    B3D_DelModel(0x9D);
    for (i = 0; i < 4; i++) {
        B3D_DelModel(i + 0x4A);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x4E);
    }
    for (i = 0; i < (D_00582238 + floor)->countX; i++) {
        B3D_DelModel(i + 0x50);
    }
    for (i = 0; i < (D_00582238 + floor)->countZ; i++) {
        B3D_DelModel(i + 0x7D);
    }
    B3D_DelModel(0x9B);
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0x9E);
    }
    for (i = 0; i < 2; i++) {
        B3D_DelModel(i + 0xA5);
    }
    for (i = 0; i < 3; i++) {
        B3D_DelModel(i + 0xA0);
    }
}

/* from ovl/fmap/work/port/func_00542CA8.c */
/* Shows one dungeon map model half transparent on top and hides up to two others. */
void func_00542CA8(s32 near, s32 mid, s32 far)
{
    B3dModel *model;

    model = B3D_GetModel(near);
    model->unkE |= 1;
    B3D_ModelSetNodeZMask(near, -1, 3);
    B3D_ModelSetNodeBlend(near, -1, 3);
    B3D_ModelSetMaterialAlpha(0x50, near, -1);
    if (mid != -1) {
        model = B3D_GetModel(mid);
        model->unkE &= ~1;
    }
    if (far != -1) {
        model = B3D_GetModel(far);
        model->unkE &= ~1;
    }
    D_0061EDC0 = near;
}

/* from ovl/fmap/work/port/func_00542D78.c */
/* Starts (or reverses) the cross fade between two dungeon map models. */
void func_00542D78(s32 from, s32 to)
{
    BmapDgFadeWork *work;
    B3dModel *model;
    s16 alpha;

    if (D_0061EDC0 == from) {
        return;
    }
    if (D_0061EDBC == NULL) {
        D_0061EDBC = SYS_RgstTask(func_00542F50, sizeof(BmapDgFadeWork), 0xFF);
        work = (BmapDgFadeWork *)D_0061EDBC->state;
        work->toModel = to;
        work->fromModel = from;
        work->fromAlpha = 0;
        work->toAlpha = 0x50;
        model = B3D_GetModel(from);
        model->unkE |= 1;
        B3D_ModelSetNodeZMask(work->fromModel, -1, 3);
        B3D_ModelSetNodeBlend(work->fromModel, -1, 3);
        B3D_ModelSetMaterialAlpha(0, work->fromModel, -1);
        model = B3D_GetModel(work->toModel);
        model->unkE |= 1;
        B3D_ModelSetNodeZMask(work->toModel, -1, 3);
        B3D_ModelSetNodeBlend(work->toModel, -1, 3);
        B3D_ModelSetMaterialAlpha(0x50, work->toModel, -1);
    } else {
        work = (BmapDgFadeWork *)D_0061EDBC->state;
        alpha = work->fromAlpha;
        work->toModel = to;
        work->fromModel = from;
        work->fromAlpha = work->toAlpha;
        work->toAlpha = alpha;
        model = B3D_GetModel(from);
        model->unkE |= 1;
        B3D_ModelSetNodeZMask(work->fromModel, -1, 3);
        B3D_ModelSetNodeBlend(work->fromModel, -1, 3);
        B3D_ModelSetMaterialAlpha(work->fromAlpha, work->fromModel, -1);
        model = B3D_GetModel(work->toModel);
        model->unkE |= 1;
        B3D_ModelSetNodeZMask(work->toModel, -1, 3);
        B3D_ModelSetNodeBlend(work->toModel, -1, 3);
        B3D_ModelSetMaterialAlpha(work->toAlpha, work->toModel, -1);
    }
    D_0061EDC0 = from;
}

/* from ovl/fmap/work/port/func_00542F50.c */
/* Task: fades one dungeon map model in and the other out, then hides the old one. */
void func_00542F50(Task *task)
{
    BmapDgFadeWork *work = (BmapDgFadeWork *)task->state;
    B3dModel *model;

    work->fromAlpha += 10;
    work->toAlpha -= 10;
    if (work->fromAlpha >= 0x50) {
        work->fromAlpha = 0x50;
        B3D_ModelSetMaterialAlpha(work->fromAlpha, work->fromModel, -1);
        model = B3D_GetModel(work->toModel);
        model->unkE &= ~1;
        SYS_DelTask(D_0061EDBC);
        D_0061EDBC = NULL;
    } else {
        B3D_ModelSetMaterialAlpha(work->fromAlpha, work->fromModel, -1);
        B3D_ModelSetMaterialAlpha(work->toAlpha, work->toModel, -1);
    }
}

/* from ovl/fmap/work/port/MapNaibu_AcidJikko.c */
/* Acid floor: every party member with flag bit 0 loses a twentieth of its MS's maximum value (never below 1); returns how many were hit. */
s32 MapNaibu_AcidJikko(void)
{
    s32 count = 0;
    s32 i;
    u16 *hp;
    s16 maxHp;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF && (GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk8 & 1)) {
            maxHp = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk16[0];
            hp = &GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk4;
            *hp -= maxHp / 20;
            if ((s16)*hp <= 0) {
                *hp = 1;
            }
            count++;
        }
    }
    return count;
}

/* from ovl/fmap/work/port/BIT_ADDSUM.c */
/* Scrambles size bytes of src with key into work (key, data, 16-bit sum) and packs that into 255-byte blocks with a sum byte each. */
s32 BIT_ADDSUM(u16 *src, u8 *work, u8 *dst, s32 size, u16 key)
{
    s32 i;
    s32 j;
    s32 sum;
    s32 total;
    s32 blocks;
    s32 len;
    u16 offset;
    u16 *in;
    u16 *wp;
    u8 *bp;

    /* word count first, later the payload size (key + data + sum, word aligned) */
    total = size / 2;
    total += size & 1;
    in = src;
    offset = 0;
    *(u16 *)work = key;
    wp = (u16 *)(work + 2);
    for (i = 0; i < total; i++) {
        *wp++ = *in++ ^ (key + offset);
        offset += 2;
    }
    bp = work + 2;
    sum = 0;
    for (i = 0; i < size; i++) {
        sum += *bp++;
    }
    total = size & 1;
    total = (total == 0) ? size + 4 : size + 5;
    *wp = sum;
    if (total % 255 == 0) {
        blocks = total / 255;
    } else {
        blocks = total / 255 + 1;
    }
    for (i = 0; i < blocks; i++) {
        if (total / ((i + 1) * 255) != 0) {
            len = 255;
        } else {
            len = total % 255;
        }
        bp = dst;
        for (j = 0; j < 255; j++) {
            if (j < len) {
                *dst = *work++;
            } else {
                *dst = 0;
            }
            dst++;
        }
        sum = 0;
        for (j = 0; j < 255; j++) {
            sum += *bp++;
        }
        *dst++ = sum;
    }
    return 1;
}

/* from ovl/fmap/work/port/BIT_CHKSUM.c */
/* Verifies the 255-byte blocks of src, unpacks them into work, checks the 16-bit sum and unscrambles size bytes into dst. */
s32 BIT_CHKSUM(u8 *src, u8 *work, u16 *dst, s32 size)
{
    s32 i;
    s32 j;
    s32 sum;
    s32 total;
    s32 packed;
    s32 offset;
    s32 ret;
    s32 words;
    u16 key;
    u16 *kp;
    u8 *bp;
    u8 *wp;

    /* size of the packed data: 256 bytes (255 + sum byte) per block of the size + 4 payload bytes */
    packed = (((size + 4) % 255 == 0) ? (size + 4) / 255 : (size + 4) / 255 + 1) * 256;
    total = ((size & 1) == 0) ? size + 4 : size + 5;
    bp = src;
    for (i = 0; i < packed / 256; i++) {
        sum = 0;
        for (j = 0; j < 255; j++) {
            sum += *bp++;
        }
        ret = -1; /* set before the test: the compiler reuses this -1 for the division below */
        if ((sum & 0xFF) != *bp++) {
            return ret;
        }
    }
    bp = src;
    wp = work;
    sum = 0;
    for (i = 0; i < packed / 256; i++) {
        for (j = 0; j < 255; j++) {
            *wp++ = *bp++;
            sum++;
            if (sum >= total) {
                break;
            }
        }
        bp++;
    }
    /* 16-bit sum over the scrambled data, stored after it (word aligned) */
    wp = work + 2;
    sum = 0;
    for (i = 0; i < size; i++) {
        sum += *wp++;
    }
    wp += size & 1;
    if ((sum & 0xFFFF) != *(u16 *)wp) {
        return -1;
    }
    kp = (u16 *)work;
    key = *kp++;
    words = size / 2;
    words += size & 1;
    offset = 0;
    for (i = 0; i < words; i++) {
        *dst++ = *kp++ ^ (key + offset);
        offset += 2;
    }
    return 1;
}

/* from ovl/fmap/work/port/SL_StartGameDataLoad.c */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_006202C8 = SYS_RgstTask(func_00546B10, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_006202C8->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_006202D8 = 0;
    D_006202DC = 0;
    D_00620F88 = 0;
    SYS_SetValResetKyokaFlag(0);
}

/* from ovl/fmap/work/port/SL_GetGameDataLoadStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataLoadStat(void)
{
    return ((SlLoadWork *)D_006202C8->state)->stat;
}

/* from ovl/fmap/work/port/SL_GameDataLoadPadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataLoadPadOn(void)
{
    ((ItemSortWinWork *)D_006202C8->state)->closing = 1;
}

/* from ovl/fmap/work/port/SL_EndGameDataLoad.c */
/* Deletes the game-data load task and allows soft reset again. */
void SL_EndGameDataLoad(void)
{
    SYS_DelTask(D_006202C8);
    D_006202C8 = NULL;
    SYS_SetValResetKyokaFlag(1);
}

/* from ovl/fmap/work/port/SL_StartSaveKakunin.c */
/* Registers the save confirmation task, forbids soft reset and stops the play-time counter. */
void SL_StartSaveKakunin(void)
{
    SlKakuninWork *work;

    D_006202C4 = SYS_RgstTask(func_00547470, sizeof(SlKakuninWork), 0xFF);
    work = (SlKakuninWork *)D_006202C4->state;
    work->unkC = 1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00620F88 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", SL_SaveKakuninPadOn);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", SL_GetSaveKakuninStat);

/* from ovl/fmap/work/port/SL_EndSaveKakunin.c */
/* Unlinks the save confirmation's 2D primitives, deletes its task and restarts the play-time counter. */
void SL_EndSaveKakunin(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6BF);
        B3D_UnLink2DDrawPrim(i + 0x6C1);
        B3D_UnLink2DDrawPrim(i + 0x6C3);
    }
    B3D_UnLink2DDrawPrim(0x6C5);
    SYS_DelTask(D_006202C4);
    D_006202C4 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/fmap/work/port/SL_StartGameDataSave.c */
/* Starts the save-game screen task and stops the play-time counter while it runs. */
void SL_StartGameDataSave(s16 arg0, s16 arg1)
{
    SlSaveWork *work;
    Task *task;

    task = SYS_RgstTask(func_00547AC8, sizeof(SlSaveWork), 0xFF);
    work = (SlSaveWork *)task->state;
    D_006202C8 = task;
    work->unk22 = arg1;
    work->unk20 = arg0;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->unk0 = 0;
    D_006202D8 = 0;
    D_006202DC = 0;
    D_00620F88 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

/* from ovl/fmap/work/port/SL_GetGameDataSaveStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataSaveStat(void)
{
    return ((SlLoadWork *)D_006202C8->state)->stat;
}

/* from ovl/fmap/work/port/SL_GameDataSavePadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataSavePadOn(void)
{
    ((ItemSortWinWork *)D_006202C8->state)->closing = 1;
}

/* from ovl/fmap/work/port/SL_EndGameDataSave.c */
/* Deletes the save screen task and restarts the play-time counter. */
void SL_EndGameDataSave(void)
{
    SYS_DelTask(D_006202C8);
    D_006202C8 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/fmap/work/port/SL_SlotSosaDispOn.c */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00620F88 = 1;
}

/* from ovl/fmap/work/port/func_00543730.c */
/* Starts the black full-screen fade panel (prim 0x71C): fadeOut != 0 starts opaque and fades out, 0 fades in. */
void func_00543730(s8 fadeOut)
{
    Task *task;
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    task = SYS_RgstTask(func_00543840, sizeof(SlFadeWork), 0xFF);
    work = (SlFadeWork *)task->state;
    D_006202D4 = task;
    work->done = 0;
    prim = B3D_Get2DDrawPrim(0x71C);
    prim->unk8 = 0xF81;
    prim->unkC = 3;
    prim->unkD = 1;
    prim->unkE = 0xFF;
    prim->unkF = 3;
    prim->color.r = 0;
    prim->color.g = 0;
    prim->color.b = 0;
    prim->unk28 = -1;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x1C0;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = 0.0f;
    B3D_Link2DDrawPrim(0x71C);
    if (fadeOut == 0) {
        prim->color.a = 0;
        work->mode = 1;
        work->alpha = 0;
    } else {
        prim->color.a = 0xFF;
        work->alpha = 0xFF;
        work->mode = 0;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00543840);

/* from ovl/fmap/work/port/func_005438D8.c */
/* If the fade has finished, removes the fade panel and its task and returns 1; otherwise returns 0. */
s32 func_005438D8(void)
{
    if (((SlFadeWork *)D_006202D4->state)->done != 1) {
        return 0;
    }
    B3D_UnLink2DDrawPrim(0x71C);
    SYS_DelTask(D_006202D4);
    D_006202D4 = NULL;
    return 1;
}

/* from ovl/fmap/work/port/func_00543928.c */
/* Loads the save screen's three textures from file fileNo and sets up the background quad and the bar/line prims. */
void func_00543928(u16 fileNo)
{
    B3dRGBA colors[4] = { { 0xBE, 0xB7, 0xB1, 0xFF }, { 0x79, 0x6A, 0x5C, 0xFF }, { 0xBE, 0xB7, 0xB1, 0xFF }, { 0x79, 0x6A, 0x5C, 0xFF } };
    s32 handle;
    void *data;
    B3d2DDrawPrim *back;
    B3d2DDrawQuad *quad;
    s32 i;

    handle = FIFO_GetHandle(DISC_GetFifoId(fileNo));
    FIFO_LockMemory(handle);
    data = FIFO_GetAddress(handle);
    B3D_SetImageTexture(func_00546AF0(data, 0), 1, 0, -1, 0x40);
    B3D_SetImageTexture(func_00546AF0(data, 1), 1, 0, -1, 0x41);
    B3D_SetImageTexture(func_00546AF0(data, 2), 1, 0, -1, 0x42);
    FIFO_UnLockMemory(handle);
    FIFO_OpenMemory(handle);

    back = B3D_Get2DDrawPrim(0x6CA);
    quad = (B3d2DDrawQuad *)back;
    back->unk8 = 0x4F81;
    back->unkC = 3;
    back->unkD = 1;
    back->unkE = 0;
    back->unkF = 3;
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = colors[i].r;
        quad->colors[i].g = colors[i].g;
        quad->colors[i].b = colors[i].b;
        quad->colors[i].a = colors[i].a;
    }
    quad->u[0] = 0;
    quad->u[1] = 0x200;
    quad->u[2] = 0x200;
    quad->u[3] = 0;
    quad->v[0] = 0;
    quad->v[1] = 0;
    quad->v[2] = 0x1C0;
    quad->v[3] = 0x1C0;
    quad->x[0] = 0.0f;
    quad->x[1] = 512.0f;
    quad->x[2] = 512.0f;
    quad->x[3] = 0.0f;
    quad->y[0] = 0.0f;
    quad->y[1] = 0.0f;
    quad->y[2] = 448.0f;
    quad->y[3] = 448.0f;
    quad->z[0] = 0.0f;
    quad->z[1] = 0.0f;
    quad->z[2] = 0.0f;
    quad->z[3] = 0.0f;
    quad->unk98 = 0x40;
    B3D_Link2DDrawPrim(0x6CA);

    for (i = 0; i < 2; i++) {
        B3d2DDrawPrim *bar = B3D_Get2DDrawPrim(i + 0x6CB);

        bar->unk8 = 0xF81;
        bar->unkC = 3;
        bar->unkD = 1;
        bar->unkE = 1;
        bar->unkF = 3;
        bar->color.r = 5;
        bar->color.g = 5;
        bar->color.b = 5;
        bar->color.a = 0xFF;
        bar->unk28 = -1;
        bar->unk2A = 0;
        bar->unk2C = 0;
        bar->unk2E = 0x200;
        bar->unk30 = 0x45 - i * 0x20;
        bar->unk32 = 0;
        bar->unk34 = 0;
        bar->unk38 = 1.0f;
        bar->unk3C = 0;
        bar->x = 1.0f;
        bar->y = i * 0x19B;
        bar->unk48 = 0.0f;
        B3D_Link2DDrawPrim(i + 0x6CB);
    }

    for (i = 0; i < 2; i++) {
        B3d2DDrawPrim *line = B3D_Get2DDrawPrim(i + 0x6CD);

        line->unk8 = 0xF81;
        line->unkC = 3;
        line->unkD = 1;
        line->unkE = 2;
        line->unkF = 3;
        line->color.r = 0x5F;
        line->color.g = 0x32;
        line->color.b = 0x2B;
        line->color.a = 0xFF;
        line->unk28 = -1;
        line->unk2A = 0;
        line->unk2C = 0;
        line->unk2E = 0x200;
        line->unk30 = 2;
        line->unk32 = 0;
        line->unk34 = 0;
        line->unk38 = 1.0f;
        line->unk3C = 0;
        line->x = 0.0f;
        line->y = 0x3C + i * 0x172;
        line->unk48 = 0.0f;
        B3D_Link2DDrawPrim(i + 0x6CD);
    }
}

/* from ovl/fmap/work/port/func_00543CD8.c */
/* Removes the save screen background prims (0x6CA-0x6CE) and deletes its three textures. */
void func_00543CD8(void)
{
    s32 i;

    B3D_UnLink2DDrawPrim(0x6CA);
    for (i = 0; i < 2; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6CB);
    }
    for (i = 0; i < 2; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6CD);
    }
    B3D_DelTexture(0x40);
    B3D_DelTexture(0x41);
    B3D_DelTexture(0x42);
}

/* from ovl/fmap/work/port/func_00543D50.c */
/* Marks all 16 save file entries as unused (slot 0xFF). */
void func_00543D50(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_006205E0[i].slot = 0xFF;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00543D88);

/* from ovl/fmap/work/port/func_00543DC0.c */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_00543DC0(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_005846B8) {
    case 0:
        func_00543D50();
        func_00543D88();
        D_00620AF0 = 0;
        strcpy(D_00620AB0, "/BASLUS-21270G*");
        D_005846B8 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_00620AB0, 0x10, D_0061F180);
        if (ret > 0) {
            D_00620AF0 = ret;
            for (i = 0; i < D_00620AF0; i++) {
                strcpy(D_006205E0[i].path, "/");
                strcat(D_006205E0[i].path, D_0061F180[i].name);
                D_006205E0[i].year = D_0061F180[i].modified.year;
                D_006205E0[i].month = D_0061F180[i].modified.month;
                D_006205E0[i].day = D_0061F180[i].modified.day;
                D_006205E0[i].hour = D_0061F180[i].modified.hour;
                D_006205E0[i].min = D_0061F180[i].modified.min;
                D_006205E0[i].sec = D_0061F180[i].modified.sec;
                D_006205E0[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_0061F9C0 = 0;
            D_005846B8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_005846B8 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_005846B8 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_0061F980, D_006205E0[D_0061F9C0].path);
        strcat((char *)D_0061F980, "/*");
        slot = (D_0061F980[0x10] - '0') * 10 + (D_0061F980[0x11] - '0');
        D_005846B8 = 3;
        D_006205E0[D_0061F9C0].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_0061F980, 6, D_0061F580);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_0061F580[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00620300[D_0061F9C0].unk0 = 0xFF;
                D_0061F9C0++;
                if (D_0061F9C0 >= D_00620AF0) {
                    D_005846B8 = 0;
                    return 1;
                }
                D_005846B8 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_0061F580[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_0061F580[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_0061F580[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_0061F580[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_0061F580[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_0061F980, D_006205E0[D_0061F9C0].path);
                    strcat((char *)D_0061F980, "/");
                    strcat((char *)D_0061F980, "pad.bin");
                    D_005846B8 = 4;
                } else {
                    D_00620300[D_0061F9C0].unk0 = 0xFF;
                    D_0061F9C0++;
                    if (D_0061F9C0 >= D_00620AF0) {
                        D_005846B8 = 0;
                        return 1;
                    }
                    D_005846B8 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00620300[D_0061F9C0].unk0 = 0xFF;
            D_0061F9C0++;
            if (D_0061F9C0 >= D_00620AF0) {
                D_005846B8 = 0;
                return 1;
            }
            D_005846B8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005846B8 = 0;
            D_00620AF0 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_0061F980, (u8 *)&D_00620300[D_0061F9C0], sizeof(SlFileHead));
        if (ret == 1) {
            D_0061F9C0++;
            if (D_0061F9C0 >= D_00620AF0) {
                D_005846B8 = 0;
                return 1;
            }
            D_005846B8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00620300[D_0061F9C0].unk0 = 0xFF;
            D_0061F9C0++;
            if (D_0061F9C0 >= D_00620AF0) {
                D_005846B8 = 0;
                return 1;
            }
            D_005846B8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005846B8 = 0;
            D_00620AF0 = 0;
            return -1;
        }
        break;
    }
    return 0;
}

/* from ovl/fmap/work/port/func_00544308.c */
/* Sorts the save file entries and their headers by save slot number; unused slots become empty. */
void func_00544308(void)
{
    SlSaveFileEntry entries[16];
    SlFileHead headers[16];
    s32 i;
    s32 j;

    for (i = 0; i < 16; i++) {
        entries[i].slot = 0xFF;
        headers[i].unk0 = 0xFE;
    }
    /* i is the save slot here, j the directory index */
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (D_006205E0[j].slot == i) {
                entries[i] = D_006205E0[j];
                headers[i] = D_00620300[j];
            }
        }
    }
    for (i = 0; i < 16; i++) {
        D_006205E0[i] = entries[i];
        D_00620300[i] = headers[i];
    }
}

/* from ovl/fmap/work/port/func_00544640.c */
/* Registers the memory card slot selection task and sets up its work. */
void func_00544640(void)
{
    SlPortSelWork *work;

    D_006202CC = SYS_RgstTask(func_005446F0, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_006202CC->state;
    work->cursor = D_006202D8;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_006202DC;
}

/* from ovl/fmap/work/port/func_00544698.c */
/* When the memory card slot selection task is done, returns its result in *result, deletes the task and returns 1. */
s32 func_00544698(s32 *result)
{
    SlPortSelWork *work;

    work = (SlPortSelWork *)D_006202CC->state;
    if (work->done == 1) {
        *result = work->result;
        SYS_DelTask(D_006202CC);
        D_006202CC = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/func_005446F0.c */
/* Task of the memory card slot selection: two windows and a cursor quad, up/down moves, circle picks the port, cross cancels. */
void func_005446F0(Task *task)
{
    SlPortSelWork *work = (SlPortSelWork *)task->state;
    B3d2DQuadPrim *prim;
    s32 i;

    switch (work->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_00620AF8[i].unk0 = 3;
            D_00620AF8[i].unk4 = i * 5 + 0x6CF;
            D_00620AF8[i].unkC = i * 0x40 + 0x50;
            D_00620AF8[i].unk8 = 0x28;
            D_00620AF8[i].unk10 = 0xCE;
            D_00620AF8[i].unk14 = 0x28;
            D_00620AF8[i].unk18 = 0xFF;
            D_00620AF8[i].unk1C = 0xFF;
            D_00620AF8[i].unk20 = 1;
            D_00620AF8[i].unk38 = D_00620B78[i];
            D_00620AF8[i].unk3C = D_00620C08[i];
            func_684F10(&D_00620AF8[i]);
            func_6855B0(&D_00620AF8[i]);
        }
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6D9);
        prim->unk8 = 0x4F85;
        prim->unkD = 2;
        prim->unkE = 0xA;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = D_00584668[i].r;
            prim->colors[i].g = D_00584668[i].g;
            prim->colors[i].b = D_00584668[i].b;
            prim->colors[i].a = D_00584668[i].a;
        }
        prim->x[3] = prim->x[0] = 42.0f;
        prim->x[2] = prim->x[1] = 244.0f;
        prim->y[1] = prim->y[0] = work->cursor * 0x40 + 0x52;
        prim->y[3] = prim->y[2] = prim->y[0] + 36.0f;
        prim->q[0] = 0.0f;
        prim->q[1] = 0.0f;
        prim->q[2] = 0.0f;
        prim->q[3] = 0.0f;
        prim->unk98 = -1;
        B3D_Link2DDrawPrim(0x6D9);
        work->state = 1;
        break;
    case 1:
        if (sys_padRepeat[0] & 0x1000) {
            work->cursor--;
            if (work->cursor < 0) {
                if (sys_padTrig[0] & 0x1000) {
                    work->cursor = 1;
                    SNDDRV_StartSound(0xFC);
                } else {
                    work->cursor = 0;
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            work->cursor++;
            if (work->cursor >= 2) {
                if (sys_padTrig[0] & 0x4000) {
                    work->cursor = 0;
                    SNDDRV_StartSound(0xFC);
                } else {
                    work->cursor = 1;
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        }
        if (sys_padTrig[0] & 0x20) {
            work->result = -1;
            work->state = 2;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            D_006202D8 = work->cursor;
            D_006202DC = work->slot;
            MC_SetPort(D_006202D8);
            MC_SetSlot(D_006202DC);
            work->result = 1;
            work->state = 2;
            SNDDRV_StartSound(0xFD);
        }
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6D9);
        prim->y[1] = prim->y[0] = work->cursor * 0x40 + 0x52;
        prim->y[3] = prim->y[2] = prim->y[0] + 36.0f;
        FSF_SetFont(0);
        FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
        FSF_SetPriority(5);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_MoveFocus(1, 60.0f, 89.0f);
        FSF_Print("MEMORY CARD slot 1");
        FSF_MoveFocus(1, 60.0f, 153.0f);
        FSF_Print("MEMORY CARD slot 2");
        if ((s8)D_00620F88 == 1) {
            FSF_SetFont(1);
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
            FSF_SetPriority(5);
            FSF_SetFontColor(0xFF, 0xFF, 0, 0xFF);
            FSF_MoveFocus(1, 320.0f, 408.0f);
            FSF_Print("\x81\x9B button\x81\x46Save Done");
        }
        break;
    case 2:
        for (i = 0; i < 10; i++) {
            B3D_UnLink2DDrawPrim(i + 0x6CF);
        }
        B3D_UnLink2DDrawPrim(0x6D9);
        work->done = 1;
        work->state = 3;
        break;
    }
}

/* from ovl/fmap/work/port/func_00544BD8.c */
/* Starts the save-file list task and puts the cursor on the newest file (or, when saving, on the file last used). */
void func_00544BD8(s32 mode)
{
    SlFileListWork *work;
    s32 file;
    s32 i;

    D_006202D0 = SYS_RgstTask(func_005454D8, sizeof(SlFileListWork), 0xFF);
    work = (SlFileListWork *)D_006202D0->state;
    work->unk18 = 0xFF;
    work->state = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    work->result = -1;
    work->mode = mode;
    if (mode == 0) {
        file = func_00549460();
    } else {
        file = func_00549460();
        if ((s8)SL_LAST_SAVE->slot != -1) {
            for (i = 0; i < 16; i++) {
                if (D_006205E0[i].slot == (s8)SL_LAST_SAVE->slot) {
                    SlFileHead *head = &D_00620300[i];

                    if (SL_LAST_SAVE->unk2D2D == head->unk28
                        && SL_LAST_SAVE->unk2D2E == head->unk29
                        && SL_LAST_SAVE->unk2D2F == head->unk2A
                        && SL_LAST_SAVE->unk2D30 == head->unk2B
                        && SL_LAST_SAVE->unk2D31 == head->unk2C
                        && SL_LAST_SAVE->unk2D32 == head->unk2D) {
                        file = i;
                    }
                }
            }
        }
    }
    if (file >= 5) {
        work->top = file - 4;
        work->cursor = file - work->top;
        if (file + 1 < D_00620AF1) {
            work->top++;
            work->cursor--;
        }
    } else {
        work->top = 0;
        work->cursor = file;
        if (file == 4 && file + 1 < D_00620AF1) {
            work->top++;
            work->cursor--;
        }
    }
}

/* from ovl/fmap/work/port/func_00544D98.c */
/* Closes the save-file list: ends its five windows, unlinks its draw prims and deletes the task. */
void func_00544D98(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        func_6858E0(&D_00620C48[i]);
    }
    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6F3);
    }
    for (i = 0; i < 20; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6F8);
    }
    B3D_UnLink2DDrawPrim(0x70C);
    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(i + 0x70D);
    }
    for (i = 0; i < 10; i++) {
        B3D_UnLink2DDrawPrim(i + 0x712);
    }
    SYS_DelTask(D_006202D0);
    D_006202D0 = NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00544E80);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00544EC8);

/* from ovl/fmap/work/port/func_00544EE0.c */
/* Returns the index of the file under the cursor of the save-file list. */
s32 func_00544EE0(void)
{
    SlFileListWork *work = (SlFileListWork *)D_006202D0->state;

    return work->top + work->cursor;
}

/* from ovl/fmap/work/port/func_00544F00.c */
/* Makes the save-file list active again: clears its result and redraws its windows and prims at full brightness. */
void func_00544F00(void)
{
    SlFileListWork *work = (SlFileListWork *)D_006202D0->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 1;
    work->result = -1;
    work->unk18 = 0xFF;
    for (i = 0; i < 5 && i < D_00620AF1; i++) {
        D_00620C48[i].unk18 = work->unk18;
        func_6855B0(&D_00620C48[i]);
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x6F3);
        prim->color.r = work->unk18 / 51;
        prim->color.g = work->unk18 / 51;
        prim->color.b = work->unk18 / 51;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
            for (k = 0; k < 4; k++) {
                quad->colors[k].r = D_00584678[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_00584678[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_00584678[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_00584668[i].r * work->unk18 / 255;
        quad->colors[i].g = D_00584668[i].g * work->unk18 / 255;
        quad->colors[i].b = D_00584668[i].b * work->unk18 / 255;
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x70D);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
    for (i = 0; i < 10; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x712);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
}

/* from ovl/fmap/work/port/func_005451F0.c */
/* Makes the save-file list inactive: redraws its windows and prims at half brightness. */
void func_005451F0(void)
{
    SlFileListWork *work = (SlFileListWork *)D_006202D0->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 2;
    work->unk18 = 0x80;
    for (i = 0; i < 5 && i < D_00620AF1; i++) {
        D_00620C48[i].unk18 = work->unk18;
        func_6855B0(&D_00620C48[i]);
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x6F3);
        prim->color.r = work->unk18 / 51;
        prim->color.g = work->unk18 / 51;
        prim->color.b = work->unk18 / 51;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
            for (k = 0; k < 4; k++) {
                quad->colors[k].r = D_00584678[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_00584678[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_00584678[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_00584668[i].r * work->unk18 / 255;
        quad->colors[i].g = D_00584668[i].g * work->unk18 / 255;
        quad->colors[i].b = D_00584668[i].b * work->unk18 / 255;
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x70D);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
    for (i = 0; i < 10; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x712);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005454D8);

/* from ovl/fmap/work/port/func_00546AF0.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_00546AF0(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

/* from ovl/fmap/work/port/func_00546B10.c */
/* Game-data load screen task: loads the screen, asks for confirmation, checks the memory card, lists the files, reads the chosen one and closes. */
void func_00546B10(Task *task)
{
    SlLoadWork *work = (SlLoadWork *)task->state;
    s32 result;
    s32 ret;
    s32 file;
    s32 handle;

    switch (work->state) {
    case 0:
        work->unk18 = _DISC_RegistReadFile(0x6489, 4, 0xFFFFFFFF);
        if (work->unk18 != -1) {
            work->state = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->unk18) == 1) {
            func_00543928(0x6489);
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_00543730(1);
            func_68D2A0(-1, NULL);
            work->state = 2;
        }
        break;
    case 2:
        if (func_005438D8() == 1) {
            work->state = 3;
        }
        break;
    case 3:
        if (work->padOn == 1) {
            work->state = 4;
        }
        break;
    case 4:
        func_00544640();
        func_68D610(0x56, NULL);
        work->state = 5;
        break;
    case 5:
        if (func_00544698(&result) == 1) {
            if (result == 1) {
                func_68D610(-1, NULL);
                work->state = 6;
            } else {
                work->state = 0x18;
            }
        }
        break;
    case 6:
        MCW_OpenMcWindow(0);
        work->nextState = 7;
        work->state = 0x13;
        break;
    case 7:
        ret = MC_GetInfo(&D_006202E0, &D_006202E4, &D_006202E8);
        if (ret == 1) {
            if (D_006202E0 == 2) {
                if (D_006202E8 == 1) {
                    work->state = 10;
                } else {
                    MCW_CloseMcWindow();
                    work->unk14 = 2;
                    work->nextState = 9;
                    work->state = 0x14;
                }
            } else {
                MCW_CloseMcWindow();
                work->unk14 = 1;
                work->nextState = 8;
                work->state = 0x14;
            }
        }
        break;
    case 8:
        if (MC_GetInfo(&D_006202E0, NULL, NULL) == 1 && D_006202E0 == 2) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x14;
        } else if (MCW_GetMcWindowKey() != -1) {
            MCW_CloseMcWindow();
            work->nextState = 4;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 9:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                MCW_CloseMcWindow();
                work->nextState = 4;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x14;
        } else if (ret == -2) {
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 8;
            work->state = 0x14;
        }
        break;
    case 10:
        ret = func_00543DC0();
        if (ret == 1) {
            if (D_00620AF0 == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 2;
                work->nextState = 0xB;
                work->state = 0x14;
            } else {
                func_00544308();
                MCW_CloseMcWindow();
                work->nextState = 0xC;
                work->state = 0x14;
            }
        } else if (ret == -1) {
            work->state = 7;
        }
        break;
    case 11:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                MCW_CloseMcWindow();
                work->nextState = 4;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x14;
        } else if (ret == -2) {
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 8;
            work->state = 0x14;
        }
        break;
    case 12:
        D_00620AF1 = 0x10;
        func_00544BD8(0);
        func_68D610(0x57, NULL);
        work->state = 0xD;
        break;
    case 13:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_00544EC8();

            if (sel == 0) {
                file = func_00544EE0();
                if (D_00620300[file].unk0 == 0xFF) {
                    SNDDRV_StartSound(0xFD);
                    func_005451F0();
                    MCW_OpenMcWindow(0xF);
                    work->nextState = 0xE;
                    work->state = 0x13;
                } else if (D_00620300[file].unk0 != 0xFE) {
                    SNDDRV_StartSound(0xFD);
                    func_005451F0();
                    D_00620F87 = file;
                    strcpy(D_0061F9C8, D_006205E0[file].path);
                    strcat(D_0061F9C8, D_006205E0[file].path);
                    MC_InitSLSize();
                    MCW_OpenMcWindow(3);
                    work->nextState = 0xF;
                    work->state = 0x13;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            } else if (sel == 1) {
                func_00544D98();
                func_68D610(-1, NULL);
                work->state = 4;
            }
        } else if (ret == -1) {
            func_00544D98();
            func_68D610(-1, NULL);
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x12;
        } else if (ret == -2) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 8;
            work->state = 0x13;
        }
        break;
    case 14:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                func_00544F00();
                MCW_CloseMcWindow();
                work->nextState = 0xD;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        } else if (ret == -2) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 15:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Read(D_0061F9C8, FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            func_00549370();
            SL_LAST_SAVE->slot = D_006205E0[D_00620F87].slot;
            head = &D_00620300[D_00620F87];
            SL_LAST_SAVE->unk2D2D = head->unk28;
            SL_LAST_SAVE->unk2D2E = head->unk29;
            SL_LAST_SAVE->unk2D2F = head->unk2A;
            SL_LAST_SAVE->unk2D30 = head->unk2B;
            SL_LAST_SAVE->unk2D31 = head->unk2C;
            SL_LAST_SAVE->unk2D32 = head->unk2D;
            MCW_CloseMcWindow();
            work->unk14 = 5;
            work->nextState = 0x10;
            work->state = 0x14;
        } else if (ret == -1 || ret == -3) {
            MCW_CloseMcWindow();
            work->unk14 = 4;
            work->nextState = 0x11;
            work->state = 0x14;
        } else if (ret == -2) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 8;
            work->state = 0x14;
        } else if (ret == -4) {
            MCW_CloseMcWindow();
            work->unk14 = 0xF;
            work->nextState = 0x11;
            work->state = 0x14;
        }
        break;
    case 16:
        if (MCW_GetMcWindowKey() != -1) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x16;
            work->state = 0x14;
        }
        break;
    case 17:
        if (MCW_GetMcWindowKey() != -1) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 0x14;
            work->nextState = 4;
            work->state = 0x15;
        }
        break;
    case 18:
        break;
    case 19:
        if (MCW_OpenMcWindowIsEnd() == 1) {
            work->state = work->nextState;
        }
        break;
    case 20:
        if (MCW_CloseMcWindowIsEnd() == 1) {
            if (work->unk14 != -1) {
                MCW_OpenMcWindow(work->unk14);
                work->unk14 = -1;
                work->state = 0x13;
            } else {
                work->state = work->nextState;
            }
        }
        break;
    case 21:
        if (MC_CheckConnect() != 0) {
            work->state = work->retryState;
        }
        break;
    case 22:
        func_00543730(0);
        func_68DB08();
        work->state = 0x17;
        break;
    case 23:
        if (func_005438D8() == 1 && func_68DB20() == 1) {
            func_00543CD8();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 1;
            work->state = 0x1A;
        }
        break;
    case 24:
        func_00543730(0);
        func_68DB08();
        work->state = 0x19;
        break;
    case 25:
        if (func_005438D8() == 1 && func_68DB20() == 1) {
            func_00543CD8();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->state = 0x1A;
        }
        break;
    }
}

/* from ovl/fmap/work/port/func_00547470.c */
/* Task of the "save your progress?" confirmation: builds its bars, lines and cursor, moves the cursor and reports Yes/No. */
void func_00547470(Task *task)
{
    B3dRGBA cursorColors[4] = { { 0x00, 0x21, 0x98, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x00, 0x21, 0x98, 0xFF } };
    f32 leftAlpha[4] = { 0.0f, 128.0f, 128.0f, 0.0f };
    f32 rightAlpha[4] = { 128.0f, 0.0f, 0.0f, 128.0f };
    SlKakuninWork *work = (SlKakuninWork *)task->state;
    B3d2DQuadPrim *quad;
    s32 i;
    s32 j;
    s16 lineSpace;

    switch (work->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            B3d2DDrawPrim *bar = B3D_Get2DDrawPrim(i + 0x6BF);

            bar->unk8 = 0xF81;
            bar->unkC = 3;
            bar->unkD = 1;
            bar->unkE = 1;
            bar->unkF = 3;
            bar->color.r = 5;
            bar->color.g = 5;
            bar->color.b = 5;
            bar->color.a = 0xFF;
            bar->unk28 = -1;
            bar->unk2A = 0;
            bar->unk2C = 0;
            bar->unk2E = 0x200;
            bar->unk30 = 0xE0;
            bar->unk32 = 0;
            bar->unk34 = 0;
            bar->unk38 = 1.0f;
            bar->unk3C = 0;
            bar->x = 0.0f;
            bar->y = i * 0xE0;
            bar->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x6BF);
        }

        for (i = 0; i < 2; i++) {
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C1);
            quad->unk8 = 0x4F85;
            quad->unkC = 3;
            quad->unkD = 1;
            quad->unkE = 2;
            quad->unkF = 3;
            for (j = 0; j < 4; j++) {
                quad->colors[j].r = 0;
                quad->colors[j].g = 0x5C;
                quad->colors[j].b = 0xCD;
                quad->colors[j].a = leftAlpha[j];
            }
            quad->x[0] = 0.0f;
            quad->x[1] = 256.0f;
            quad->x[2] = quad->x[1];
            quad->x[3] = quad->x[0];
            quad->y[0] = i * 0xA0 + 0x6A;
            quad->y[1] = quad->y[0];
            quad->y[2] = quad->y[0] + 2.0f;
            quad->y[3] = quad->y[2];
            quad->q[0] = 0.0f;
            quad->q[1] = 0.0f;
            quad->q[2] = 0.0f;
            quad->q[3] = 0.0f;
            quad->unk98 = -1;
            B3D_Link2DDrawPrim(i + 0x6C1);

            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C3);
            quad->unk8 = 0x4F85;
            quad->unkC = 3;
            quad->unkD = 1;
            quad->unkE = 2;
            quad->unkF = 3;
            for (j = 0; j < 4; j++) {
                quad->colors[j].r = 0;
                quad->colors[j].g = 0x5C;
                quad->colors[j].b = 0xCD;
                quad->colors[j].a = rightAlpha[j];
            }
            quad->x[0] = 256.0f;
            quad->x[1] = 512.0f;
            quad->x[2] = quad->x[1];
            quad->x[3] = quad->x[0];
            quad->y[0] = i * 0xA0 + 0x6A;
            quad->y[1] = quad->y[0];
            quad->y[2] = quad->y[0] + 2.0f;
            quad->y[3] = quad->y[2];
            quad->q[0] = 0.0f;
            quad->q[1] = 0.0f;
            quad->q[2] = 0.0f;
            quad->q[3] = 0.0f;
            quad->unk98 = -1;
            B3D_Link2DDrawPrim(i + 0x6C3);
        }

        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C5);
        quad->unk8 = 0x4F84;
        quad->unkC = 3;
        quad->unkD = 2;
        quad->unkE = 10;
        quad->unkF = 3;
        for (i = 0; i < 4; i++) {
            quad->colors[i].r = cursorColors[i].r;
            quad->colors[i].g = cursorColors[i].g;
            quad->colors[i].b = cursorColors[i].b;
            quad->colors[i].a = cursorColors[i].a;
        }
        quad->x[0] = 100.0f;
        quad->x[1] = 180.0f;
        quad->x[2] = quad->x[1];
        quad->x[3] = quad->x[0];
        quad->y[0] = work->unkC * 24 + 200;
        quad->y[1] = quad->y[0];
        quad->y[2] = quad->y[0] + 24.0f;
        quad->y[3] = quad->y[2];
        quad->q[0] = 0.0f;
        quad->q[1] = 0.0f;
        quad->q[2] = 0.0f;
        quad->q[3] = 0.0f;
        quad->unk98 = -1;
        B3D_Link2DDrawPrim(0x6C5);
        work->state = 1;
        break;
    case 1:
        if (work->padOn == 1) {
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C5);
            quad->unk8 |= 1;
            work->state = 2;
        }
        break;
    case 2:
        if (sys_padRepeat[0] & 0x5000) {
            work->unkC = (work->unkC + 1) & 1;
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C5);
            quad->y[0] = work->unkC * 24 + 200;
            quad->y[1] = quad->y[0];
            quad->y[2] = quad->y[0] + 24.0f;
            quad->y[3] = quad->y[2];
            SNDDRV_StartSound(0xFC);
        }
        if (sys_padTrig[0] & 0x20) {
            work->stat = 2;
            work->state = 3;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->unkC == 0) {
                work->stat = 1;
                SNDDRV_StartSound(0xFD);
            } else {
                work->stat = 2;
                SNDDRV_StartSound(0xFE);
            }
            work->state = 3;
        }
        break;
    }

    FSF_SetFont(0);
    FSF_SetDispArea(100, 132, 512, 448, 0);
    FSF_SetPriority(5);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_MoveFocus(1, 0.0f, 0.0f);
    lineSpace = FSF_SetLineSpace(24);
    FSF_Print("Do you want to save your game progress?\n\n\n  Yes\n  No");
    FSF_SetLineSpace(lineSpace);
}

/* from ovl/fmap/work/port/func_00547AC8.c */
/* Game-data save screen task: loads the screen, asks for confirmation, checks/formats the memory card, lists the files, writes the chosen one and closes. */
void func_00547AC8(Task *task)
{
    SlSaveWork *work = (SlSaveWork *)task->state;
    s32 result;
    s32 ret;
    s32 key;
    s32 file;
    s32 handle;

    switch (work->unk0) {
    case 0:
        work->unk18 = _DISC_RegistReadFile(0x6489, 4, 0xFFFFFFFF);
        if (work->unk18 == -1) {
            break;
        }
        work->unk0 = 1;
    case 1:
        work->unk1C = _DISC_RegistReadFile(0x648A, 4, 0xFFFFFFFF);
        if (work->unk1C != -1) {
            work->unk0 = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->unk18) && DISC_ReadEndChk(work->unk1C)) {
            func_00543928(0x6489);
            FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(0x648A)));
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_00549220();
            func_00543730(1);
            func_68D2A0(-1, NULL);
            work->unk0 = 3;
        }
        break;
    case 3:
        if (func_005438D8() == 1) {
            work->unk0 = 4;
        }
        break;
    case 4:
        if (work->padOn == 1) {
            work->unk0 = 5;
        }
        break;
    case 5:
        func_00544640();
        func_68D610(0x32, NULL);
        work->unk0 = 6;
        break;
    case 6:
        if (func_00544698(&result) == 1) {
            if (result == 1) {
                func_68D610(-1, NULL);
                work->unk0 = 7;
            } else {
                work->unk0 = 0x21;
            }
        }
        break;
    case 7:
        MCW_OpenMcWindow(0);
        work->nextState = 8;
        work->unk0 = 0x1C;
        break;
    case 8:
        ret = MC_GetInfo(&D_006202E0, &D_006202E4, &D_006202E8);
        if (ret == 1) {
            if (D_006202E0 == 2) {
                if (D_006202E8 == 1) {
                    work->unk0 = 0xD;
                } else {
                    MCW_CloseMcWindow();
                    work->unk14 = 6;
                    work->nextState = 0xA;
                    work->unk0 = 0x1D;
                }
            } else {
                MCW_CloseMcWindow();
                work->unk14 = 1;
                work->nextState = 9;
                work->unk0 = 0x1D;
            }
        }
        break;
    case 9:
        if (MC_GetInfo(&D_006202E0, NULL, NULL) == 1 && D_006202E0 == 2) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 8;
            work->unk0 = 0x1D;
        } else if (MCW_GetMcWindowKey() != -1) {
            MCW_CloseMcWindow();
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 10:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            key = MCW_GetMcWindowKey();
            if (key == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 7;
                work->nextState = 0xB;
                work->retryState = 0x1D;
                work->unk0 = 0x1E;
            } else if (key == 1) {
                MCW_CloseMcWindow();
                work->nextState = 5;
                work->retryState = 0x1D;
                work->unk0 = 0x1E;
            }
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 8;
            work->unk0 = 0x1D;
        } else if (ret == -2) {
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 11:
        ret = MC_Format();
        if (ret == 1) {
            MCW_CloseMcWindow();
            work->nextState = 0xE;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 8;
            work->nextState = 0xC;
            work->unk0 = 0x1D;
        }
        break;
    case 12:
        if (MCW_GetMcWindowKey() != -1) {
            MCW_CloseMcWindow();
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 13:
        ret = func_00543DC0();
        if (ret == 1) {
            func_00544308();
            MCW_CloseMcWindow();
            work->nextState = 0x10;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            work->unk0 = 8;
        }
        break;
    case 14:
        if (MC_GetInfo(&D_006202E0, &D_006202E4, &D_006202E8) == 1) {
            work->unk0 = 0xF;
        }
        break;
    case 15:
        ret = func_00543DC0();
        if (ret == 1) {
            func_00544308();
            work->unk0 = 0x10;
        } else if (ret == -1) {
            work->unk0 = 0xE;
        }
        break;
    case 16:
        D_00620AF1 = 0x10;
        func_00544BD8(1);
        func_68D610(0x33, NULL);
        work->unk0 = 0x12;
        break;
    case 17:
        func_00544F00();
        work->unk0 = 0x12;
        break;
    case 18:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_00544EC8();

            if (sel == 0) {
                SNDDRV_StartSound(0xFD);
                MC_InitSLSize();
                file = func_00544EE0();
                D_00620F87 = file;
                if (D_00620300[file].unk0 == 0xFE) {
                    if (D_006202E4 >= 0x5EU) {
                        MCW_OpenMcWindow(0x10);
                        work->nextState = 0x14;
                        work->unk0 = 0x1C;
                    } else {
                        MCW_OpenMcWindow(9);
                        work->nextState = 0x13;
                        work->unk0 = 0x1C;
                    }
                } else {
                    MCW_OpenMcWindow(0xE);
                    work->nextState = 0x19;
                    work->unk0 = 0x1C;
                }
                func_005451F0();
            } else if (sel == 1) {
                func_00544D98();
                func_68D610(-1, NULL);
                work->unk0 = 5;
            }
        } else if (ret == -1) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_OpenMcWindow(0);
            work->nextState = 8;
            work->unk0 = 0x1C;
        } else if (ret == -2) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 9;
            work->unk0 = 0x1C;
        }
        break;
    case 19:
        if (MCW_GetMcWindowKey() != -1) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 20:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            key = MCW_GetMcWindowKey();
            if (key == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 0xA;
                work->nextState = 0x15;
                work->unk0 = 0x1D;
            } else if (key == 1) {
                MCW_CloseMcWindow();
                work->nextState = 0x11;
                work->unk0 = 0x1D;
            }
        } else if (ret == -1) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 21:
        ret = func_005485F8(0, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            D_00620F87 = D_00620F86;
            SL_LAST_SAVE->slot = D_006205E0[D_00620F87].slot;
            head = &D_00620300[D_00620F87];
            SL_LAST_SAVE->unk2D2D = head->unk28;
            SL_LAST_SAVE->unk2D2E = head->unk29;
            SL_LAST_SAVE->unk2D2F = head->unk2A;
            SL_LAST_SAVE->unk2D30 = head->unk2B;
            SL_LAST_SAVE->unk2D31 = head->unk2C;
            SL_LAST_SAVE->unk2D32 = head->unk2D;
            MCW_CloseMcWindow();
            work->unk14 = 0xB;
            work->nextState = 0x16;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0xC;
            work->nextState = 0x17;
            work->unk0 = 0x1D;
        } else if (ret == -2) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 22:
        if (MCW_GetMcWindowKey() != -1) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x1F;
            work->unk0 = 0x1D;
        }
        break;
    case 23:
    case 24:
        if (MCW_GetMcWindowKey() != -1) {
            func_00544D98();
            MCW_CloseMcWindow();
            func_68D610(-1, NULL);
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 25:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            key = MCW_GetMcWindowKey();
            if (key == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 0xD;
                work->nextState = 0x1A;
                work->unk0 = 0x1D;
            } else if (key == 1) {
                MCW_CloseMcWindow();
                work->nextState = 0x11;
                work->unk0 = 0x1D;
            }
        } else if (ret == -1) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 26:
        ret = func_005485F8(1, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            SL_LAST_SAVE->slot = D_006205E0[D_00620F87].slot;
            head = &D_00620300[D_00620F87];
            SL_LAST_SAVE->unk2D2D = head->unk28;
            SL_LAST_SAVE->unk2D2E = head->unk29;
            SL_LAST_SAVE->unk2D2F = head->unk2A;
            SL_LAST_SAVE->unk2D30 = head->unk2B;
            SL_LAST_SAVE->unk2D31 = head->unk2C;
            SL_LAST_SAVE->unk2D32 = head->unk2D;
            MCW_CloseMcWindow();
            work->unk14 = 0xB;
            work->nextState = 0x16;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0xC;
            work->nextState = 0x17;
            work->unk0 = 0x1D;
        } else if (ret == -2) {
            func_00544D98();
            func_68D610(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 27:
        break;
    case 28:
        if (MCW_OpenMcWindowIsEnd() == 1) {
            work->unk0 = work->nextState;
        }
        break;
    case 29:
        if (MCW_CloseMcWindowIsEnd() == 1) {
            if (work->unk14 != -1) {
                MCW_OpenMcWindow(work->unk14);
                work->unk14 = -1;
                work->unk0 = 0x1C;
            } else {
                work->unk0 = work->nextState;
            }
        }
        break;
    case 30:
        if (MC_CheckConnect() != 0) {
            work->unk0 = work->retryState;
        }
        break;
    case 31:
        func_00543730(0);
        func_68DB08();
        work->unk0 = 0x20;
        break;
    case 32:
        ret = func_005438D8();
        if (ret == 1) {
            s32 end = func_68DB20();

            if (end == ret) {
                func_00543CD8();
                handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
                FIFO_OpenMemory(handle);
                FIFO_UnLockMemory(handle);
                FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
                work->stat = end;
                work->unk0 = 0x23;
            }
        }
        break;
    case 33:
        func_00543730(0);
        func_68DB08();
        work->unk0 = 0x22;
        break;
    case 34:
        if (func_005438D8() == 1 && func_68DB20() == 1) {
            func_00543CD8();
            handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
            FIFO_OpenMemory(handle);
            FIFO_UnLockMemory(handle);
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->unk0 = 0x23;
        }
        break;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005485F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00549220);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00549370);

/* from ovl/fmap/work/port/func_00549460.c */
/* Returns the index of the valid save file with the newest time stamp. */
s32 func_00549460(void)
{
    s32 newest;
    s32 i;

    newest = 0;
    for (i = 1; i < 16; i++) {
        if (D_006205E0[i].slot == 0xFF) {
            continue;
        }
        if (D_00620300[i].unk0 == 0xFF) {
            continue;
        }
        if (D_006205E0[newest].year < D_006205E0[i].year) {
            newest = i;
        } else if (D_006205E0[newest].year == D_006205E0[i].year) {
            if (D_006205E0[newest].month < D_006205E0[i].month) {
                newest = i;
            } else if (D_006205E0[newest].month == D_006205E0[i].month) {
                if (D_006205E0[newest].day < D_006205E0[i].day) {
                    newest = i;
                } else if (D_006205E0[newest].day == D_006205E0[i].day) {
                    if (D_006205E0[newest].hour < D_006205E0[i].hour) {
                        newest = i;
                    } else if (D_006205E0[newest].hour == D_006205E0[i].hour) {
                        if (D_006205E0[newest].min < D_006205E0[i].min) {
                            newest = i;
                        } else if (D_006205E0[newest].min == D_006205E0[i].min) {
                            if (D_006205E0[newest].sec < D_006205E0[i].sec) {
                                newest = i;
                            }
                        }
                    }
                }
            }
        }
    }
    return newest;
}

/* from ovl/fmap/work/port/MCW_OpenMcWindow.c */
/* Opens the memory card message window for the given message. */
void MCW_OpenMcWindow(s32 message)
{
    McWinWork *work;

    D_00621000 = SYS_RgstTask(func_00549728, 0x20, 0xFF);
    work = (McWinWork *)D_00621000->state;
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

/* from ovl/fmap/work/port/MCW_OpenMcWindowIsEnd.c */
/* Returns 1 once the memory card window has finished opening. */
s32 MCW_OpenMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00621000->state;

    return work->unk1D == 1;
}

/* from ovl/fmap/work/port/MCW_CloseMcWindow.c */
/* Starts closing the memory card window. */
void MCW_CloseMcWindow(void)
{
    McWinWork *work = (McWinWork *)D_00621000->state;

    work->state = 2;
    work->unk1D = 2;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MCW_CloseMcWindowIsEnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MCW_GetMcWindowKey);

/* from ovl/fmap/work/port/func_00549728.c */
/* Task of the memory card message window: builds the frame, the Yes/No cursor and the progress bar, prints the
   message, handles the confirm / Yes-No input or advances the progress bar, and removes the prims on close. */
void func_00549728(Task *task)
{
    B3dRGBA cursorColors[4] = { { 0x00, 0x21, 0x98, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x28, 0x2A, 0x7B, 0xFF }, { 0x00, 0x21, 0x98, 0xFF } };
    B3dRGBA shadeColors[2][4] = {
        { { 0x02, 0x4B, 0x9E, 0x00 }, { 0x02, 0x4B, 0x9E, 0x64 }, { 0x02, 0x4B, 0x9E, 0x64 }, { 0x02, 0x4B, 0x9E, 0x00 } },
        { { 0x02, 0x4B, 0x9E, 0x64 }, { 0x02, 0x4B, 0x9E, 0x00 }, { 0x02, 0x4B, 0x9E, 0x00 }, { 0x02, 0x4B, 0x9E, 0x64 } },
    };
    B3dRGBA barBackColors[4] = { { 0x14, 0x14, 0x14, 0x80 }, { 0x14, 0x14, 0x14, 0x80 }, { 0x61, 0x61, 0x61, 0x80 }, { 0x61, 0x61, 0x61, 0x80 } };
    B3dRGBA barColors[4] = { { 0xF1, 0xB6, 0x4C, 0xFF }, { 0xF1, 0xBA, 0x4C, 0xFF }, { 0xF2, 0x70, 0x28, 0xFF }, { 0xF2, 0x70, 0x28, 0xFF } };
    McWinWork *work = (McWinWork *)task->state;
    B3d2DQuadPrim *prim;
    B3d2DDrawPrim *line;
    s16 lineSpace;
    s32 i;
    s32 j;

    switch (work->state) {
    case 0:
        D_00621008.unk0 = 3;
        D_00621008.unk4 = 0x6BF;
        D_00621008.unk8 = 0x50;
        D_00621008.unkC = work->unk10;
        D_00621008.unk10 = 0x160;
        D_00621008.unk14 = work->unk14;
        D_00621008.unk18 = 0xFF;
        D_00621008.unk1C = 0xFF;
        D_00621008.unk20 = 0xD;
        D_00621008.unk38 = D_00621048;
        D_00621008.unk3C = D_00621090;
        func_684F10(&D_00621008);
        func_6855B0(&D_00621008);

        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C4);
        prim->unk8 = 0x4F84;
        prim->unkD = 2;
        prim->unkE = 0xE;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = cursorColors[i].r;
            prim->colors[i].g = cursorColors[i].g;
            prim->colors[i].b = cursorColors[i].b;
            prim->colors[i].a = cursorColors[i].a;
        }
        prim->x[3] = prim->x[0] = 88.0f;
        prim->x[2] = prim->x[1] = 424.0f;
        prim->y[1] = prim->y[0] = work->unk10 + 9 + work->unk18 + work->unk1E * 0x18;
        prim->y[3] = prim->y[2] = prim->y[0] + 20.0f;
        prim->q[0] = 0.0f;
        prim->q[1] = 0.0f;
        prim->q[2] = 0.0f;
        prim->q[3] = 0.0f;
        prim->unk98 = -1;
        B3D_Link2DDrawPrim(0x6C4);

        for (i = 0; i < 2; i++) {
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C5);
            prim->unk8 = 0x4F84;
            prim->unkD = 1;
            prim->unkE = 0xE;
            prim->unkC = 3;
            prim->unkF = 3;
            for (j = 0; j < 4; j++) {
                prim->colors[j].r = shadeColors[i][j].r;
                prim->colors[j].g = shadeColors[i][j].g;
                prim->colors[j].b = shadeColors[i][j].b;
                prim->colors[j].a = shadeColors[i][j].a;
            }
            prim->x[0] = prim->x[3] = i * 0xAE + 0x52;
            prim->x[2] = prim->x[1] = prim->x[0] + 174.0f;
            prim->y[1] = prim->y[0] = 260.0f;
            prim->y[3] = prim->y[2] = 282.0f;
            prim->q[0] = 0.0f;
            prim->q[1] = 0.0f;
            prim->q[2] = 0.0f;
            prim->q[3] = 0.0f;
            prim->unk98 = -1;
            B3D_Link2DDrawPrim(i + 0x6C5);
        }

        line = B3D_Get2DDrawPrim(0x6C7);
        line->unk8 = 0xF80;
        line->unkC = 3;
        line->unkD = 1;
        line->unkE = 0xF;
        line->unkF = 3;
        line->color.r = 0x1E;
        line->color.g = 0x1E;
        line->color.b = 0x1E;
        line->color.a = 0xFF;
        line->unk28 = -1;
        line->unk2A = 0;
        line->unk2C = 0;
        line->unk2E = 0xCE;
        line->unk30 = 0x10;
        line->unk32 = 0;
        line->unk34 = 0;
        line->unk38 = 1.0f;
        line->unk3C = 0;
        line->x = 149.0f;
        line->y = 263.0f;
        line->unk48 = 0.0f;
        B3D_Link2DDrawPrim(0x6C7);

        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C8);
        prim->unk8 = 0x4F84;
        prim->unkD = 2;
        prim->unkE = 0x10;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = barBackColors[i].r;
            prim->colors[i].g = barBackColors[i].g;
            prim->colors[i].b = barBackColors[i].b;
            prim->colors[i].a = barBackColors[i].a;
        }
        prim->x[0] = 152.0f;
        prim->x[1] = 352.0f;
        prim->x[2] = 352.0f;
        prim->x[3] = 152.0f;
        prim->y[0] = 266.0f;
        prim->y[1] = 266.0f;
        prim->y[2] = 276.0f;
        prim->y[3] = 276.0f;
        prim->q[0] = 0.0f;
        prim->q[1] = 0.0f;
        prim->q[2] = 0.0f;
        prim->q[3] = 0.0f;
        prim->unk98 = -1;
        B3D_Link2DDrawPrim(0x6C8);

        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C9);
        prim->unk8 = 0x4784;
        prim->unkD = 2;
        prim->unkE = 0x11;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = barColors[i].r;
            prim->colors[i].g = barColors[i].g;
            prim->colors[i].b = barColors[i].b;
            prim->colors[i].a = barColors[i].a;
        }
        prim->x[3] = prim->x[2] = prim->x[1] = prim->x[0] = 152.0f;
        prim->y[1] = prim->y[0] = 266.0f;
        prim->y[3] = prim->y[2] = 276.0f;
        prim->q[3] = prim->q[2] = prim->q[1] = prim->q[0] = 0.0f;
        prim->unk98 = -1;
        B3D_Link2DDrawPrim(0x6C9);

        work->unk1D = 1;
        work->state = 1;
        break;
    case 1:
        FSF_SetFont(0);
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(0x5F, (s16)(work->unk10 + 0xA), 0x160, (u16)work->unk14, 0);
        FSF_SetPriority(0xF);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_MoveFocus(1, 0.0f, 0.0f);
        lineSpace = FSF_SetLineSpace(0x18);
        switch (work->message) {
        case 1:
            FSF_Print(gMCWIN_PARAM[work->message].text, MC_GetPort() + 1);
            break;
        case 9:
        case 17:
        case 18:
            FSF_Print(gMCWIN_PARAM[work->message].text, 0x5E);
            break;
        default:
            FSF_Print(gMCWIN_PARAM[work->message].text);
            break;
        }
        FSF_SetLineSpace(lineSpace);

        if (work->unk1C == 1) {
            if (sys_padTrig[0] & 0x60) {
                work->key = 0;
                SNDDRV_StartSound(0xFD);
            }
        } else if (work->unk1C >= 2 && work->unk1C <= 3) {
            if (sys_padTrig[0] & 0x5000) {
                work->unk1E = (work->unk1E + 1) & 1;
                SNDDRV_StartSound(0xFC);
            }
            if (sys_padTrig[0] & 0x20) {
                work->key = 1;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                if (work->unk1E == 0) {
                    work->key = 0;
                    SNDDRV_StartSound(0xFD);
                } else {
                    work->key = 1;
                    SNDDRV_StartSound(0xFE);
                }
            }
            FSF_MoveFocus(1, 16.0f, work->unk18);
            FSF_Print("Yes");
            FSF_MoveFocus(1, 16.0f, work->unk18 + 0x18);
            FSF_Print("No");
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C4);
            prim->unk8 |= 1;
            prim->x[3] = prim->x[0] = 88.0f;
            prim->x[2] = prim->x[1] = 424.0f;
            prim->y[1] = prim->y[0] = work->unk10 + 9 + work->unk18 + work->unk1E * 0x18;
            prim->y[3] = prim->y[2] = prim->y[0] + 20.0f;
        } else if (work->unk1C == 4) {
            for (i = 0; i < 2; i++) {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x6C5);
                prim->unk8 |= 1;
            }
            line = B3D_Get2DDrawPrim(0x6C7);
            line->unk8 |= 1;
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C8);
            prim->unk8 |= 1;
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6C9);
            prim->unk8 |= 1;
            prim->x[2] = prim->x[1] = prim->x[0] + (MC_GetSLSize() * 100 / work->dataSize) * 2;
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            B3D_UnLink2DDrawPrim(i + 0x6BF);
        }
        B3D_UnLink2DDrawPrim(0x6C4);
        for (i = 0; i < 2; i++) {
            B3D_UnLink2DDrawPrim(i + 0x6C5);
        }
        B3D_UnLink2DDrawPrim(0x6C7);
        B3D_UnLink2DDrawPrim(0x6C8);
        B3D_UnLink2DDrawPrim(0x6C9);
        work->state = 3;
        break;
    }
}

/* from ovl/fmap/work/port/SNTEND_LoadStart.c */
void SNTEND_LoadStart(void)
{
    Task *task = SYS_RgstTask(func_0054A2A0, 12, 255);
    u8 *state = task->state;
    D_00585BBC = task;
    ((s32 *)state)[2] = -1;
    state[0] = 0;
}

/* from ovl/fmap/work/port/SNTEND_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEndLoad(void)
{
    return D_00585BBC == 0;
}

/* from ovl/fmap/work/port/SNTEND_LoadReset.c */
void SNTEND_LoadReset(void)
{
    if (win_texHList[70] != -1) {
        B3D_DelTexture(win_texHList[70]);
        win_texHList[70] = -1;
        if (D_00585BBC != NULL) {
            s32 *state = (s32 *)D_00585BBC->state;
            if (state[2] != -1) {
                DISC_ReadCancel(state[2]);
                state[2] = -1;
            }
            SYS_DelTask(D_00585BBC);
            D_00585BBC = NULL;
        }
    }
}

/* from ovl/fmap/work/port/func_0054A2A0.c */
void func_0054A2A0(Task *task)
{
    MenuTextureLoad *load = (MenuTextureLoad *)task->state;
    s32 fifo;
    switch (load->state) {
    case 0:
        load->readId = _DISC_RegistReadFile(0x1C2, 4, 0xFFFFFFFF);
        if (load->readId != -1) load->state = 1;
        break;
    case 1:
        if (DISC_ReadEndChk(load->readId) != 1) break;
        fifo = FIFO_GetHandle(DISC_GetFifoId(0x1C2));
        FIFO_LockMemory(fifo);
        win_texHList[70] = B3D_SetImageTexture(FIFO_GetAddress(fifo), 1, 0, -1, win_texHTop + 70);
        FIFO_UnLockMemory(fifo);
        FIFO_OpenMemory(fifo);
        SYS_DelTask(task);
        D_00585BBC = NULL;
        break;
    }
}

/* from ovl/fmap/work/port/SMENU_LoadInit.c */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_00585BBC = NULL;
}

/* from ovl/fmap/work/port/SMENU_LoadStart.c */
void SMENU_LoadStart(s32 mode)
{
    Task *task;
    MenuTextureLoad *load;
    s32 texture = win_texHList[D_00585AD8[0]];
    if (texture != -1) return;
    if (D_00585BBC != NULL) {
        load = (MenuTextureLoad *)D_00585BBC->state;
        load->mode = mode;
    } else {
        task = SYS_RgstTask(func_0054A450, 12, 255);
        load = (MenuTextureLoad *)task->state;
        D_00585BBC = task;
        load->readId = texture;
        load->mode = mode;
        load->state = 0;
    }
}

/* from ovl/fmap/work/port/SMENU_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SMENU_IsEndLoad(void)
{
    return D_00585BBC == 0;
}

/* from ovl/fmap/work/port/func_0054A450.c */
/* Load the menu texture archive and process the six party portrait slots. */
void func_0054A450(Task *task)
{
    MenuTextureLoad *work = (MenuTextureLoad *)task->state;
    s32 handle;
    void *file;
    s32 i;
    s32 slot;
    u8 chara;

    switch (work->state) {
    case 0:
        work->readId = _DISC_RegistReadFile(0x2A2, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            work->readId = -1;
            handle = FIFO_GetHandle(DISC_GetFifoId(0x2A2));
            if (work->mode == 0) {
                FIFO_OpenMemory(handle);
            } else {
                handle = FIFO_GetHandle(DISC_GetFifoId(0x2A2));
                FIFO_LockMemory(handle);
                file = FIFO_GetAddress(handle);
                for (i = 0; i < 57; i++) {
                    win_texHList[D_00585AD8[i]] = B3D_SetImageTexture(func_683230(file, i), 1, 0, -1, win_texHTop + D_00585AD8[i]);
                }
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            work->state = 2;
            work->index = 0;
        }
        break;
    case 2:
        slot = work->index;
        if (slot == 6) {
            SYS_DelTask(task);
            D_00585BBC = NULL;
        } else if (GLB_DATA->unkB90[slot].unk0 != 0xFF && win_texHList[slot] == -1) {
            chara = GLB_DATA->unkB90[slot].unk0;
            work->fileId = chara + 0x1EA;
            work->readId = _DISC_RegistReadFile(work->fileId, 4, 0xFFFFFFFF);
            if (work->readId != -1) {
                work->state = 3;
                work->index++;
            }
        } else {
            work->index++;
        }
        break;
    case 3:
        if (DISC_ReadEndChk(work->readId) == 1) {
            work->readId = -1;
            handle = FIFO_GetHandle(DISC_GetFifoId(work->fileId));
            if (work->mode == 0) {
                FIFO_OpenMemory(handle);
            } else {
                FIFO_LockMemory(handle);
                file = FIFO_GetAddress(handle);
                face_charaNo[work->index - 1] = GLB_DATA->unkB90[work->index - 1].unk0;
                win_texHList[work->index - 1] = B3D_SetImageTexture(func_683230(file, 0), 1, 0, -1, win_texHTop + (work->index - 1));
                win_texHList[work->index + 5] = B3D_SetImageTexture(func_683230(file, 1), 1, 0, -1, win_texHTop + 5 + work->index);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            if (work->index == 6) {
                SYS_DelTask(task);
                D_00585BBC = NULL;
            } else {
                work->state = 2;
            }
        }
        break;
    }
}

/* from ovl/fmap/work/port/SMENU_LoadReset.c */
void SMENU_LoadReset(void)
{
    if (D_00585BBC != NULL) {
        s32 *state = (s32 *)D_00585BBC->state;
        if (state[2] != -1) {
            DISC_ReadCancel(state[2]);
            state[2] = -1;
        }
        SYS_DelTask(D_00585BBC);
        D_00585BBC = NULL;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", SUBGAMEN_LoadStart);

/* from ovl/fmap/work/port/SUBGAMEN_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SUBGAMEN_IsEndLoad(void)
{
    return D_006210B0 == 0;
}

/* from ovl/fmap/work/port/SUBGAME_LoadReset.c */
/* Frees the sub screen's window and face textures and stops its loader task. */
void SUBGAME_LoadReset(void)
{
    SubBgWork *work;
    s32 i;

    for (i = 0; i < 43; i++) {
        if (win_texHList[D_00585BC0[i]] != -1) {
            B3D_DelTexture(win_texHList[D_00585BC0[i]]);
            win_texHList[D_00585BC0[i]] = -1;
        }
    }
    for (i = 0; i < 6; i++) {
        if (win_texHList[i] != -1) {
            B3D_DelTexture(win_texHList[i]);
            B3D_DelTexture(win_texHList[i + 6]);
            win_texHList[i] = -1;
            win_texHList[i + 6] = -1;
        }
    }
    if (D_006210B0 != NULL) {
        work = (SubBgWork *)D_006210B0->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        SYS_DelTask(D_006210B0);
        D_006210B0 = NULL;
    }
}

/* from ovl/fmap/work/port/func_0054A9C8.c */
/* Sub screen loader task: loads the window textures, then the face textures of every party member. */
void func_0054A9C8(Task *task)
{
    SubBgWork *work = (SubBgWork *)task->state;
    s32 handle;
    void *file;
    s32 i;
    s32 slot;
    u8 chara;

    switch (work->state) {
    case 0:
        work->readId = _DISC_RegistReadFile(0x1C1, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(0x1C1));
            FIFO_LockMemory(handle);
            file = FIFO_GetAddress(handle);
            for (i = 0; i < 43; i++) {
                win_texHList[D_00585BC0[i]] = B3D_SetImageTexture(func_683230(file, i), 1, 0, -1, win_texHTop + D_00585BC0[i]);
            }
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 2;
            work->index = 0;
        }
        break;
    case 2:
        slot = work->index;
        if (slot == 6) {
            SYS_DelTask(task);
            D_006210B0 = NULL;
        } else if (GLB_DATA->unkB90[slot].unk0 != 0xFF && win_texHList[slot] == -1) {
            chara = GLB_DATA->unkB90[slot].unk0;
            face_charaNo[slot] = chara;
            work->camera = chara + 0x1EA;
            work->readId = _DISC_RegistReadFile(work->camera, 4, 0xFFFFFFFF);
            if (work->readId != -1) {
                work->state = 3;
                work->index++;
            }
        } else {
            work->index++;
        }
        break;
    case 3:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(work->camera));
            FIFO_LockMemory(handle);
            file = FIFO_GetAddress(handle);
            win_texHList[work->index - 1] = B3D_SetImageTexture(func_683230(file, 0), 1, 0, -1, win_texHTop + (work->index - 1));
            win_texHList[work->index + 5] = B3D_SetImageTexture(func_683230(file, 1), 1, 0, -1, win_texHTop + 5 + work->index);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            if (work->index == 6) {
                SYS_DelTask(task);
                D_006210B0 = NULL;
            } else {
                work->state = 2;
            }
        }
        break;
    }
}

/* from ovl/fmap/work/port/CharaHaichiCheck.c */
/* Returns 1 if the character should be placed on the map: story-scripted cases first, else when it is in the party. */
s32 CharaHaichiCheck(s32 chara, s32 map)
{
    s32 progress;
    s32 member;
    s32 baseMap;
    u32 i;

    progress = EvtGetHensu(6);
    if (map == 0xC7 && progress == 0x12D) {
        return 0;
    }
    switch (chara) {
    case 9:
        if (map == 0x3F) {
            if (progress >= 0x23 && progress < 0x4B) {
                return 1;
            }
            return progress >= 0x5C && progress < 0x8E;
        }
        break;
    case 8:
        if (map == 0x59 && (progress >= 0x55 && progress < 0x8E)) {
            return 1;
        }
        break;
    case 11:
        if (map == 0x9C) {
            if (progress >= 0x88 && progress < 0xC3) {
                return 1;
            }
            if (progress >= 0x68 && progress < 0x6A) {
                return 1;
            }
        }
        break;
    case 24:
        if (map == 0x56 && progress < 0x114) {
            return 1;
        }
        break;
    case 25:
        if (map == 0x56 && progress < 0x8E) {
            return 1;
        }
        break;
    case 26:
        if (map == 0x5A && progress < 0x113) {
            return 1;
        }
        break;
    case 49:
        if (map == 0x8F && progress < 0x87) {
            return 1;
        }
        break;
    case 19:
        if (map == 0xC8) {
            if (progress < 0x129) {
                return 1;
            }
            if (progress >= 0x12E) {
                return 1;
            }
        } else if (map == 0xC5 && (progress >= 0x12A && progress < 0x12E)) {
            return 1;
        }
        break;
    case 50:
        baseMap = 0xD4;
        goto lastBattle;
    case 12:
        baseMap = 0xE4;
    lastBattle:
        if (map == baseMap) {
            if (progress < 0x12B) {
                return 1;
            }
            if (progress >= 0x12E) {
                return 1;
            }
        } else if (map == 0xC5 && (progress >= 0x12B && progress < 0x12E)) {
            return 1;
        }
        break;
    }
    member = chara - 1;
    if (member < 11) {
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 == member) {
                return 1;
            }
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/CMMF_CMapMainBoot.c */
/* Registers the sub-screen main task with a cleared work area and remembers the boot mode. */
void CMMF_CMapMainBoot(s32 mode)
{
    Task *task;

    task = SYS_RgstTask(func_0054B0C8, 0x94, 0x64);
    memset(task->state, 0, 0x94);
    CMMV_taskcmain = task;
    D_00585C78 = mode;
}

/* from ovl/fmap/work/port/CMMF_CMapMainSetVisitFlag.c */
/* Marks the current map (and for dungeon maps its area) as visited in the save data; returns 1 on success. */
s32 CMMF_CMapMainSetVisitFlag(void)
{
    s16 fmapNo;
    s16 areaNo;
    s16 kind;

    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, &areaNo, &kind);
    fmapNo--;
    areaNo--;
    if (kind == 1) {
        if (fmapNo >= 14) {
            return 0;
        }
        CMMF_SetFlagBit((u32 *)0x01FFFB2C, fmapNo);
        CMMF_SetFlagBit((u32 *)0x01FFFD28, fmapNo);
    } else if (kind == 2) {
        if (fmapNo >= 27) {
            return 0;
        }
        CMMF_SetFlagBit((u32 *)0x01FFFB30, fmapNo);
        CMMF_SetFlagBit((u32 *)0x01FFFB34 + areaNo / 32 + fmapNo * 3, areaNo);
    } else {
        return 0;
    }
    return 1;
}

/* from ovl/fmap/work/port/CMMF_Rand.c */
/* Returns a random number in the inclusive range [lo, hi]. */
s32 CMMF_Rand(s32 lo, s32 hi)
{
    return (RND_Godo0() >> 1) % (u32)(hi - lo + 1) + lo;
}

/* from ovl/fmap/work/port/func_0054B0C8.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_0054B0C8(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_00587150[work->unk0](work) != 1);
}

/* from ovl/fmap/work/port/func_0054B128.c */
/* Loading task of the field map: loads the DLL, map files, sub game data and messages, then sets up the map. */
s32 func_0054B128(CmmvMainWork *work)
{
    FmapChengInfo *cheng;

    switch (work->step) {
    case 0:
        SYS_RgstDLL(D_00587148, 1, 0);
        work->bgFileId = -1;
        work->sceneFileId = -1;
        work->bgReadId = -1;
        work->sceneReadId = -1;
        work->loadFlags = 0;
        work->step = 1;
        break;
    case 1:
        if (!SYS_IsReadyDLL(D_00587148, 1)) {
            break;
        }
        work->step = 2;
    case 2:
        func_0054C1B8(work);
        work->step = 3;
        break;
    case 3:
        if (!func_0054C260(work)) {
            break;
        }
        work->step = 4;
    case 4:
        if (func_0054B368(work, D_00585C78)) {
            work->step = 5;
        }
        break;
    case 5:
        if (!func_0054B440(work)) {
            break;
        }
        work->step = 6;
    case 6:
        SUBGAMEN_LoadStart();
        work->step = 7;
        break;
    case 7:
        if (!SUBGAMEN_IsEndLoad()) {
            break;
        }
        work->step = 8;
    case 8:
        work->msgNo = func_0054B7E0(D_00585C78);
        if (!EVMF_InitMsg(work->msgNo)) {
            break;
        }
        work->step = 9;
    case 9:
        work->unk7C = func_0054B9D0(D_00585C78, -1);
        if (EVMF_InitNpcMsg(work->unk7C)) {
            work->step = 10;
        }
        break;
    case 10:
        if (!EVMF_IsUseMsg()) {
            break;
        }
        work->step = 11;
    case 11:
        cheng = (FmapChengInfo *)&work->ivent.kind;
        func_0054BB60(D_00585C78);
        MEFFECT_Init();
        EvtSet_EvtFunc(EVENT_funcM);
        LFaceAnimInit();
        MNMF_MapMenuMsgInit();
        func_0054FA08();
        func_0054F6C0(cheng, D_00585C78);
        FMAP_ChengSet(cheng);
        EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
        work->flags |= 0x80000000;
        work->flags |= 0x06000000;
        CMMV_hbgm_map = func_0054B5A0(D_00585C78, 0);
        work->unk0 = 7;
        work->step = 0;
        return 0;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0054B368.c */
/* Starts reading the current field map's background and scene files; returns 0 when a read cannot be registered. */
s32 func_0054B368(CmmvMainWork *work, s32 kind)
{
    BmapMapFileInfo *info;

    info = func_0054B4E8(kind);
    if (info->bgFileId < 0) {
        work->bgReadId = -1;
        return 1;
    }
    if (work->bgReadId < 0) {
        work->bgReadId = _DISC_RegistReadFile(info->bgFileId, 4, (u32)D_006210C8);
        if (work->bgReadId < 0) {
            return 0;
        }
        work->bgFileId = info->bgFileId;
    }
    if (info->sceneFileId < 0) {
        work->sceneReadId = -1;
        return 1;
    }
    if (work->sceneReadId < 0) {
        work->sceneReadId = _DISC_RegistReadFile(info->sceneFileId, 4, (u32)D_0062B0C8);
        if (work->sceneReadId < 0) {
            return 0;
        }
        work->sceneFileId = info->sceneFileId;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0054B440.c */
/* Waits for the field map's background and scene reads; returns 1 when both are done (and sets the scene). */
s32 func_0054B440(CmmvMainWork *work)
{
    if (work->bgReadId < 0) {
        return 1;
    }
    if (!(work->loadFlags & 1)) {
        if (DISC_ReadEndChk(work->bgReadId) != 1) {
            return 0;
        }
        work->loadFlags |= 1;
    }
    if (work->sceneReadId < 0) {
        return 1;
    }
    if (!(work->loadFlags & 2)) {
        if (DISC_ReadEndChk(work->sceneReadId) != 1) {
            return 0;
        }
        work->loadFlags |= 2;
        EvtScene_SetSceneAdr(D_0062B0C8);
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0054B4E8.c */
/* Returns the file info entry of the current field map from the table of the given kind. */
BmapMapFileInfo *func_0054B4E8(s32 kind)
{
    BmapMapFileInfo *table;
    s16 fmapNo;
    s16 mapNo;

    if (kind == 0) {
        table = D_00585CB0;
        mapNo = *(s16 *)0x01FFF57A;
    } else if (kind == 1) {
        table = D_00585CD0;
        mapNo = *(s16 *)0x01FFF57A;
    } else {
        table = D_00585F00;
        mapNo = *(s16 *)0x01FFF57A;
    }
    FMAP_getMapAreaNo(mapNo, &fmapNo, NULL, NULL);
    return &table[fmapNo - 1];
}

/* from ovl/fmap/work/port/func_0054B568.c */
/* Returns the zero-based field map number of the current map. */
s32 func_0054B568(void)
{
    s16 fmapNo;

    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, NULL, NULL);
    return fmapNo - 1;
}

/* from ovl/fmap/work/port/func_0054B5A0.c */
/* Picks the BGM of the current field map: the map's default, overridden by the first matching conditional entry. */
s32 func_0054B5A0(s32 kind, s32 checkFlag)
{
    s32 i;
    s16 result;
    s16 bgm;
    s32 hensu;
    s32 fmapNo;
    u16 mapNo;
    s16 value;
    s32 flagId;
    register s32 area __asm__("$2");
    register s32 track __asm__("$3");

    result = -1;
    mapNo = *(u16 *)0x01FFF57A;
    bgm = func_0054B4E8(kind)->unk6;
    hensu = EvtGetHensu(6);
    fmapNo = func_0054B568();
    i = 0;
    while ((area = D_00586850[i]) >= 0) {
        track = D_00586850[++i];
        if (area == fmapNo && track == bgm) {
            i++;
            switch (D_00586850[i++]) {
            case 0:
                if (hensu >= D_00586850[i + 1]) {
                    result = D_00586850[i];
                }
                break;
            case 1:
                if (mapNo >= D_00586850[i + 1] && mapNo <= D_00586850[i + 2]) {
                    result = D_00586850[i];
                }
                break;
            case 2:
                value = D_00586850[i++];
                while (D_00586850[i] >= 0) {
                    if (mapNo == D_00586850[i]) {
                        result = value;
                        break;
                    }
                    i++;
                }
                break;
            case 3:
                if (checkFlag != 0 && (*(u8 *)0x01FDDB8F & 0x80)) {
                    result = D_00586850[i];
                }
                break;
            }
        }
        while (D_00586850[i] >= 0) {
            i++;
        }
        i++;
    }
    if (result >= 0) {
        bgm = result;
    }
    if (kind == 2) {
        flagId = -1;
        switch (func_0054B568()) {
        case 8:
            flagId = 8;
            break;
        case 9:
            flagId = 9;
            break;
        case 10:
            flagId = 10;
            break;
        case 11:
            flagId = 11;
            break;
        }
        if (flagId >= 0) {
            if (EvtGetHensu((u16)flagId) == -1) {
                bgm = 0x16;
            }
        }
    }
    return bgm;
}

/* from ovl/fmap/work/port/func_0054B7E0.c */
/* Looks up the replacement for the current map's scene id in the condition table (by event variable 6 or map number). */
s32 func_0054B7E0(s32 kind)
{
    u16 mapNo;
    s32 result;
    s16 sceneId;
    s32 progress;
    s32 i;
    s16 type;
    s32 value;

    mapNo = *(u16 *)0x01FFF57A;
    result = -1;
    sceneId = func_0054B4E8(kind)->unkC;
    progress = EvtGetHensu(6);
    /* entries: scene id, condition type, parameters..., negative terminator; a 0 scene id ends the table */
    for (i = 0; (value = D_00586908[i]) != 0; i++) {
        if (value == sceneId) {
            i++;
            type = D_00586908[i];
            i++;
            switch (type) {
            case 0:
                if (D_00586908[i + 1] <= progress) {
                    result = D_00586908[i];
                }
                break;
            case 1:
                if (D_00586908[i + 1] <= mapNo && mapNo <= D_00586908[i + 2]) {
                    result = D_00586908[i];
                }
                break;
            case 4:
                if (D_00586908[i + 1] <= mapNo && mapNo <= D_00586908[i + 2]) {
                    value = D_00586908[i];
                    i += 3;
                    while (D_00586908[i] >= 0) {
                        if (D_00586908[i] <= progress) {
                            result = value;
                        }
                        i++;
                        value++;
                    }
                }
                break;
            }
        }
        while (D_00586908[i] >= 0) {
            i++;
        }
    }
    if (result < 0) {
        return sceneId;
    }
    return result;
}

/* from ovl/fmap/work/port/func_0054B9D0.c */
/* Picks the variant of the current map's id from progress (or event variable 0x1C) and stores the variant index in array 0x5F when it changed. */
s32 func_0054B9D0(s32 map, s32 prevId)
{
    s32 id;
    s32 baseId;
    s32 progress;
    s32 fmapNo;
    s32 value;
    s32 n;

    id = baseId = func_0054B4E8(D_00585C78)->unkE;
    if (id < 0) {
        return -1;
    }
    if (id == 0x643B && (u32)(*(u16 *)0x01FFF57A - 0x4D) < 14) {
        id = baseId = 0x6441;
    }
    progress = EvtGetHensu(6);
    fmapNo = func_0054B568();
    if (baseId == 0x6477) {
        value = EvtGetHensu(0x1C);
        for (n = 0; n < 6; n++) {
            if (value == D_005869A0[fmapNo][n]) {
                id = baseId + n;
                break;
            }
        }
    } else {
        for (n = 0; n < 6; n++) {
            if (D_005869A0[fmapNo][n] >= 0 && D_005869A0[fmapNo][n] < progress) {
                id = baseId + n;
            }
        }
    }
    if (id != prevId) {
        for (n = 0; n < 0x100; n++) {
            EvtSetHairetsu(0x5F, n, id - baseId);
        }
    }
    return id;
}

/* from ovl/fmap/work/port/func_0054BB60.c */
/* Sets the sound effect (reverb) depth of the current area; returns 1 when one was set from the table. */
s32 func_0054BB60(s32 kind)
{
    s16 fmapNo;
    s16 areaNo;

    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, &areaNo, NULL);
    fmapNo--;
    areaNo--;
    if (kind == 2) {
        if (fmapNo >= 27) {
            return 0;
        }
        if (areaNo < D_00586C48[fmapNo].count) {
            SND_SetEffect(D_00586C48[fmapNo].depth[areaNo]);
            return 1;
        }
    } else {
        SND_SetEffect(0);
    }
    return 0;
}

/* from ovl/fmap/work/port/func_0054BC18.c */
/* Closing sequence of the common map main task: stops sounds and effects, runs the exit wipe, closes the field map and deletes the task. */
s32 func_0054BC18(CmmvMainWork *work)
{
    s32 i;
    s32 wipe;
    s32 state;

    wipe = 0;
    if (work->mode == 0 || work->mode == 7) {
        wipe = 1;
    }
    switch (work->step) {
    case 0:
        if (*(u8 *)0x01FFFD21 == 0) {
            for (i = 0; i < 2; i++) {
                if (EvtGetHairetsu(0x66, i) == 0 && SWEF_SwEffectState() == 5 && ((s32 *)0x01FFF878)[i] >= 0) {
                    SNDDRV_StopSound(((s32 *)0x01FFF878)[i]);
                }
            }
        }
        if (SWEF_SwEffectState() == 5) {
            SND_StopAllSE();
        }
        func_0054F950(work);
        if (wipe && SWEF_SwEffectState() == 5) {
            SWEF_BlurRemove();
        }
        ESEF_ScreenEffectStop(-1);
        func_6833A0();
        work->step = 1;
        break;
    case 1:
        if (wipe) {
            SWEF_SwEffectBoot(CMMF_GetSwEffectInfo());
        } else {
            SWEF_FadeCancel();
            work->flags &= ~0x00100000;
        }
        work->step = 2;
    case 2:
        if (wipe) {
            state = SWEF_SwEffectState();
            if (state != 4 && (u32)(state - 1) >= 2) {
                break;
            }
            if (FMAP_TaskClose() != 0) {
                break;
            }
            if (SWEF_SwEffectState() != 2) {
                break;
            }
            func_0054FBC0();
            work->unk60 = *(u8 *)0x01FEFF52;
            work->unk62 = 1;
            work->unk64 |= 0xFFC0;
            func_0054FAA8(&work->unk60);
        } else {
            if (SWEF_FadeSync() != 0) {
                break;
            }
            SWEF_BlurRemove();
            func_0054FB30();
        }
        ESEF_LFilterRemove();
        ESEF_ScreenEffectStop(0x1B);
        func_0054C030(work);
        work->step = 3;
        break;
    case 3:
        if (FMAP_TaskClose() != 0) {
            break;
        }
        work->step = 4;
    case 4:
        if (wipe) {
            if (func_0054FB20() == 1) {
                break;
            }
            if (SWEF_SwEffectState() < 4) {
                break;
            }
        } else {
            FMAP_MS_close();
        }
        FMAP_sakiyomi_close();
        work->step = 5;
        break;
    case 5:
        if (FMAP_sakiyomi_closeIsEnd() == 0) {
            break;
        }
        func_0054BFF8(work);
        work->step = 6;
        break;
    case 6:
        switch (work->mode) {
        case 0:
        case 7:
            *(u8 *)0x01FFF5AE = 5;
            break;
        case 1:
        case 4:
        case 8:
            *(u8 *)0x01FFF5AE = 2;
            break;
        case 2:
        case 5:
        case 9:
            *(u8 *)0x01FFF5AE = 3;
            break;
        case 3:
        case 6:
        case 10:
            *(u8 *)0x01FFF5AE = 4;
            if (D_00585C78 == 0 && EvtGetHensu(0x22) == 1) {
                if (*(s16 *)0x01FFF870 >= 0) {
                    *(u16 *)0x01FFF872 = *(u16 *)0x01FFF870;
                } else {
                    *(u16 *)0x01FFF872 = *(u16 *)0x01FFF874;
                }
            }
            break;
        case 11:
            *(u8 *)0x01FFF5AE = 0;
            break;
        case 13:
            *(u8 *)0x01FFF5AE = 6;
            break;
        case 12:
            *(u8 *)0x01FFF5AE = 1;
            break;
        }
        SYS_DelDLL(D_00587148, 1);
        SYS_DelTask(CMMV_taskcmain);
        CMMV_taskcmain = NULL;
        break;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0054BFF8.c */
/* Final cleanup of the map main task: frees the encounter radar data, map effects, screen fade and the effect sub-system. */
void func_0054BFF8(CmmvMainWork *work)
{
    func_0054C298(work);
    MEFFECT_Term();
    SWEF_FadeCancel();
    func_0054FA68();
}

/* from ovl/fmap/work/port/func_0054C030.c */
/* Closes the event message, map menu message, pachi effect and face animation once. */
void func_0054C030(CmmvMainWork *work)
{
    if (!(work->flags & 0x08000000)) {
        work->flags |= 0x08000000;
        EVMF_ExitMsg();
        MNMF_MapMenuMsgExit();
        EVPF_PachiStop();
        HFaceAnimDelTask();
    }
}

/* from ovl/fmap/work/port/CMMF_GetSwEffectInfo.c */
/* Picks the screen-wipe effect parameters from the kinds of the (up to five) units of the party. */
u16 *CMMF_GetSwEffectInfo(void)
{
    s32 kindMask;
    s32 special;
    s32 i;
    s32 index;
    s32 unitNo;

    kindMask = 0;
    special = -1;
    for (i = 0; i < 5; i++) {
        if (((u16 *)0x01FEFF54)[i] == 0xFFFF) {
            continue;
        }
        unitNo = ((u16 *)0x01FEFF54)[i];
        /* unit records of 0x14 bytes: +0 kind, +4 attribute */
        if (*(u16 *)(unitNo * 0x14 + 0x01FEFFB4) == 0xC0) {
            special = 8;
        }
        switch (*(u16 *)(unitNo * 0x14 + 0x01FEFFB0)) {
        case 0:
        case 8:
            break;
        case 1:
        case 9:
            kindMask |= 2;
            break;
        case 2:
        case 10:
            kindMask |= 4;
            break;
        case 3:
        case 11:
            kindMask |= 8;
            break;
        case 4:
        case 12:
            kindMask |= 0x10;
            break;
        case 5:
        case 13:
            kindMask |= 0x20;
            break;
        case 6:
        case 14:
            kindMask |= 0x40;
            break;
        case 7:
        case 15:
            kindMask |= 0x80;
            break;
        }
    }
    if (kindMask & 0x40) {
        index = 6;
    } else if (kindMask & 0x20) {
        index = 5;
    } else if (kindMask & 0x80) {
        index = 7;
    } else if (kindMask & 0x10) {
        index = 4;
    } else if (kindMask & 8) {
        index = 3;
    } else if (kindMask & 4) {
        index = 2;
    } else if (kindMask & 2) {
        index = 1;
    } else {
        index = 0;
    }
    if (special >= 0) {
        index = special;
    }
    return D_00586D20[index];
}

/* from ovl/fmap/work/port/func_0054C1B8.c */
/* Registers the encounter radar data once, except on kind-1 maps and kind-2 maps past the 27th. */
s32 func_0054C1B8(CmmvMainWork *work)
{
    s16 fmapNo;
    s16 kind;

    if (work->flags & 0x20000) {
        return 1;
    }
    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, NULL, &kind);
    fmapNo--;
    if (kind == 1) {
        return 1;
    }
    if (kind == 2 && fmapNo >= 27) {
        return 1;
    }
    ENCRADAR_RegistData();
    work->flags |= 0x20000;
    return 1;
}

/* from ovl/fmap/work/port/func_0054C260.c */
/* Returns 1 once the encounter radar registration has finished (or was never started). */
s32 func_0054C260(CmmvMainWork *work)
{
    if (!(work->flags & 0x20000)) {
        return 1;
    }
    return ENCRADAR_RegistCheck() == 1;
}

/* from ovl/fmap/work/port/func_0054C298.c */
/* Frees the encounter radar data if it was registered. */
s32 func_0054C298(CmmvMainWork *work)
{
    if (!(work->flags & 0x20000)) {
        return 1;
    }
    ENCRADAR_DelData();
    return 1;
}

/* from ovl/fmap/work/port/func_0054C2D0.c */
/* Main loop step of the map: shows the entry message, wakes the field map up and then polls events every frame. */
s32 func_0054C2D0(CmmvMainWork *work)
{
    s32 msgNo;

    work->unk68 = 0;
    switch (work->step) {
    case 1:
    show_msg:
        if (EVMF_ResetMsg(work->unk7C, 1) != 0) {
            break;
        }
        goto msg_done;
    case 0:
        if (!(work->flags & 0x400)) {
            msgNo = func_0054B9D0(D_00585C78, work->unk7C);
            if (msgNo != work->unk7C) {
                work->unk7C = msgNo;
                work->step = 1;
                goto show_msg;
            }
        }
    msg_done:
        work->flags &= ~0x400;
        work->step = 2;
    case 2:
        if (!(work->flags & 0x2800000)) {
            if ((s32)work->flags < 0) {
                func_0054F890(work);
            }
            work->flags &= 0x7FFFFFFF;
        }
        if (work->flags & 0x30000000) {
            if (work->flags & 0x20000000) {
                FMAP_TaskDispOn();
                ESEF_LFilterSetDispChunk(1);
            }
            work->flags &= 0xCFFFFFFF;
        }
        work->step = 3;
        break;
    case 3:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        work->step = 4;
    case 4:
        if (work->flags & 0x2800000) {
            work->step = 5;
            break;
        }
        if (FMAP_TaskWakeup() != 2) {
            return 1;
        }
        if (D_00585C78 != 1 && !(work->unk64 & 1)) {
            work->unk60 = FMAP_GetPlayerTikei();
            work->unk62 = 0;
            work->unk64 |= 0xDF80;
            func_0054FAA8(&work->unk60);
        }
        if (!(work->unk64 & 1)) {
            ((s32 (*)(s32, s32))SWEF_BlurMake)(3, 1);
        }
        work->unk64 |= 1;
        if (work->flags & 2) {
            SNDDRV_StartSound(CMMV_hbgm_plane);
        }
        work->flags &= ~2;
        work->step = 5;
    case 5:
        if (func_0054C5F8(work) == 1) {
            FMAP_TaskSuspend();
            SWEF_BlurStop(2);
            return 0;
        }
        if (func_0054C7B0(work) == 1) {
            FMAP_TaskSuspend();
            return 1;
        }
        func_0054C560(work);
        break;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0054C560.c */
/* Accumulates walked distance and triggers the acid floor damage effect when it passes the step length. */
void func_0054C560(CmmvMainWork *work)
{
    if (D_00585C78 == 1) {
        return;
    }
    work->unk8C += FMAP_getSpeed();
    if (work->unk8C >= D_00587140[0]) {
        work->unk8C = 0;
        if (MapNaibu_AcidJikko()) {
            SWEF_BlurStart(0xE);
            SNDDRV_StartSound(0x12C);
            SNDDRV_SetVolume(0x12C, 0x23);
        }
    }
}

/* from ovl/fmap/work/port/func_0054C5F8.c */
/* Checks for a pending map event, an encounter or a menu request; returns 1 when the main loop must switch state. */
s32 func_0054C5F8(CmmvMainWork *work)
{
    s32 encount;
    s16 map;
    u32 flags;
    u32 id;

    if (work->flags & 0x2800000) {
        work->step = 0;
        work->unk0 = 7;
        return 1;
    }
    if (FMAP_IventChk(&work->ivent) == 1) {
        if (work->ivent.active & 1) {
            func_0054F798(&work->ivent);
            map = work->ivent.kind;
            if (map == D_00585C78) {
                work->step = 0;
                work->unk0 = 7;
                work->flags |= 0x200000;
            } else {
                if (map == 0) {
                    work->mode = 1;
                } else if (map == 1) {
                    work->mode = 2;
                } else {
                    work->mode = 3;
                }
                work->step = 0;
                work->unk0 = 7;
                work->flags |= 0x400000;
            }
        } else if (work->ivent.active & 0xE) {
            work->unk68 = 1;
            work->unk0 = 7;
            work->step = 0;
        }
        return 1;
    }
    encount = FMAP_EncountChk(&work->encount);
    if (encount != 0) {
        if (SWEF_FadeSync() != 0) {
            return 0;
        }
        func_0054F7F8(&work->encount);
        if (encount == 1) {
            func_0054FBC0();
            flags = work->unk64 | 0xDF80;
            __asm__ ("" : "+r"(flags));
            id = *(u8 *)0x01FEFF52;
            work->unk62 = 0;
            work->unk60 = id;
            work->unk64 = flags;
            func_0054FAA8(&work->unk60);
            return 0;
        }
        work->unk0 = 1;
        work->mode = 0;
        work->step = 0;
        return 1;
    }
    if (!(*(s8 *)0x01FFFD20 & 0x80)) {
        return 0;
    }
    *(u8 *)0x01FFFD20 &= 0x7F;
    work->unk0 = 9;
    work->step = 0;
    return 1;
}

/* from ovl/fmap/work/port/func_0054C7B0.c */
/* Marks the map visited once, then opens the menu or the map screen on a button press; returns 1 when switching state. */
s32 func_0054C7B0(CmmvMainWork *work)
{
    if (!(work->flags & 0x2000)) {
        if (*(u8 *)0x01FFFD22 != 0) {
            *(u8 *)0x01FFFD22 = 0;
            FMAP_DisebleKorijyon();
        }
        CMMF_CMapMainSetVisitFlag();
        work->flags |= 0x2000;
    }
    if (FMAP_IventStatElevator() != 1) {
        if (D_003C98C0 & 0x10) {
            SNDDRV_StartSound(0x132);
            work->step = 0;
            work->unk0 = 3;
            return 1;
        }
        if ((D_003C98C0 & 0x100) && (D_00585C78 == 0 || D_00585C78 == 2)) {
            SNDDRV_StartSound(0x132);
            work->step = 0;
            work->unk0 = 6;
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C888);

/* from ovl/fmap/work/port/func_0054CAB0.c */
/* Opens the in-map menu: turns the partner NPC towards the player, boots the menu with the right BGM and restores the NPC when it closes. */
s32 func_0054CAB0(CmmvMainWork *work)
{
    void *npc;
    s32 bgm;
    register s16 next __asm__("$3");

    switch (work->step) {
    case 0:
        SWEF_BlurStop(1);
        func_0054F950(work);
        work->flags |= 0x80000000;
        if (work->unk92 == 0) {
            npc = FMAP_getNpcData(-1, -1, work->unkA);
            FMAP_getNpcRoteto2(npc, NULL, &work->partnerRotationY, NULL);
            FMAP_setNpcMoveOFF(npc);
            FMAP_setNpcFollowOnNpc(npc, 1);
            next = 2;
            work->step = next;
            break;
        }
        if (work->unk92 == 1) {
            npc = FMAP_getNpcData(-1, -1, work->unkA);
            FMAP_getNpcRoteto2(npc, NULL, &work->partnerRotationY, NULL);
            FMAP_setNpcMoveOFF(npc);
            FMAP_setNpcLookAtNpc2(npc, 1, 1.0f / 6.0f);
            work->step = 2;
            break;
        }
    boot:
        bgm = EvtGetHairetsu(0x5C, 0);
        if (bgm < 0) {
            bgm = *(s32 *)0x01FFF878;
            if (bgm < 0) {
                bgm = CMMV_hbgm_map;
            }
        }
        CMMV_hbgm_plane = bgm;
        MNMF_MapMenuMainBoot(D_00585C78, work->unk4, work->unk8, work->unk6);
        if (work->unk4 != 5) {
            SNDDRV_StartSound(0x132);
        }
        work->step++;
        break;
    case 1:
        if (MNMF_MapMenuMainQuery() == 1) {
            break;
        }
        if (EvtGetHensu(0x12) != -1) {
            func_0054CD50(work);
            break;
        }
        if (work->unk92 == 0) {
            npc = FMAP_getNpcData(-1, -1, work->unkA);
            FMAP_setNpcMoveAUTO(npc);
            FMAP_setNpcFollowOffNpc(npc);
        }
        if (work->unk92 == 1) {
            npc = FMAP_getNpcData(-1, -1, work->unkA);
            FMAP_setNpcMoveAUTO(npc);
            FMAP_setNpcFollowOffNpc(npc);
        }
        work->unk0 = 2;
        work->step = 0;
        work->flags |= 0x400;
        break;
    case 2:
        npc = FMAP_getNpcData(-1, -1, work->unkA);
        if (FMAP_chkNpcLookAtIsEnd(npc) == 0) {
            break;
        }
        if (FMAP_chkNpcFollowIsEnd(npc) == 0) {
            break;
        }
        FMAP_playKihonMotionModel(work->unkA);
        work->step = 0;
        goto boot;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0054CD50.c */
/* Moves to the map stored in event variable 0x12 (an inn stay or save point return) and picks the next main state. */
void func_0054CD50(CmmvMainWork *work)
{
    s32 mapNo;
    s16 kind;

    mapNo = EvtGetHensu(0x12);
    EvtSetHensu(0x12, -1);
    FMAP_getMapAreaNo(mapNo, NULL, NULL, &kind);
    work->ivent.mapNo = mapNo;
    work->ivent.active = 1;
    work->ivent.unk8 = -2;
    work->ivent.kind = kind;
    func_0054F798(&work->ivent);
    EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
    FMAP_TaskDispOff();
    if (work->ivent.kind == D_00585C78) {
        work->step = 0;
        work->unk0 = 10;
        work->flags |= 0x10000;
        return;
    }
    ESEF_LFilterSetDispChunk(0);
    if (work->ivent.kind == 0) {
        work->mode = 4;
    } else if (work->ivent.kind == 1) {
        work->mode = 5;
    } else {
        work->mode = 6;
    }
    work->step = 0;
    work->unk0 = 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054CE50);

/* from ovl/fmap/work/port/func_0054D110.c */
/* Big map screen sequence: fades out the field, opens the field or dungeon big map, waits for it to close and returns. */
s32 func_0054D110(CmmvMainWork *work)
{
    switch (work->step) {
    case 0:
        SWEF_BlurStop(1);
        func_0054F950(work);
        work->flags |= 0x80000000;
        ESEF_LFilterSetDispChunk(0);
        FMAP_TaskDispOff();
        work->flags |= 0x20000000;
        SWEF_FadeOut(0xFF, 1, 0);
        work->step++;
        break;
    case 1:
        if (D_00585C78 == 0) {
            GM_OpenBigFGMap();
        } else if (D_00585C78 == 2) {
            GM_OpenBigDGMap(*(u16 *)0x01FFF57A);
        }
        work->step++;
        break;
    case 2:
        if (D_00585C78 == 0) {
            if (GM_GetJotaiBigFGMap() != 1) {
                break;
            }
        } else if (D_00585C78 == 2) {
            if (GM_GetJotaiBigDGMap() != 1) {
                break;
            }
        }
        SWEF_FadeIn(0x30, 1, 0);
        work->step++;
    case 3:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        if (D_00585C78 == 0) {
            GM_SetPadBigFGMap();
        } else if (D_00585C78 == 2) {
            GM_SetPadBigDGMap();
        }
        work->step++;
    case 4:
        if (D_00585C78 == 0) {
            if (GM_GetJotaiBigFGMap() != 4) {
                break;
            }
        } else if (D_00585C78 == 2) {
            if (GM_GetJotaiBigDGMap() != 4) {
                break;
            }
        }
        SWEF_FadeOut(0xFF, 1, 0);
        work->step++;
        break;
    case 5:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        if (D_00585C78 == 0) {
            GM_CloseBigFGMap();
        } else if (D_00585C78 == 2) {
            GM_CloseBigDGMap();
        }
        SWEF_FadeIn(0x30, 1, 0);
        work->unk0 = 2;
        work->step = 0;
        work->flags |= 0x400;
        break;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0054D360.c */
/* Map event state: starts the map's event script, runs it, then handles doors, item boxes and BGM and picks the next main state; returns 1 when the main state did not change. */
s32 func_0054D360(CmmvMainWork *work)
{
    s32 prevState;
    s32 result;
    s32 i;
    s32 stat;
    s32 hensu;
    s32 value;
    s32 mode;
    s32 next;
    s32 playBgm;
    s32 stopBgm;
    s32 open;
    s16 id;
    s16 fmapNo[2];
    s16 areaKind;

    prevState = work->unk0;
    switch (work->step) {
    case 0:
        if (!(work->ivent.active & 4) || func_0054E3C8(work->ivent.unk28) != 0) {
            func_0054F950(work);
            work->flags |= 0x80000000;
        }
        CMMV_RETURN_SAVE->unk25AF = 0;
        EvtSetHensu(0x22, 0);
        EvtSetHensu(0x23, 0);
        CMMV_RETURN_SAVE->unk2D21 = 0;
        EvtSetHairetsu(0x5C, 0, -1);
        EvtSetHairetsu(0x5C, 1, -1);
        EvtSetHensu(0x12, -1);
        if (work->ivent.active & 2) {
            work->unk86 = func_0054E000(work, work->ivent.unk30);
            if (work->flags & 0x100000) {
                D_00585C7C = (u16)CMMV_RETURN_SAVE->mapNo;
                EvtSetHensu(0x22, 1);
            }
        } else if (work->ivent.active & 4) {
            work->unk86 = func_0054E070(work, work->ivent.unk28);
            if (work->flags & 0x100000) {
                D_00585C7C = (u16)CMMV_RETURN_SAVE->mapNo;
                EvtSetHensu(0x22, 1);
            }
            EvtSetHensu(0x23, 1);
        } else if (work->ivent.active & 8) {
            work->unk86 = func_0054E120(work->ivent.unk2C);
        } else {
            if (work->flags & 0x400000) {
                EvtSetHensu(0x22, 1);
                EvtSetHensu(0, work->ivent.unk30);
                EvtSetHensu(1, 1);
                work->unk86 = 2;
            } else if (work->flags & 0x200000) {
                EvtSetHensu(0x22, 1);
                EvtSetHensu(0, work->ivent.unk30);
                EvtSetHensu(1, 1);
                work->unk86 = 2;
            } else if (work->flags & 0x5000000) {
                if (work->flags & 0x4000000) {
                    work->unk86 = 0;
                    work->flags &= ~0x4000000;
                } else if (work->flags & 0x1000000) {
                    work->unk86 = 0;
                    work->flags &= ~0x1000000;
                }
            } else if (work->flags & 0x2800000) {
                HFaceAnimInit();
                HFaceAnimRegistTask();
                EVPF_PachiStart();
                    if (work->flags & 0x2000000) {
                    work->unk86 = 1;
                    work->flags &= ~0x2000000;
                } else if (work->flags & 0x800000) {
                    work->unk86 = 1;
                    work->flags &= ~0x800000;
                }
            } else if (work->flags & 0x80000) {
                EvtSetHensu(0, D_6A6618.unk2);
                EvtSetHensu(1, D_6A6618.unk0 != 1);
                EvtSetHensu(2, 4);
                value = -1;
                if (D_6A6618.unk6 == 1) {
                    value = D_6A6618.unk4;
                }
                EvtSetHensu(3, value);
                work->unk86 = 3;
            }
        }
        if ((work->ivent.active & 0xE) && !(work->flags & 0x100000)) {
            /* the original passes an argument (0) that func_0054F870 does not take */
            ((void (*)(s32))func_0054F870)(0);
        }
        CPT_RgstTask();
        EVTHI_StartEvent(D_006210C8, D_00585CA0[D_00585C78][work->unk86]);
        work->step++;
    case 1:
        result = EVTHI_EventMain();
        if (result == 0) {
            break;
        }
        if (result == 1) {
            CPT_DelTask();
            if (work->unk86 == 0) {
                if (CMMV_RETURN_SAVE->unk2D21 != 0) {
                    CMMV_hbgm_map = func_0054B5A0(D_00585C78, 0);
                    CMMV_RETURN_SAVE->unk2D21 = 0;
                } else {
                    s32 bgm[2] = { -1, -1 };

                    CMMV_hbgm_map = func_0054B5A0(D_00585C78, 0);
                    for (i = 0; i < 2; i++) {
                        if (EvtGetHairetsu(0x66, i) == 0) {
                            bgm[i] = EvtGetHairetsu(0x5C, i);
                            if (bgm[i] != -1) {
                                stat = SNDDRV_GetStat(bgm[i]);
                                if (stat == 0 || stat == 4 || stat == 5) {
                                    CMMV_RETURN_SAVE->bgm[i] = bgm[i];
                                    SNDDRV_StartSound(bgm[i]);
                                }
                            }
                        }
                    }
                    if (bgm[0] < 0 && EvtGetHairetsu(0x66, 0) == 0) {
                        if (work->flags & 4) {
                            CMMV_RETURN_SAVE->bgm[0] = CMMV_hbgm_plane;
                            SNDDRV_StartSound(CMMV_hbgm_plane);
                        } else if ((work->flags & 1) || CMMV_RETURN_SAVE->bgm[0] < 0
                                   || (stat = SNDDRV_GetStat(CMMV_RETURN_SAVE->bgm[0]), stat == 0 || stat == 4 || stat == 5)) {
                            CMMV_RETURN_SAVE->bgm[0] = CMMV_hbgm_map;
                            SNDDRV_StartSound(CMMV_hbgm_map);
                        }
                    }
                }
                work->flags &= ~5;
            }
            if (work->flags & 0x700000) {
                if (EvtGetHensu(0x22) == 0) {
                    work->flags &= ~0x700000;
                    if (D_00585C7C >= 0) {
                        CMMV_RETURN_SAVE->mapNo = D_00585C7C;
                    }
                    work->ivent.active = 0;
                    goto map_main;
                }
                if (CMMV_RETURN_SAVE->unk25AF == 0) {
                    if (work->flags & 0x100000) {
                        FMAP_IventOpenDoor(work->ivent.unk30, (FmapChengInfo *)&work->ivent.kind);
                        func_0054F798(&work->ivent);
                        ESEF_ScreenEffectStart(0xB);
                    }
                    goto change_map;
                }
            }
            work->flags &= ~0x400000;
            if (CMMV_RETURN_SAVE->unk25AF == 0) {
                work->flags &= ~0x100000;
                if (FMAP_TaskStatusChk() == 0) {
                    SWEF_SetLFilterForBattle(0);
                    work->step = 3;
                    break;
                }
                if (work->unk86 == 1 && (work->flags & 0x1000)) {
                    work->step = 0;
                    work->unk0 = 13;
                    break;
                }
                if (work->flags & 0x200000) {
                    work->step = 0;
                    work->unk0 = 10;
                    break;
                }
                if (work->flags & 0x80000) {
                    work->step = 0;
                    work->unk0 = 8;
                    break;
                }
                if (work->ivent.active & 8) {
                    if (CMMV_RETURN_SAVE->unk2D22 == 0 && D_00585C78 == 2
                        && func_0054E168(work->ivent.unk2C, &work->unk4, &work->unk8, &work->unk6, &work->unk92, 5) == 1) {
                        work->unk0 = 4;
                        work->unkA = work->ivent.unk2C;
                        work->step = 0;
                        break;
                    }
                    if (EvtGetHensu(0x56) == 0
                        && func_0054E448(work->ivent.unk2C, &work->unk4, &work->unk8, &work->unk6) == 1) {
                        work->step = 0;
                        work->unk0 = 13;
                        break;
                    }
                }
                hensu = EvtGetHensu(0x23);
                if (hensu == 1 && (work->ivent.active & 4)) {
                    id = work->ivent.unk28;
                    if ((work->unk6C = func_0054E2E8(id)) != 0) {
                        work->unk0 = 9;
                        work->step = 0;
                        work->flags |= 0x8000;
                        break;
                    }
                    if ((work->unk74 = CMMF_DoEvent_CheckItemBox(id)) != 0 && func_0054E3C8(id) == hensu) {
                        work->unk0 = 9;
                        work->step = 0;
                        work->flags |= 0x4000;
                        break;
                    }
                    if ((GLB_DATA->unkB8F & 0x7F) && (u16)CMMV_RETURN_SAVE->mapNo == 0
                        && CMMV_RETURN_SAVE->unk2D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
                        if (GLB_DATA->unkB8F & 0x80) {
                            stopBgm = EvtGetHairetsu(0x5C, 0);
                            playBgm = 3;
                            if (stopBgm < 0) {
                                stopBgm = CMMV_RETURN_SAVE->bgm[0];
                                if (stopBgm < 0) {
                                    stopBgm = CMMV_hbgm_map;
                                }
                            }
                        } else {
                            playBgm = EvtGetHairetsu(0x5C, 0);
                            stopBgm = 3;
                            if (playBgm < 0) {
                                playBgm = CMMV_hbgm_map;
                            }
                        }
                        /* stat 1 and 2: the sound is playing */
                        if (playBgm < 0 || (u32)(SNDDRV_GetStat(playBgm) - 1) >= 2) {
                            if (stopBgm >= 0 && (u32)(SNDDRV_GetStat(stopBgm) - 1) < 2) {
                                SNDDRV_StopSound(stopBgm);
                            }
                            CMMV_hbgm_plane = playBgm;
                            if (playBgm >= 0) {
                                stat = SNDDRV_GetStat(playBgm);
                                if (stat == 0 || stat == 4 || stat == 5) {
                                    CMMV_RETURN_SAVE->bgm[0] = CMMV_hbgm_plane;
                                    work->flags |= 2;
                                    goto wakeup;
                                }
                            }
                        }
                    }
                }
            map_main:
                if (func_0054C7B0(work) != 1) {
                wakeup:
                    FMAP_TaskWakeup();
                    work->step = 0;
                    work->unk0 = 2;
                } else if (work->unk86 == 1) {
                    /* the original passes a second argument (1) that SWEF_BlurMake does not take */
                    ((s32 (*)(s32, s32))SWEF_BlurMake)(3, 1);
                }
            } else {
                work->ivent.active = 0;
                switch (CMMV_RETURN_SAVE->unk25B0) {
                case 4:
                    next = 7;
                    goto set_mode;
                case 2:
                case 3:
                    FMAP_getMapAreaNo(CMMV_RETURN_SAVE->mapNo, NULL, NULL, &areaKind);
                    if (areaKind == 0) {
                        work->ivent.kind = 0;
                    } else if (areaKind == 1) {
                        work->ivent.kind = 1;
                    } else {
                        work->ivent.kind = 2;
                    }
                change_map:
                    EvtSetHensu(0x13, (u16)CMMV_RETURN_SAVE->mapNo);
                    func_0054E158(&work->ivent);
                    FMAP_getMapAreaNo(CMMV_RETURN_SAVE->mapNo, &fmapNo[0], NULL, NULL);
                    fmapNo[1] = -1;
                    if (D_00585C7C >= 0) {
                        FMAP_getMapAreaNo(D_00585C7C, &fmapNo[1], NULL, NULL);
                    }
                    if (fmapNo[0] >= 0x1B) {
                        D_00585C7C = (u16)CMMV_RETURN_SAVE->mapNo;
                    }
                    if (work->ivent.kind == D_00585C78 && fmapNo[0] == fmapNo[1]) {
                        work->step = 0;
                        work->unk0 = 10;
                        break;
                    }
                    if (CMMV_RETURN_SAVE->unk25B0 == 3 && CMMV_RETURN_SAVE->unk25AF != 0) {
                        work->step = 0;
                        work->unk0 = 10;
                        work->flags |= 0x10000;
                        break;
                    }
                    if (work->ivent.kind == 0) {
                        work->mode = 8;
                    } else if (work->ivent.kind == 1) {
                        work->mode = 9;
                    } else {
                        work->mode = 10;
                    }
                    if (work->flags & 0x100000) {
                        work->step = 0;
                        work->unk0 = 11;
                        break;
                    }
                    ESEF_LFilterRemove();
                    work->step = 0;
                    work->unk0 = 1;
                    break;
                case 0:
                    next = 11;
                    goto set_mode;
                case 1:
                    next = 13;
                    goto set_mode;
                case 6:
                    next = 12;
                set_mode:
                    work->mode = next;
                    next = 1;
                    work->step = 0;
                    work->unk0 = next;
                    break;
                case 5:
                    mode = -1;
                    if (work->ivent.unk28 == 0xC) {
                        mode = EvtGetHensu(7) == 0 ? 4 : 0;
                    }
                    if (func_0054E168(work->ivent.unk28, &work->unk4, &work->unk8, &work->unk6, &work->unk92, mode) != 1) {
                        goto map_main;
                    }
                    work->unkA = work->ivent.unk28;
                    if (EvtGetHensu(0) >= 0) {
                        work->step = 0;
                        work->unk0 = 4;
                    } else {
                        work->step = 0;
                        work->unk0 = 5;
                    }
                    break;
                }
            }
        } else if (result == 2) {
            work->step = 0;
            work->unk0 = 12;
        }
        break;
    case 2:
        EVTHI_RestartEvent(D_006210C8, work->unk86);
        work->step--;
        break;
    case 3:
        if (FMAP_TaskOpen() != 1) {
            if (work->unk86 == 0 && (work->flags & 0x1000)) {
                open = 1;
                if (work->flags & 0x800) {
                    open = EvtGetHensu(0x57);
                    if (open == 0) {
                        work->flags &= ~0x1800;
                    }
                    MNMF_GSysMenuMainSend(open);
                }
                if (open != 0) {
                    work->flags |= 0x800;
                }
            }
            work->unk0 = 2;
            work->flags &= ~0x2000;
            work->step = 0;
        }
        break;
    }
    return work->unk0 == prevState;
}

/* from ovl/fmap/work/port/func_0054E000.c */
/* Event handler: marks the work when the target is a kind-2 id, then stores the id in event variables 0/1. */
s16 func_0054E000(CmmvMainWork *work, s16 id)
{
    if (FMAP_ChkID(id) == 2) {
        work->flags |= 0x100000;
    }
    EvtSetHensu(0, id);
    EvtSetHensu(1, 1);
    return 2;
}

/* from ovl/fmap/work/port/func_0054E070.c */
/* Event handler: stores the id in event variable 0 and clears variable 1; a kind-2 target also marks the work. */
s16 func_0054E070(CmmvMainWork *work, s16 id)
{
    s16 ret;

    ret = 2;
    if (id == 0x2E4 || id == 0x2E5) {
        EvtSetHensu(0, id);
        EvtSetHensu(1, 0);
    } else {
        switch (FMAP_ChkID(id)) {
        case 11:
            EvtSetHensu(0, id);
            EvtSetHensu(1, 0);
            break;
        case 2:
            work->flags |= 0x100000;
            /* fall through */
        default:
            EvtSetHensu(0, id);
            EvtSetHensu(1, 0);
            break;
        }
    }
    return ret;
}

/* from ovl/fmap/work/port/func_0054E120.c */
/* Event handler: stores the id in event variable 0 and sets variable 1. */
s16 func_0054E120(s16 id)
{
    EvtSetHensu(0, id);
    EvtSetHensu(1, 1);
    return 2;
}

/* from ovl/fmap/work/port/func_0054E158.c */
/* Marks the event info as active. */
void func_0054E158(FmapIventInfo *info)
{
    info->active = 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E168);

/* from ovl/fmap/work/port/func_0054E2E8.c */
/* Returns the event NPC entry with this id on the current map, or 0. */
s32 func_0054E2E8(s16 id)
{
    s32 count;
    EvmfNpcInfo *npc;
    s32 i;

    npc = EVMF_GetNpcInfo(&count);
    for (i = 0; i < count; i++, npc++) {
        if (npc->mapId == GLB_DATA->unk2257A && npc->id == id) {
            return (s32)npc;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/CMMF_DoEvent_CheckItemBox.c */
/* Returns the event item box entry with this id, or 0. */
s32 CMMF_DoEvent_CheckItemBox(s16 id)
{
    s32 count;
    EvmfItemBoxInfo *box;
    s32 i;

    box = EVMF_GetItemBoxInfo(&count);
    for (i = 0; i < count; i++, box++) {
        if (box->id == id) {
            return (s32)box;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_0054E3C8.c */
/* Returns 1 if the item box with this id is still closed (its flag in event array 0x60-0x62 is clear). */
s32 func_0054E3C8(s16 id)
{
    EvmfItemBoxInfo *box;
    s32 flag;
    s32 bit;
    s32 block;

    box = (EvmfItemBoxInfo *)CMMF_DoEvent_CheckItemBox(id);
    if (box == NULL) {
        return 1;
    }
    flag = box->id - 2000;
    block = flag / 256;
    bit = flag % 256;
    if (block == 0) {
        block = 0x60;
    } else if (block == 1) {
        block = 0x61;
    } else {
        block = 0x62;
    }
    return EvtGetHairetsu(block, bit) == 0;
}

/* from ovl/fmap/work/port/func_0054E448.c */
/* Looks up id in the table D_00596210 (ended by a negative id) and returns its three values; 0 when not found. */
s32 func_0054E448(s16 id, u16 *out6, u16 *out2, u16 *out4)
{
    s32 i;
    s16 cur;

    if (id == 0x4E8 || id == 0x4EC) {
        return 0;
    }
    for (i = 0; (cur = D_005870D0[i].id) >= 0; i++) {
        if (cur == id) {
            *out2 = D_005870D0[i].unk2;
            *out4 = D_005870D0[i].unk4;
            *out6 = D_005870D0[i].unk6;
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E4D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E930);

/* from ovl/fmap/work/port/func_0054E9E8.c */
/* Fills the event info with the destination map of the current map entry (and its start position); returns 0 when there is none. */
s32 func_0054E9E8(FmapIventInfo *info)
{
    BmapMapFileInfo *entry;
    CmmaTwnPlane *plane;
    u16 mapNo;

    entry = NULL;
    info->active = 0;
    plane = NULL;
    if (D_6A6618.unk6 == 1) {
        entry = &D_00585CD0[D_6A6618.unk4];
        if (EvtGetHensu(0x5B) == 0) {
            plane = &CMMA_mapplace_twn_plane[D_6A6618.unk4];
        }
    } else if (D_6A6618.unk6 == 2) {
        entry = &D_00585F00[func_0054B568()];
    }
    if (entry != NULL) {
        info->active = 1;
        info->kind = entry->unk0;
        info->mapNo = entry->unk2;
        info->unk8 = entry->unk4;
        if (D_6A6618.unk6 == 2) {
            switch ((s16)entry->unk4) {
            case 0xDB2:
            case 0xDB4:
            case 0xDB5:
            case 0xDB6:
            case 0xDB8:
            case 0xDBA:
            case 0xDBC:
            case 0xDC7:
                mapNo = *(u16 *)0x01FFF872;
                if ((u32)(mapNo - 0xDAC) < 0x22) {
                    info->unk8 = mapNo;
                }
                break;
            }
        }
        if (plane != NULL) {
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[0] = plane->pos[0];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[1] = plane->pos[1];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[2] = plane->pos[2];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[0] = plane->rot[0];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[1] = plane->rot[1];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[2] = plane->rot[2];
        }
        return 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054EB78);

/* from ovl/fmap/work/port/func_0054F058.c */
/* Gives the contents of an item box (item, MS or money); returns the message for a failure, or -1. */
s32 func_0054F058(s32 kind, s32 *itemNo, s32 *count)
{
    s32 msg;
    s32 money;
    GlbItemRow *row;

    msg = -1;
    switch (kind) {
    case 0 ... 4:
        *count = MMSF_ApplyItemCount(*itemNo, *count);
        if (*count < 0) {
            msg = 0x1276;
        } else if (kind == 2) {
            row = GLB_ITEM_ROW(*itemNo);
            if (GLB_ITEM_KIND(row) == kind && GLB_DATA->unkF6A8[GLB_ITEM_INFONO(row)].unk0 == 0) {
                func_678928(-1, 9, *itemNo);
            }
        } else if (kind == 4) {
            if (MNMF_GSysCreateStockMS(*itemNo, 1) == 0) {
                msg = 0x1276;
            }
        }
        break;
    case 5:
        if (GLB_DATA->unk0 > 999998 && *itemNo > 0) {
            msg = 0x129C;
        } else {
            money = *itemNo;
            if (GLB_DATA->unk0 + money > 999999) {
                money = 999999 - GLB_DATA->unk0;
            } else if (GLB_DATA->unk0 + money < 0) {
                money = -GLB_DATA->unk0;
            }
            GLB_DATA->unk0 += money;
            *itemNo = money;
        }
        break;
    }
    return msg;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F1E0);

/* from ovl/fmap/work/port/func_0054F508.c */
/* Main state 11: waits for screen effect 11 to end, hides the field map and goes back to main state 1. */
s32 func_0054F508(CmmvMainWork *work)
{
    if (work->step != 0) {
        return 1;
    }
    if (ESEF_ScreenEffectQuery(0xB) != 0) {
        return 1;
    }
    FMAP_TaskDispOff();
    ESEF_LFilterRemove();
    work->step = 0;
    work->unk0 = 1;
    return 0;
}

/* from ovl/fmap/work/port/func_0054F568.c */
/* Main state 12: switches to main state 7 (step 2) and reports that the frame continues. */
s32 func_0054F568(CmmvMainWork *work)
{
    if (work->step == 0) {
        work->unk0 = 7;
        work->step = 2;
        return 0;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0054F590.c */
/* Main state 13: runs the system menu; when it asks for a map change, sets up the move to the chosen map. */
s32 func_0054F590(CmmvMainWork *work)
{
    s32 result;
    s32 stock;

    switch (work->step) {
    case 0:
        if (work->flags & 0x1000) {
            work->step++;
            work->flags &= ~0x1800;
        } else {
            func_0054F950(work);
            work->flags |= 0x80000000;
            MNMF_GSysMenuMainBoot(work->unk8, work->unk6);
            SNDDRV_StartSound(0x132);
            work->step++;
        }
        break;
    case 1:
        result = MNMF_GSysMenuMainQuery();
        if (result == 1) {
            break;
        }
        if (result == 2) {
            CMMV_RETURN_SAVE->mapNo = work->unk4;
            SL_LAST_SAVE->unk2870 = -2;
            D_00585C7C = (u16)CMMV_RETURN_SAVE->mapNo;
            work->ivent.active = 1;
            work->ivent.kind = 2;
            work->flags |= 0x11000;
            stock = MNMF_GSysMenuMainStockIndex();
            if (stock >= 0) {
                EvtSetHensu(0, stock + 0x41A);
            }
            work->step = 0;
            work->unk0 = 10;
        } else {
            work->unk0 = 2;
            work->step = 0;
        }
        break;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_0054F6C0.c */
/* Fills a map change request for the given kind from the saved return map and position. */
void func_0054F6C0(FmapChengInfo *info, s32 kind)
{
    register s32 signedKind __asm__("$3");
    register u32 upper __asm__("$2");
    register s32 change __asm__("$2");
    register u32 mapNo __asm__("$2");

    upper = (u32)kind << 16;
    signedKind = (s32)upper >> 16;
    info->unk0 = kind;
    if (signedKind != 0) {
        /* The retail routine retains this otherwise unused change marker. */
        __asm__ volatile ("addiu %0, $0, 1" : "=r"(change) : "r"(signedKind));
    }
    mapNo = *(u16 *)0x01FFF57A;
    info->unk2 = mapNo;
    __asm__ volatile ("" : : : "memory");
    info->unk4 = SL_LAST_SAVE->unk2870;
    info->pos[0] = CMMV_RETURN_SAVE->pos[0];
    info->pos[1] = CMMV_RETURN_SAVE->pos[1];
    info->pos[2] = CMMV_RETURN_SAVE->pos[2];
    info->rot[0] = CMMV_RETURN_SAVE->rot[0];
    info->rot[1] = CMMV_RETURN_SAVE->rot[1];
    info->rot[2] = CMMV_RETURN_SAVE->rot[2];
}

/* from ovl/fmap/work/port/func_0054F728.c */
/* Saves the player's current field map and position as the map to return to (previous map kept in D_00594DBC). */
void func_0054F728(void)
{
    FmapChengInfo info;

    FMAP_ChengGet(&info);
    D_00585C7C = (u16)CMMV_RETURN_SAVE->mapNo;
    CMMV_RETURN_SAVE->mapNo = info.unk2;
    CMMV_RETURN_SAVE->unk2870 = -1;
    CMMV_RETURN_SAVE->pos[0] = info.pos[0];
    CMMV_RETURN_SAVE->pos[1] = info.pos[1];
    CMMV_RETURN_SAVE->pos[2] = info.pos[2];
    CMMV_RETURN_SAVE->rot[0] = info.rot[0];
    CMMV_RETURN_SAVE->rot[1] = info.rot[1];
    CMMV_RETURN_SAVE->rot[2] = info.rot[2];
}

/* from ovl/fmap/work/port/func_0054F798.c */
/* Sets the map to return to (map number, entry point and position) from a map event (previous map kept in D_00594DBC). */
void func_0054F798(FmapIventInfo *info)
{
    D_00585C7C = (u16)CMMV_RETURN_SAVE->mapNo;
    CMMV_RETURN_SAVE->mapNo = info->mapNo;
    CMMV_RETURN_SAVE->unk2874 = CMMV_RETURN_SAVE->unk2870 = info->unk8;
    CMMV_RETURN_SAVE->pos[0] = info->pos[0];
    CMMV_RETURN_SAVE->pos[1] = info->pos[1];
    CMMV_RETURN_SAVE->pos[2] = info->pos[2];
    CMMV_RETURN_SAVE->rot[0] = info->rot[0];
    CMMV_RETURN_SAVE->rot[1] = info->rot[1];
    CMMV_RETURN_SAVE->rot[2] = info->rot[2];
}

/* from ovl/fmap/work/port/func_0054F7F8.c */
/* Stores an encounter team in the game data, saves the return map and sets event variable 0x13 to the map number. */
void func_0054F7F8(FmapEncountTeam *team)
{
    s32 i;

    GLB_DATA->unk12F52 = team->unk0;
    GLB_DATA->unk12F53 = 0xFF;
    GLB_DATA->unk12F5E = 0;
    for (i = 0; i < 5; i++) {
        GLB_DATA->unk12F54[i] = team->unk2[i];
    }
    func_0054F728();
    EvtSetHensu(0x13, GLB_DATA->unk2257A);
}

/* from ovl/fmap/work/port/func_0054F870.c */
/* Removes the fade task and its resources. */
void func_0054F870(void)
{
    func_0054F728();
}

/* from ovl/fmap/work/port/func_0054F890.c */
/* Opens the small field or dungeon map (and the encounter radar when enabled) if the minimap is switched on. */
void func_0054F890(CmmvMainWork *work)
{
    if (GLB_DATA->unk225AC == 0) {
        return;
    }
    if (work->flags & 0x40000000) {
        return;
    }
    work->flags |= 0x40000000;
    if (D_00585C78 == 0) {
        GM_OpenSmallFGMap();
        if (work->flags & 0x20000) {
            ENCRADAR_Open();
        }
    } else if (D_00585C78 == 2) {
        GM_OpenSmallDGMap(GLB_DATA->unk2257A);
        if (work->flags & 0x20000) {
            ENCRADAR_Open();
        }
    }
}

/* from ovl/fmap/work/port/func_0054F950.c */
/* Closes the small field or dungeon map (and the encounter radar when enabled) if it is open. */
void func_0054F950(CmmvMainWork *work)
{
    if (GLB_DATA->unk225AC == 0) {
        return;
    }
    if (!(work->flags & 0x40000000)) {
        return;
    }
    work->flags &= ~0x40000000;
    if (D_00585C78 == 0) {
        GM_CloseSmallFGMap();
        if (work->flags & 0x20000) {
            ENCRADAR_Close();
        }
    } else if (D_00585C78 == 2) {
        GM_CloseSmallDGMap();
        if (work->flags & 0x20000) {
            ENCRADAR_Close();
        }
    }
}

/* from ovl/fmap/work/port/func_0054FA08.c */
/* Starts the map's preloading and loader tasks (battle loaders only when not in a town). */
void func_0054FA08(void)
{
    FMAP_sakiyomi_open();
    SLC_InitLoadBg();
    SLC_InitLoadCamera();
    SMENU_LoadInit();
    LDMS_TaskStart(0xFF);
    if (D_00585C78 != 1) {
        LDBA_TaskStart(0xFF);
        LDBE_TaskStart(0xFF);
    }
}

/* from ovl/fmap/work/port/func_0054FA68.c */
/* Closes the loader tasks started by func_005555B8. */
void func_0054FA68(void)
{
    LDMS_TaskClose();
    if (D_00585C78 != 1) {
        LDBA_TaskClose();
        LDBE_TaskClose();
    }
}

/* from ovl/fmap/work/port/func_0054FAA8.c */
/* Starts the effect task for a request (if not already running) and hands it the request. */
void func_0054FAA8(s16 *arg)
{
    CmmvEffectReq *req = (CmmvEffectReq *)arg;
    Task *task;

    req->unk8 = 0;
    if (D_00585C74 == NULL) {
        task = SYS_RgstTask(func_0054FBE0, 0x10, 0x64);
        memset(task->state, 0, 0x10);
        D_00585C74 = task;
        *(CmmvEffectReq **)task->state = req;
    }
}

/* from ovl/fmap/work/port/func_0054FB20.c */
/* Returns 1 while the sub-screen main task exists. */
s32 func_0054FB20(void)
{
    return D_00585C74 != NULL;
}

/* from ovl/fmap/work/port/func_0054FB30.c */
/* Aborts the load task: marks the request done, cancels every load step and deletes the task. */
void func_0054FB30(void)
{
    CmmvLoadWork *work;
    CmmvLoadStep *step;

    if (D_00585C74 != NULL) {
        work = (CmmvLoadWork *)D_00585C74->state;
        work->unk8 = 0;
        work->req->unk4 |= 6;
        for (step = D_00587188; step->start != NULL; step++) {
            step->cancel((CmmvLoadWork *)D_00585C74->state);
        }
        SYS_DelTask(D_00585C74);
        D_00585C74 = NULL;
    }
}

/* from ovl/fmap/work/port/func_0054FBC0.c */
/* Removes the fade task and its resources. */
void func_0054FBC0(void)
{
    func_0054FB30();
}

/* from ovl/fmap/work/port/func_0054FBE0.c */
/* Load task: runs the load step table (start, poll, finish per step) and deletes itself after the last step. */
void func_0054FBE0(Task *task)
{
    CmmvLoadWork *work = (CmmvLoadWork *)D_00585C74->state;
    s32 ret;
    s32 again;

    switch (work->phase) {
    case 0:
    start:
        if (work->req->unk8 != 0) {
            return;
        }
        ret = D_00587188[work->step].start(work);
        if (ret < 0) {
            return;
        }
        if (ret == 0) {
            again = 1;
            break;
        }
        work->phase = 1;
        return;
    case 1:
        if (D_00587188[work->step].poll(work) == 0) {
            return;
        }
        work->phase = 2;
    case 2:
        again = D_00587188[work->step].finish(work) == 0;
        break;
    default:
        return;
    }
    work->phase = 0;
    work->step++;
    if (D_00587188[work->step].start == NULL) {
        SYS_DelTask(D_00585C74);
        D_00585C74 = NULL;
        return;
    }
    if (again) {
        goto start;
    }
}

/* from ovl/fmap/work/port/func_0054FD38.c */
/* Load step "background": starts loading the requested BG once the request allows it. */
s32 func_0054FD38(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    u32 flags = req->unk4;
    s32 build;

    if (!(flags & 0x8000)) {
        return 0;
    }
    build = req->unk2 != 0;
    if (req->unk2 != 0 && (s32)flags < 0) {
        return 0;
    }
    SLC_StartLoadBg(work->req->unk0, build);
    work->unkE = build;
    return 1;
}

/* from ovl/fmap/work/port/func_0054FDA8.c */
/* Load step "background": returns 1 once the BG load has finished. */
s32 func_0054FDA8(CmmvLoadWork *work)
{
    return SLC_LoadIsEndBg() == 1;
}

/* from ovl/fmap/work/port/func_0054FDD0.c */
/* Load step "background": flags the request as having its built BG ready. */
s32 func_0054FDD0(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x80000000;
    }
    return 0;
}

/* from ovl/fmap/work/port/func_0054FE00.c */
/* Load step "background": cancels the BG load. */
s32 func_0054FE00(CmmvLoadWork *work)
{
    SLC_CancelLoadBg();
    return 1;
}

/* from ovl/fmap/work/port/func_0054FE20.c */
/* Load step "camera": starts loading the camera data once the request allows it. */
s32 func_0054FE20(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    u32 flags = req->unk4;
    s32 mode;

    if (!(flags & 0x4000)) {
        return 0;
    }
    mode = req->unk2 != 0;
    if (req->unk2 != 0 && (flags & 0x40000000)) {
        return 0;
    }
    SLC_StartLoadCamera(mode);
    work->unkE = mode;
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FE88);

/* from ovl/fmap/work/port/func_0054FEB0.c */
/* Load step "camera": flags the request as having its camera data ready. */
s32 func_0054FEB0(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x40000000;
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FED8);

/* from ovl/fmap/work/port/func_0054FEF8.c */
/* Load step "MS models": starts loading the model of the current unit slot, skipping slots not requested. */
s32 func_0054FEF8(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    s32 alt;

    if (!(req->unk4 & (0x2000 >> work->unk8)) || GLB_DATA->unkB89[work->unk8] == 0xFF
        || ((alt = req->unk2 != 0, req->unk2 != 0) && (req->unk4 & (0x20000000 >> work->unk8)))) {
        work->unk8++;
        return 0;
    }
    LDMS_SetModel(work->unk8 + 1, work->unk8, alt, 0xF);
    work->unkE = alt;
    return 1;
}

/* from ovl/fmap/work/port/func_0054FFB0.c */
/* Load step "MS models": returns 1 once the current slot's model is loaded (state 2 or 3). */
s32 func_0054FFB0(CmmvLoadWork *work)
{
    return (u8)(LDMS_GetMSStat(work->unk8 + 1) - 2) < 2;
}

/* from ovl/fmap/work/port/func_0054FFE0.c */
/* Load step "MS models": marks the slot's alternate model as loaded and moves on to the next slot. */
s32 func_0054FFE0(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x20000000 >> work->unk8;
    }
    work->unk8++;
    return 0;
}

/* from ovl/fmap/work/port/func_00550028.c */
/* Load step "MS models": cancels the current slot's model load if it was requested, then moves on. */
s32 func_00550028(CmmvLoadWork *work)
{
    if (work->req->unk4 & (8 >> work->unk8)) {
        LDMS_LoadCancel(work->unk8 + 1);
    }
    work->unk8++;
    return 1;
}

/* from ovl/fmap/work/port/func_00550088.c */
/* Load step "battle animation": starts the battle animation load if requested and not already built. */
s32 func_00550088(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    u32 flags = req->unk4;
    s32 alt;

    if (!(flags & 0x400)) {
        return 0;
    }
    alt = req->unk2 != 0;
    if (req->unk2 != 0 && (flags & 0x4000000)) {
        return 0;
    }
    LDBA_SetBtlAnm(alt);
    work->unkE = alt;
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005500F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550118);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550140);

/* from ovl/fmap/work/port/func_00550160.c */
/* Load step "battle effects": starts the battle effect load if requested and not already built. */
s32 func_00550160(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    u32 flags = req->unk4;
    s32 alt;

    if (!(flags & 0x200)) {
        return 0;
    }
    alt = req->unk2 != 0;
    if (req->unk2 != 0 && (flags & 0x2000000)) {
        return 0;
    }
    LDBE_SetBtlEff(alt);
    work->unkE = alt;
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005501C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005501F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550218);

/* from ovl/fmap/work/port/func_00550238.c */
/* Load step "status menu": starts the status menu data load if requested and not already built. */
s32 func_00550238(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    u32 flags = req->unk4;
    s32 alt;

    if (!(flags & 0x100)) {
        return 0;
    }
    alt = req->unk2 != 0;
    if (req->unk2 != 0 && (flags & 0x1000000)) {
        return 0;
    }
    SMENU_LoadStart(alt);
    work->unkE = alt;
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005502A0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005502C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005502F0);

/* from ovl/fmap/work/port/func_00550310.c */
/* Load step "file 4": registers the read of file 4 if requested and not yet in the FIFO; -1 on failure. */
s32 func_00550310(CmmvLoadWork *work)
{
    if (!(work->req->unk4 & 0x80) || FIFO_CheckID(4, 0) == 1) {
        return 0;
    }
    work->unkA = _DISC_RegistReadFile(4, 2, 0);
    if (work->unkA < 0) {
        return -1;
    }
    work->unkC = 1;
    return 1;
}

/* from ovl/fmap/work/port/func_00550390.c */
/* Load step "file 4" wait: once the read is done, clears the reading flag and expands file 4; 1 when finished. */
s32 func_00550390(CmmvLoadWork *work)
{
    if (DISC_ReadEndChk(work->unkA) != 1) {
        return 0;
    }
    work->unkC = 0;
    DISC_RegistTenkai(4, 1, 0);
    return 1;
}

/* from ovl/fmap/work/port/func_005503E0.c */
/* Load step "file 4" update: nothing to do. */
s32 func_005503E0(CmmvLoadWork *work)
{
    return 0;
}

/* from ovl/fmap/work/port/func_005503E8.c */
/* Load step "file 4" cleanup: cancels the read if it is still running. */
s32 func_005503E8(CmmvLoadWork *work)
{
    if (work->unkC != 0) {
        DISC_ReadCancel(work->unkA);
    }
    return 1;
}

/* from ovl/fmap/work/port/CPT_RgstTask.c */
/* Creates the cockpit task: five model slots with their scene space and two lights each, the cockpit cameras and the effect slots. */
void CPT_RgstTask(void)
{
    u8 kinds[2] = { 0, 1 };
    CptWork *work;
    B3dLightSlot *light;
    B3dCameraParam *cam;
    s32 i;
    s32 j;
    s32 lightNo;

    D_0062C0C8 = SYS_RgstTask(func_00551AC0, sizeof(CptWork), 0);
    work = (CptWork *)D_0062C0C8->state;
    D_00587AB0 = 0;
    for (i = 0; i < 5; i++) {
        work->slot[i].state = 0xFF;
        D_0062C100[i].model = -1;
        B3D_MakeSceneSpace(&D_00587AB8, &D_00587AC8, i + 8);
        for (j = 0; j < 2; j++) {
            lightNo = i * 2 + 6 + j;
            B3D_MakeLight(kinds[j], lightNo);
            light = B3D_GetLight(lightNo);
            light->unk8 = i + 8;
            light->unk18 = D_005877D0[j][0];
            light->unk19 = D_005877D0[j][1];
            light->unk1A = D_005877D0[j][2];
            light->unk1B = D_005877D0[j][3];
            *(s32 *)light->pad10 = 0;
            light->unkC = 0.0f;
            light->unkA = 3;
            if (kinds[j] != 0) {
                B3D_QuatConvertToMatrix((B3dMatrix *)light->unk14, D_005877C0[0], D_005877C0[1], D_005877C0[2], D_005877C0[3]);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        work->cameraOwner[i] = 0xFF;
        B3D_CreateCamera(D_00587680[i]);
        cam = B3D_GetCamera(D_00587680[i]);
        cam->flags = 0;
        cam->clearColor[0] = 0;
        cam->clearColor[1] = 0;
        cam->clearColor[2] = 0;
        cam->clearColor[3] = 0;
        cam->nearPlane = 0.2f;
        cam->farPlane = 150.0f;
        cam->animHn = -1;
        cam->animParam[0] = 0.0f;
        cam->animParam[1] = 0.0f;
        cam->animParam[2] = 0.0f;
        cam->animParam[3] = 0.0f;
        cam->viewOffset.x = 0.0f;
        cam->viewOffset.y = 0.0f;
        if (D_005876A0[i] != -1) {
            B3D_CreateCamera(D_005876A0[i]);
            cam = B3D_GetCamera(D_005876A0[i]);
            cam->flags = 0;
            cam->clearColor[0] = 0;
            cam->clearColor[1] = 0;
            cam->clearColor[2] = 0;
            cam->clearColor[3] = 0;
            cam->nearPlane = 0.2f;
            cam->farPlane = 150.0f;
            cam->animHn = -1;
            cam->animParam[0] = 0.0f;
            cam->animParam[1] = 0.0f;
            cam->animParam[2] = 0.0f;
            cam->animParam[3] = 0.0f;
            cam->viewOffset.x = 0.0f;
            cam->viewOffset.y = 0.0f;
        }
    }
    for (i = 0; i < 6; i++) {
        D_0062C0D0[i].unk0 = -1;
        D_0062C0D0[i].unk4 = 0;
    }
}

/* from ovl/fmap/work/port/CPT_SetModel.c */
/* Puts the cockpit model pair (`model`, `subModel`) into slot `no`: shows both in the slot's scene at the origin and starts the cockpit effect of cockpit models 0x453..0x484. */
void CPT_SetModel(s32 no, s32 model, s32 subModel)
{
    CptWork *work;
    FmapModelObj *obj;

    work = (CptWork *)D_0062C0C8->state;
    work->slot[no].state = 0;
    work->slot[no].model = model;
    work->slot[no].subModel = subModel;
    work->slot[no].unk4 = 1;
    work->slot[no].unk8 = 0;
    work->slot[no].unk5 = 0;
    FMAP_setSceneModel(model, no + 8);
    FMAP_setLocateModelXYZ(model, 0.0f, 0.0f, 0.0f);
    FMAP_setRotetoModelXYZ(model, 0.0f, 0.0f, 0.0f);
    FMAP_setSceneModel(subModel, no + 8);
    FMAP_setLocateModelXYZ(subModel, 0.0f, 0.0f, 0.0f);
    FMAP_setRotetoModelXYZ(subModel, 0.0f, 0.0f, 0.0f);
    if (subModel >= 0x453 && subModel < 0x485) {
        obj = (FmapModelObj *)FMAP_MdlSerch(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList, -1, subModel + 0x16, -1);
        if (obj != NULL) {
            D_0062C100[no].model = obj->handle;
            CPT_EffectInit(obj->handle, FMAP_getCokpitID(subModel), &D_0062C100[no]);
        }
    }
}

/* from ovl/fmap/work/port/CPT_RemoveModel.c */
/* Frees cockpit slot `no`: releases its cameras and hides its two models. */
void CPT_RemoveModel(s32 no)
{
    CptWork *work;
    s32 i;

    work = (CptWork *)D_0062C0C8->state;
    work->slot[no].state = 0xFF;
    D_0062C100[no].model = -1;
    for (i = 0; i < 8; i++) {
        if (no == work->cameraOwner[i]) {
            work->cameraOwner[i] = 0xFF;
        }
    }
    FMAP_setSceneModel(work->slot[no].model, -1);
    FMAP_setSceneModel(work->slot[no].subModel, -1);
}

/* from ovl/fmap/work/port/CPT_SetCameraParam.c */
/* Stores the camera parameters of cockpit slot `no` and applies them to every camera the slot owns, widening the view window for camera kinds 1..12 and 13..21. */
void CPT_SetCameraParam(s32 no, s32 param0, s32 param1)
{
    CptWork *work;
    B3dCameraParam *cam;
    s32 i;

    f32 width = 76608.0f;
    f32 height = 74240.0f;
    f32 inverseWidth = (1.0f / 512.0f);

    work = (CptWork *)D_0062C0C8->state;
    work->slot[no].camParam0 = param0;
    work->slot[no].camParam1 = param1;
    for (i = 0; i < 8; i++) {
        if (no != work->cameraOwner[i]) {
            continue;
        }
        func_00553200(D_00587680[i], work->slot[no].model, param0, param1);
        if (work->slot[no].cameraKind >= 1 && work->slot[no].cameraKind <= 12) {
            cam = B3D_GetCamera(D_00587680[i]);
            cam->viewWindow.x = cam->viewWindow.x * D_005876E0[work->slot[no].cameraKind] * inverseWidth;
        }
        if (work->slot[no].cameraKind >= 13 && work->slot[no].cameraKind <= 21) {
            cam = B3D_GetCamera(D_00587680[i]);
            cam->viewWindow.x = cam->viewWindow.x * width / height;
        }
    }
}

/* from ovl/fmap/work/port/CPT_OpenCockpitGamen.c */
/* Opens the cockpit screen: layouts 0..2 show one or two units, the others three. */
void CPT_OpenCockpitGamen(s32 id0, s32 id1, s32 id2, s32 layout)
{
    if (layout < 3) {
        CPT_OpenCockpitGamen1(id0, id1, layout);
    } else {
        CPT_OpenCockpitGamen2(id0, id1, id2, layout);
    }
}

/* from ovl/fmap/work/port/CPT_OpenCockpitGamen1.c */
/* Opens the cockpit view of one or two units: full screen for one, a split screen with a frame quad for two. */
void CPT_OpenCockpitGamen1(s32 id0, s32 id1, s32 layout)
{
    s32 ids[2];
    u8 splitTbl[6] = { 1, 2, 3, 4, 5, 6 };
    CptCamera *camera;
    CptScreen *screen;
    CptQuadPrim *prim;
    s32 i;
    s32 j;
    s32 quad;
    s32 none = -1;    /* "no unit" id */
    s32 empty = 0xFF; /* free screen slot marker */

    camera = B3D_GetCamera(3);
    camera->flags &= ~4;
    screen = (CptScreen *)D_0062C0C8->state;
    ids[0] = id0;
    ids[1] = id1;
    for (i = 0; i < 2; i++) {
        if (ids[i] == none) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (screen->slot[j] == empty) {
                screen->slot[j] = ids[i];
                break;
            }
        }
        if (ids[1 - i] == none) {
            screen->unit[ids[i]].layout = 0;
            B3D_MakeSubRaster(0, 0, 0x200, 0x1C0, ids[i] * 2 + 0x40);
            camera = B3D_GetCamera(D_00587680[j]);
            func_00553200(D_00587680[j], screen->unit[ids[i]].model, screen->unit[ids[i]].unk18, screen->unit[ids[i]].unk1C);
            camera->raster = ids[i] + 8;
            camera->rasterId = ids[i] * 2 + 0x40;
            camera->flags |= 7;
            CPT_StartEffectModelAnime(ids[i], D_0062C100[ids[i]].model, &D_0062C100[ids[i]]);
        } else {
            screen->unit[ids[i]].layout = splitTbl[layout * 2 + i];
            quad = screen->unit[ids[i]].layout - 1;
            B3D_MakeSubRaster(D_005876C0[screen->unit[ids[i]].layout], 0, D_005876E0[screen->unit[ids[i]].layout], 0x1C0, ids[i] * 2 + 0x40);
            camera = B3D_GetCamera(D_00587680[j]);
            func_00553200(D_00587680[j], screen->unit[ids[i]].model, screen->unit[ids[i]].unk18, screen->unit[ids[i]].unk1C);
            camera->raster = ids[i] + 8;
            camera->rasterId = ids[i] * 2 + 0x40;
            camera->viewX = camera->viewX * D_005876E0[screen->unit[ids[i]].layout] * (1.0f / 512.0f);
            if (i == 0) {
                camera->flags |= 7;
            } else {
                camera->flags = (camera->flags & ~4) | 3;
            }
            prim = (CptQuadPrim *)B3D_Get2DDrawPrim(ids[i] + 0x261);
            prim->unk8 = 0x4901;
            prim->unkC = D_00587680[j];
            prim->unk98 = -1;
            prim->unkD = 3;
            prim->v[0] = prim->u[0] = 0;
            prim->v[1] = prim->u[1] = 0;
            prim->v[2] = prim->u[2] = 0;
            prim->v[3] = prim->u[3] = 0;
            prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0;
            prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0;
            prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0;
            prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0;
            prim->unkF = 0;
            prim->x[0] = D_00587700[quad][0];
            prim->y[0] = D_00587700[quad][1];
            prim->z[0] = 65535.0f;
            prim->x[1] = D_00587700[quad][2];
            prim->y[1] = D_00587700[quad][3];
            prim->z[1] = 65535.0f;
            prim->x[2] = D_00587700[quad][4];
            prim->y[2] = D_00587700[quad][5];
            prim->z[2] = 65535.0f;
            prim->x[3] = D_00587700[quad][6];
            prim->y[3] = D_00587700[quad][7];
            prim->z[3] = 65535.0f;
            prim->unkE = 0xFF;
            B3D_Link2DDrawPrim(ids[i] + 0x261);
            CPT_StartEffectModelAnime(ids[i], D_0062C100[ids[i]].model, &D_0062C100[ids[i]]);
        }
    }
}

/* from ovl/fmap/work/port/CPT_OpenCockpitGamen2.c */
/* Opens a three-way split cockpit view: each of the three units gets its own raster, camera and frame quad. */
void CPT_OpenCockpitGamen2(s32 id0, s32 id1, s32 id2, s32 layout)
{
    s32 ids[3];
    u8 splitTbl[6] = { 8, 7, 9, 11, 10, 12 };
    CptCamera *camera;
    CptScreen *screen;
    CptQuadPrim *prim;
    s32 i;
    s32 j;
    s32 index;
    register s32 opacity __asm__("$12");

    camera = B3D_GetCamera(3);
    camera->flags &= ~4;
    screen = (CptScreen *)D_0062C0C8->state;
    ids[0] = id1;
    ids[1] = id0;
    ids[2] = id2;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (screen->slot[j] == 0xFF) {
                screen->slot[j] = ids[i];
                break;
            }
        }
        index = (layout - 3) * 3 + i;
        screen->unit[ids[i]].layout = splitTbl[index];
        B3D_MakeSubRaster(D_005876C0[screen->unit[ids[i]].layout], 0, D_005876E0[screen->unit[ids[i]].layout], 0x1C0, ids[i] * 2 + 0x40);
        camera = B3D_GetCamera(D_00587680[j]);
        func_00553200(D_00587680[j], screen->unit[ids[i]].model, screen->unit[ids[i]].unk18, screen->unit[ids[i]].unk1C);
        camera->viewX = camera->viewX * D_005876E0[screen->unit[ids[i]].layout] * (1.0f / 512.0f);
        camera->raster = ids[i] + 8;
        camera->rasterId = ids[i] * 2 + 0x40;
        if (i == 0) {
            camera->flags |= 7;
        } else {
            camera->flags = (camera->flags & ~4) | 3;
        }
        index = screen->unit[ids[i]].layout - 1;
        prim = (CptQuadPrim *)B3D_Get2DDrawPrim(ids[i] + 0x261);
        opacity = 255;
        __asm__ ("" : "+r"(opacity));
        prim->unk8 = 0x4901;
        prim->unkC = D_00587680[j];
        prim->unk98 = -1;
        prim->unkD = 3;
        prim->v[0] = prim->u[0] = 0;
        prim->v[1] = prim->u[1] = 0;
        prim->v[2] = prim->u[2] = 0;
        prim->v[3] = prim->u[3] = 0;
        prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0;
        prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0;
        prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0;
        prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0;
        prim->unkF = 0;
        prim->x[0] = D_00587700[index][0];
        prim->y[0] = D_00587700[index][1];
        prim->z[0] = 65535.0f;
        prim->x[1] = D_00587700[index][2];
        prim->y[1] = D_00587700[index][3];
        prim->z[1] = 65535.0f;
        prim->x[2] = D_00587700[index][4];
        prim->y[2] = D_00587700[index][5];
        prim->z[2] = 65535.0f;
        prim->x[3] = D_00587700[index][6];
        prim->y[3] = D_00587700[index][7];
        prim->z[3] = 65535.0f;
        prim->unkE = opacity;
        B3D_Link2DDrawPrim(ids[i] + 0x261);
        CPT_StartEffectModelAnime(ids[i], D_0062C100[ids[i]].model, &D_0062C100[ids[i]]);
    }
}

/* from ovl/fmap/work/port/CPT_CloseCockpitGamen.c */
/* Closes every open cockpit view: frees its raster and frame quad, hides its camera and stops its effect model. */
void CPT_CloseCockpitGamen(void)
{
    CptScreen *screen;
    CptCamera *camera;
    s32 id;
    s32 j;

    screen = (CptScreen *)D_0062C0C8->state;
    for (j = 0; j < 3; j++) {
        id = screen->slot[j];
        if (id != 0xFF) {
            B3D_DelTexture(id * 2 + 0x40);
            if (screen->unit[id].layout != 0) {
                B3D_UnLink2DDrawPrim(id + 0x261);
            }
            camera = B3D_GetCamera(D_00587680[j]);
            camera->flags &= ~1;
            screen->slot[j] = 0xFF;
            CPT_StopEffectModelAnime(id);
        }
    }
    camera = B3D_GetCamera(3);
    camera->flags |= 4;
}

/* from ovl/fmap/work/port/CPT_OpenMonitor.c */
/* Opens monitor window `kind` for cockpit slot `id`: takes a free monitor camera and sets up its four frame parts. */
void CPT_OpenMonitor(s32 id, s32 kind, s32 instant)
{
    u8 partSide[4] = { 0, 1, 0, 1 };
    u8 partType[4] = { 3, 3, 2, 2 };
    CptWork *work;
    CptPart *part;
    s32 cam;
    s32 i;

    work = (CptWork *)D_0062C0C8->state;
    work->slot[id].state = 0;
    work->slot[id].cameraKind = kind + 0xD;
    if (work->slot[id].cameraKind != 0x11) {
        for (i = 3; i < 8; i++) {
            if (work->cameraOwner[i] == 0xFF) {
                work->cameraOwner[i] = id;
                cam = i;
                break;
            }
        }
    } else {
        work->cameraOwner[7] = id;
        cam = 7;
    }
    if (instant == 0) {
        work->slot[id].unk6 = 8;
    } else {
        work->slot[id].unk6 = 0;
    }
    for (i = 0; i < 4; i++) {
        part = &work->slot[id].part[i];
        part->unk18 = D_005876A0[cam];
        part->unk0 = 1;
        part->unk5 = instant;
        part->unk4 = partSide[i];
        part->unk1 = partType[i];
        part->unk16 = 0xFF;
        part->unk12 = id * 16 + 0x27A + i * 4;
        func_00554930(part, kind);
    }
}

/* from ovl/fmap/work/port/CPT_CloseMonitor.c */
/* Closes the monitor window of cockpit slot `id`: frees its camera at once, or starts closing its four frame parts. */
void CPT_CloseMonitor(s32 id, s32 instant)
{
    CptWork *work;
    CptCamera *camera;
    s32 i;

    work = (CptWork *)D_0062C0C8->state;
    if (work->slot[id].state == 0) {
        for (i = 3; i < 8; i++) {
            if (id == work->cameraOwner[i]) {
                work->cameraOwner[i] = 0xFF;
                break;
            }
        }
    } else {
        for (i = 3; i < 8; i++) {
            if (id == work->cameraOwner[i]) {
                camera = B3D_GetCamera(D_00587680[i]);
                camera->flags &= ~1;
                break;
            }
        }
        work->slot[id].state = 3;
        func_00553B00(&work->slot[id].part[0], instant);
        func_00553B00(&work->slot[id].part[1], instant);
        func_00553B00(&work->slot[id].part[2], instant);
        func_00553B00(&work->slot[id].part[3], instant);
        if (instant == 0) {
            work->slot[id].unk6 = 0;
        }
    }
}

/* from ovl/fmap/work/port/CPT_GetMonitorStat.c */
/* Returns nonzero while cockpit slot `id` owns a monitor camera and its monitor is not in state 2. */
s32 CPT_GetMonitorStat(s32 id)
{
    CptWork *work;
    s32 i;

    work = (CptWork *)D_0062C0C8->state;
    for (i = 3; i < 8; i++) {
        if (work->cameraOwner[i] == id) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    return work->slot[id].state != 2;
}

/* from ovl/fmap/work/port/CPT_DelTask.c */
/* Deletes the cockpit task with the scene spaces, lights and cameras of its five model slots. */
void CPT_DelTask(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        B3D_DelScene(i + 8);
        for (j = 0; j < 2; j++) {
            B3D_DelLight(i * 2 + 6 + j);
        }
    }
    for (i = 0; i < 8; i++) {
        B3D_DelCamera(D_00587680[i]);
        if (D_005876A0[i] != -1) {
            B3D_DelCamera(D_005876A0[i]);
        }
    }
    SYS_DelTask(D_0062C0C8);
}

/* from ovl/fmap/work/port/CPT_StartShindoCockpit.c */
/* Starts the shaking ("shindo") of the cockpit model in slot `id` with strength `power`. */
void CPT_StartShindoCockpit(s32 id, u8 power)
{
    CptWork *work;

    work = (CptWork *)D_0062C0C8->state;
    work->slot[id].unk5 = 1;
    work->slot[id].unk4 = 1;
    work->slot[id].unk8 = 0;
    work->slot[id].unk3 = power;
}

/* from ovl/fmap/work/port/CPT_EndShindoCockpit.c */
/* Stops the shaking of the cockpit model in slot `id` and puts its two models back at the origin. */
void CPT_EndShindoCockpit(s32 id)
{
    CptWork *work;

    work = (CptWork *)D_0062C0C8->state;
    work->slot[id].unk5 = 0;
    FMAP_setLocateModelXYZ(work->slot[id].model, 0.0f, 0.0f, 0.0f);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, 0.0f, 0.0f, 0.0f);
}

/* from ovl/fmap/work/port/func_00551AC0.c */
/* Cockpit task: runs each camera's model shake and opens/holds/closes its monitor window (sub raster, frame quad and border lines). */
void func_00551AC0(Task *task)
{
    u8 lineX0[4] = { 0x01, 0xAD, 0x01, 0x01 };
    u8 lineY0[4] = { 0x01, 0x02, 0x93, 0x02 };
    u8 lineX1[4] = { 0xAE, 0xAD, 0xAE, 0x01 };
    u8 lineY1[4] = { 0x01, 0x93, 0x93, 0x93 };
    CptWork *work;
    CptCamera *camera;
    CptQuadPrim *quad;
    CptLinePrim *line;
    s32 i;
    s32 k;
    s32 kind;
    u8 id;

    work = (CptWork *)task->state;
    for (i = 0; i < 8; i++) {
        if (work->cameraOwner[i] == 0xFF) {
            continue;
        }
        id = work->cameraOwner[i];
        if ((s8)work->slot[id].unk5 != 0) {
            switch (work->slot[id].unk3) {
            case 0:
                func_00552230(id);
                break;
            case 1:
                func_00552450(id);
                break;
            case 2:
                func_00552560(id);
                break;
            case 3:
                func_00552A00(id);
                break;
            case 4:
                func_00552CB8(id);
                break;
            }
        }
        if (work->slot[id].cameraKind < 0xD || work->slot[id].cameraKind >= 0x16) {
            continue;
        }
        func_00553B28(&work->slot[id].part[0]);
        func_00553B28(&work->slot[id].part[1]);
        func_00553B28(&work->slot[id].part[2]);
        func_00553B28(&work->slot[id].part[3]);
        kind = work->slot[id].cameraKind - 0xD;
        switch (work->slot[id].state) {
        case 0:
            B3D_MakeSubRaster(D_00587650[kind] + 2, D_00587668[kind] + 2, 0xAB, 0x91, id * 2 + 0x40);
            B3D_MakeSubRaster(D_00587650[kind], D_00587668[kind], 0xAF, 0x95, id * 2 + 0x41);
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(id + 0x261);
            quad->unk8 = 0x4904;
            quad->unkC = D_00587680[i];
            quad->unk98 = -1;
            quad->v[0] = quad->u[0] = 0;
            quad->v[1] = quad->u[1] = 0;
            quad->v[2] = quad->u[2] = 0;
            quad->v[3] = quad->u[3] = 0;
            quad->colors[0].r = quad->colors[1].r = quad->colors[2].r = quad->colors[3].r = 0;
            quad->colors[0].g = quad->colors[1].g = quad->colors[2].g = quad->colors[3].g = 0;
            quad->colors[0].b = quad->colors[1].b = quad->colors[2].b = quad->colors[3].b = 0;
            quad->colors[2].a = quad->colors[1].a = quad->colors[0].a = 0;
            quad->colors[3].a = 0xFF;
            quad->unkD = 3;
            quad->unkF = 3;
            quad->z[0] = 65535.0f;
            quad->z[1] = 65535.0f;
            quad->z[2] = 65535.0f;
            quad->z[3] = 65535.0f;
            quad->unkE = 0xFF;
            B3D_Link2DDrawPrim(id + 0x261);
            for (k = 0; k < 4; k++) {
                line = (CptLinePrim *)B3D_Get2DDrawPrim(id * 4 + 0x266 + k);
                line->unk8 = 0x8900;
                line->unkC = D_005876A0[i];
                line->colors[1].r = 0;
                line->colors[1].g = 0x40;
                line->colors[0].g = 0x40;
                line->colors[1].b = 0x38;
                line->colors[0].b = 0x38;
                line->colors[1].a = 0xE0;
                line->colors[0].a = 0xE0;
                line->colors[0].r = 0;
                line->unkD = 1;
                line->unkF = 3;
                line->x[0] = lineX0[k];
                line->y[0] = lineY0[k];
                line->x[1] = lineX1[k];
                line->y[1] = lineY1[k];
                line->z[0] = 65535.0f;
                line->z[1] = 65535.0f;
                line->unkE = 1;
                B3D_Link2DDrawPrim(id * 4 + 0x266 + k);
            }
            CPT_StartEffectModelAnime(id, D_0062C100[id].model, &D_0062C100[id]);
            work->slot[id].state = 1;
            if (work->slot[id].unk6 == 0) {
                SNDDRV_StartSound(0x13A);
            }
            /* fallthrough */
        case 1:
            if (work->slot[id].part[0].unk0 != 3) {
                break;
            }
            if (work->slot[id].unk6 < 8) {
                work->slot[id].unk6++;
            }
            func_00553398(id + 0x261, work->slot[id].unk6, kind);
            camera = B3D_GetCamera(D_00587680[i]);
            func_00553200(D_00587680[i], work->slot[id].model, work->slot[id].camParam0, work->slot[id].camParam1);
            camera->raster = id + 8;
            camera->rasterId = id * 2 + 0x40;
            camera->flags = (camera->flags & ~4) | 3;
            camera->viewX = camera->viewX * 76608.0f / 74240.0f;
            camera = B3D_GetCamera(D_005876A0[i]);
            camera->raster = -1;
            camera->rasterId = id * 2 + 0x41;
            camera->flags = (camera->flags & ~4) | 3;
            for (k = 0; k < 4; k++) {
                line = (CptLinePrim *)B3D_Get2DDrawPrim(id * 4 + 0x266 + k);
                line->unk8 |= 1;
            }
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(id + 0x261);
            quad->unk8 |= 1;
            if (work->slot[id].unk6 == 8) {
                work->slot[id].state = 2;
            }
            break;
        case 2:
            break;
        case 3:
            if (work->slot[id].unk6 == 8) {
                SNDDRV_StartSound(0x13B);
            }
            for (k = 0; k < 4; k++) {
                line = (CptLinePrim *)B3D_Get2DDrawPrim(id * 4 + 0x266 + k);
                line->unk8 &= ~1;
            }
            if (work->slot[id].unk6 > 0) {
                work->slot[id].unk6--;
            }
            func_00553398(id + 0x261, work->slot[id].unk6, kind);
            if (work->slot[id].unk6 != 0) {
                break;
            }
            for (k = 0; k < 4; k++) {
                B3D_UnLink2DDrawPrim(id * 4 + 0x266 + k);
            }
            B3D_DelTexture(id * 2 + 0x40);
            B3D_UnLink2DDrawPrim(id + 0x261);
            work->slot[id].state = 4;
            CPT_StopEffectModelAnime(id);
            /* fallthrough */
        case 4:
            if (work->slot[id].part[0].unk0 == 0) {
                B3D_DelTexture(id * 2 + 0x41);
                camera = B3D_GetCamera(D_005876A0[i]);
                camera->flags &= ~1;
                work->slot[id].state = 0;
                work->cameraOwner[i] = 0xFF;
            }
            break;
        }
    }
}

/* from ovl/fmap/work/port/func_00552230.c */
/* Random cockpit shake of model slot `id`: moves both models to a random offset, flipping the vertical sign each frame. */
void func_00552230(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    halfX = D_00587AD4 / 200000.0f;
    halfZ = D_00587ADC / 200000.0f;
    work = (CptWork *)D_0062C0C8->state;
    x = (RND_Godo0() % D_00587AD4) / 100000.0f - halfX;
    y = (RND_Godo0() % D_00587AD8) / 100000.0f * work->slot[id].unk4;
    z = (RND_Godo0() % D_00587ADC) / 100000.0f - halfZ;
    FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
    work->slot[id].unk4 *= -1;
}

/* from ovl/fmap/work/port/func_00552450.c */
/* Vertical cockpit shake of model slot `id`: a decaying up/down bounce that restarts every D_00596C24 frames. */
void func_00552450(s32 id)
{
    CptWork *work;
    f32 y;

    work = (CptWork *)D_0062C0C8->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk1C = D_00587AE0;
        SNDDRV_StartSound(0x10C);
    }
    y = work->slot[id].unk1C * work->slot[id].unk4;
    work->slot[id].unk1C = work->slot[id].unk1C / D_00587AE8;
    FMAP_setLocateModelXYZ(work->slot[id].model, 0.0f, y, 0.0f);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, 0.0f, y, 0.0f);
    if (++work->slot[id].unk8 == D_00587AE4) {
        work->slot[id].unk8 = 0;
    }
    work->slot[id].unk4 *= -1;
}

/* from ovl/fmap/work/port/func_00552560.c */
/* Shakes cockpit model slot `id`: a strong random shake while its counter is positive, a weaker one while it counts back up. */
void func_00552560(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_0062C0C8->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk8 = -12;
        D_00587AF8 = 5000;
        D_00587AFC = 10000;
        D_00587B00 = 5000;
    }
    if (work->slot[id].unk8 > 0) {
        halfX = D_00587AEC / 200000.0f;
        halfZ = D_00587AF4 / 200000.0f;
        x = (RND_Godo0() % D_00587AEC) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00587AF0) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00587AF4) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (--work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = 0xFFFE - (RND_Godo0() & 7);
            D_00587AF8 = 2500;
            D_00587AFC = 5000;
            D_00587B00 = 2500;
        }
    } else {
        halfX = D_00587AF8 / 200000.0f;
        halfZ = D_00587B00 / 200000.0f;
        x = (RND_Godo0() % D_00587AF8) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00587AFC) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00587B00) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (++work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
        }
    }
}

/* from ovl/fmap/work/port/func_00552A00.c */
/* Shakes cockpit model slot `id` with a random offset whose range grows by 20% per frame for the first 16 frames. */
void func_00552A00(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_0062C0C8->state;
    if (work->slot[id].unk8 == 0) {
        D_00587B04 = 100;
        D_00587B08 = 500;
        D_00587B0C = 100;
    }
    halfX = D_00587B04 / 200000.0f;
    halfZ = D_00587B0C / 200000.0f;
    x = (RND_Godo0() % D_00587B04) / 100000.0f - halfX;
    y = (RND_Godo0() % D_00587B08) / 100000.0f * work->slot[id].unk4;
    z = (RND_Godo0() % D_00587B0C) / 100000.0f - halfZ;
    FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
    work->slot[id].unk4 *= -1;
    if (work->slot[id].unk8 < 16) {
        D_00587B04 = D_00587B04 * 1.2f;
        D_00587B08 = D_00587B08 * 1.2f;
        D_00587B0C = D_00587B0C * 1.2f;
        work->slot[id].unk8++;
    }
}

/* from ovl/fmap/work/port/func_00552CB8.c */
/* Shakes cockpit model slot `id`: a random shake with one amplitude while its counter is positive, another while it counts back up. */
void func_00552CB8(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_0062C0C8->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
    }
    if (work->slot[id].unk8 > 0) {
        halfX = D_00587B10 / 200000.0f;
        halfZ = D_00587B18 / 200000.0f;
        x = (RND_Godo0() % D_00587B10) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00587B14) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00587B18) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (--work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = 0xFFFE - (RND_Godo0() & 7);
        }
    } else {
        halfX = D_00587B1C / 200000.0f;
        halfZ = D_00587B24 / 200000.0f;
        x = (RND_Godo0() % D_00587B1C) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00587B20) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00587B24) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (++work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
        }
    }
}

/* from ovl/fmap/work/port/CPT_StartEffectModelAnime.c */
/* Starts effect animation slot `anime` on model `model`: installs the effect pre-render callback and remembers the model and its effect work. */
void CPT_StartEffectModelAnime(s32 anime, s32 model, EvtSceneCockpit *work)
{
    if (model != -1) {
        ((B3dModelParam *)B3D_GetModel(model))->preRender = func_00553678;
        D_0062C0D0[anime].unk0 = model;
        D_0062C0D0[anime].unk4 = (s32)work;
    }
}

/* from ovl/fmap/work/port/CPT_StopEffectModelAnime.c */
/* Stops effect animation slot `anime`: removes the model's pre-render callback and clears the slot. */
void CPT_StopEffectModelAnime(s32 anime)
{
    if (D_0062C0D0[anime].unk0 != -1) {
        ((B3dModelParam *)B3D_GetModel(D_0062C0D0[anime].unk0))->preRender = 0;
        D_0062C0D0[anime].unk0 = -1;
        D_0062C0D0[anime].unk4 = 0;
    }
}

/* from ovl/fmap/work/port/func_00553200.c */
/* Places cockpit camera `camera` at preset `preset` (height adjusted by the body type of model `id`) and sets its view window for distance `dist`. */
void func_00553200(s32 camera, s32 id, s32 preset, s32 dist)
{
    B3dCamera *cam;
    CptCameraDef *def;
    B3dV3d *pos;
    f32 ofsY;
    f32 view;

    ofsY = 0.0f;
    switch (FMAP_getModelTaikei(id)) {
    case 1:
        ofsY = -0.05f;
        break;
    case 2:
        ofsY = -0.02f;
        break;
    case 3:
        ofsY = -0.04f;
        break;
    case 6:
        ofsY = 0.05f;
        break;
    case 0:
    case 4:
    case 5:
    case 7:
    case 8:
        ofsY = 0.0f;
        break;
    }
    cam = B3D_GetCamera(camera);
    def = &D_00587230[preset];
    B3D_QuatConvertToMatrix(cam->matrix, def->quat[0], def->quat[1], def->quat[2], def->quat[3]);
    pos = &cam->matrix->pos;
    pos->x = def->pos.x;
    pos->y = def->pos.y + ofsY;
    pos->z = def->pos.z + 0.08f;
    view = tan(39.598f * 3.1415927f / 180.0f * 0.5f) * 100.0 / dist;
    cam->unk3C = view;
    cam->unk40 = view * 3.0f * 0.25f;
}

/* from ovl/fmap/work/port/func_00553398.c */
/* Sets 2D prim `id` to a 171x145 greenish quad whose alpha fades with `level`. */
void func_00553398(s32 id, s32 level, s32 kind)
{
    CptQuadPrim *prim;

    prim = (CptQuadPrim *)B3D_Get2DDrawPrim(id);
    prim->x[0] = 0.0f;
    prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0;
    prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0xFF;
    prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0xE6;
    prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0x80 - level * 14;
    prim->y[0] = 0.0f;
    prim->x[2] = prim->x[1] = 171.0f;
    prim->x[3] = prim->y[1] = prim->x[0];
    prim->y[3] = prim->y[2] = 145.0f;
}

/* from ovl/fmap/work/port/CPT_EffectInit.c */
/* Sets up the effect points of cockpit type `cockpit` for model `model`: node, kind and parameters from the type's table, start position from the node's matrix. */
void CPT_EffectInit(s32 model, s32 cockpit, EvtSceneCockpit *work)
{
    B3dAlignedMatrix mtx;
    B3dV3d *axis;
    s32 i;

    for (i = 0; i < D_00587AA0[cockpit]; i++) {
        switch (cockpit) {
        case 0:
        case 2:
            work->point[i].node = D_00587910[i].node;
            work->point[i].kind = D_00587910[i].kind;
            work->point[i].unk10 = D_00587910[i].unk4;
            work->point[i].unk14 = D_00587910[i].unk8;
            break;
        case 1:
        case 3:
            work->point[i].node = D_00587A00[i].node;
            work->point[i].kind = D_00587A00[i].kind;
            work->point[i].unk10 = D_00587A00[i].unk4;
            work->point[i].unk14 = D_00587A00[i].unk8;
            break;
        }
        switch (work->point[i].kind) {
        case 2:
        case 3:
        case 5:
            work->point[i].pos.x = 0;
            break;
        case 0:
            B3D_ModelGetMatrix(model, work->point[i].node, &mtx);
            axis = &mtx.m.up;
            work->point[i].pos.x = axis->x;
            work->point[i].pos.y = axis->y;
            work->point[i].pos.z = axis->z;
            break;
        case 1:
            B3D_ModelGetMatrix(model, work->point[i].node, &mtx);
            axis = &mtx.m.at;
            work->point[i].pos.x = axis->x;
            work->point[i].pos.y = axis->y;
            work->point[i].pos.z = axis->z;
            break;
        }
        work->point[i].unk2 = 0;
    }
    if (cockpit == 1 || cockpit == 3) {
        work->point[i].node = -1;
    }
    work->model = model;
    work->unk4 = 0;
}

/* from ovl/fmap/work/port/func_00553678.c */
/* Plays the keyframe animation of cockpit model `model`: per track, interpolates node scale (y or z), texture UV scroll or material alpha between two keys of a 120-frame loop. */
void func_00553678(s32 model)
{
    EvtSceneCockpit *anim;
    CptEffectPoint *track;
    B3dV3d scale;
    B3dAlignedMatrix mtx;
    B3dV3d *axis;
    s32 i;
    s32 frame;
    s32 key;
    s32 prev;
    s32 range;
    s32 alpha;
    s32 step;
    f32 elapsed;
    f32 delta;
    f32 now;

    /* Shared struct fields: work->unk4 = current frame; point.unk2 = index of the next key, point.unk10 = key frame numbers, point.unk14 = key values (s32 or f32 by kind), point.pos = rest axis / last UV offset. */
    anim = NULL;
    for (i = 0; i < 6; i++) {
        if (model == D_0062C0D0[i].unk0) {
            anim = (EvtSceneCockpit *)D_0062C0D0[i].unk4;
            break;
        }
    }
    if (anim == NULL) {
        return;
    }
    for (i = 0; i < 20 && (track = &anim->point[i])->node != -1; i++) {
        frame = anim->unk4;
        if (frame == track->unk10[track->unk2]) {
            if (frame == 120) {
                track->unk2 = 1;
                frame = 0;
            } else {
                track->unk2++;
            }
        }
        key = track->unk2;
        prev = key - 1;
        switch (track->kind) {
        case 0:
            range = ((s32 *)track->unk14)[key] - ((s32 *)track->unk14)[prev];
            scale.y = (f32)(((s32 *)track->unk14)[prev] + range * (frame - track->unk10[prev]) / (track->unk10[key] - track->unk10[prev])) / 100.0f;
            scale.x = 1.0f;
            scale.z = 1.0f;
            B3D_ModelGetMatrix(anim->model, track->node, &mtx);
            axis = &mtx.m.up;
            axis->x = track->pos.x;
            axis->y = track->pos.y;
            axis->z = track->pos.z;
            B3D_ScaleObject((B3dMatrix *)&mtx, &scale, 0);
            B3D_ModelSetMatrix(anim->model, track->node, &mtx);
            break;
        case 1:
            range = ((s32 *)track->unk14)[key] - ((s32 *)track->unk14)[prev];
            scale.z = (f32)(((s32 *)track->unk14)[prev] + range * (frame - track->unk10[prev]) / (track->unk10[key] - track->unk10[prev]));
            B3D_GetModel(anim->model);
            scale.x = 1.0f;
            scale.y = 1.0f;
            scale.z /= 100.0f;
            B3D_ModelGetMatrix(anim->model, track->node, &mtx);
            axis = &mtx.m.at;
            axis->x = track->pos.x;
            axis->y = track->pos.y;
            axis->z = track->pos.z;
            B3D_ScaleObject((B3dMatrix *)&mtx, &scale, 0);
            B3D_ModelSetMatrix(anim->model, track->node, &mtx);
            break;
        case 2:
            elapsed = (f32)(frame - track->unk10[prev]);
            now = ((f32 *)track->unk14)[prev] + (((f32 *)track->unk14)[key] - ((f32 *)track->unk14)[prev]) * elapsed / (f32)(track->unk10[key] - track->unk10[prev]);
            delta = now - track->pos.x;
            track->pos.x = now;
            B3D_TransformGeometryTextureUV(anim->model, track->node, delta, 0.0f);
            break;
        case 3:
            elapsed = (f32)(frame - track->unk10[prev]);
            now = ((f32 *)track->unk14)[prev] + (((f32 *)track->unk14)[key] - ((f32 *)track->unk14)[prev]) * elapsed / (f32)(track->unk10[key] - track->unk10[prev]);
            delta = now - track->pos.x;
            track->pos.x = now;
            B3D_TransformGeometryTextureUV(anim->model, track->node, 0.0f, delta);
            break;
        case 4:
            step = (((s32 *)track->unk14)[key] - ((s32 *)track->unk14)[prev]) * (frame - track->unk10[prev]) / (track->unk10[key] - track->unk10[prev]);
            alpha = ((s32 *)track->unk14)[prev] + step;
            B3D_ModelSetMaterialAlpha(alpha, anim->model, track->node);
            break;
        case 5:
            delta = track->pos.x;
            track->pos.x = ((f32 *)track->unk14)[prev];
            delta = track->pos.x - delta;
            B3D_TransformGeometryTextureUV(anim->model, track->node, delta, 0.0f);
            break;
        }
    }
    if (D_00587AB0 != 1) {
        if (anim->unk4 == 120) {
            anim->unk4 = 0;
        }
        anim->unk4++;
    }
}

/* from ovl/fmap/work/port/func_00553B00.c */
/* Starts closing a monitor frame part: state 4 (shrink first) when `animate` is nonzero, otherwise state 5 (remove its prims now). */
void func_00553B00(CptPart *part, s32 animate)
{
    part->unk5 = animate;
    if (part->unk5 != 0) {
        part->unk0 = 4;
    } else {
        part->unk0 = 5;
    }
}

/* from ovl/fmap/work/port/func_00553B28.c */
/* Runs one monitor frame part: 1 = create its four 2D prims and pick the start corner, 2/3 = move in, 4 = shrink, 5 = remove the prims. */
void func_00553B28(CptPart *part)
{
    u16 width[2] = { 0x142, 0x40 };
    u8 red[2] = { 0x00, 0xF0 };
    u8 green[2] = { 0xFF, 0xF0 };
    u8 blue[2] = { 0x00, 0xF0 };
    u8 blend[2] = { 0x80, 0x81 };
    u8 mode[2] = { 1, 3 };
    B3d2DDrawPrim *prim;
    s32 id;
    s32 i;
    s32 offset;

    switch (part->unk0) {
    case 0:
        break;
    case 1:
        id = (u16)part->unk12;
        for (i = 0; i < 4; i++) {
            prim = B3D_Get2DDrawPrim(id);
            prim->unk8 = 0x8984;
            prim->unkC = part->unk18;
            prim->color.r = red[part->unk4];
            prim->pad1C[0] = red[part->unk4];
            prim->color.g = green[part->unk4];
            prim->pad1C[1] = green[part->unk4];
            prim->color.b = blue[part->unk4];
            prim->pad1C[2] = blue[part->unk4];
            prim->unkD = mode[part->unk4];
            prim->unkF = 3;
            prim->unk48 = 65535.0f;
            *(f32 *)prim->pad4C = 65535.0f;
            prim->unkE = blend[part->unk4];
            B3D_Link2DDrawPrim(id++);
        }
        part->unk14 = width[part->unk4];
        for (i = 0; i < 3; i++) {
            if (((CptWork *)D_0062C0C8->state)->cameraOwner[i] == 0xFF) {
                break;
            }
        }
        offset = (i == 3) ? 0x100 : 0;
        if (part->unk5 != 0) {
            if (part->unk1 == 0) {
                part->unk6 = part->unkA;
                part->unk8 = part->unk10 + offset;
            } else if (part->unk1 == 1) {
                part->unk6 = part->unkE;
                part->unk8 = part->unkC - offset;
            } else if (part->unk1 == 2) {
                part->unk6 = part->unkE + offset;
                part->unk8 = part->unk10;
            } else {
                part->unk6 = part->unkA - offset;
                part->unk8 = part->unkC;
            }
            part->unk0 = 2;
            part->unk3 = 0;
            part->unk2 = 0x82;
        } else {
            if (part->unk1 == 0) {
                part->unk6 = part->unkA;
                part->unk8 = part->unkC;
            } else if (part->unk1 == 1) {
                part->unk6 = part->unkE;
                part->unk8 = part->unk10;
            } else if (part->unk1 == 2) {
                part->unk6 = part->unkA;
                part->unk8 = part->unk10;
            } else {
                part->unk6 = part->unkE;
                part->unk8 = part->unkC;
            }
            part->unk0 = 3;
            part->unk3 = 2;
            part->unk2 = 2;
        }
        break;
    case 2:
        func_00553F58(part);
        func_005540A8(part);
        if (part->unk2 >= 3) {
            part->unk2 -= 0x10;
        }
        if (part->unk3 != 0) {
            part->unk0 = 3;
        }
        break;
    case 3:
        if (part->unk2 >= 3) {
            part->unk2 -= 0x10;
        }
        if (part->unk16 >= 0x40) {
            part->unk16 -= 8;
        }
        func_00553F58(part);
        func_005540A8(part);
        break;
    case 4:
        func_00553F58(part);
        func_005540A8(part);
        if (part->unk16 > 0x10) {
            part->unk16 -= 0x10;
        } else {
            part->unk0 = 5;
        }
        break;
    case 5:
        id = (u16)part->unk12;
        for (i = 0; i < 4; i++) {
            B3D_UnLink2DDrawPrim(id++);
        }
        part->unk0 = 0;
        break;
    }
}

/* from ovl/fmap/work/port/func_00553F58.c */
/* Moves a monitor frame part along its rectangle (x unkA..unkE, y unkC..unk10) by unk2 per frame, turning the corner when it overshoots; counts up to two turns in unk3. */
void func_00553F58(CptPart *part)
{
    u8 dir;
    u16 limit;

    dir = part->unk1;
    if (part->unk1 == 0) {
        part->unk8 -= part->unk2;
        limit = part->unkC;
        if (part->unk8 < part->unkC) {
            part->unk6 += limit - part->unk8;
            part->unk8 = limit;
            part->unk1 = 3;
        }
    } else if (part->unk1 == 1) {
        part->unk8 += part->unk2;
        limit = part->unk10;
        if (part->unk8 > part->unk10) {
            part->unk6 -= part->unk8 - limit;
            part->unk8 = limit;
            part->unk1 = 2;
        }
    } else if (part->unk1 == 2) {
        part->unk6 -= part->unk2;
        limit = part->unkA;
        if (part->unk6 < part->unkA) {
            part->unk8 -= limit - part->unk6;
            part->unk6 = limit;
            part->unk1 = 0;
        }
    } else {
        part->unk6 += part->unk2;
        limit = part->unkE;
        if (part->unk6 > part->unkE) {
            part->unk8 += part->unk6 - limit;
            part->unk6 = limit;
            part->unk1 = 1;
        }
    }
    if (part->unk3 < 2 && dir != part->unk1) {
        part->unk3++;
    }
}

/* from ovl/fmap/work/port/func_005540A8.c */
/* Draws a monitor frame part as up to four fading line segments that run clockwise around its rectangle. */
void func_005540A8(CptPart *part)
{
    CptLinePrim *line;
    s32 i;
    s32 prim;
    s32 corners;
    s32 len;
    s32 x;
    s32 y;
    s32 side;
    s32 alpha;
    s32 n;
    s32 fade;
    f32 fx;
    f32 fy;

    prim = (u16)part->unk12;
    corners = part->unk3;
    len = part->unk14;
    x = part->unk6;
    y = part->unk8;
    side = part->unk1;
    alpha = part->unk16;
    for (i = 0; i < 4; i++) {
        line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
        if (len == 0) {
            line->unk8 &= ~1;
            continue;
        }
        fx = x;
        fy = y;
        line->unk8 |= 1;
        line->unkC = part->unk18;
        line->x[0] = fx;
        line->y[0] = fy;
        line->colors[0].a = alpha;
        if (side == 0) {
            /* down the right edge */
            line->x[1] = fx;
            if (corners == 0) {
                n = (s32)(part->unk10 - fy);
                if (n > 0 && n < len) {
                    s32 alpha1;
                    len -= n;
                    line->y[1] = fy + n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    y = part->unk10;
                    line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
                    line->unkC = 3;
                    line->x[0] = fx;
                    line->x[1] = fx;
                    line->y[0] = y;
                    line->unk8 |= 1;
                    line->colors[0].a = alpha;
                }
                line->colors[1].a = 0;
                line->y[1] = line->y[0] + len;
                alpha = 0;
                len = 0;
            } else {
                n = (s32)(part->unk10 - fy);
                if (n < len) {
                    s32 alpha1;
                    len -= n;
                    line->y[1] = fy + n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    y = part->unk10;
                } else {
                    line->colors[1].a = 0;
                    line->y[1] = fy + len;
                    alpha = 0;
                    len = 0;
                }
                corners--;
            }
            side = 2;
        } else if (side == 1) {
            /* up the left edge */
            line->x[1] = fx;
            if (corners == 0) {
                n = (s32)(fy - part->unkC);
                if (n > 0 && n < len) {
                    s32 alpha1;
                    len -= n;
                    line->y[1] = fy - n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    y = part->unkC;
                    line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
                    line->unkC = 3;
                    line->x[0] = fx;
                    line->x[1] = fx;
                    line->y[0] = y;
                    line->unk8 |= 1;
                    line->colors[0].a = alpha;
                }
                line->colors[1].a = 0;
                line->y[1] = line->y[0] - len;
                alpha = 0;
                len = 0;
            } else {
                n = (s32)(fy - part->unkC);
                if (n < len) {
                    s32 alpha1;
                    len -= n;
                    line->y[1] = fy - n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    y = part->unkC;
                } else {
                    line->colors[1].a = 0;
                    line->y[1] = fy - len;
                    alpha = 0;
                    len = 0;
                }
                corners--;
            }
            side = 3;
        } else if (side == 2) {
            /* along the bottom edge */
            line->y[1] = fy;
            if (corners == 0) {
                n = (s32)(part->unkE - fx);
                if (n > 0 && n < len) {
                    s32 alpha1;
                    len -= n;
                    line->x[1] = fx + n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    x = part->unkE;
                    line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
                    line->unkC = 3;
                    line->y[0] = fy;
                    line->y[1] = fy;
                    line->x[0] = x;
                    line->unk8 |= 1;
                    line->colors[0].a = alpha;
                }
                line->colors[1].a = 0;
                line->x[1] = line->x[0] + len;
                alpha = 0;
                len = 0;
            } else {
                n = (s32)(part->unkE - fx);
                if (n < len) {
                    s32 alpha1;
                    len -= n;
                    line->x[1] = fx + n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    x = part->unkE;
                } else {
                    line->colors[1].a = 0;
                    line->x[1] = fx + len;
                    alpha = 0;
                    len = 0;
                }
                corners--;
            }
            side = 1;
        } else {
            /* along the top edge */
            line->y[1] = fy;
            if (corners == 0) {
                n = (s32)(fx - part->unkA);
                if (n > 0 && n < len) {
                    s32 alpha1;
                    len -= n;
                    line->x[1] = fx - n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    x = part->unkA;
                    line = (CptLinePrim *)B3D_Get2DDrawPrim(prim++);
                    line->unkC = 3;
                    line->y[0] = fy;
                    line->y[1] = fy;
                    line->x[0] = x;
                    line->unk8 |= 1;
                    line->colors[0].a = alpha;
                }
                line->colors[1].a = 0;
                line->x[1] = line->x[0] - len;
                len = 0;
                alpha = 0;
            } else {
                n = (s32)(fx - part->unkA);
                if (n < len) {
                    s32 alpha1;
                    len -= n;
                    line->x[1] = fx - n;
                    alpha1 = alpha + 1;
                    fade = alpha1 - (part->unk16 + 1) * n / part->unk14;
                    if (fade < 0) {
                        fade = 0;
                    }
                    line->colors[1].a = fade;
alpha = alpha1 - (part->unk16 + 1) * (n + 1) / part->unk14; if (alpha < 0) { alpha = 0; }
                    x = part->unkA;
                } else {
                    line->colors[1].a = 0;
                    line->x[1] = fx - len;
                    len = 0;
                    alpha = 0;
                }
                corners--;
            }
            side = 0;
        }
    }
}

/* from ovl/fmap/work/port/func_00554930.c */
/* Sets a monitor frame part's rectangle from the position table of monitor `kind` (size 0xAE x 0x94). */
void func_00554930(CptPart *part, s32 kind)
{
    part->unkA = D_00587650[kind];
    part->unkC = D_00587668[kind];
    part->unkE = part->unkA + 0xAE;
    part->unk10 = part->unkC + 0x94;
}

/* from ovl/fmap/work/port/func_00554970.c */
/* Sets the animation speed of both playing animations of the current map's model `id`. */
void func_00554970(s16 id, f32 speed)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMdlBlock *mdl;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    mdl = (FmapMdlBlock *)FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        if (mdl->anim.cur != -1) {
            mdl->anim.curSpeed = speed;
        }
        if (mdl->anim.next != -1) {
            mdl->anim.nextSpeed = speed;
        }
    }
}

/* from ovl/fmap/work/port/CPT_PauseOnEffectModelAnime.c */
/* Freezes the animations of the cockpit effect models (ids 0x469-0x473, 0x491-0x49A). */
void CPT_PauseOnEffectModelAnime(void)
{
    func_00554970(0x469, 0.0f);
    func_00554970(0x46A, 0.0f);
    func_00554970(0x46B, 0.0f);
    func_00554970(0x46C, 0.0f);
    func_00554970(0x46D, 0.0f);
    func_00554970(0x46E, 0.0f);
    func_00554970(0x46F, 0.0f);
    func_00554970(0x470, 0.0f);
    func_00554970(0x471, 0.0f);
    func_00554970(0x472, 0.0f);
    func_00554970(0x473, 0.0f);
    func_00554970(0x491, 0.0f);
    func_00554970(0x492, 0.0f);
    func_00554970(0x493, 0.0f);
    func_00554970(0x494, 0.0f);
    func_00554970(0x495, 0.0f);
    func_00554970(0x496, 0.0f);
    func_00554970(0x497, 0.0f);
    func_00554970(0x498, 0.0f);
    func_00554970(0x499, 0.0f);
    func_00554970(0x49A, 0.0f);
    D_00587AB0 = 1;
}

/* from ovl/fmap/work/port/CPT_PauseOffEffectModelAnime.c */
/* Resumes the animations of the cockpit effect models (ids 0x469-0x473, 0x491-0x49A) at normal speed. */
void CPT_PauseOffEffectModelAnime(void)
{
    func_00554970(0x469, 1.0f);
    func_00554970(0x46A, 1.0f);
    func_00554970(0x46B, 1.0f);
    func_00554970(0x46C, 1.0f);
    func_00554970(0x46D, 1.0f);
    func_00554970(0x46E, 1.0f);
    func_00554970(0x46F, 1.0f);
    func_00554970(0x470, 1.0f);
    func_00554970(0x471, 1.0f);
    func_00554970(0x472, 1.0f);
    func_00554970(0x473, 1.0f);
    func_00554970(0x491, 1.0f);
    func_00554970(0x492, 1.0f);
    func_00554970(0x493, 1.0f);
    func_00554970(0x494, 1.0f);
    func_00554970(0x495, 1.0f);
    func_00554970(0x496, 1.0f);
    func_00554970(0x497, 1.0f);
    func_00554970(0x498, 1.0f);
    func_00554970(0x499, 1.0f);
    func_00554970(0x49A, 1.0f);
    D_00587AB0 = 0;
}

/* from ovl/fmap/work/port/ENCRADAR_RegistData.c */
/* Starts the task that loads the encounter radar textures. */
s32 ENCRADAR_RegistData(void)
{
    if (D_00587B3C != 0) {
        PS2_SysError2("ENCRADAR_RegistData::error\n");
    } else {
        D_00587B34 = SYS_RgstTask(func_00554FC0, 0x40, 10);
        *D_00587B34->state = 0;
    }
    return 0;
}

/* from ovl/fmap/work/port/ENCRADAR_RegistCheck.c */
/* Returns nonzero while the config window is open. */
s32 ENCRADAR_RegistCheck(void)
{
    return D_00587B3C;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ENCRADAR_Open);

/* from ovl/fmap/work/port/ENCRADAR_Close.c */
/* Stops the encounter radar task and unlinks its four 2D prims. */
s32 ENCRADAR_Close(void)
{
    s32 i;

    if (D_00587B30 != NULL) {
        SYS_DelTask(D_00587B30);
        D_00587B30 = NULL;
        for (i = 0; i < 4; i++) {
            B3D_UnLink2DDrawPrim(i + 0x6BA);
        }
    } else {
        PS2_SysError2("ENCRADAR_Close::error\n");
    }
    return 0;
}

/* from ovl/fmap/work/port/ENCRADAR_DelData.c */
/* Frees the four encounter radar textures. */
s32 ENCRADAR_DelData(void)
{
    s32 i;

    if (D_00587B3C != 0) {
        D_00587B3C = 0;
        for (i = 0; i < 4; i++) {
            B3D_DelTexture(i + 0xB0);
        }
    } else {
        PS2_SysError2("ENCRADAR_DelData::error\n");
    }
    return 0;
}

/* from ovl/fmap/work/port/func_00554FC0.c */
/* Load task: reads the radar texture file and registers its four images. */
void func_00554FC0(Task *task)
{
    s32 handle;
    u8 *file;
    s32 *ofs;
    s32 i;

    if (*D_00587B34->state == 0) {
        D_0062CC74 = _DISC_RegistReadFile(0x6497, 4, 0xFFFFFFFF);
        if (D_0062CC74 >= 0) {
            *D_00587B34->state = 1;
        }
    } else if (DISC_ReadEndChk(D_0062CC74) != 0) {
        handle = FIFO_GetHandle(DISC_GetFifoId(0x6497));
        file = FIFO_GetAddress(handle);
        ofs = (s32 *)(file + 0xC);
        D_00587B3C = 1;
        for (i = 0; i < 4; i++) {
            B3D_SetImageTexture((s32 *)(file + *ofs), 1, 1, -1, i + 0xB0);
            ofs++;
        }
        FIFO_OpenMemory(handle);
        SYS_DelTask(D_00587B34);
        D_00587B34 = NULL;
    }
}

/* from ovl/fmap/work/port/func_005550D0.c */
/* Radar task: animates the pulse and needle for the current encounter level. */
void func_005550D0(Task *task)
{
    B3d2DDrawPrim *prim;
    f32 *rot;

    if (D_00587B3C != 0) {
        if (D_0062CC70 >= D_0058FDA0[D_00587B38]) {
            D_0062CC70 = D_0058FDA0[D_00587B38];
        }
        prim = B3D_Get2DDrawPrim(0x6BC);
        prim->color.r = D_0058F950[D_00587B38].r;
        prim->color.g = D_0058F950[D_00587B38].g;
        prim->color.b = D_0058F950[D_00587B38].b;
        prim->unk38 = D_00587B40[D_00587B38][D_0062CC70].scale;
        prim->color.a = D_00587B40[D_00587B38][D_0062CC70].alpha;
        prim = B3D_Get2DDrawPrim(0x6BD);
        rot = (f32 *)&prim->unk3C;
        *rot = *rot + D_0058FD90[D_00587B38];
        if (*rot >= 360.0f) {
            *rot = *rot - 360.0f;
        }
        D_0062CC70++;
        if (D_0062CC70 >= D_0058FDA0[D_00587B38]) {
            D_0062CC70 = 0;
            D_00587B38 = 0;
            if (FMAP_EncountRitsu() > D_0058FDB0[0]) {
                D_00587B38++;
            }
            if (D_0058FDB0[1] <= FMAP_EncountRitsu()) {
                D_00587B38++;
            }
            if (D_0058FDB0[2] <= FMAP_EncountRitsu()) {
                D_00587B38++;
            }
        }
    } else {
        PS2_SysError2("ENCRADAR MainTask::error\n");
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVENT_funcM);

/* from ovl/fmap/work/port/func_00558208.c */
/* Event task: waits until map objects, ADX data and effect materials are loaded, then resets the pachi effect and ends. */
void func_00558208(Task *task)
{
    EvfTaskWork *work;
    s32 done;

    if (FMAP_CreateObjStatAll() == 0) {
        done = SNDDRV_ReadAdxDataEndChk();
        if (done == 1 && MEFFECT_SozaiGetStat(-1) == done) {
            work = (EvfTaskWork *)task->state;
            EVPF_PachiReset();
            gEvtFuncInfo[work->slot].unk0 = 0;
            gEvtFuncInfo[work->slot].state = 2;
            SYS_DelTask(task);
        }
    }
}

/* from ovl/fmap/work/port/func_005582A0.c */
/* Event task: waits until the model stops moving, then ends. */
void func_005582A0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_statMoveModel(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558310);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558380);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005583F0);

/* from ovl/fmap/work/port/func_00558460.c */
/* Event task: waits for the NPC to finish turning, shows its message, then lets it walk again and ends. */
void func_00558460(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    switch (work->unk10) {
    case 0:
        if (FMAP_chkNpcLookAtIsEnd(FMAP_getNpcData(-1, -1, (s16)work->unkC)) == 0) {
            work->unk10 = 1;
        }
        break;
    case 1:
        if (EVMF_SetCharMsg(work->unkC, work->unk8, 0, 1) == 0) {
            if (work->unkC != -1) {
                FMAP_setNpcMoveAUTO(FMAP_getNpcData(-1, -1, (s16)work->unkC));
            }
            gEvtFuncInfo[work->slot].unk0 = 0;
            gEvtFuncInfo[work->slot].state = 2;
            SYS_DelTask(task);
        }
        break;
    }
}

/* from ovl/fmap/work/port/func_00558548.c */
/* Event task: shows a character message; when done, cancels the character's running motion tasks and ends. */
void func_00558548(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    EvfTaskWork *other;
    s32 i;

    if (EVMF_SetCharMsg(work->unkC, work->unk8, work->unk10, 1) == 0) {
        if (work->unkC != -1) {
            for (i = 0; i < 18; i++) {
                if (gEvtFuncInfo[i].state == 1) {
                    other = (EvfTaskWork *)((Task *)gEvtFuncInfo[i].unk0)->state;
                    if (other->unk0 == 13 && work->unkC == other->unk8) {
                        FMAP_cancelMotionModel(work->unkC);
                    }
                }
            }
        }
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558650);

/* from ovl/fmap/work/port/func_005586F8.c */
/* Event task: fades the BGM volume in over unk10 frames, then sets the final volume and ends. */
void func_005586F8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s32 volume;

    if (work->unk14 < work->unk10) {
        volume = work->slot * work->unk14 / work->unk8;
        work->unk14++;
    } else {
        volume = work->unkC;
        SYS_DelTask(task);
    }
    SNDDRV_SetVolume(work->unk8, volume);
}

/* from ovl/fmap/work/port/func_00558778.c */
/* Event task: fades the BGM out over unkC frames from volume unk10, then stops it and ends. */
void func_00558778(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (work->unkC > work->slot) {
        SNDDRV_SetVolume(work->unk8, work->unk10 - work->unk10 * work->slot / work->unkC);
        work->slot++;
    } else {
        SNDDRV_StopSound(work->unk8);
        SYS_DelTask(task);
    }
}

/* from ovl/fmap/work/port/func_00558800.c */
/* Event task: waits until the sound has stopped, fires trigger 0 once, then ends. */
void func_00558800(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s32 stat;

    stat = SNDDRV_GetStat(work->unk8);
    if (stat == 4 || stat == 0) {
        if (D_00587EF4 == 0) {
            EVMF_SetTrigger(0, 1);
            D_00587EF4 = -1;
        }
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/fmap/work/port/func_005588B0.c */
/* Event task: waits until the ADX data has been read, then ends. */
void func_005588B0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (SNDDRV_ReadAdxDataEndChk() == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558920);

/* from ovl/fmap/work/port/func_00558990.c */
/* Event task: opens a treasure box and gives its content (item, unit with its parts, or money), then shows the message. */
void func_00558990(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s16 boxState[2];
    s32 stock;
    s32 i;

    switch (work->unk18) {
    case 0:
        if (work->unk8 != -1) {
            FMAP_IventOpenBox(work->unk8, boxState);
        }
        if (work->unkC == 0) {
            if (work->unk1C != -1) {
                ((void (*)(s32, s32))EVMF_SetInsVal)(work->unk14, 1);
            }
            func_6787E0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 1) {
            func_6787E0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 2) {
            func_6787E0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 3) {
            func_6787E0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 4) {
            func_6787E0(GLB_DATA->unk1BAE8[work->unk10].unk3A[0], 1);
            stock = func_678928(-1, 9, GLB_DATA->unk1BAE8[work->unk10].unk3A[0]);
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[1] != 0xFFFF) {
                func_6787E0(GLB_DATA->unk1BAE8[work->unk10].unk3A[1], 1);
                func_678928(stock, 4, GLB_DATA->unk1BAE8[work->unk10].unk3A[1]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[2] != 0xFFFF) {
                func_6787E0(GLB_DATA->unk1BAE8[work->unk10].unk3A[2], 1);
                func_678928(stock, 5, GLB_DATA->unk1BAE8[work->unk10].unk3A[2]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[3] != 0xFFFF) {
                func_6787E0(GLB_DATA->unk1BAE8[work->unk10].unk3A[3], 1);
                func_678928(stock, 6, GLB_DATA->unk1BAE8[work->unk10].unk3A[3]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[4] != 0xFFFF) {
                func_6787E0(GLB_DATA->unk1BAE8[work->unk10].unk3A[4], 1);
                func_678928(stock, 7, GLB_DATA->unk1BAE8[work->unk10].unk3A[4]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[5] != 0xFFFF) {
                func_6787E0(GLB_DATA->unk1BAE8[work->unk10].unk3A[5], 1);
                func_678928(stock, 8, GLB_DATA->unk1BAE8[work->unk10].unk3A[5]);
            }
            /* weapons of the unit (unk3A[6..9]) go to slots 0-3 */
            for (i = 0; i < 4; i++) {
                if (*(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100) != 0xFFFF) {
                    func_6787E0(*(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100), 1);
                    func_678928(stock, i, *(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100));
                }
            }
        } else if (work->unkC == 5) {
            GLB_DATA->unk0 += work->unk10;
            if (GLB_DATA->unk0 > 999999) {
                GLB_DATA->unk0 = 999999;
            }
        }
        if (work->unk1C != -1) {
            ((void (*)(s32, s32))EVMF_SetInsVal)(work->unk10, 0);
            SNDDRV_StartSound(0x10B);
            work->unk18 = 1;
        } else {
            gEvtFuncInfo[work->slot].unk0 = 0;
            gEvtFuncInfo[work->slot].state = 2;
            SYS_DelTask(task);
        }
        break;
    case 1:
        if (EVMF_SetMsg(work->unk1C) == 0) {
            gEvtFuncInfo[work->slot].unk0 = 0;
            gEvtFuncInfo[work->slot].state = 2;
            SYS_DelTask(task);
        }
        break;
    }
}

/* from ovl/fmap/work/port/func_00558D90.c */
/* Event task: waits until all effect materials are loaded, then ends. */
void func_00558D90(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_SozaiGetStat(-1) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/fmap/work/port/func_00558E08.c */
/* Event task: waits until the effect in slot work->unk8 has finished, then deletes it, frees the slot and ends. */
void func_00558E08(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_EffectGetWork(D_00587EE0[work->unk8])->unk0 == 0xFF) {
        MEFFECT_EffectDel(D_00587EE0[work->unk8]);
        D_00587EE0[work->unk8] = -1;
        SYS_DelTask(task);
    }
}

/* from ovl/fmap/work/port/func_00558E98.c */
/* Event task: waits until effect slot work->unk8 is free, then ends. */
void func_00558E98(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (D_00587EE0[work->unk8] == -1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/fmap/work/port/func_00558F10.c */
/* Event task: waits until the event scene has ended, then starts the pachi effect and ends. */
void func_00558F10(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (EvtScene_EndChk() == 1) {
        EVPF_PachiStart();
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558F88);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558FF8);

/* from ovl/fmap/work/port/func_00559068.c */
/* Event task: waits until the MS work->unk8 has finished its entrance, then ends. */
void func_00559068(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_IventStatToujyo((s16)work->unk8) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005590E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00559158);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005591D0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00559248);

/* from ovl/fmap/work/port/func_005592C0.c */
/* Builds character unit charaNo from unit template tmplNo: copies name, parts and equipment, lays the equipment out on the 8x8 grid and updates the sortie record. */
void func_005592C0(s32 charaNo, s32 tmplNo)
{
    BmapCharaUnit *unit = (BmapCharaUnit *)&GLB_DATA->unk1DA8[charaNo];
    BmapUnitTemplate *tmpl = &D_00587B50[tmplNo];
    u8 grid[8][8];
    s32 i;
    s32 x;
    s32 y;
    s32 r;
    s32 bit;
    s32 ok;
    s32 placed;
    s32 shapeNo;
    u8 row;
    s32 cy;
    s32 cx;
    u8 slot;

    strcpy(unit->name, tmpl->name);
    for (i = 0; i < 3; i++) {
        unit->unk12[i] = tmpl->unk12[i];
    }
    unit->parts[0] = tmpl->parts[0];
    unit->parts[1] = tmpl->parts[1];
    unit->parts[2] = tmpl->parts[2];
    unit->parts[3] = tmpl->parts[3];
    unit->parts[4] = tmpl->parts[4];
    unit->parts[5] = tmpl->parts[5];
    unit->weapons[0] = tmpl->weapons[0];
    unit->weapons[1] = tmpl->weapons[1];
    unit->weapons[2] = tmpl->weapons[2];
    unit->weapons[3] = tmpl->weapons[3];
    unit->gridW = glb_wset[GLB_DATA->unk22FC[unit->parts[0]].unk20][0];
    unit->gridH = glb_wset[GLB_DATA->unk22FC[unit->parts[0]].unk20][1];
    for (i = 0; i < 6; i++) {
        unit->sobi[i].part = tmpl->sobi[i];
    }
    unit->partCol[0] = tmpl->partCol[0];
    unit->partCol[1] = tmpl->partCol[1];
    unit->partCol[2] = tmpl->partCol[2];
    unit->partCol[3] = tmpl->partCol[3];
    unit->partCol[4] = tmpl->partCol[4];
    unit->partCol[5] = tmpl->partCol[5];
    for (i = 0; i < 2; i++) {
        unit->weaponCol[i] = tmpl->weaponCol[i];
    }
    unit->subCol[0] = tmpl->subCol[0];
    unit->subCol[1] = tmpl->subCol[1];
    unit->subCol[2] = tmpl->subCol[2];
    for (i = 0; i < 2; i++) {
        unit->unk74[i] = tmpl->unk44[i];
    }
    for (i = 0; i < 6; i++) {
        GLB_SetCharaUnitSobiIchi((GlbCharaUnit *)unit, i);
    }
    GLB_SetCharaUnitExSobi((LdmsUnitModel *)unit);
    GLB_SetCharaUnitStatus((GlbCharaUnit *)unit);

    for (y = 0; y < 8; y++) {
        for (x = 7; x >= 0; x--) {
            grid[y][x] = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        if (unit->sobi[i].type == 0xFFFF || unit->sobi[i].part == 0xFFFF) {
            continue;
        }
        if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[unit->sobi[i].part].unk20].unk1C == 0xFF) {
            continue;
        }
        placed = 0;
        for (y = 0; y < unit->gridH; y++) {
            for (x = 0; x < unit->gridW; x++) {
                shapeNo = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[unit->sobi[i].part].unk20].unk1C;

                ok = 1;
                for (r = 0; r < 8; r++) {
                    row = D_6A66F0[shapeNo][r];
                    cy = y + r;
                    for (bit = 0; bit < 8; bit++) {
                        cx = bit + x;
                        if ((row >> (7 - bit)) & 1) {
                            if (GLB_DATA->unk1DA8[charaNo].unk20 - 1 < cx || GLB_DATA->unk1DA8[charaNo].unk21 - 1 < cy || grid[0][y * 8 + x + (r * 8 + bit)] != 0) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    if (!ok) {
                        break;
                    }
                }
                if (ok) {
                    unit->sobiPos[i].type = x;
                    unit->sobiPos[i].part = y;
                    for (r = 0; r < 8 && (cy = r + y) < 8; r++) {
                        for (bit = 0; bit < 8 && (cx = bit + x) < 8; bit++) {
                            if ((D_6A66F0[shapeNo][r] >> (7 - bit)) & 1) {
                                grid[cy][cx] = 1;
                            }
                        }
                    }
                    placed = 1;
                    break;
                }
            }
            if (placed == 1) {
                break;
            }
        }
    }

    for (i = 0; (u32)i < 6; i++) {
        slot = GLB_DATA->unkB89[i];
        if (slot != 0xFF && GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0 == charaNo) {
            GLB_DATA->unkB90[slot].unk4 = unit->unk16[0];
            break;
        }
    }
}

/* from ovl/fmap/work/port/func_00559898.c */
/* Event task: waits until effect material 3 is loaded, then clears D_00597150 and ends. */
void func_00559898(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_SozaiGetStat(3) != 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
        D_00587EF8 = 0;
    }
}

/* from ovl/fmap/work/port/func_00559910.c */
/* Event task: waits until the MS reload has finished, then ends. */
void func_00559910(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_chkMsReloadIsEnd() != 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/fmap/work/port/func_00559978.c */
/* Returns the first free event function slot (0 if all are used). */
s32 func_00559978(void)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (gEvtFuncInfo[i].state == 0) {
            return i;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_005599B0.c */
/* Debug print stub: takes printf-style arguments and does nothing (output compiled out). */
void func_005599B0(const char *fmt, ...)
{
}

/* from ovl/fmap/work/port/EVMF_InitMsg.c */
/* Starts loading event message file msgNo (if any) and resets the message system and window state; 0 if the read could not be queued. */
s32 EVMF_InitMsg(s32 msgNo)
{
    s32 i;
    u32 j;

    D_00587F00[0] = msgNo;
    D_00587F08[1] = -1;
    D_00587F08[0] = -1;
    if (msgNo >= 0) {
        D_00587F08[0] = _DISC_RegistReadFile(msgNo, 4, (u32)D_0062CCB0);
        if (D_00587F08[0] < 0) {
            return 0;
        }
    }
    MSF_Init();
    D_0062CC94 = 0;
    for (i = 0; i < 1; i++) {
        D_0062CC98[i] = D_0062CCA0[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        D_006370B0[j] = 0;
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_InitNpcMsg);

/* from ovl/fmap/work/port/EVMF_IsUseMsg.c */
/* Waits for the message files to load, then unpacks the system messages and creates the message window and form; 0 while still loading. */
s32 EVMF_IsUseMsg(void)
{
    s32 i;
    s32 id;
    s32 handle;
    u8 *sysFile;

    for (i = 0; i < 2; i++) {
        if (D_00587F08[i] >= 0) {
            if (DISC_ReadEndChk(D_00587F08[i]) != 1) {
                return 0;
            }
            D_00587F08[i] = -1;
        }
    }
    handle = FIFO_GetMemory(0xCB21, D_00587F18.size);
    FIFO_LockMemory(handle);
    sysFile = FIFO_GetAddress(handle);
    PS_DecSlide(sysFile, &D_00587F18);
    D_005881F4 = func_0055B5F8((MrgArchive *)sysFile, 0);
    D_00588448[1] = func_0055B5F8((MrgArchive *)sysFile, 1);
    D_00588448[7] = func_0055B5F8((MrgArchive *)sysFile, 2);
    for (id = 0; id < 1; id++) {
        if (MSF_MsgCreate(id, 0, D_005885A0, 0) < 0) {
            continue;
        }
        MSF_MsgSetInsertCallBack(id, func_0055AA18);
        MSF_MsgSetSelectCallBack(id, func_0055ABB0);
        MSF_MsgSetPakCallBack(id, func_0055ABD0);
        MSF_MsgSetAnimCallBack_Wnd(id, EVMF_MsgAnimCallBack);
        MSF_MsgSetAnimCallBack_Pgcur(id, EVMF_MsgAnimCallBack_Pgcur);
        MSF_MsgSetAnimCallBack_Edcur(id, EVMF_MsgAnimCallBack_Edcur);
        MSF_MsgSetSpkColor(id, D_00591138);
        MSF_MsgSetRegion(id, 8, 0x10, 0x1F0, 0x1A0);
        MSF_MsgSetRegionFlag(id, D_005885C0[1]);
        MSF_MsgAdd(id, func_0055B5F8((MrgArchive *)D_005885E8, 0), 1);
        if (D_00587F00[0] >= 0) {
            MSF_MsgAdd(id, func_0055B5F8((MrgArchive *)D_0062CCB0, 0), 1);
        }
        if (D_00587F00[1] >= 0) {
            MSF_MsgAdd(id, func_0055B5F8((MrgArchive *)D_00630CB0, 0), 1);
        }
    }
    MSF_SetupForm(D_006373E0, D_005883D8, D_00637378, 3, 0, 0x120, 1, 1);
    FIFO_UnLockMemory(handle);
    FIFO_FreeMemory(handle);
    return 1;
}

/* from ovl/fmap/work/port/EVMF_ResetMsg.c */
/* Swaps the current window's message file for msgNo (event or NPC file): first call queues the read, a later call adds it once loaded; 0 when done. */
s32 EVMF_ResetMsg(s32 msgNo, s32 isNpc)
{
    u8 *file;
    s16 state;

    if (isNpc) {
        file = D_00630CB0;
    } else {
        file = D_0062CCB0;
    }
    state = D_0062CC98[D_0062CC94];
    switch (state) {
    case 0:
        if (msgNo < 0) {
            return 0;
        }
        MSF_MsgAdd(D_0062CC94, func_0055B5F8((MrgArchive *)file, 0), 0);
        D_0062CC90 = _DISC_RegistReadFile(msgNo, 4, (u32)file);
        if (D_0062CC90 >= 0) {
            D_0062CC98[D_0062CC94]++;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(D_0062CC90) != state) {
            return 1;
        }
        MSF_MsgAdd(D_0062CC94, func_0055B5F8((MrgArchive *)file, 0), 1);
        D_0062CC98[D_0062CC94] = 0;
        return 0;
    }
    return 1;
}

/* from ovl/fmap/work/port/EVMF_ExitMsg.c */
/* Removes the message form and shuts the message system down. */
s32 EVMF_ExitMsg(void)
{
    MSF_RemoveForm(D_006373E0);
    MSF_Exit();
    return 1;
}

/* from ovl/fmap/work/port/EVMF_GetMsgAddr.c */
/* Returns the first message of the event message file; *sysMsg (if given) gets the first system message. */
void *EVMF_GetMsgAddr(void **sysMsg)
{
    if (sysMsg != NULL) {
        *sysMsg = func_0055B5F8((MrgArchive *)D_005885E8, 0);
    }
    return func_0055B5F8((MrgArchive *)D_0062CCB0, 0);
}

/* from ovl/fmap/work/port/EVMF_GetNpcInfo.c */
/* Returns the NPC table of the event message file (NULL if the file has none); *count gets its number of 20-byte entries. */
void *EVMF_GetNpcInfo(u32 *count)
{
    MrgArchive *archive = (MrgArchive *)D_0062CCB0;
    u32 start;
    u32 end;

    if (archive->count < 3) {
        return NULL;
    }
    start = archive->offsets[2];
    end = archive->offsets[3];
    if (archive->count < 4) {
        end = archive->unk4;
    }
    end -= start;
    if (count != NULL) {
        *count = end / 20;
    }
    return D_0062CCB0 + start;
}

/* from ovl/fmap/work/port/EVMF_GetItemBoxInfo.c */
/* Returns the item box table of the event message file (NULL if the file has none); *count gets its number of 12-byte entries. */
void *EVMF_GetItemBoxInfo(u32 *count)
{
    MrgArchive *archive = (MrgArchive *)D_0062CCB0;
    u32 start;
    u32 end;

    if (archive->count < 4) {
        return NULL;
    }
    start = archive->offsets[3];
    end = archive->offsets[4];
    if (archive->count < 5) {
        end = archive->unk4;
    }
    end -= start;
    if (count != NULL) {
        *count = end / 12;
    }
    return D_0062CCB0 + start;
}

/* from ovl/fmap/work/port/EVMF_SetCharMsg.c */
/* Event step: shows message msgNo spoken by a character, optionally lip-syncing pak animation pakNo; returns 0 when done, 1 while busy. */
s32 EVMF_SetCharMsg(s32 pakNo, s32 msgNo, s32 fadeIn, s32 autoWait)
{
    s16 state = D_0062CCA0[D_0062CC94];
    s32 status;
    s32 pos;
    s32 flagOn;
    s32 waitKey;
    f32 speed;
    f32 fade;
    EvmfMsgTable *table;
    u8 *pakData;
    s32 index;

    switch (state) {
    case 0:
        if (fadeIn) {
            pos = -1;
            D_00587F0C = -1;
            speed = 0.0f;
            fade = 0.05f;
            flagOn = 1;
        } else if (autoWait) {
            D_00587F0C = autoWait;
            fade = 0.0f;
            speed = EVMA_msg_speed[*(u8 *)0x01FFF573];
            flagOn = 0;
            pos = -1;
        } else {
            fade = 0.0f;
            D_00587F0C = 0;
            flagOn = 1;
            speed = fade;
            pos = 9;
        }
        waitKey = 0;
        if (autoWait) {
            waitKey = 1;
        }
        func_0055A720(flagOn, waitKey, 20, speed, fade);
        func_0055A870(msgNo, pos, 0);
        MSF_MsgOn(D_0062CC94, msgNo);
        D_0062CCA4 = pakNo;
        if (pakNo >= 0 && autoWait) {
            table = NULL;
            pakData = NULL;
            func_0055A958(msgNo, &table);
            if (table != NULL) {
                index = FSF_BSearchSJ_asm(msgNo, (u8 *)table + (table->count * table->keySize + 8), table->count);
                pakData = (u8 *)table + ((u16 *)table->data)[index];
            }
            D_0062CCA8 = pakData;
            EVPF_PakStart(pakNo, pakData, -1);
            D_00587F10 = 0;
            D_00587F12 = 1;
            EVPF_PakPause(1);
        }
        D_0062CCA0[D_0062CC94]++;
        break;
    case 1:
        status = MSF_MsgGetStatus(D_0062CC94);
        if (D_0062CCA4 >= 0) {
            if (D_00587F0C != 0 && D_00587F12 != 0 && D_00587F10 != 0) {
                EVPF_PakPause(0);
            }
            if (D_0062CCA4 >= 0 && (u32)(status - 1) < 2) {
                if (status == 2 || (u32)(MSF_MsgGeBusy(D_0062CC94) - 1) < 2) {
                    if (EVPF_PakQuery() == 1) {
                        EVPF_PakStop(0);
                        D_0062CCA0[D_0062CC94]++;
                    }
                }
                break;
            }
        }
        if (status == 0) {
            EVPF_PakStop(0);
            D_00587F0C = -1;
            D_0062CCA0[D_0062CC94] = 0;
            return 0;
        }
        break;
    case 2:
        status = MSF_MsgGetStatus(D_0062CC94);
        if ((u32)(status - 1) < 2) {
            if (status == state) {
                D_0062CCA4 = -1;
                goto done;
            }
            if ((u32)(MSF_MsgGeBusy(D_0062CC94) - 1) < 2) {
                break;
            }
        }
        EVPF_PakStart(D_0062CCA4, D_0062CCA8, -1);
        D_00587F12 = 1;
        D_00587F10 = 0;
        EVPF_PakPause(0);
    done:
        D_0062CCA0[D_0062CC94]--;
        break;
    }
    return 1;
}

/* from ovl/fmap/work/port/EVMF_SetMsg.c */
/* Event step: opens message msgNo at the configured text speed, then waits until it is closed; returns 0 when done, 1 while busy. */
s32 EVMF_SetMsg(s32 msgNo)
{
    switch (D_0062CCA0[D_0062CC94]) {
    case 0:
        D_00587F0C = -1;
        func_0055A720(0, 1, 20, EVMA_msg_speed[*(u8 *)0x01FFF573], 0.0f);
        func_0055A870(msgNo, -1, 1);
        MSF_MsgOn(D_0062CC94, msgNo);
        D_0062CCA0[D_0062CC94]++;
        break;
    case 1:
        if (MSF_MsgGetStatus(D_0062CC94) == 0) {
            D_00587F0C = -1;
            D_0062CCA0[D_0062CC94] = 0;
            return 0;
        }
        break;
    }
    return 1;
}

/* from ovl/fmap/work/port/EVMF_DelMsg.c */
/* Closes the event message window (requesting the close animation when animate is set) and resets its state. */
void EVMF_DelMsg(s32 animate)
{
    MSF_MsgSetFlag(D_0062CC94, 0x10000, animate == 0);
    if (animate) {
        MSF_MsgReqOff(D_0062CC94);
    }
    D_0062CCA0[D_0062CC94] = 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_SetInsVal);

/* from ovl/fmap/work/port/EVMF_GetInsVal.c */
/* Returns message insert slot idx (0-7), or -1 if idx is out of range. */
s32 EVMF_GetInsVal(u32 idx)
{
    if (idx >= 8) {
        return -1;
    }
    return D_006370B0[idx];
}

/* from ovl/fmap/work/port/EVMF_SetPriority.c */
/* Sets the draw priority of the event message window. */
void EVMF_SetPriority(s32 priority)
{
    MSF_MsgSetPriority(D_0062CC94, priority);
}

/* from ovl/fmap/work/port/EVMF_SetPageCursor.c */
/* Turns the page cursor flags of the event message window on or off. */
void EVMF_SetPageCursor(s32 on)
{
    MSF_MsgSetFlag(D_0062CC94, 0x600000, on);
}

/* from ovl/fmap/work/port/EVMF_SetCamera.c */
/* Sets the camera used by the event message window. */
void EVMF_SetCamera(s32 camera)
{
    MSF_MsgSetCamera(D_0062CC94, camera);
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_GetCamera);

/* from ovl/fmap/work/port/EVMF_SetTrigger.c */
/* Sets whether the event message waits for a button trigger (and whether it auto-advances) and assigns the trigger table. */
void EVMF_SetTrigger(s32 useTrigger, s32 waitKey)
{
    if (waitKey) {
        MSF_MsgSetFlag(D_0062CC94, 0x800, 0);
        D_00589208[1] = 0xFFFFFFFF;
    } else {
        D_00589208[1] = 0;
    }
    MSF_MsgSetFlag(D_0062CC94, 0x20000000, useTrigger ? waitKey : 1);
    MSF_MsgTriggerAssign(D_0062CC94, D_00589208);
}

/* from ovl/fmap/work/port/EVMF_SetWndPos.c */
/* Selects the event message window position (region flag) from the position table. */
void EVMF_SetWndPos(s32 pos)
{
    MSF_MsgSetRegionFlag(D_0062CC94, D_005885C0[pos]);
}

/* from ovl/fmap/work/port/EVMF_SetInsWord.c */
/* Removes the fade task and its resources. */
void EVMF_SetInsWord(void)
{
    EVMF_SetInsVal();
}

/* from ovl/fmap/work/port/func_0055A720.c */
void func_0055A720(s32 flagOn, s32 waitKey, s32 offset, f32 speed, f32 fade)
{
    s32 autoOn = 0;

    MSF_MsgSetSpeed(D_0062CC94, speed);
    MSF_MsgSetFade(D_0062CC94, 1, fade);
    MSF_MsgSetFade(D_0062CC94, 0, fade);
    MSF_MsgSetFlag(D_0062CC94, 0xC0100C00, flagOn);
    if (MSF_MsgGetTrigger(D_0062CC94, 1) == 0) {
        MSF_MsgSetFlag(D_0062CC94, 0x800, 1);
    }
    MSF_MsgSetFlag(D_0062CC94, 0x20000000, waitKey);
    MSF_MsgSetFlag(D_0062CC94, 0x2000, waitKey == 0);
    if (fade != 0.0f) {
        MSF_MsgSetFlag(D_0062CC94, 0x20000000, 0);
        autoOn = 1;
    }
    MSF_MsgTriggerAutoOn(D_0062CC94, 3, autoOn);
    MSF_MsgSetOffset(D_0062CC94, -1, -1, -1, offset);
    MSF_MsgSetSpaceSize(D_0062CC94, 6, 12);
    MSF_MsgSetFlag(D_0062CC94, 0x10000, 0);
}

/* from ovl/fmap/work/port/func_0055A870.c */
/* Sets the message window position for message code: pos < 0 looks it up in the message file's position table (default 1, or 7 when alt). */
void func_0055A870(s32 code, s32 pos, s32 alt)
{
    MrgArchive *file = func_0055A958(code, NULL);
    EvmfMsgTable *table;
    u8 *posTable;
    s32 index;

    if (file != NULL) {
        table = func_0055B5F8(file, 0);
        posTable = func_0055B5F8(file, 1);
        if (pos < 0) {
            index = FSF_BSearchSJ_asm(code, (u8 *)table + (table->count * table->keySize + 8), table->count);
            if (index >= 0) {
                pos = posTable[index];
            } else {
                pos = 0xFF;
            }
            if (pos == 0xFF) {
                pos = alt ? 7 : 1;
            }
        }
        MSF_MsgSetRegionFlag(D_0062CC94, D_005885C0[pos]);
    }
}

/* from ovl/fmap/work/port/func_0055A958.c */
/* Finds which of the three loaded message files has message code in its key table; returns the file (0 if none) and optionally its key table. */
MrgArchive *func_0055A958(s32 code, EvmfMsgTable **outTable)
{
    u32 i;

    for (i = 0; i < 3; i++) {
        MrgArchive *file = D_00589230[i];
        EvmfMsgTable *table = func_0055B5F8(file, 0);

        if (table != NULL && FSF_BSearchSJ_asm(code, (u8 *)table + (table->count * table->keySize + 8), table->count) >= 0) {
            if (outTable != NULL) {
                *outTable = table;
            }
            return file;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_0055AA18.c */
/* Event insert-value lookup: returns in *out the save-data record that insert value idx selects for the given kind (0 = pointer to data, 1 = pointer to the raw value, -1 = unknown kind). */
s32 func_0055AA18(s32 arg0, s32 arg1, u32 kind, s32 idx, void **out)
{
    switch (kind) {
    case 0:
        *out = &GLB_DATA->unk1880[0];
        return 0;
    case 1:
    case 8:
    case 32:
        *out = &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[D_006370B0[idx]]].unk0];
        return 0;
    case 2:
    case 5:
    case 6:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
        *out = &GLB_DATA->unk1880[D_006370B0[idx]];
        return 0;
    case 12:
    case 13:
    case 14:
    case 15:
    case 25:
    case 38:
        *out = &GLB_DATA->unk22FC[D_006370B0[idx]];
        return 0;
    case 26:
    case 33:
        *out = &GLB_DATA->unk116D8[D_006370B0[idx]];
        return 0;
    case 34:
        *out = &GLB_DATA->unk12024[D_006370B0[idx]];
        return 0;
    case 16:
        *out = &GLB_DATA->unk1BAE8[D_006370B0[idx]];
        return 0;
    case 17:
    case 18:
        *out = &D_006370B0[idx];
        return 1;
    default:
        return -1;
    }
}

/* from ovl/fmap/work/port/func_0055ABB0.c */
/* Event command: stores value in event variable 7. */
void func_0055ABB0(s32 arg0, s32 arg1, s32 value)
{
    EvtSetHensu(7, value);
}

/* from ovl/fmap/work/port/func_0055ABD0.c */
/* Event command: pauses (value != 0) or resumes the event pack playback and records the pause state. */
void func_0055ABD0(s32 arg0, s32 arg1, s32 pause)
{
    if (pause) {
        EVPF_PakPause(0);
        D_00587F12 = 1;
    } else {
        EVPF_PakPause(1);
        D_00587F12 = 0;
    }
}

/* from ovl/fmap/work/port/EVMF_MsgAnimCallBack.c */
/* Message animation callback of the event message window: runs the frame open/close animation, then lays out and fades the frame parts. */
s16 EVMF_MsgAnimCallBack(s32 msg, s32 mode, s32 result)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *anim;
    MsfForm *form;
    MsfFormElem *elem;
    f32 x;
    f32 y;
    s32 alpha;
    s32 i;
    s32 j;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (D_00587F0C == 0) {
        result = func_0055B078(ctx, mode);
        D_00587F10 = result;
        return result;
    }
    anim = &ctx->anim;
    form = anim->form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (anim->fade != 0.0f) {
            for (j = 0; j < 4; j++) {
                elem->colors[j] = D_00589240[j];
            }
            elem++;
            for (i = 1; i < form->count; i++, elem++) {
                for (j = 0; j < 4; j++) {
                    elem->colors[j].a = 0;
                }
            }
        }
        break;
    case 1:
        x = elem->unkC;
        y = elem->unk10;
        elem++;
        for (i = 1; i < form->count; i++, elem++) {
            if (i == 1 || i == 2) {
                elem->unkC = x;
            }
            if (i == 3 || i == 4) {
                elem->unk10 = y - 4.0f;
            }
            if (i == 2) {
                elem->y = (y - 2.0f) + form->height;
            }
            if (i == 4) {
                elem->x = (x - 2.0f) + form->width;
            }
            if (i == 5 || i == 6) {
                elem->unkC = x - 4.0f;
            }
            if (i == 7 || i == 8) {
                elem->unk10 = y - 8.0f;
            }
            if (i == 6) {
                elem->y = (y - 4.0f) + form->height;
            }
            if (i == 8) {
                elem->x = (x - 4.0f) + form->width;
            }
            if (i == 10 || i == 12) {
                elem->x = (x - 32.0f) + form->width - 1.0f;
            }
            if (i == 11 || i == 12) {
                elem->y = (y - 32.0f) + form->height - 1.0f;
            }
            MSF_Update2D(elem, 0x80000000);
            alpha = form->parts[i].alpha * (1.0f - anim->fade * 0.5f);
            for (j = 0; j < 4; j++) {
                elem->colors[j].a = alpha;
            }
        }
        break;
    case 2:
        elem++;
        for (i = 1; i < form->count; i++, elem++) {
            alpha = elem->colors[0].a;
            alpha -= 0x30;
            if (alpha < 0) {
                alpha = 0;
            }
            for (j = 0; j < 4; j++) {
                elem->colors[j].a = alpha;
            }
        }
        break;
    }
    D_00587F10 = result;
    return result;
}

/* from ovl/fmap/work/port/func_0055B078.c */
/* Animation of the event message window frame: fade in (mode 0/1) or fade out (mode 2); returns 1 while still busy. */
s32 func_0055B078(MsfMsgContext *ctx, s32 mode)
{
    MsfMsgAnim *anim;
    MsfForm *form;
    MsfFormElem *elem;
    s32 busy;
    s32 alpha;
    s32 i;
    s32 j;

    anim = &ctx->anim;
    form = (MsfForm *)D_006373E0;
    busy = 1;
    anim->form = form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (ctx->flags & 0x2000000) {
            func_0055B390(ctx, 1, 1);
            anim->fade = 0.0f;
            break;
        }
        if (MSM_AttrForm(form, 1)) {
            MSF_UpdateForm(anim->form, 0x10000000);
        }
        anim->fade = 1.0f;
        func_0055B390(ctx, 1, 1);
        for (i = 0; i < form->count; i++, elem++) {
            elem->sprite->unkC = anim->local.elems->sprite->unkC;
            elem->sprite->unkE = ctx->unk1D0;
        }
        elem = form->elems;
        busy = 0;
    case 1:
        if (anim->fade != 0.0f) {
            anim->fade -= 0.1f;
            if (anim->fade < 0.00001f) {
                anim->fade = 0.0f;
                ctx->flags |= 0x2000000;
            }
            for (i = 0; i < form->count; i++, elem++) {
                alpha = form->parts[i].alpha * (1.0f - anim->fade);
                for (j = 0; j < 4; j++) {
                    if (i == 0 && j < 2) {
                        elem->colors[j].a = 0;
                    } else {
                        elem->colors[j].a = alpha;
                    }
                }
            }
        }
        if (anim->fade > 0.2f) {
            busy = 0;
        }
        break;
    case 2:
        busy = 0;
        for (i = 0; i < form->count; i++, elem++) {
            alpha = elem->colors[3].a;
            alpha -= 0x20;
            if (alpha < 0) {
                alpha = 0;
                busy = 1;
            }
            for (j = 0; j < 4; j++) {
                if (i == 0 && j < 2) {
                    elem->colors[j].a = 0;
                } else {
                    elem->colors[j].a = alpha;
                }
            }
        }
        break;
    }
    anim->form = &anim->local;
    return busy;
}

/* from ovl/fmap/work/port/func_0055B390.c */
/* Positions the message window: centers it horizontally on the 512-wide screen and/or puts it at y 358. */
void func_0055B390(MsfMsgContext *ctx, s32 centerX, s32 setY)
{
    u16 size[2];

    MSF_MsgGetSizeMax(ctx->msg, ctx->text, &size[0], &size[1]);
    if (centerX) {
        ctx->posX = (0x200 - size[0]) / 2;
    }
    if (setY) {
        ctx->posY = 0x166;
    }
}

/* from ovl/fmap/work/port/EVMF_MsgAnimCallBack_Pgcur.c */
/* Message animation callback of the page cursor: makes its four vertices pulse in alpha with a cosine. */
s32 EVMF_MsgAnimCallBack_Pgcur(s32 msg, s32 mode)
{
    MsfMsgContext *ctx;
    MsfPgcurAnim *pg;
    f32 amp;
    s32 alpha;
    s32 i;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    pg = &ctx->pgcur;
    switch (mode) {
    case 0:
        pg->amp = 0x60;
        pg->speed = 0.13089967f;
        pg->frame = 0;
    case 1:
        amp = pg->amp;
        alpha = (s32)(amp - amp * cosf(pg->speed * pg->frame++)) + 0x3F;
        for (i = 0; i < 4; i++) {
            pg->obj->mesh->colors[i].a = alpha;
        }
        break;
    case 2:
        break;
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_MsgAnimCallBack_Edcur);

/* from ovl/fmap/work/port/func_0055B5F8.c */
/* Returns the address of entry `index` of an "MRG" archive in memory, or 0 if the header or index is invalid. */
void *func_0055B5F8(MrgArchive *archive, s32 index)
{
    if (archive->magic != 0x47524D) {
        return 0;
    }
    if (index < 0 || (u32)index >= archive->count) {
        return 0;
    }
    return (u8 *)archive + archive->offsets[index];
}

/* from ovl/fmap/work/port/LFaceAnimInit.c */
/* Clears all 32 lip/face animation buffers: no model, idle, every joint's flags off. */
s32 LFaceAnimInit(void)
{
    u32 i;
    u32 j;

    for (i = 0; i < 32; i++) {
        D_006374C0[i].handle = -1;
        D_006374C0[i].state = 0;
        for (j = 0; j < 21; j++) {
            D_006374C0[i].joint[j].flags = 0;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/LFaceAnimGetBuf.c */
/* Returns face animation buffer number no. */
LFaceAnimBuf *LFaceAnimGetBuf(s32 no)
{
    return &D_006374C0[no];
}

/* from ovl/fmap/work/port/LFaceAnimSetDefaultBuf.c */
/* Resets face animation buffer no to the rest pose: identity rotations, zero offsets, default joint flags. */
void LFaceAnimSetDefaultBuf(s32 no)
{
    LFaceAnimBuf *buf = &D_006374C0[no];
    LFaceAnimJoint *joint;
    s32 i;

    buf->handle = -1;
    buf->state = 0x80000000;
    for (i = 0; i < 21; i++) {
        joint = &buf->joint[i];
        if ((i >= 14 && i <= 16) || i == 20) {
            joint->flags = 0xA0000000;
        } else {
            joint->flags = 0xC0000000;
        }
        RtQuatInitMacro(&joint->rotFrom, 0.0f, 0.0f, 0.0f, 1.0f);
        RtQuatInitMacro(&joint->rotTo, 0.0f, 0.0f, 0.0f, 1.0f);
        joint->posFrom.x = joint->posFrom.y = joint->posFrom.z = 0.0f;
        joint->posTo.x = joint->posTo.y = joint->posTo.z = 0.0f;
        joint->duration = 1.0f;
        joint->time = 0.0f;
    }
}

/* from ovl/fmap/work/port/LFaceAnimCallbackFunc.c */
/* Model render callback: applies the lip/face joint animation of the model's buffer to its frames, then copies the frame LTMs into the HAnim matrices. */
void LFaceAnimCallbackFunc(s32 handle)
{
    B3dV3d v;
    RtQuatSlerpCache cache;
    B3dQuat q;
    f32 angle;
    B3dModel *model;
    LFaceAnimBuf *buf;
    LFaceAnimJoint *joint;
    B3dRwFrame *frame;
    B3dHAnimNodeInfo *node;
    f32 t;
    u32 i;

    buf = NULL;
    model = B3D_GetModel(handle);
    for (i = 0; i < 32; i++) {
        if (D_006374C0[i].handle == handle) {
            buf = &D_006374C0[i];
            break;
        }
    }
    if (buf->state < 0) {
        for (i = 0; i < 21; i++) {
            joint = &buf->joint[i];
            frame = B3D_ModelGetFrame(handle, D_005911F8[i]);
            if (joint->flags & 0x40000000) {
                t = joint->time / joint->duration;
                RwV3dSubMacro(&v, &joint->posTo, &joint->posFrom);
                v.x = v.x * t + joint->posFrom.x;
                v.y = v.y * t + joint->posFrom.y;
                v.z = v.z * t + joint->posFrom.z;
                RwFrameTranslate(frame, &v, 1);
            }
            if (joint->flags & 0x20000000) {
                t = joint->time / joint->duration;
                RtQuatSetupSlerpCache(&joint->rotFrom, &joint->rotTo, &cache);
                RtQuatSlerpMacro(&q, &joint->rotFrom, &joint->rotTo, t, &cache);
                RtQuatQueryRotate(&q, &v, &angle);
                RwFrameRotate(frame, &v, angle, 1);
            }
        }
        RwFrameGetLTM(model->clump->frame);
        node = ((B3dHAnimNodeTable *)model->hierarchy[0])->nodeInfo;
        for (i = 0; (s32)i < model->hierarchy[0]->numNodes; i++, node++) {
            frame = node->frame;
            *func_0055C558(model->hierarchy[0], node->nodeID) = ((LFaceRwFrame *)frame)->ltm;
        }
    }
    model->unk54 = 0;
}

/* from ovl/fmap/work/port/HFaceAnimInit.c */
/* Clears all 32 face (expression) animation buffers. */
s32 HFaceAnimInit(void)
{
    u32 i;

    for (i = 0; i < 32; i++) {
        D_00642840[i].anim = NULL;
        D_00642840[i].handle = -1;
        D_00642840[i].flags = 0;
    }
    return 1;
}

/* from ovl/fmap/work/port/HFaceAnimGetBuf.c */
/* Returns face (expression) animation buffer number no. */
HFaceAnimBuf *HFaceAnimGetBuf(s32 no)
{
    return &D_00642840[no];
}

/* from ovl/fmap/work/port/HFaceAnimGetAnimDuration.c */
/* Returns the length of a face animation in seconds: its frame count (s16 at +0xE) / 512. */
f32 HFaceAnimGetAnimDuration(u8 *anim)
{
    return *(s16 *)(anim + 0xE) * (1.0f / 512.0f);
}

/* from ovl/fmap/work/port/HFaceAnimGetPakDuration.c */
/* Returns the length in seconds of a packed (mouth shape) face animation: last frame number over the frame rate. */
f32 HFaceAnimGetPakDuration(HFacePakAnim *anim)
{
    return (f32)(anim->numFrames - 1) / anim->fps;
}

/* from ovl/fmap/work/port/HFaceAnimRegistTask.c */
/* Starts the task that plays the high-detail face animations. */
s32 HFaceAnimRegistTask(void)
{
    D_00589250 = SYS_RgstTask(func_0055BCD8, 0, 5);
    return 1;
}

/* from ovl/fmap/work/port/HFaceAnimDelTask.c */
/* Stops the high-detail face animation task. */
s32 HFaceAnimDelTask(void)
{
    SYS_DelTask(D_00589250);
    D_00589250 = NULL;
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055BCD8);

/* from ovl/fmap/work/port/func_0055C558.c */
/* Returns the matrix of the hierarchy node with the given node ID (pMatrixArray sits at +8). */
B3dAlignedMatrix *func_0055C558(B3dHAnimHierarchy *hierarchy, s32 nodeID)
{
    s32 index = RpHAnimIDGetIndex(hierarchy, nodeID);

    return *(B3dAlignedMatrix **)hierarchy->pad8 + index;
}

/* from ovl/fmap/work/n000/FMMF_FMapMainBoot.c */
/* Starts the field map: boots the common map main task unless it is already running. */
void FMMF_FMapMainBoot(void)
{
    if (CMMV_taskcmain == NULL) {
        CMMF_CMapMainBoot(0);
    }
}

/* from ovl/fmap/work/port/FMMF_FMapMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 FMMF_FMapMainQuery(void)
{
    return CMMV_taskcmain != NULL;
}

void MMSF_MapNameStart(void) {
}

/* from ovl/fmap/work/port/MMSF_ApplyItemCount.c */
/* Adds num (may be negative) of an item, clamped to 0..99; returns how many were really moved or -1. */
s32 MMSF_ApplyItemCount(u16 itemNo, s32 num)
{
    s32 have;
    s32 total;

    if (itemNo == 0xFFFF) {
        return -1;
    }
    have = func_6787C8(itemNo);
    total = have + num;
    if (have >= 99 && num > 0) {
        return -1;
    }
    if (total >= 100) {
        num = 99 - have;
    } else if (total < 0) {
        num = -have;
    }
    func_6787E0(itemNo, num);
    return num < 0 ? -num : num;
}

/* from ovl/fmap/work/port/MEFFECT_Init.c */
/* Clears the map effect tables (material slots, running effects) and starts the effect task. */
s32 MEFFECT_Init(void)
{
    s32 i;

    for (i = 9; i >= 0; i--) {
        D_00644090[i] = 0;
    }
    for (i = 14; i >= 0; i--) {
        D_006440A0[i] = 0;
    }
    for (i = 19; i >= 0; i--) {
        D_006440B0[i] = 0;
    }
    for (i = 59; i >= 0; i--) {
        D_006440C8[i] = 0;
    }
    for (i = 11; i >= 0; i--) {
        D_00644108[i] = 0;
    }
    for (i = 9; i >= 0; i--) {
        D_00644118[i] = 0;
    }
    for (i = 433; i >= 0; i--) {
        D_00644128[i].stat = 0;
        D_00644128[i].refCount = 0;
        D_00644128[i].handle = -1;
    }
    for (i = 19; i >= 0; i--) {
        D_00642C40[i].id = -1;
    }
    D_00644124 = SYS_RgstTask(func_0055D050, 0x1E, 0xA);
    return 1;
}

/* from ovl/fmap/work/port/MEFFECT_SozaiRegist.c */
/* Requests the effect materials of a material set: each one is marked for loading or gets one more reference. */
s32 MEFFECT_SozaiRegist(s32 set)
{
    u32 i;
    u32 j;
    s32 part;
    s32 no;
    MeffectSozai *sozai;

    for (i = 0; i < 5; i++) {
        part = D_005924F0[set][i];
        if (part == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            no = D_005918D8[part][j];
            if (no == -1) {
                continue;
            }
            sozai = &D_00644128[no];
            if (sozai->stat == 0) {
                sozai->refCount = 1;
                sozai->stat = 1;
            } else if (sozai->stat == 1) {
                sozai->refCount++;
            } else if (sozai->stat == 2) {
                sozai->refCount++;
            } else if (sozai->stat == 3) {
                sozai->refCount = 1;
                sozai->stat = 2;
            } else if (sozai->stat == 4) {
                sozai->refCount = 1;
                sozai->stat = 1;
            } else if (sozai->stat == 5) {
                sozai->refCount++;
            }
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/MEFFECT_SozaiGetStat.c */
/* Returns 1 when every material of a set (set -1: of all sets) has finished loading, else 0. */
s32 MEFFECT_SozaiGetStat(s32 set)
{
    u32 i;
    u32 j;
    u32 k;
    s32 no;
    s32 part;
    s32 n;

    if (set != -1) {
        for (i = 0; i < 5; i++) {
            part = D_005924F0[set][i];
            if (part == -1) {
                continue;
            }
            for (j = 0; j < 6; j++) {
                /* the material number lives in the counter the all-sets branch uses for its inner loop */
                k = D_005918D8[part][j];
                if ((s32)k == -1) {
                    continue;
                }
                if (D_00644128[k].stat != 5) {
                    return 0;
                }
            }
        }
        return 1;
    }
    for (n = 0; D_005924F0[n][0] != -1; n++) {
        for (j = 0; j < 5; j++) {
            part = D_005924F0[n][j];
            if (part == -1) {
                continue;
            }
            for (k = 0; k < 6; k++) {
                no = D_005918D8[part][k];
                if (no == -1) {
                    continue;
                }
                if (D_00644128[no].stat == 1 || D_00644128[no].stat == 2) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/MEFFECT_SozaiRegistCancel.c */
/* Cancels a material registration: drops one reference, abandoning pending loads and freeing loaded materials nobody uses. */
s32 MEFFECT_SozaiRegistCancel(s32 effectNo)
{
    u32 i;
    u32 j;
    s32 group;
    s32 sozaiNo;
    MeffectSozai *sozai;
    s8 type;

    for (i = 0; i < 5; i++) {
        group = D_005924F0[effectNo][i];
        if (group == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            sozaiNo = D_005918D8[group][j];
            if (sozaiNo == -1) {
                continue;
            }
            sozai = &D_00644128[sozaiNo];
            if (sozai->stat == 2) {
                if (--sozai->refCount == 0) {
                    sozai->stat = 3;
                }
            } else if (sozai->stat == 5) {
                if (--sozai->refCount == 0) {
                    type = D_00591720[sozaiNo];
                    sozai->stat = 0;
                    if (type == 0) {
                        B3D_DelTexture(D_00644128[sozaiNo].handle);
                        D_00644090[D_00644128[sozaiNo].handle - 0xA5] = 0;
                    } else if (type == 1) {
                        B3D_DelTextureDictionary(D_00644128[sozaiNo].handle);
                        D_006440A0[D_00644128[sozaiNo].handle - 0x6A] = 0;
                    } else if (type == 2) {
                        B3D_DelAnimation(D_00644128[sozaiNo].handle);
                        D_006440B0[D_00644128[sozaiNo].handle - 2] = 0;
                    } else if (type == 3) {
                        u8 *slots;
                        register s32 handle __asm__("$3");
                        register u8 *entry __asm__("$3");

                        B3D_DelDMorphAnim(D_00644128[sozaiNo].handle);
                        handle = D_00644128[sozaiNo].handle;
                        __asm__ ("la %0, %1" : "=r"(slots) : "i"(D_006440C8), "r"(handle));
                        __asm__ ("" : "+r"(handle), "+r"(slots));
                        __asm__ ("addu %0, %1, %2" : "=r"(entry) : "r"(handle), "r"(slots));
                        *entry = 0;
                    } else {
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[sozaiNo])));
                    }
                    D_00644128[sozaiNo].handle = -1;
                }
            } else {
                func_00560930("MEFFECT_SozaiRegistCancel::error");
            }
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/MEFFECT_SozaiDel.c */
/* Releases one reference to every material of an effect and frees the materials nobody uses any more. */
s32 MEFFECT_SozaiDel(s32 effectNo)
{
    u32 i;
    u32 j;
    s32 group;
    s32 sozaiNo;
    MeffectSozai *sozai;
    s8 type;

    for (i = 0; i < 5; i++) {
        group = D_005924F0[effectNo][i];
        if (group == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            sozaiNo = D_005918D8[group][j];
            if (sozaiNo == -1) {
                continue;
            }
            sozai = &D_00644128[sozaiNo];
            if (sozai->stat == 5) {
                if (--sozai->refCount == 0) {
                    type = D_00591720[sozaiNo];
                    sozai->stat = 0;
                    if (type == 0) {
                        B3D_DelTexture(D_00644128[sozaiNo].handle);
                        D_00644090[D_00644128[sozaiNo].handle - 0xA5] = 0;
                    } else if (type == 1) {
                        B3D_DelTextureDictionary(D_00644128[sozaiNo].handle);
                        D_006440A0[D_00644128[sozaiNo].handle - 0x6A] = 0;
                    } else if (type == 2) {
                        B3D_DelAnimation(D_00644128[sozaiNo].handle);
                        D_006440B0[D_00644128[sozaiNo].handle - 2] = 0;
                    } else if (type == 3) {
                        B3D_DelDMorphAnim(D_00644128[sozaiNo].handle);
                        D_006440C8[D_00644128[sozaiNo].handle] = 0;
                    } else {
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[sozaiNo])));
                    }
                    D_00644128[sozaiNo].handle = -1;
                }
            } else {
                func_00560930("MEFFECT_SozaiDel::error \n");
            }
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/MEFFECT_EffectStart.c */
/* Starts a map effect in a free effect slot and returns the slot (-1 when all slots are busy). */
s32 MEFFECT_EffectStart(s32 effectNo)
{
    s32 i;

    for (i = 19; i >= 0; i--) {
        if (D_00642C40[i].id == -1) {
            break;
        }
    }
    if (i < 0) {
        func_00560930("EFFECT RUN NO SPACE \n");
        return -1;
    }
    D_00642C40[i].id = effectNo;
    D_00642C40[i].work[0] = 0;
    return i;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_EffectGetWork);

/* from ovl/fmap/work/port/MEFFECT_EffectDel.c */
/* Frees an effect slot once its effect has finished (state 0xFF); returns -1 while it still runs. */
s32 MEFFECT_EffectDel(s32 slot)
{
    MeffectSlot *effect;

    effect = &D_00642C40[slot];
    if (effect->work[0] == 0xFF) {
        effect->id = -1;
        return 1;
    }
    return -1;
}

/* from ovl/fmap/work/port/MEFFECT_GetStat.c */
/* Returns bit 0 when an effect still runs and bit 1 when a material is still loaded or loading. */
s32 MEFFECT_GetStat(void)
{
    s32 stat;
    s32 i;

    stat = 0;
    for (i = 19; i >= 0; i--) {
        if (D_00642C40[i].id != -1) {
            stat |= 1;
        }
    }
    for (i = 0x1B1; i >= 0; i--) {
        if (D_00644128[i].stat != 0) {
            stat |= 2;
        }
    }
    return stat;
}

/* from ovl/fmap/work/port/MEFFECT_Term.c */
/* Shuts the map effect system down (complains when effects or materials are still alive). */
s32 MEFFECT_Term(void)
{
    if (MEFFECT_GetStat() != 0) {
        func_00560930("MEFFECT_Term::NG\n");
    }
    SYS_DelTask(D_00644124);
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055D050);

/* from ovl/fmap/work/port/func_0055D3E0.c */
/* Runs a particle map effect: sets the particle up from the effect's materials, follows its position, deletes it on request (0xFE). */
void func_0055D3E0(s32 group, MeffectParticleWork *work)
{
    s32 i;
    s32 fifo;
    s32 texDic;
    s32 anim;
    B3dParticle *particle;
    B3dFrame *frame;
    B3dV3d scale;

    if (work->stat == 0) {
        for (i = 11; i >= 0; i--) {
            if (D_00644108[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_00644108[i] = 1;
            work->particle = i;
            particle = B3D_GetParticle(work->particle);
            fifo = FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[group][0]]));
            texDic = D_00644128[D_005918D8[group][1]].handle;
            B3D_SetParticle(FIFO_GetAddress(fifo), texDic, work->particle);
            anim = D_005918D8[group][2];
            particle->unkC = work->unk1;
            particle->unkA |= 0x11;
            if (anim != -1) {
                particle->unk1C = D_00644128[anim].handle;
                ((FmapB3dParticleAnim *)particle)->unk20 = 0.0f;
                particle->unk1E = -1;
                ((FmapB3dParticleAnim *)particle)->unk24 = B3D_GetAnimationDuration(particle->unk1C);
                ((FmapB3dParticleAnim *)particle)->speed = 1.0f;
                particle->unkA |= 6;
                ((FmapB3dParticleAnim *)particle)->unk28 = 0.0f;
            } else {
                particle->unk1E = particle->unk1C = anim;
            }
            frame = particle->clump->frame;
            RwFrameSetIdentity(frame);
            scale.x = scale.y = scale.z = work->scale;
            RwFrameScale(frame, &scale, 1);
            B3D_ParticleSetScale(particle->unk8, -1, work->scale, work->scale);
            work->stat = 1;
        } else {
            func_00560930("particle over \n");
        }
    }
    if (work->stat == 1) {
        particle = B3D_GetParticle(work->particle);
        particle->clump->frame->modelling.pos = work->pos;
        RwFrameUpdateObjects((B3dRwFrame *)particle->clump->frame);
    }
    if (work->stat == 0xFE) {
        B3D_DelParticle(work->particle);
        i = work->particle;
        D_00644108[i] = 0;
        work->stat = 0xFF;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055D650);

/* from ovl/fmap/work/port/func_0055DA28.c */
/* Effect part: one screen sprite whose colour and texture window follow interpolated key frames. */
void func_0055DA28(s32 part, MeffectPartWork *work)
{
    CptQuadPrim *quad;
    MeffectSprite *spr;
    MeffectSpriteKey *key;
    MeffectSpriteKey *next;
    s32 handle;
    s32 fifo;
    CptQuadPrim *prim;
    MeffectSprite *sprite;
    u8 *data;
    s32 i;
    u32 k;
    f32 t;

    if (work->stat == 0) {
        work->prim[0] = -1;
        for (i = 9; i >= 0; i--) {
            if (D_00644118[i] == 0) {
                work->prim[0] = i + 0x6AA;
                D_00644118[i] = 1;
                break;
            }
        }
        if (work->prim[0] >= 0) {
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[0]);
            fifo = FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][1]]));
            data = FIFO_GetAddress(fifo);
            spr = (MeffectSprite *)(data + ((MeffectSpriteHeader *)FIFO_GetAddress(fifo))->spriteOfs);
            quad->unk8 = 0x4801;
            quad->unkC = work->prio;
            quad->unkD = spr->blend;
            quad->unkE = 0xFF;
            quad->unkF = 3;
            for (i = 0; i < ARRAY_COUNT(quad->colors); i++) {
                quad->colors[i].r = 0xFF;
                quad->colors[i].g = 0xFF;
                quad->colors[i].b = 0xFF;
                quad->colors[i].a = 0xFF;
            }
            quad->unk98 = D_00644128[D_005918D8[part][0]].handle;
            quad->x[0] = quad->x[3] = spr->x;
            quad->x[1] = quad->x[2] = spr->x + spr->w;
            quad->y[0] = quad->y[1] = spr->y;
            quad->y[2] = quad->y[3] = spr->y + spr->h;
            quad->z[0] = quad->z[1] = quad->z[2] = quad->z[3] = ourGlobals.zBufferNear;
            B3D_Link2DDrawPrim(work->prim[0]);
            work->stat = 1;
        }
    }
    if (work->stat == 1) {
        prim = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[0]);
        handle = FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][1]]));
        key = FIFO_GetAddress(handle);
        sprite = (MeffectSprite *)((u8 *)key + ((MeffectSpriteHeader *)FIFO_GetAddress(handle))->spriteOfs);
        key = FIFO_GetAddress(handle);
        key = (MeffectSpriteKey *)((u8 *)key + ((MeffectSpriteHeader *)FIFO_GetAddress(handle))->keyOfs);
        for (;;) {
            next = key + 1;
            if (next->frame == -1) {
                for (k = 0; k < 4; k++) {
                    prim->colors[k].r = key->r;
                    prim->colors[k].g = key->g;
                    prim->colors[k].b = key->b;
                    prim->colors[k].a = key->a;
                }
                prim->u[0] = prim->u[3] = key->u;
                prim->u[1] = prim->u[2] = prim->u[0] + sprite->w;
                prim->v[0] = prim->v[1] = key->v;
                prim->v[2] = prim->v[3] = prim->v[0] + sprite->h;
                break;
            }
            if (next->frame >= work->frame) {
                t = (f32)(work->frame - key->frame) / (f32)(next->frame - key->frame);
                for (k = 0; k < 4; k++) {
                    prim->colors[k].r = key->r + (next->r - key->r) * t;
                    prim->colors[k].g = key->g + (next->g - key->g) * t;
                    prim->colors[k].b = key->b + (next->b - key->b) * t;
                    prim->colors[k].a = key->a + (next->a - key->a) * t;
                }
                prim->u[0] = prim->u[3] = key->u + (next->u - key->u) * t;
                prim->u[1] = prim->u[2] = prim->u[0] + sprite->w;
                prim->v[0] = prim->v[1] = key->v + (next->v - key->v) * t;
                prim->v[2] = prim->v[3] = prim->v[0] + sprite->h;
                break;
            }
            key = next;
        }
    }
    if (work->stat == 0xFE) {
        B3D_UnLink2DDrawPrim(work->prim[0]);
        D_00644118[work->prim[0] - 0x6AA] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/fmap/work/port/func_0055DFA8.c */
/* Effect part: a looping animated model (60-frame cycle) with a scrolling texture and node 8 shown in frames 16..57. */
void func_0055DFA8(s32 part, MeffectLoopModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_006440C8[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_006440C8[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][0]]))),
                         D_00644128[D_005918D8[part][work->tex + 2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_00644128[D_005918D8[part][1]].handle;
            model->unk58 = 0;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->callback = func_005603C0;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->time = 0;
            model->matrix->pos = work->pos;
            work->stat = 2;
            work->frame = 0;
        } else {
            func_00560930("model over \n");
        }
    }
    if (work->stat == 1) {
        work->frame = 0;
    }
    if (work->stat == 2) {
        model = (MeffectModel *)B3D_GetModel(work->model);
        model->flags |= 7;
        model->matrix->pos.x = work->pos.x;
        model->matrix->pos.y = work->pos.y;
        model->matrix->pos.z = work->pos.z;
        model->frame = work->frame;
        if (work->frame == 0x10) {
            B3D_ModelSetNodeDisp(work->model, 8, 0);
        }
        if (work->frame == 0x3A) {
            B3D_ModelSetNodeDisp(work->model, 8, 1);
        }
        B3D_TransformGeometryTextureUV(work->model, 4, 0.0f, -0.016383333f);
        model->time = work->frame * (1.0f / 30.0f);
        work->frame++;
        work->frame %= 60;
    }
    if (work->stat == 0xFE) {
        B3D_DelModel(work->model);
        D_006440C8[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/fmap/work/port/func_0055E2A8.c */
/* Effect part: an animated model that fades in over 18 frames once started (stat 2), then hides itself again. */
void func_0055E2A8(s32 part, MeffectFadeModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_006440C8[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_006440C8[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][0]]))),
                         D_00644128[D_005918D8[part][2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_00644128[D_005918D8[part][1]].handle;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->callback = func_00560498;
            model->time = 0;
            model->unk58 = 0;
            model->matrix->pos = work->pos;
            work->stat = 1;
            work->frame = 0;
        } else {
            func_00560930("model over \n");
        }
    }
    if (work->stat == 1) {
        work->frame = 0;
    }
    if (work->stat == 2) {
        model = (MeffectModel *)B3D_GetModel(work->model);
        model->flags |= 7;
        model->matrix->pos.x = work->pos.x;
        model->matrix->pos.y = work->pos.y;
        model->matrix->pos.z = work->pos.z;
        model->frame = work->frame;
        if (work->frame < 18) {
            B3D_ModelSetMaterialAlpha(D_00592ED0[work->frame], work->model, 1);
        }
        if (work->frame >= 18) {
            model->flags &= 0xFFFE;
            work->stat = 1;
        }
        model->time = (s32)work->frame * (1.0f / 30.0f);
        work->frame++;
    }
    if (work->stat == 0xFE) {
        B3D_DelModel(work->model);
        D_006440C8[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/fmap/work/port/func_0055E570.c */
/* Effect part: an animated model that follows the part's position and plays its animation once. */
void func_0055E570(s32 part, MeffectAnimModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_006440C8[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_006440C8[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][0]]))),
                         D_00644128[D_005918D8[part][work->tex + 1]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->prio = work->prio;
            anim = D_00644128[D_005918D8[part][4]].handle;
            model->unk2C = 0;
            model->anim = anim;
            model->nextAnim = -1;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->flags |= 6;
            model->speed = 1.0f;
            model->time = 0;
            model->callback = NULL;
            model->unk58 = 0;
            model->matrix->pos.x = work->pos.x;
            model->matrix->pos.y = work->pos.y;
            model->matrix->pos.z = work->pos.z;
            work->stat = 1;
            work->frame = 0;
        } else {
            func_00560930("model over \n");
        }
    }
    if (work->stat == 1) {
        model = (MeffectModel *)B3D_GetModel(work->model);
        model->flags |= 1;
        model->matrix->pos.x = work->pos.x;
        model->matrix->pos.y = work->pos.y;
        model->matrix->pos.z = work->pos.z;
        model->time = work->frame * (1.0f / 30.0f);
        work->frame++;
    }
    if (work->stat == 0xFE) {
        B3D_DelModel(work->model);
        D_006440C8[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/fmap/work/port/func_0055E7E0.c */
/* Effect part: the save point model, tinted with the colour of its type, looping a 60-frame animation. */
void func_0055E7E0(s32 part, MeffectSavePointWork *work)
{
    u8 colors[2][4] = { { 0x1F, 0x24, 0xFD, 0xFF }, { 0x1C, 0x5D, 0x13, 0xFF } };
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_006440C8[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_006440C8[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][0]]))),
                         D_00644128[D_005918D8[part][2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_00644128[D_005918D8[part][1]].handle;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->callback = func_00560500;
            model->time = 0;
            model->unk58 = 0;
            model->matrix->pos = work->pos;
            if (work->type < 2) {
                B3D_ModelSetMaterialColorInFrame((s32)colors[work->type], 7, work->model, 2);
                B3D_ModelSetMaterialColorInFrame((s32)colors[work->type], 7, work->model, 3);
            } else {
                func_00560930("SAVEPOINT TYPE ERROR \n");
            }
            work->frame = 0;
            work->stat = 2;
        } else {
            func_00560930("model over \n");
        }
    }
    if (work->stat == 1) {
        work->frame = 0;
    }
    if (work->stat == 2) {
        model = (MeffectModel *)B3D_GetModel(work->model);
        model->flags |= 7;
        model->matrix->pos = work->pos;
        model->frame = work->frame;
        work->frame++;
        work->frame %= 60;
    }
    if (work->stat == 0xFE) {
        B3D_DelModel(work->model);
        D_006440C8[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/fmap/work/port/func_0055EAC0.c */
/* Effect part: a particle system placed with a quaternion rotation, whose emitters are shown/hidden per frame by a key table. */
void func_0055EAC0(s32 part, MeffectQuatParticleWork *work)
{
    u16 particleFlags;
    s32 i;
    u32 n;
    s32 k;
    MeffectParticle *particle;
    MeffectParticle *shown;
    B3dMatrix *matrix;
    s32 anim;
    u16 animNo;
    s32 fifo;
    s32 flags;
    MeffectDispHeader *disp;
    MeffectDispNode *node;
    MeffectDispKey *key;

    if (work->stat == 0) {
        for (i = 11; i >= 0; i--) {
            if (D_00644108[i] == 0) {
                break;
            }
        }
        D_00644108[i] = 1;
        work->handle = i;
        particle = (MeffectParticle *)B3D_GetParticle(i);
        fifo = FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][0]]));
        i = D_00644128[D_005918D8[part][1]].handle;
        B3D_SetParticle(FIFO_GetAddress(fifo), i, work->handle);
        particleFlags = particle->flags | 0x11;
        __asm__ ("" : "+r"(particleFlags));
        anim = D_005918D8[part][3];
        particle->prio = work->prio;
        particle->flags = particleFlags;
        if (anim != -1) {
            animNo = D_00644128[anim].handle;
            particle->unk20 = 0;
            particle->nextAnim = -1;
            particle->anim = animNo;
            particle->duration = B3D_GetAnimationDuration((s16)animNo);
            particle->speed = 1.0f;
            particle->flags |= 6;
            particle->time = 0;
        } else {
            particle->anim = anim;
            particle->nextAnim = anim;
        }
        matrix = &particle->clump->frame->modelling;
        do {
            f32 scale;
            B3dV3d scaled;
            B3dV3d scaledW;
            B3dV3d square;
            B3dV3d cross;

            scale = 2.0f / (work->rot.real * work->rot.real
                            + (work->rot.imag.x * work->rot.imag.x + work->rot.imag.y * work->rot.imag.y + work->rot.imag.z * work->rot.imag.z));
            do {
                scaled.x = work->rot.imag.x * scale;
                scaled.y = work->rot.imag.y * scale;
                scaled.z = work->rot.imag.z * scale;
            } while (0);
            do {
                scaledW.x = scaled.x * work->rot.real;
                scaledW.y = scaled.y * work->rot.real;
                scaledW.z = scaled.z * work->rot.real;
            } while (0);
            square.x = work->rot.imag.x * scaled.x;
            square.y = work->rot.imag.y * scaled.y;
            square.z = work->rot.imag.z * scaled.z;
            cross.x = work->rot.imag.y * scaled.z;
            cross.y = work->rot.imag.z * scaled.x;
            cross.z = work->rot.imag.x * scaled.y;
            matrix->right.x = 1.0f - (square.y + square.z);
            matrix->right.y = cross.z + scaledW.z;
            matrix->right.z = cross.y - scaledW.y;
            matrix->up.x = cross.z - scaledW.z;
            matrix->up.y = 1.0f - (square.z + square.x);
            matrix->up.z = cross.x + scaledW.x;
            matrix->at.x = cross.y + scaledW.y;
            matrix->at.y = cross.x - scaledW.x;
            matrix->at.z = 1.0f - (square.x + square.y);
            matrix->pos.x = 0.0f;
            matrix->pos.y = 0.0f;
            matrix->pos.z = 0.0f;
            matrix->flags = 3;
        } while (0);
        matrix->pos = work->pos;
        RwMatrixOptimize(matrix, NULL);
        work->stat = 1;
    }
    if (work->stat == 1) {
        disp = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][2]])));
        shown = (MeffectParticle *)B3D_GetParticle(work->handle);
        shown->flags |= 0x10;
        for (n = 0; n < disp->count; n++) {
            key = (MeffectDispKey *)((u8 *)disp + disp->keyOfs);
            node = (MeffectDispNode *)((u8 *)disp + disp->nodeOfs) + n;
            for (k = 0; k < node->num; k++) {
                if (key[node->first + k].frame == work->frame) {
                    if (key[node->first + k].hide == 0) {
                        B3D_ParticleSetNodeDisp(work->handle, node->node, 1);
                        flags = B3D_ParticleGetEmitterFlags(work->handle, node->node);
                        B3D_ParticleSetEmitterFlags(work->handle, node->node, flags & 0xFFFFFFF7);
                    } else {
                        B3D_ParticleSetNodeDisp(work->handle, node->node, 0);
                        flags = B3D_ParticleGetEmitterFlags(work->handle, node->node);
                        B3D_ParticleSetEmitterFlags(work->handle, node->node, flags | 8);
                    }
                }
            }
        }
        shown->time = (f32)(work->frame * SYS_GetVsyncVal()) / 60.0f;
    }
    if (work->stat == 2) {
        ((MeffectParticle *)B3D_GetParticle(work->handle))->flags &= ~0x10;
    }
    if (work->stat == 0xFE) {
        B3D_DelParticle(work->handle);
        i = work->handle;
        D_00644108[i] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/fmap/work/port/func_0055EFC0.c */
/* Effect part: a model placed with a quaternion rotation whose nodes, material alpha and texture scroll follow key tables. */
void func_0055EFC0(s32 part, MeffectKeyModelWork *work)
{
    s32 i;
    MeffectKeyModel *model;
    s32 anim;
    u8 *data;
    MeffectDispHeader *hdr;
    u32 n;
    s32 k;
    s32 idx;
    s32 next;
    s32 prev;
    u8 alpha;
    s8 on;
    MeffectDispNode *node;
    MeffectDispKey *key;
    MeffectAlphaKey *akey;
    MeffectUvNode *uv;
    MeffectUvKey *ukey;
    MeffectDispNode *anode;
    MeffectUvNode *uv2;
    MeffectUvKey *ukey2;
    s8 on2;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_006440C8[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_006440C8[i] = 1;
            work->handle = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][0]]))),
                         D_00644128[D_005918D8[part][1]].handle, work->handle);
            model = (MeffectKeyModel *)B3D_GetModel(work->handle);
            anim = D_005918D8[part][3];
            model->prio = work->prio;
            model->flags = 1;
            if (anim != -1) {
                u16 animNo = D_00644128[anim].handle;

                model->unk2C = 0;
                model->nextAnim = -1;
                model->anim = animNo;
                model->duration = B3D_GetAnimationDuration((s16)animNo);
                model->speed = 1.0f;
                model->flags |= 6;
                model->time = 0;
            } else {
                model->anim = anim;
                model->nextAnim = anim;
            }
            model->unk58 = 0;
            model->part = part;
            model->callback = func_00560650;
            do {
                f32 scale;
                B3dV3d scaled;
                B3dV3d scaledW;
                B3dV3d square;
                B3dV3d cross;

                scale = 2.0f / (work->rot.real * work->rot.real
                                + (work->rot.imag.x * work->rot.imag.x + work->rot.imag.y * work->rot.imag.y + work->rot.imag.z * work->rot.imag.z));
                do {
                    scaled.x = work->rot.imag.x * scale;
                    scaled.y = work->rot.imag.y * scale;
                    scaled.z = work->rot.imag.z * scale;
                } while (0);
                do {
                    scaledW.x = scaled.x * work->rot.real;
                    scaledW.y = scaled.y * work->rot.real;
                    scaledW.z = scaled.z * work->rot.real;
                } while (0);
                square.x = work->rot.imag.x * scaled.x;
                square.y = work->rot.imag.y * scaled.y;
                square.z = work->rot.imag.z * scaled.z;
                cross.x = work->rot.imag.y * scaled.z;
                cross.y = work->rot.imag.z * scaled.x;
                cross.z = work->rot.imag.x * scaled.y;
                model->matrix->right.x = 1.0f - (square.y + square.z);
                model->matrix->right.y = cross.z + scaledW.z;
                model->matrix->right.z = cross.y - scaledW.y;
                model->matrix->up.x = cross.z - scaledW.z;
                model->matrix->up.y = 1.0f - (square.z + square.x);
                model->matrix->up.z = cross.x + scaledW.x;
                model->matrix->at.x = cross.y + scaledW.y;
                model->matrix->at.y = cross.x - scaledW.x;
                model->matrix->at.z = 1.0f - (square.x + square.y);
                model->matrix->pos.x = 0.0f;
                model->matrix->pos.y = 0.0f;
                model->matrix->pos.z = 0.0f;
                model->matrix->flags = 3;
            } while (0);
            model->matrix->pos = work->pos;
            RwMatrixOptimize((B3dMatrix *)model->matrix, NULL);
            work->stat = 1;
        }
    }
    if (work->stat == 1) {
        data = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][2]])));
        hdr = (MeffectDispHeader *)data;
        for (n = 0; n < hdr->count; n++) {
            node = (MeffectDispNode *)(data + hdr->nodeOfs) + n;
            key = (MeffectDispKey *)(data + hdr->keyOfs);
            for (k = 0; k < node->num; k++) {
                idx = node->first + k;
                if (key[idx].frame == work->frame) {
                    if (key[idx].hide == 0) {
                        B3D_ModelSetNodeDisp(work->handle, node->node, 1);
                    } else {
                        B3D_ModelSetNodeDisp(work->handle, node->node, 0);
                    }
                    break;
                }
            }
        }
        hdr++;
        for (n = 0; n < hdr->count; n++) {
            anode = (MeffectDispNode *)(data + hdr->nodeOfs) + n;
            akey = (MeffectAlphaKey *)(data + hdr->keyOfs);
            next = -1;
            prev = -1;
            for (k = 0; k < anode->num; k++) {
                idx = anode->first + k;
                if (akey[idx].frame < work->frame) {
                    prev = idx;
                } else {
                    next = idx;
                    break;
                }
            }
            if (next == 0) {
                alpha = akey[0].alpha;
            } else if (next == -1) {
                idx = anode->first + anode->num - 1;
                alpha = akey[idx].alpha;
            } else if (prev != -1) {
                alpha = akey[prev].alpha + (akey[next].alpha - akey[prev].alpha) * (s16)(work->frame - akey[prev].frame)
                                               / (s16)(akey[next].frame - akey[prev].frame);
            }
            if (prev != -1) {
                B3D_ModelSetMaterialAlpha(alpha, work->handle, anode->node);
            }
        }
        hdr++;
        for (n = 0; n < hdr->count; n++) {
            uv = (MeffectUvNode *)(data + hdr->nodeOfs) + n;
            ukey = (MeffectUvKey *)(data + hdr->keyOfs);
            on = 0;
            for (k = 0; k < uv->num; k++) {
                idx = uv->first + k;
                if (work->frame >= ukey[idx].frame) {
                    on = ukey[idx].on;
                }
            }
            if (on != 0) {
                ((MeffectUvScrollFunc)B3D_TransformGeometryTextureUV)(uv->speed, 0.0f, work->handle, uv->node);
            }
        }
        hdr++;
        for (n = 0; n < hdr->count; n++) {
            uv2 = (MeffectUvNode *)(data + hdr->nodeOfs) + n;
            ukey2 = (MeffectUvKey *)(data + hdr->keyOfs);
            on2 = 0;
            for (k = 0; k < uv2->num; k++) {
                idx = uv2->first + k;
                if (work->frame >= ukey2[idx].frame) {
                    on2 = ukey2[idx].on;
                }
            }
            if (on2 != 0) {
                ((MeffectUvScrollFunc)B3D_TransformGeometryTextureUV)(0.0f, uv2->speed, work->handle, uv2->node);
            }
        }
        model = (MeffectKeyModel *)B3D_GetModel(work->handle);
        model->frame = work->frame;
        model->time = (f32)(work->frame * SYS_GetVsyncVal()) / 60.0f;
    }
    if (work->stat == 0xFE) {
        B3D_DelModel(work->handle);
        D_006440C8[work->handle - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/fmap/work/port/func_0055F720.c */
/* Runs one frame of a single-part map effect: calls the handler of the effect's first part. */
void func_0055F720(s32 slot)
{
    s32 part = D_005924F0[D_00642C40[slot].id][0];

    D_00589258[part](part, D_00642C40[slot].work);
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055F788);

/* from ovl/fmap/work/port/func_0055F8E8.c */
/* Effect with seven parts at one position: parts 1-4 restart at frames 13/28/42/1 of a 60-frame cycle. */
void func_0055F8E8(s32 slot)
{
    u8 kind[7] = { 0, 1, 1, 1, 1, 2, 3 };
    MeffectSevenWork *work;
    MeffectModelExWork *ring;
    MeffectObjExWork *flash;
    s32 effectNo;
    s32 handler;
    s32 i;

    effectNo = D_00642C40[slot].id;
    work = (MeffectSevenWork *)D_00642C40[slot].work;
    if (work->stat == 0) {
        MeffectModelExWork *first = &work->part[0].model;

        first->stat = 0;
        first->tex = work->prio;
        first->prio = work->unk2;
        first->pos = work->pos;
        for (i = 1; i < 5; i++) {
            MeffectObjExWork *obj = &work->part[i].obj;
            obj->stat = 0;
            first->prio = work->unk2; /* the original rewrites part 0 here, not part i */
            obj->pos = work->pos;
        }
        ring = &work->part[5].model;
        flash = &work->part[6].obj;
        ring->stat = 0;
        ring->tex = work->unk2;
        ring->prio = work->unk3;
        ring->unk3 = work->prio;
        ring->pos = work->pos;
        flash->stat = 0;
        flash->prio = work->unk2;
        flash->pos = work->pos;
        flash->scale = 1.0f;
        for (i = 0; i < sizeof(kind); i++) {
            handler = D_005924F0[effectNo][kind[i]];
            D_00589258[handler](handler, &work->part[i]);
        }
        work->frame = 0;
        work->stat = 1;
    }
    if (work->stat == 1) {
        flash = &work->part[6].obj;
        work->part[0].model.pos = work->pos;
        for (i = 1; i < 5; i++) {
            work->part[i].obj.pos = work->pos;
        }
        work->part[5].model.pos = work->pos;
        work->part[6].obj.pos = work->pos;
        flash->scale = 1.0f;
        for (i = 0; i < 4; i++) {
            if (work->frame == D_00593830[i]) {
                MeffectObjExWork *obj = &work->part[1 + i].obj;
                obj->stat = 2;
                obj->frame = 0;
            }
        }
        for (i = 0; i < sizeof(kind); i++) {
            handler = D_005924F0[effectNo][kind[i]];
            D_00589258[handler](handler, &work->part[i]);
        }
        work->frame++;
        work->frame = work->frame % 60;
    }
    if (work->stat == 0xFE) {
        for (i = 0; i < sizeof(kind); i++) {
            work->part[i].obj.stat = 0xFE;
            handler = D_005924F0[effectNo][kind[i]];
            D_00589258[handler](handler, &work->part[i]);
        }
        work->stat = 0xFF;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055FCC0);

/* from ovl/fmap/work/port/func_0055FE50.c */
/* Runs every part handler of the effect in a slot (up to 5 parts, list ends at -1), all on the same work buffer. */
void func_0055FE50(s32 slot)
{
    u32 i;
    s32 *parts;
    s32 part;

    parts = D_005924F0[D_00642C40[slot].id];
    for (i = 0; i < 5 && (part = parts[i]) != -1; i++) {
        D_00589258[part](part, D_00642C40[slot].work);
    }
}

/* from ovl/fmap/work/port/func_0055FF20.c */
/* Effect with three parts on nodes 3/11/21 of a unit's model: each part starts and stops at its own frame and follows its node. */
void func_0055FF20(s32 slot)
{
    s32 timing[3][2] = { { 0, 125 }, { 4, 129 }, { 8, 133 } };
    s32 nodes[3] = { 3, 11, 21 };
    MeffectUnit3Work *work;
    MeffectObjWork *part;
    s32 effectNo;
    s16 unitNo;
    s32 handle;
    B3dMatrix16 *ltm;
    u16 *frame;
    s32 i;

    effectNo = D_00642C40[slot].id;
    work = (MeffectUnit3Work *)D_00642C40[slot].work;
    unitNo = work->unitNo;
    frame = &work->frame;
    part = work->part;
    if (work->stat == 0) {
        *frame = 0;
        for (i = 0; i < 3; i++) {
            part[i].prio = 0;
            if (unitNo >= 0x3FC) {
                part[i].scale = 1.0f;
            } else {
                part[i].scale = GLB_DATA->unk1BAE8[(s16)(unitNo - 0x2EE)].unk20 / 10.0f;
            }
            part[i].stat = 0xFF;
        }
        work->stat = 1;
    }
    if (work->stat == 1) {
        ltm = RwMatrixCreate();
        for (i = 0; i < 3; i++) {
            if (timing[i][0] == *frame) {
                part[i].stat = 0;
            } else if (timing[i][1] == *frame) {
                part[i].stat = 0xFE;
            }
            handle = FMAP_getModelHandle(unitNo);
            if (handle != -1) {
                B3D_ModelGetLTM(handle, nodes[i], (B3dAlignedMatrix *)ltm);
                part[i].pos = ltm->m.pos;
            } else {
                func_00560930("objectID error\n");
            }
        }
        RwMatrixDestroy(ltm);
        if (*frame < 0xFFFF) {
            (*frame)++;
        }
    }
    if (work->stat == 0xFE) {
        for (i = 0; i < 3; i++) {
            if (part[i].stat != 0xFF) {
                part[i].stat = 0xFE;
            }
        }
        work->stat = 0xFF;
    }
    for (i = 0; i < 3; i++) {
        D_00589258[D_005924F0[effectNo][i]](D_005924F0[effectNo][i], &part[i]);
    }
}

/* from ovl/fmap/work/port/func_00560210.c */
/* Effect on a unit's map model: scales it by the unit's size (units below 0x3FC), follows the model's node 3, then runs its part. */
void func_00560210(s32 slot)
{
    MeffectUnitWork *work;
    MeffectObjWork *part;
    s32 effectNo;
    s16 unitNo;
    s32 handle;
    B3dMatrix16 *ltm;

    effectNo = D_00642C40[slot].id;
    work = (MeffectUnitWork *)D_00642C40[slot].work;
    part = &work->part;
    unitNo = work->unitNo;
    if (work->stat == 0) {
        part->stat = 0;
        part->prio = 0;
        if (unitNo >= 0x3FC) {
            part->scale = 1.0f;
        } else {
            part->scale = GLB_DATA->unk1BAE8[(s16)(unitNo - 0x2EE)].unk20 / 10.0f;
        }
        work->stat = 1;
    }
    if (work->stat == 1) {
        handle = FMAP_getModelHandle(unitNo);
        if (handle != -1) {
            ltm = RwMatrixCreate();
            B3D_ModelGetLTM(handle, 3, (B3dAlignedMatrix *)ltm);
            part->pos = ltm->m.pos;
            RwMatrixDestroy(ltm);
        } else {
            func_00560930("objectID error\n");
        }
    }
    if (work->stat == 0xFE) {
        if (part->stat != 0xFF) {
            part->stat = 0xFE;
        }
        work->stat = 0xFF;
    }
    D_00589258[D_005924F0[effectNo][0]](D_005924F0[effectNo][0], part);
}

/* from ovl/fmap/work/port/func_005603C0.c */
/* Scales three nodes of a model by the per-frame scale tables (frame number at model+0x5C, first 60 frames only). */
void func_005603C0(s32 handle)
{
    s32 nodes[3] = { 2, 3, 8 };
    u32 i;
    u32 frame;
    B3dV3d *scales;
    B3dRwFrame *rwFrame;

    frame = *(u32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    for (i = 0; i < 3; i++) {
        scales = D_00589648[i];
        rwFrame = B3D_ModelGetFrame(handle, nodes[i]);
        if (rwFrame != NULL && frame < 60) {
            RwFrameScale(rwFrame, &scales[frame], 1);
        }
    }
}

/* from ovl/fmap/work/port/func_00560498.c */
/* Scales node 2 of a model by the per-frame scale table (frame number at model+0x5C, first 18 frames only). */
void func_00560498(s32 handle)
{
    u32 frame;
    B3dRwFrame *rwFrame;

    frame = *(u32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    if (frame < 18) {
        rwFrame = B3D_ModelGetFrame(handle, 2);
        if (rwFrame != NULL) {
            RwFrameScale(rwFrame, &D_00593758[frame], 1);
        }
    }
}

/* from ovl/fmap/work/port/func_00560500.c */
/* Pulses two nodes of a model over a 60-frame cycle (scale 1.0 -> 1.05/1.2 -> 1.0, frame number at model+0x5C). */
void func_00560500(s32 handle)
{
    s32 nodes[2] = { 2, 3 };
    s32 frame;
    B3dV3d scale;
    B3dRwFrame *rwFrame;
    s32 i;

    frame = *(s32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    if (frame < 30) {
        scale.x = scale.y = ((f32)frame * 5.0f / 30.0f + 100.0f) / 100.0f;
        scale.z = ((f32)frame * 20.0f / 30.0f + 100.0f) / 100.0f;
    } else {
        scale.x = scale.y = ((f32)(frame - 30) * -5.0f / 30.0f + 105.0f) / 100.0f;
        scale.z = ((f32)(frame - 30) * -20.0f / 30.0f + 120.0f) / 100.0f;
    }
    for (i = 0; i < 2; i++) {
        rwFrame = B3D_ModelGetFrame(handle, nodes[i]);
        if (rwFrame != NULL) {
            RwFrameScale(rwFrame, &scale, 1);
        }
    }
}

/* from ovl/fmap/work/port/func_00560650.c */
/* Applies a keyframed per-axis node scale animation (from the model's sozai file) to a model at its current frame. */
void func_00560650(s32 handle)
{
    B3dModel *model;
    s32 frame;
    u16 part;
    BmapScaleAnimFile *file;
    u32 nodeNum[3];
    s32 nodeOfs[3];
    s32 keyOfs[3];
    s32 axis;
    u32 j;
    s32 k;
    s32 idx;
    s32 hi;
    s32 lo;
    BmapScaleAnimNode *node;
    BmapScaleAnimKey *keys;
    f32 value;
    s16 dt;
    s16 span;
    B3dV3d scale;
    B3dRwFrame *rwFrame;

    model = B3D_GetModel(handle);
    part = *(u16 *)((u8 *)model + 0x5E);
    frame = *(u16 *)((u8 *)model + 0x5C);
    file = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005913B8[D_005918D8[part][2]])));
    nodeNum[0] = file->axis[0].nodeNum;
    nodeNum[1] = file->axis[1].nodeNum;
    nodeNum[2] = file->axis[2].nodeNum;
    nodeOfs[0] = file->axis[0].nodeOfs;
    nodeOfs[1] = file->axis[1].nodeOfs;
    nodeOfs[2] = file->axis[2].nodeOfs;
    keyOfs[0] = file->axis[0].keyOfs;
    keyOfs[1] = file->axis[1].keyOfs;
    keyOfs[2] = file->axis[2].keyOfs;
    for (axis = 0; axis < 3; axis++) {
        for (j = 0; j < nodeNum[axis]; j++) {
            scale.x = scale.y = scale.z = 1.0f;
            node = (BmapScaleAnimNode *)((u8 *)file + nodeOfs[axis]) + j;
            keys = (BmapScaleAnimKey *)((u8 *)file + keyOfs[axis]);
            hi = -1;
            lo = -1;
            for (k = 0; k < node->keyNum; k++) {
                idx = node->keyStart + k;
                if (keys[idx].frame < frame) {
                    lo = idx;
                    continue;
                }
                hi = idx;
                break;
            }
            if (hi == 0) {
                value = keys[0].value;
            } else if (hi == -1) {
                idx = node->keyStart + node->keyNum - 1;
                value = keys[idx].value;
            } else if (lo != -1) {
                dt = frame - keys[lo].frame;
                span = keys[hi].frame - keys[lo].frame;
                value = (keys[hi].value - keys[lo].value) * dt / span + keys[lo].value;
            }
            if (lo != -1) {
                scale.x = scale.y = scale.z = 1.0f;
                if (axis == 0) {
                    scale.x = value;
                } else if (axis == 1) {
                    scale.y = value;
                } else {
                    scale.z = value;
                }
                rwFrame = B3D_ModelGetFrame(handle, node->nodeId);
                if (rwFrame != NULL) {
                    RwFrameScale((B3dFrame *)rwFrame, &scale, 1);
                } else {
                    /* "NODEID ga ijou %d\n" (bad node id) */
                    func_00560930("NODEID \202\252\210\331\217\355 %d\n", node->nodeId);
                }
            }
        }
    }
}

/* from ovl/fmap/work/port/func_00560930.c */
/* Debug print stub: takes printf-style arguments and does nothing (output compiled out). */
void func_00560930(const char *fmt, ...)
{
}

/* from ovl/fmap/work/port/MNMF_MapMenuMainBoot.c */
/* Starts the map menu task (once) with the map number, the menu to open and its two parameters. */
void MNMF_MapMenuMainBoot(s32 map, s32 menu, s32 arg8, s32 arg6)
{
    Task *task;
    MnmfMapMenuWork *work;

    if (D_00589658 == NULL) {
        task = SYS_RgstTask(func_00560D10, sizeof(MnmfMapMenuWork), 100);
        memset(task->state, 0, sizeof(MnmfMapMenuWork));
        work = (MnmfMapMenuWork *)task->state;
        D_00589658 = task;
        work->map = map;
        work->menu = menu;
        work->unk8 = arg8;
        work->unk48 = arg6;
    }
}

/* from ovl/fmap/work/port/MNMF_MapMenuMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 MNMF_MapMenuMainQuery(void)
{
    return D_00589658 != NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_MapMenuMainBreak);

/* from ovl/fmap/work/port/MNMF_MapMenuMsgInit.c */
/* Creates message window 1 for the map menu: callbacks, flags, the two message files, speed, colours and region. */
void MNMF_MapMenuMsgInit(void)
{
    s32 sysMsg;
    s32 msg;

    MSF_MsgCreate(1, 0, D_00589908, 0);
    MSF_MsgSetInsertCallBack(1, func_00567AA8);
    MSF_MsgSetAnimCallBack_Wnd(1, EVMF_MsgAnimCallBack);
    MSF_MsgSetAnimCallBack_Pgcur(1, EVMF_MsgAnimCallBack_Pgcur);
    MSF_MsgSetFlag(1, 0x20800000, 0);
    msg = EVMF_GetMsgAddr(&sysMsg);
    MSF_MsgAdd(1, sysMsg, 1);
    MSF_MsgAdd(1, msg, 1);
    MSF_MsgSetSpaceSize(1, 6, 12);
    MNMF_MapMenuMsgSpeed();
    MSF_MsgSetSpkColor(1, D_00593A68);
    MSF_MsgSetRegion(1, 0x1C, 0x12, 0x1C8, 0x19C);
    MSF_MsgSetRegionFlag(1, 0x2400);
}

/* from ovl/fmap/work/port/MNMF_MapMenuMsgExit.c */
/* Suspends the battle item selection list (list 1). */
void MNMF_MapMenuMsgExit(void)
{
    MSF_MsgDestroy(1);
}

/* from ovl/fmap/work/port/MNMF_MapMenuMsgSpeed.c */
/* Sets the map menu's message speed from the message-speed option of the save data. */
void MNMF_MapMenuMsgSpeed(void)
{
    MSF_MsgSetSpeed(1, EVMA_msg_speed[*(u8 *)0x01FFF573]);
}

/* from ovl/fmap/work/port/MNMF_GSysMenuMainBoot.c */
/* Starts the system menu task (once) with the menu to open and its parameter. */
void MNMF_GSysMenuMainBoot(s32 menu, s32 param)
{
    Task *task;
    MnmfGSysMenuWork *work;

    if (D_0058965C == NULL) {
        task = SYS_RgstTask(func_00567B70, sizeof(MnmfGSysMenuWork), 100);
        memset(task->state, 0, sizeof(MnmfGSysMenuWork));
        work = (MnmfGSysMenuWork *)task->state;
        D_0058965C = task;
        work->menu = menu;
        work->param = param;
    }
}

/* from ovl/fmap/work/port/MNMF_GSysMenuMainQuery.c */
/* System menu state: 0 = not running, 2 = waiting (flag 0x8000 set), 1 = running. */
s32 MNMF_GSysMenuMainQuery(void)
{
    if (D_0058965C != NULL) {
        if (((MnmfGSysMenuWork *)D_0058965C->state)->flags & 0x8000) {
            return 2;
        }
        return 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_GSysMenuMainStockIndex);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_GSysMenuMainSend);

/* from ovl/fmap/work/port/func_00560D10.c */
/* Map menu task: runs the handler of the current mode until one ends the frame, then plays a delayed sound. */
void func_00560D10(Task *task)
{
    MnmfMapMenuWork *work;

    do {
        work = (MnmfMapMenuWork *)task->state;
    } while (D_00589D18[work->mode](work) != 1);

    if (work->unk56 != 0) {
        if (--work->unk56 == 0) {
            SNDDRV_StartSound(work->unk58);
        }
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560DA0);

/* from ovl/fmap/work/port/func_00560E88.c */
/* Map menu exit mode: restores what the menu changed (per the flags), then deletes the menu task. */
s32 func_00560E88(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        if (!(work->unk40 & 0x20)) {
            func_68DB08();
        }
        if (!(work->unk40 & 0x80)) {
            EvtSetHensu(0x12, -1);
        }
        if (work->map == 2) {
            FMAP_DisebleKorijyon();
        }
        work->step++;
        break;
    case 1:
        SYS_DelTask(D_00589658);
        D_00589658 = NULL;
        break;
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560F38);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00561130);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00561230);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005617B8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005618F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00562028);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005624A0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00562710);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00562C68);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00562E70);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00562F28);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00563258);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00563558);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00563798);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005638D0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00563B60);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00563DF0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00563FE8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005642C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00564520);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005647C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005648B8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00564A98);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00564D68);

/* from ovl/fmap/work/port/func_00564FE0.c */
/* Returns the message number of the name of item `itemNo` (by item kind), or -1 for no item. */
s32 func_00564FE0(s32 itemNo)
{
    GlbItemRow *row;
    u8 kind;
    u16 infoNo;

    if (itemNo < 0 || itemNo == 0xFFFF) {
        return -1;
    }
    row = GLB_ITEM_ROW(itemNo);
    kind = GLB_ITEM_KIND(row);
    if (kind == 0) {
        return GLB_ITEM_INFONO(row) + 0x71;
    }
    if (kind == 1) {
        return GLB_ITEM_INFONO(row) + 0xCD;
    }
    infoNo = GLB_ITEM_INFONO(row);
    if (GLB_DATA->unkF6A8[infoNo].unk0 < 6) {
        return infoNo + 0x19C;
    }
    return infoNo + 0x149;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565068);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005650F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565170);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005651E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565260);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565360);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565430);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565500);

/* from ovl/fmap/work/port/func_00565580.c */
/* Unused list step (its list calls are unresolved imports): triangle (3), L1/R1 (5/6), or ok (1, with cursor) / cancel; returns 1 once decided. */
s32 func_00565580(BmapPartsShopWork *work)
{
    u16 trig;
    s32 stat;
    s32 button;

    trig = sys_padTrig[0];
    if (trig & 0x10) {
        work->result = 3;
    } else if (trig & 0xC) {
        if (trig & 4) {
            work->result = 5;
        } else {
            work->result = 6;
        }
    } else {
        goto list;
    }
    func_0(0);
    return 1;
list:
    stat = func_0();
    if (stat != 2) {
        return 0;
    }
    button = func_0();
    if (button == 1) {
        work->result = button;
        work->cursor = func_0();
    } else if (button == 0) {
        work->result = stat;
    } else {
        work->result = -1;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_00565648.c */
/* Parts list step: triangle (3), L1/R1 (5/6, then calls func_6AEB68) or the list's own result. */
void func_00565648(BmapPartsShopWork *work)
{
    u16 trig;

    trig = sys_padTrig[0];
    if (trig & 0x10) {
        work->result = 3;
    } else if (trig & 0xC) {
        if (trig & 4) {
            work->result = 5;
        } else {
            work->result = 6;
        }
        func_692668();
    } else {
        func_692430(&work->result);
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005656A8);

/* from ovl/fmap/work/port/func_00565728.c */
/* Unused list step (its list calls are unresolved imports): triangle (3), L1/R1 (5/6), or ok (1, with cursor) / cancel; returns 1 once decided. */
s32 func_00565728(BmapPartsShopWork *work)
{
    u16 trig;
    s32 stat;
    s32 button;

    trig = sys_padTrig[0];
    if (trig & 0x10) {
        work->result = 3;
    } else if (trig & 0xC) {
        if (trig & 4) {
            work->result = 5;
        } else {
            work->result = 6;
        }
    } else {
        goto list;
    }
    func_0(0);
    return 1;
list:
    stat = func_0();
    if (stat != 2) {
        return 0;
    }
    button = func_0();
    if (button == 1) {
        work->result = button;
        work->cursor = func_0();
    } else if (button == 0) {
        work->result = stat;
    } else {
        work->result = -1;
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005657F0);

/* from ovl/fmap/work/port/func_00565870.c */
/* Polls an (unresolved) list: when it is done stores the result; in menu 1 / mode 9 also reacts to pad buttons. */
s32 func_00565870(MnmfMapMenuWork *work)
{
    s32 stat;
    s32 button;
    s32 pad;
    s32 held;

    stat = func_0();
    if ((u32)(stat - 2) >= 2) {
        if (work->menu == 1 && work->mode == 9) {
            pad = D_003C98C0;
            if (pad & 0x10) {
                work->unk20 = 3;
            } else {
                held = pad | D_003C98A0;
                if (held & 0x5003) {
                    if (held & 0x1001) {
                        work->unk20 = 0x3EA;
                    } else {
                        work->unk20 = 0x3EB;
                    }
                } else {
                    return 0;
                }
            }
            func_0(0);
            return 1;
        }
        return 0;
    }
    if (stat == 2 || (button = func_0()) == 1) {
        work->unk20 = 1;
        work->unk24 = func_0();
    } else if (button == 0) {
        work->unk20 = 2;
    } else {
        work->unk20 = -1;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_00565970.c */
/* Polls an (unresolved) list: status 1 = cancelled, status 3 = finished (1 = item chosen, 2 = cancelled, -1 = other). */
s32 func_00565970(MnmfMapMenuWork *work)
{
    s32 stat;
    s32 button;

    stat = func_0();
    if (stat != 1) {
        if (stat != 3) {
            return 0;
        }
        button = func_0();
        if (button == 1) {
            work->unk20 = button;
            work->unk24 = func_0();
        } else if (button == 0) {
            work->unk20 = 2;
        } else {
            work->unk20 = -1;
        }
    } else {
        work->unk20 = 2;
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005659E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565A40);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565A80);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565AF0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565B20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565B50);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565B80);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565BB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565BE0);

/* from ovl/fmap/work/port/func_00565C20.c */
/* Turns the shop's status display on or off (flag 0x4000) and updates the imported info window. */
void func_00565C20(MnmfMapMenuWork *work, s32 on)
{
    if (on == 1) {
        work->unk40 |= 0x4000;
        if (work->map == 1 && !(work->unk40 & 0x10)) {
            func_0(0, 3);
            func_0(0, func_00565F10());
        }
    } else {
        work->unk40 &= ~0x4000;
        if (work->map == 1 && !(work->unk40 & 0x10)) {
            func_0(0);
        }
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565CB0);

/* from ovl/fmap/work/port/func_00565D20.c */
/* Opens or closes the item preview (flag 0x1000) and dims or restores the menus. */
void func_00565D20(MnmfMapMenuWork *work, s32 on, s32 itemNo)
{
    if (on == 1) {
        if (!(work->unk40 & 0x1000)) {
            func_69CD30(itemNo, 0x100, 0xE0, 0xFA);
        }
        func_0(0x32);
        func_0(0, 0x32);
        work->unk40 |= 0x1000;
    } else {
        if (work->unk40 & 0x1000) {
            func_69D068();
        }
        func_0(0, 100);
        func_0(100);
        work->unk40 &= ~0x1000;
    }
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565DC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565E40);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565EB0);

/* from ovl/fmap/work/port/func_00565F10.c */
/* Returns the first word of the global game data. */
s32 func_00565F10(void)
{
    return GLB_DATA->unk0;
}

/* from ovl/fmap/work/port/func_00565F20.c */
/* Identity helper: returns its argument unchanged. */
s32 func_00565F20(s32 value)
{
    return value;
}

/* from ovl/fmap/work/port/func_00565F28.c */
/* Returns byte `slot` (unk12..unk15) of a unit record: negative numbers are stock units (~no), others party units. */
u8 func_00565F28(s32 unitNo, s32 slot)
{
    s32 index = unitNo;
    if (unitNo < 0) index = -1 - unitNo;
    if (unitNo < 0) {
        return (&GLB_DATA->unkBD8[index].unk12)[slot];
    }
    return (&GLB_DATA->unk1DA8[index].unk12)[slot];
}

/* from ovl/fmap/work/port/func_00565F70.c */
/* Returns the type of equipment slot `slot` of party unit `unitNo`, or -1 for a negative unit number. */
s32 func_00565F70(s32 unitNo, s32 slot)
{
    if (unitNo < 0) {
        return -1;
    }
    return GLB_DATA->unk1DA8[unitNo].unk22[slot].type;
}

/* from ovl/fmap/work/port/func_00565FA8.c */
/* Returns the part number of equipment slot `slot` of party unit `unitNo`, or 0xFFFF for a negative unit number. */
u16 func_00565FA8(s32 unitNo, s32 slot)
{
    if (unitNo < 0) {
        return 0xFFFF;
    }
    return GLB_DATA->unk1DA8[unitNo].unk22[slot].part;
}

/* from ovl/fmap/work/port/func_00565FE0.c */
/* Copies the 9 part numbers of a unit (negative: stock unit ~no) into `parts` and counts them per kind in `counts`. */
void func_00565FE0(s32 unitNo, s32 *parts, u8 *counts)
{
    s32 i;

    if (unitNo < 0) {
        unitNo = ~unitNo;
        for (i = 0; i < 4; i++) {
            parts[i] = GLB_DATA->unkBD8[unitNo].unk20[6 + i];
        }
        parts[4] = GLB_DATA->unkBD8[unitNo].unk20[1];
        parts[5] = GLB_DATA->unkBD8[unitNo].unk20[2];
        parts[6] = GLB_DATA->unkBD8[unitNo].unk20[3];
        parts[7] = GLB_DATA->unkBD8[unitNo].unk20[4];
        parts[8] = GLB_DATA->unkBD8[unitNo].unk20[5];
    } else {
        for (i = 0; i < 4; i++) {
            parts[i] = GLB_DATA->unk1DA8[unitNo].unk52[6 + i];
        }
        parts[4] = GLB_DATA->unk1DA8[unitNo].unk52[1];
        parts[5] = GLB_DATA->unk1DA8[unitNo].unk52[2];
        parts[6] = GLB_DATA->unk1DA8[unitNo].unk52[3];
        parts[7] = GLB_DATA->unk1DA8[unitNo].unk52[4];
        parts[8] = GLB_DATA->unk1DA8[unitNo].unk52[5];
    }
    if (counts != NULL) {
        memset(counts, 0, 13);
        for (i = 0; i < 9; i++) {
            if (parts[i] != 0xFFFF) {
                counts[GLB_PARTS_TBL[GLB_DATA->unk22FC[parts[i]].unk20].unk0]++;
            }
        }
    }
}

/* from ovl/fmap/work/port/func_00566168.c */
/* Checks whether part `itemNo` still fits in the 4 slots of `parts` when slot `skip` is replaced (sizes in unk1). */
s32 func_00566168(s32 *parts, s32 skip, s32 itemNo)
{
    s32 i;
    s32 room;

    room = 4;
    for (i = 0; i < 4; i++) {
        if (parts[i] != 0xFFFF && i != skip) {
            room -= GLB_PARTS_TBL[GLB_DATA->unk22FC[parts[i]].unk20].unk1;
        }
    }
    return GLB_PARTS_TBL[GLB_DATA->unk22FC[itemNo].unk20].unk1 <= room;
}

/* from ovl/fmap/work/port/func_00566208.c */
/* Returns the party slot (0..5) whose member record holds unit `unitNo`, or -1 if none. */
s32 func_00566208(s32 unitNo)
{
    s32 i;
    s32 found;

    found = -1;
    if (unitNo < 0) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF && GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0 == unitNo) {
            found = i;
            break;
        }
    }
    return found;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005662A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005662F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005663F8);

/* from ovl/fmap/work/port/func_00566560.c */
/* Checks whether item `itemNo` can be put into equipment slot `slot` of a unit: returns -1 if fine, else a message number (0x18 no room, 0x19-0x1C pair conflict, 0x1D/0x1E pair complete); out gets the item and its paired item. */
s32 func_00566560(s32 unitNo, s32 slot, s32 itemNo, u16 *out)
{
    s32 items[9];
    s8 kindCount[13];
    s32 result;
    s32 pairKind;
    s32 sameKind;
    s32 i;

    if (itemNo == 0xFFFF) {
        return -1;
    }
    result = -1;
    if (out != NULL) {
        for (i = 0; i < 3; i++) {
            out[i] = 0xFFFF;
        }
    }
    if (slot < 4) {
        func_00565FE0(unitNo, items, (u8 *)kindCount);
        if (func_00566168(items, slot, itemNo) == 0) {
            result = 0x18;
        } else {
            pairKind = -1;
            sameKind = 0;
            if (out != NULL) {
                out[0] = itemNo;
            }
            if (items[slot] != 0xFFFF) {
                sameKind = GLB_PARTS_TBL[GLB_DATA->unk22FC[itemNo].unk20].unk0 == GLB_PARTS_TBL[GLB_DATA->unk22FC[items[slot]].unk20].unk0;
            }
            switch (GLB_PARTS_TBL[GLB_DATA->unk22FC[itemNo].unk20].unk0) {
            case 7:
                if (!sameKind && kindCount[7] != 0) {
                    result = 0x19;
                } else {
                    pairKind = 9;
                }
                break;
            case 8:
                if (!sameKind && kindCount[8] != 0) {
                    result = 0x1A;
                } else {
                    pairKind = 10;
                }
                break;
            case 9:
                if (!sameKind && kindCount[9] != 0) {
                    result = 0x1B;
                } else {
                    pairKind = 7;
                }
                break;
            case 10:
                if (!sameKind && kindCount[10] != 0) {
                    result = 0x1C;
                } else {
                    pairKind = 8;
                }
                break;
            }
            if (pairKind < 0) {
                return result;
            }
            for (i = 0; i < 4; i++) {
                if (items[i] != 0xFFFF && i != slot && GLB_PARTS_TBL[GLB_DATA->unk22FC[items[i]].unk20].unk0 == pairKind) {
                    if (out != NULL) {
                        out[1] = items[i];
                    }
                    kindCount[GLB_PARTS_TBL[GLB_DATA->unk22FC[itemNo].unk20].unk0]++;
                    if (kindCount[7] && kindCount[9]) {
                        result = 0x1D;
                    } else if (kindCount[8] && kindCount[10]) {
                        result = 0x1E;
                    }
                }
            }
        }
    }
    return result;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00566840);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00566CF8);

/* from ovl/fmap/work/port/func_005671D0.c */
/* Counts how many party units and MS currently have the part itemNo equipped. */
s32 func_005671D0(s32 itemNo)
{
    GlbRec1DA8 *unit;
    GlbRecBD8 *ms;
    s32 count;
    s32 i;
    s32 j;
    u8 unitNo;

    count = 0;
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            unitNo = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;
            if (unitNo != 0xFF) {
                unit = &GLB_DATA->unk1DA8[unitNo];
                if (unit->unk52[0] == itemNo) count++;
                if (unit->unk52[1] == itemNo) count++;
                if (unit->unk52[2] == itemNo) count++;
                if (unit->unk52[3] == itemNo) count++;
                if (unit->unk52[4] == itemNo) count++;
                if (unit->unk52[5] == itemNo) count++;
                for (j = 6; j < 10; j++) {
                    if (unit->unk52[j] == itemNo) count++;
                }
            }
        }
    }
    for (i = 0; i < 45; i++) {
        ms = &GLB_DATA->unkBD8[i];
        if (ms->unk20[0] != 0xFFFF) {
                if (ms->unk20[0] == itemNo) count++;
                if (ms->unk20[1] == itemNo) count++;
                if (ms->unk20[2] == itemNo) count++;
                if (ms->unk20[3] == itemNo) count++;
                if (ms->unk20[4] == itemNo) count++;
                if (ms->unk20[5] == itemNo) count++;
                for (j = 6; j < 10; j++) {
                    if (ms->unk20[j] == itemNo) count++;
                }
        }
    }
    return count;
}

/* from ovl/fmap/work/port/func_00567388.c */
/* Sets the per-slot flag of a unit (no >= 0) or MS (no < 0) for one slot, or for all slots when slot is 11. */
void func_00567388(s32 no, s32 slot, s32 value)
{
    GlbRecBD8 *ms;
    GlbRec1DA8 *unit;
    s32 idx;
    s32 count;

    idx = no;
    if (idx < 0) {
        idx = -idx - 1;
    }
    count = 1;
    if (slot == 11) {
        count = 11;
        slot = 0;
    }
    for (; count > 0; count--, slot++) {
        if (no < 0) {
            ms = &GLB_DATA->unkBD8[idx];
            if (slot == 0) {
                if (ms->unk20[0] != 0xFFFF) {
                    ms->unk34[0] = value;
                }
            } else if (slot == 1) {
                if (ms->unk20[1] != 0xFFFF) {
                    ms->unk34[1] = value;
                }
            } else if (slot == 2) {
                if (ms->unk20[2] != 0xFFFF) {
                    ms->unk34[2] = value;
                }
            } else if (slot == 3) {
                if (ms->unk20[3] != 0xFFFF) {
                    ms->unk34[3] = value;
                }
            } else if (slot == 4) {
                if (ms->unk20[4] != 0xFFFF) {
                    ms->unk34[4] = value;
                }
            } else if (slot == 5) {
                if (ms->unk20[5] != 0xFFFF) {
                    ms->unk34[5] = value;
                }
            } else if (slot == 6) {
                if (func_00567748(no, 0)) {
                    ms->unk34[6] = value;
                }
            } else if (slot == 7) {
                if (func_00567748(no, 1)) {
                    ms->unk34[7] = value;
                }
            }
        } else {
            unit = &GLB_DATA->unk1DA8[idx];
            if (slot == 0) {
                if (unit->unk52[0] != 0xFFFF) {
                    unit->unk66[0] = value;
                }
            } else if (slot == 1) {
                if (unit->unk52[1] != 0xFFFF) {
                    unit->unk66[1] = value;
                }
            } else if (slot == 2) {
                if (unit->unk52[2] != 0xFFFF) {
                    unit->unk66[2] = value;
                }
            } else if (slot == 3) {
                if (unit->unk52[3] != 0xFFFF) {
                    unit->unk66[3] = value;
                }
            } else if (slot == 4) {
                if (unit->unk52[4] != 0xFFFF) {
                    unit->unk66[4] = value;
                }
            } else if (slot == 5) {
                if (unit->unk52[5] != 0xFFFF) {
                    unit->unk66[5] = value;
                }
            } else if (slot == 6) {
                if (func_00567748(no, 0)) {
                    unit->unk66[6] = value;
                }
            } else if (slot == 7) {
                if (func_00567748(no, 1)) {
                    unit->unk66[7] = value;
                }
            } else if (slot == 8) {
                if (func_005676A8(idx, 2)) {
                    unit->unk66[8] = value;
                }
            } else if (slot == 9) {
                if (func_005676A8(idx, 3)) {
                    unit->unk66[9] = value;
                }
            } else if (slot == 10) {
                if (func_005676A8(idx, 4)) {
                    unit->unk66[10] = value;
                }
            }
        }
    }
}

/* from ovl/fmap/work/port/func_005676A8.c */
/* Returns 1 when the unit has an active, removable part equipped in a slot of the given type. */
s32 func_005676A8(s32 unitNo, s32 type)
{
    GlbPartEntry *sobi;
    GlbRecBFA8 *equip;
    s32 i;
    u16 itemNo;
    u8 flag;

    sobi = GLB_DATA->unk1DA8[unitNo].unk22;
    for (i = 0; i < 6; i++, sobi++) {
        itemNo = sobi->part;
        if (itemNo != 0xFFFF) {
            equip = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];
            flag = equip->unkF;
            if (equip->unkE != 5 && flag != 0 && itemNo != 0x264 && sobi->type == type) {
                return 1;
            }
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_00567748.c */
/* Checks whether the unit has a part of a kind that occupies weapon side 0 or 1. */
s32 func_00567748(s32 unitNo, s32 side)
{
    s32 items[9];
    s8 kindCount[13];

    func_00565FE0(unitNo, items, (u8 *)kindCount);
    if (side == 0) {
        if (kindCount[7] || kindCount[9] || kindCount[11] || kindCount[12]) {
            return 1;
        }
    } else if (side == 1) {
        if (kindCount[8] || kindCount[10]) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_005677D0.c */
/* Returns -1 when the unit has parts of kinds 1, 2 and 3 equipped, otherwise 0. */
s32 func_005677D0(s32 unitNo)
{
    s32 items[9];
    s8 kindCount[13];
    s32 result;

    result = -1;
    func_00565FE0(unitNo, items, (u8 *)kindCount);
    if (kindCount[1] == 0 || kindCount[2] == 0 || kindCount[3] == 0) {
        result = 0;
    }
    return result;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567820);

/* from ovl/fmap/work/port/func_00567868.c */
/* Returns 1 if the unit has a fitted part (other than part 0x264) whose equip info allows something, else 0. */
s32 func_00567868(s32 unitNo)
{
    GlbRec1DA8 *unit;
    GlbEquipInfo *equip;
    u16 partNo;
    u8 kind, flag;
    s32 i;

    unit = &GLB_DATA->unk1DA8[unitNo];
    for (i = 0; i < 6; i++) {
        partNo = unit->unk22[i].part;
        if (partNo != 0xFFFF) {
            equip = &GLB_FIXED->equip[GLB_ITEM(partNo)->infoNo];
            kind = equip->unkE;
            flag = equip->unkF;
            if (kind != 5 && flag != 0 && partNo != 0x264) {
                return 1;
            }
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005678F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567940);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567988);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005679E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567A38);

/* from ovl/fmap/work/port/func_00567A78.c */
/* Removes guest `no` from the party. */
void func_00567A78(s16 no)
{
    func_67C3C0(no, 1, 0, 0);
}

/* from ovl/fmap/work/port/func_00567AA8.c */
/* Message argument callback: gives the address of the name/value that argument `type` refers to (1 = a number). */
s32 func_00567AA8(s32 arg0, s32 arg1, u32 type, s32 arg3, s32 *out)
{
    switch (type) {
    case 0:
    case 7:
        *out = 0x01FDE880;
        return 0;
    case 2:
    case 5:
    case 6:
    case 8:
        *out = 0x01FDE880 + D_00589660[0] * 0x78;
        return 0;
    case 9:
    case 16:
        *out = 0x01FDEDA8 + D_00589664 * 0x7C;
        return 0;
    case 35:
        *out = 0x01FDF2FC + D_00589660[0] * 0x28;
        return 0;
    case 36:
        *out = 0x01FDDBD8 + D_00589660[0] * 0x48;
        return 0;
    case 3:
    case 4:
    case 10:
    case 11:
    case 37:
        *out = (s32)D_00589660;
        return 1;
    }
    return -1;
}

/* from ovl/fmap/work/port/func_00567B70.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_00567B70(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_00589D80[work->unk0](work) != 1);
}

/* from ovl/fmap/work/port/func_00567BD0.c */
/* Map menu mode: sets up the menu message once, then returns to mode 2 (no map) or 3. */
s32 func_00567BD0(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        func_68D290();
        work->step++;
    case 1:
        func_68D2A0(-1, NULL);
        work->unk2C = 1;
        if (work->map < 0) {
            work->step = 0;
            work->mode = 2;
        } else {
            work->step = 0;
            work->mode = 3;
        }
        return 0;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_00567C58.c */
/* Closes the menu windows and deletes the menu task. */
s32 func_00567C58(void)
{
    func_68DB08();
    SYS_DelTask(D_0058965C);
    D_0058965C = NULL;
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567C90);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567FD0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005683B0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005684C8);

/* from ovl/fmap/work/port/MNMF_GSysCreateStockMS.c */
/* Builds a stock MS from the parts set of a G-system entry; returns 0 if no entry, parts full or no free stock slot. */
s32 MNMF_GSysCreateStockMS(s32 msNo, s32 noBody)
{
    MnmaGsysInfo *info;
    s32 i;
    s32 item;
    s32 stockNo;
    s16 *parts;

    info = MNMA_gsys_info;
    for (i = 0; i < sizeof(MNMA_gsys_info) / sizeof(MNMA_gsys_info[0]); i++, info++) {
        if (info->items[0] == msNo) {
            break;
        }
    }
    if (i == 39) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (info->items[i] >= 0 && func_6787C8((u16)info->items[i]) >= 99) {
            return 0;
        }
    }
    for (i = 0; i < 45; i++) {
        if (GLB_DATA->unkBD8[i].unk20[0] == 0xFFFF) {
            break;
        }
    }
    if (i == 45) {
        return 0;
    }
    item = info->items[0];
    if (item >= 0) {
        if (!noBody) {
            MMSF_ApplyItemCount(item, 1);
        }
        stockNo = func_678928(-1, 9, item);
    }
    item = info->items[1];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_678928(stockNo, 4, item);
    }
    item = info->items[2];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_678928(stockNo, 5, item);
    }
    item = info->items[3];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_678928(stockNo, 6, item);
    }
    item = info->items[4];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_678928(stockNo, 7, item);
    }
    item = info->items[5];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_678928(stockNo, 8, item);
    }
    parts = &info->items[6];
    for (i = 0; i < 4; i++, parts++) {
        item = *parts;
        if (item >= 0) {
            MMSF_ApplyItemCount(item, 1);
            func_678928(stockNo, i, item);
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_SetupForm.c */
/* Builds the 2D elements of a form from its part list (terminated by type -1) at position (x, y). */
s32 MSF_SetupForm(MsfForm *form, MsfFormPart *parts, MsfFormElem *elems, s32 prio, s16 x, s16 y, u8 alpha, u32 attr)
{
    MsfPartTex *tex;
    MsfUV *uv;
    s32 count;
    s32 i;

    memset(form, 0, sizeof(MsfForm));
    form->parts = parts;
    form->elems = elems;
    form->alpha = alpha;
    form->width = x;
    form->height = y;
    count = 0;
    while (parts->type != -1) {
        tex = parts->tex;
        if (tex == NULL) {
            MSF_Setup2DColWnd(elems, parts->type, prio, parts->w, parts->h, parts->color,
                              x + parts->x, y + parts->y, alpha + parts->alphaAdd, parts->attr | attr);
        } else {
            uv = (tex->uv.w != 0 || tex->uv.h != 0) ? &tex->uv : NULL;
            MSF_Setup2DSprite(elems, parts->type, prio, tex->texture, tex->image, uv,
                              x + parts->x, y + parts->y, alpha + parts->alphaAdd, parts->attr | attr);
            if (elems->unkC == 0.0f && elems->unk10 == 0.0f) {
                elems->unkC = parts->w;
                elems->unk10 = parts->h;
                MSF_Update2D(elems, 0x80000000);
            }
            for (i = 0; i < 4; i++) {
                elems->colors[i] = parts->color;
            }
        }
        count++;
        parts++;
        elems++;
    }
    form->count = count;
    return 1;
}

/* from ovl/fmap/work/port/MSF_UpdateForm.c */
/* Applies the form's position and alpha to every element and updates its quad. */
s32 MSF_UpdateForm(MsfForm *form, u32 flags)
{
    MsfFormPart *part;
    MsfFormElem *elem;
    s32 i;

    part = form->parts;
    elem = form->elems;
    for (i = 0; i < form->count; i++) {
        if (flags & 0x80000000) {
            elem->x = form->width + part->x;
            elem->y = form->height + part->y;
        }
        if (flags & 0x08000000) {
            elem->sprite->unkE = form->alpha + part->alphaAdd;
        }
        MSF_Update2D(elem, flags);
        elem++;
        part++;
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_RemoveForm.c */
/* Removes the 2D elements of a form (freeing a part's texture when it owns an image). */
s32 MSF_RemoveForm(MsfForm *form)
{
    MsfFormPart *part;
    MsfFormElem *elem;
    s32 i;

    part = form->parts;
    elem = form->elems;
    for (i = 0; i < form->count; i++) {
        MSF_Remove2D(elem, part->tex != NULL && part->tex->image != NULL);
        elem++;
        part++;
    }
    return 1;
}

/* from ovl/fmap/work/port/MSM_AttrForm.c */
s32 MSM_AttrForm(Task *task, s32 mask)
{
    return (((s32 *)task->state)[12] & mask) != 0;
}

/* from ovl/fmap/work/port/MSF_Setup2DColWnd.c */
/* Sets up an untextured window element filled with one color. */
s32 MSF_Setup2DColWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor color, s16 x, s16 y, u8 alpha, u32 attr)
{
    MsfColor colors[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        colors[i] = color;
    }
    return func_00569178(elem, type, prio, -1, width, height, colors, NULL, x, y, alpha, attr);
}

/* from ovl/fmap/work/port/MSF_Setup2DGrdWnd.c */
/* Sets up an untextured window element with a color gradient (one color per corner). */
s32 MSF_Setup2DGrdWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor *colors, s16 x, s16 y, u8 alpha, u32 attr)
{
    return func_00569178(elem, type, prio, -1, width, height, colors, NULL, x, y, alpha, attr);
}

/* from ovl/fmap/work/port/MSF_Setup2DSprite.c */
/* Sets up a textured sprite element, first loading the image into the texture slot if one is given. */
s32 MSF_Setup2DSprite(MsfFormElem *elem, s32 type, s32 prio, s32 texture, void *image, MsfUV *uv, s16 x, s16 y, u8 alpha, u32 attr)
{
    B3dTexture *tex;

    if (image != NULL && B3D_SetImageTexture(image, 0, 1, -1, texture) < 0) {
        return 0;
    }
    tex = B3D_GetTexture(texture);
    return func_00569178(elem, type, prio, texture, tex->width, tex->height, D_00589D90, uv, x, y, alpha, attr);
}

/* from ovl/fmap/work/port/MSF_Update2D.c */
/* Updates a 2D element's quad: position (0xC0000000), UVs (0x20000000), visibility toggle (0x10000000), flips (0x04000000). */
s32 MSF_Update2D(MsfFormElem *elem, u32 flags)
{
    u32 attr;
    f32 left;
    f32 top;

    if (flags & 0xC0000000) {
        attr = elem->flags;
        if (attr & 0x6000) {
            if (attr & 0x4000) {
                elem->originX = elem->unkC;
                if (attr & 0x2000) {
                    elem->originY = elem->unk10 * 0.5f;
                }
            } else {
                elem->originX = elem->unkC * 0.5f;
                elem->originY = elem->unk10 * 0.5f;
            }
        }
        left = elem->x - elem->originX;
        top = elem->y - elem->originY;
        elem->sprite->x[0] = elem->sprite->x[3] = left;
        elem->sprite->x[1] = elem->sprite->x[2] = left + elem->unkC;
        elem->sprite->y[0] = elem->sprite->y[1] = top;
        elem->sprite->y[3] = elem->sprite->y[2] = top + elem->unk10;
    }
    if (flags & 0x20000000) {
        elem->sprite->u[0] = elem->sprite->u[3] = elem->unk1C;
        elem->sprite->u[1] = elem->sprite->u[2] = elem->unk1C + elem->unk24;
        elem->sprite->v[0] = elem->sprite->v[1] = elem->unk20;
        elem->sprite->v[3] = elem->sprite->v[2] = elem->unk20 + elem->unk28;
    }
    if (flags & 0x10000000) {
        elem->sprite->unk8 ^= 1;
        elem->flags ^= 1;
    }
    if (flags & 0x04000000) {
        if (elem->flags & 0x80000000) {
            u16 right = elem->sprite->u[1];
            u16 left = elem->sprite->u[0];
            elem->sprite->u[0] = elem->sprite->u[3] = right;
            elem->sprite->u[1] = elem->sprite->u[2] = left;
        }
        if (elem->flags & 0x40000000) {
            u16 bottom = elem->sprite->v[3];
            u16 top = elem->sprite->v[0];
            elem->sprite->v[0] = elem->sprite->v[1] = bottom;
            elem->sprite->v[3] = elem->sprite->v[2] = top;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_Remove2D.c */
/* Unlinks a 2D form element's draw prim (optionally freeing its texture); returns 1 on success. */
s32 MSF_Remove2D(MsfFormElem *elem, s32 freeTexture)
{
    if (elem->sprite == NULL) {
        return 0;
    }
    if (freeTexture != 0 && elem->sprite->texture >= 0) {
        B3D_DelTexture(elem->sprite->texture);
    }
    return B3D_UnLink2DDrawPrim(elem->sprite->unkA) == 1;
}

/* from ovl/fmap/work/port/func_00569178.c */
/* Sets up a textured 2D quad prim at (x, y) of size w x h and fills a form element for it; returns 1 on success. */
s32 func_00569178(MsfFormElem *elem, s32 primId, s32 type, s32 texture, u16 w, u16 h, MsfColor *colors, MsfRect *rect, s16 x, s16 y, u8 unkE, u32 flags)
{
    MsfSprite *prim;
    f32 fx;
    f32 fy;
    f32 fw;
    f32 fh;
    s32 i;

    prim = (MsfSprite *)B3D_Get2DDrawPrim(primId);
    if (prim == NULL) {
        return 0;
    }
    prim->unkC = type;
    prim->unk8 = 0x488D;
    prim->unkD = 1;
    prim->texture = texture;
    prim->unkF = 3;
    fx = x;
    fy = y;
    fw = w;
    fh = h;
    for (i = 0; i < 4; i++) {
        prim->colors[i] = colors[i];
    }
    prim->unkE = unkE;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = w;
    prim->v[0] = prim->v[1] = 0;
    prim->v[3] = prim->v[2] = h;
    prim->x[0] = prim->x[3] = fx;
    prim->y[0] = prim->y[1] = fy;
    prim->x[1] = prim->x[2] = x + w;
    prim->y[3] = prim->y[2] = y + h;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 65535.0f;
    B3D_Link2DDrawPrim(primId);
    memset(elem, 0, sizeof(MsfFormElem));
    elem->x = fx;
    elem->y = fy;
    elem->unkC = fw;
    elem->unk10 = fh;
    elem->sprite = prim;
    if (rect == NULL) {
        elem->unk24 = w;
        elem->unk28 = h;
        elem->unk20 = 0;
        elem->unk1C = 0;
    } else {
        elem->unk1C = rect->x;
        elem->unk20 = rect->y;
        elem->unk24 = rect->w;
        elem->unk28 = rect->h;
        elem->unkC = rect->w;
        elem->unk10 = rect->h;
        MSF_Update2D(elem, 0xA0000000);
    }
    elem->colors = prim->colors;
    elem->flags |= flags;
    if (flags & 0x8000) {
        prim->unkF = 0;
        prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    }
    if (elem->flags & 0x6000) {
        MSF_Update2D(elem, 0x40000000);
    }
    if (flags & 1) {
        elem->sprite->unk8 ^= 1;
    }
    if (elem->flags & 0xC0000000) {
        MSF_Update2D(elem, 0x04000000);
    }
    if (elem->flags & 0x20000000) {
        elem->sprite->unkD = 3;
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_Init.c */
/* Starts the message system: registers its task and marks both message contexts free. */
void MSF_Init(void)
{
    MsfMsgContext *ctx;
    s32 i;

    if (D_00589DA0.task == NULL) {
        D_00589DA0.task = SYS_RgstTask(func_0056AC60, 0, 1);
        ctx = D_00589DA0.ctx = D_006451D0;
        D_00589DA0.unk4 = 0;
        for (i = 0; i < 2; i++) {
            ctx->msg = -1;
            ctx++;
        }
    }
}

/* from ovl/fmap/work/port/MSF_Exit.c */
/* Shuts the message system down: destroys both messages and removes its task. */
void MSF_Exit(void)
{
    s32 i;

    if (D_00589DA0.task != NULL) {
        for (i = 0; i < 2; i++) {
            MSF_MsgDestroy(i);
        }
        SYS_DelTask(D_00589DA0.task);
        D_00589DA0.task = NULL;
    }
}

/* from ovl/fmap/work/port/MSF_MsgCreate.c */
/* Creates message window id (0 or 1) from a window definition: sets up its text area and font, its frame and its three cursor animations; returns id or -1. */
s32 MSF_MsgCreate(s32 id, u8 font, MsfMsgDef *def, void *msgData)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *anim;
    MsfPgcurAnim *pgcur;
    MsfPgcurAnim *edcur;
    MsfPgcurAnim *slcur;
    MsfAnimDef *adef;
    MsfAnimDef *pgDef;
    MsfAnimDef *edDef;
    MsfAnimDef *slDef;
    MsfFormDef *formDef;
    void *formWork;
    MsfFormDef *slFormDef;
    void *slFormWork;
    u16 sjW;
    u16 sjH;
    u16 asW;
    u16 fsfFlags;

    if ((u32)id >= 2) {
        return -1;
    }
    ctx = &D_00589DA0.ctx[id];
    if (ctx->msg >= 0) {
        return -1;
    }
    memset(ctx, 0, sizeof(MsfMsgContext));
    ctx->msg = id;
    ctx->unk4 = 3;
    ctx->text = -1;
    ctx->x = def->x;
    ctx->y = def->y;
    ctx->w = def->w;
    ctx->h = def->h;
    ctx->unkAC = def->columns * 2;
    ctx->lines = def->lines;
    ctx->lineGap = def->lineGap;
    ctx->unk6C = 2.0f;
    ctx->attr = def->attr | 0x20800000;
    ctx->unk18A = 3;
    ctx->unk188 = 0;
    ctx->list[0] = msgData;
    if (msgData != NULL) {
        ctx->listCount++;
    }
    strcpy(ctx->colorTag, "<CL=$FFFFFF>");
    strcpy(ctx->colorTag2, "<CL=$FFFF20>");
    strcpy(ctx->colorTag3, "<CL=$808010>");
    MSF_MsgTriggerAssign(ctx->msg, NULL);

    FSF_GetImageFontSizeSJ(font, &sjW, &sjH);
    FSF_GetImageFontSizeAS(font, &asW, NULL);
    ctx->fontW = sjW;
    ctx->fontH = sjH;
    ctx->fontWAS = asW;
    if (sjW == 0) {
        ctx->fontW = asW;
    }
    ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)((s16)(ctx->x + ctx->w), (s16)(ctx->y + ctx->h),
        (u16)(def->columns * sjW), (u16)(ctx->lines * sjH + (ctx->lines - 1) * ctx->lineGap), 0);
    FSF_SetFont(font);
    FSF_SetPriority(2);
    FSF_SetLineSpace(sjH + ctx->lineGap);
    fsfFlags = (ctx->attr & 0x10000000) ? 0x1000 : 0;
    if (ctx->attr & 0x40000) {
        fsfFlags |= 0x6000;
    }
    if (ctx->attr & 0x2000) {
        fsfFlags |= 0x400;
    }
    FSF_FlagOn(fsfFlags);
    FSF_SetColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_SaveCurrent((FsfDrawState *)ctx->drawState);

    /* window frame */
    anim = &ctx->anim;
    anim->form = &anim->local;
    adef = def->anim;
    if (adef != NULL) {
        anim->type = adef->type;
        anim->unk1 = adef->unk6;
        anim->unk4 = 0;
        formDef = D_00589E20[id];
        formWork = &D_00645B30[id];
        if (adef->formDef != NULL) {
            formDef = adef->formDef;
            formWork = adef->formWork;
        } else {
            formDef->unk0 = adef->unk0;
            formDef->color = adef->color;
        }
        MSF_SetupForm(anim->form, formDef, formWork, ctx->unk4, ctx->x, ctx->y, 1, 1);
        anim->unk1C = ctx->w * 2 + ctx->unk1A8;
        anim->unk1E = ctx->h * 2 + ctx->unk1AA;
    } else {
        anim->type = -1;
    }

    /* page cursor */
    pgcur = &ctx->pgcur;
    pgcur->obj = (MsfPgcurObj *)&pgcur->local;
    pgDef = def->pgcur;
    if (pgDef != NULL) {
        pgcur->type = pgDef->type;
        pgcur->unk5 = pgDef->unk6;
        pgcur->unkC = 0;
        if (pgDef->type == 0) {
            pgcur->unk0 = pgDef->unk0;
            pgcur->color = pgDef->color;
        } else if (pgDef->formDef != NULL) {
            MSF_SetupForm(pgcur->obj, pgDef->formDef, pgDef->formWork, ctx->unk4, ctx->x, ctx->y, 2, 1);
        }
    } else {
        pgcur->type = -1;
    }

    /* end cursor */
    edcur = &ctx->edcur;
    edcur->obj = (MsfPgcurObj *)&edcur->local;
    edDef = def->edcur;
    if (edDef != NULL) {
        edcur->type = edDef->type;
        edcur->unk5 = edDef->unk6;
        edcur->unkC = 0;
        if (edDef->type == 0) {
            edcur->unk0 = edDef->unk0;
            edcur->color = edDef->color;
        } else if (edDef->formDef != NULL) {
            MSF_SetupForm(edcur->obj, edDef->formDef, edDef->formWork, ctx->unk4, ctx->x, ctx->y, 2, 1);
        }
    } else {
        edcur->type = -1;
    }

    /* select cursor */
    slcur = &ctx->slcur;
    slcur->obj = (MsfPgcurObj *)&slcur->local;
    slDef = def->slcur;
    if (slDef != NULL) {
        slcur->type = slDef->type;
        slcur->unk5 = slDef->unk6;
        slcur->unkC = 0;
        slcur->color = slDef->color;
        if (slDef->type == 0) {
            slcur->unk0 = slDef->unk0;
        } else {
            slFormDef = D_00589E98[id];
            slFormWork = &D_00645B98[id];
            if (slDef->formDef != NULL) {
                slFormDef = slDef->formDef;
                slFormWork = slDef->formWork;
            } else {
                slFormDef->unk0 = slDef->unk0;
                slFormDef->color = slDef->color;
            }
            MSF_SetupForm(slcur->obj, slFormDef, slFormWork, ctx->unk4, ctx->x, ctx->y, 2, 1);
        }
    } else {
        slcur->type = -1;
    }
    return id;
}

/* from ovl/fmap/work/port/MSF_MsgDestroy.c */
/* Turns a message off, removes its four animation forms and frees its context; returns 1 on success. */
s32 MSF_MsgDestroy(s32 id)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    MSF_MsgOff(ctx->msg);
    if (ctx->anim.form->parts != NULL) {
        MSF_RemoveForm(ctx->anim.form);
    }
    if (ctx->pgcur.obj->parts != NULL) {
        MSF_RemoveForm(ctx->pgcur.obj);
    }
    if (ctx->edcur.obj->parts != NULL) {
        MSF_RemoveForm(ctx->edcur.obj);
    }
    if (ctx->slcur.obj->parts != NULL) {
        MSF_RemoveForm(ctx->slcur.obj);
    }
    ctx->msg = -1;
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgAdd.c */
/* Adds (add != 0) or removes a message text in the message's list of up to four; returns 1 on success. */
s32 MSF_MsgAdd(s32 id, void *msgData, s32 add)
{
    MsfMsgContext *ctx;
    void **entry;
    s32 i;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    for (i = 0, entry = ctx->list; i < 4; i++, entry++) {
        if (add != 0) {
            if (*entry == NULL) {
                if (ctx->listCount >= 4) {
                    return 0;
                }
                *entry = msgData;
                ctx->listCount++;
                return 1;
            }
        } else if (*entry == msgData) {
            if (ctx->listCount <= 0) {
                return 0;
            }
            *entry = NULL;
            ctx->listCount--;
            return 1;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/MSF_MsgSetInsertCallBack.c */
/* Sets the callback that inserts text into a message; returns 1 on success. */
s32 MSF_MsgSetInsertCallBack(s32 id, void *func)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    ctx->insertCallBack = func;
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetSelectCallBack);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetSoundCallBack);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetPakCallBack);

/* from ovl/fmap/work/port/MSF_MsgSetAnimCallBack_Wnd.c */
/* Sets the callback of a message's window animation; returns 0 if the message has none. */
s32 MSF_MsgSetAnimCallBack_Wnd(s32 msg, void *func)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx != NULL && ctx->anim.type != -1) {
        ctx->anim.unk4 = (s32)func;
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/MSF_MsgSetAnimCallBack_Pgcur.c */
s32 MSF_MsgSetAnimCallBack_Pgcur(s32 id, void *callback)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);
    if (ctx != NULL && ((s8 *)ctx)[0x230] != -1) {
        *(void **)((u8 *)ctx + 0x238) = callback;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetAnimCallBack_Edcur);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetAnimCallBack_Slcur);

/* from ovl/fmap/work/port/MSF_MsgOn.c */
/* Starts showing message text number `text` in a message window. */
s32 MSF_MsgOn(s32 msg, s32 text)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return 0;
    }
    ctx->text = text;
    ctx->flags |= 0x80000000;
    ctx->unk188 = 1;
    ctx->unk18A = 0;
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgOff.c */
/* Closes a message window at once and refreshes its four animation forms. */
s32 MSF_MsgOff(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return 0;
    }
    ctx->text = -1;
    ctx->unk18A = 3;
    ctx->flags = 0;
    ctx->unk188 = 0;
    if (ctx->anim.form->parts != NULL && MSM_AttrForm(ctx->anim.form, 1) == 0) {
        MSF_UpdateForm(ctx->anim.form, 0x10000000);
    }
    if (ctx->pgcur.obj->parts != NULL && MSM_AttrForm((MsfForm *)ctx->pgcur.obj, 1) == 0) {
        MSF_UpdateForm((MsfForm *)ctx->pgcur.obj, 0x10000000);
    }
    if (ctx->edcur.obj->parts != NULL && MSM_AttrForm((MsfForm *)ctx->edcur.obj, 1) == 0) {
        MSF_UpdateForm((MsfForm *)ctx->edcur.obj, 0x10000000);
    }
    if (ctx->slcur.obj->parts != NULL && MSM_AttrForm((MsfForm *)ctx->slcur.obj, 1) == 0) {
        MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x10000000);
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgReqOff.c */
/* Requests closing a message window: animated if it has a window animation, else immediately. */
s32 MSF_MsgReqOff(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return 0;
    }
    if (ctx->anim.type != -1) {
        ctx->flags |= 0x200;
    } else {
        MSF_MsgOff(ctx->msg);
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgGetStatus.c */
/* Returns the display status of a message window (-1 if it does not exist). */
s32 MSF_MsgGetStatus(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return -1;
    }
    return ctx->unk188;
}

/* from ovl/fmap/work/port/MSF_MsgGeBusy.c */
/* Returns the busy state of a shown message window (3 when not shown, -1 if it does not exist). */
s32 MSF_MsgGeBusy(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return -1;
    }
    if (ctx->unk188 != 1) {
        return 3;
    }
    return ctx->unk18A;
}

/* from ovl/fmap/work/port/MSF_MsgGetWndStatus.c */
/* Returns 1 when the message window is idle (its animation finished or not running). */
s32 MSF_MsgGetWndStatus(s32 msg)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *wnd;

    /* the original takes the window's address before the context is fetched (uses a stale register) */
    wnd = &ctx->anim;
    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (wnd->type != -1 && (s32)ctx->attr >= 0 && (s8)wnd->unk1 == 0 && (ctx->flags & 0x2000000)) {
        return 0;
    }
    if (wnd->unk4 != 0 && (ctx->flags & 0x2000000)) {
        return 0;
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgGetContext.c */
/* Returns the context of a message window, or NULL if the id is out of range or the window is not in use. */
MsfMsgContext *MSF_MsgGetContext(s32 msg)
{
    MsfMsgContext *ctx;

    if ((u32)msg >= 2) {
        return 0;
    }
    ctx = &D_00589DA0.ctx[msg];
    if (ctx->msg < 0) {
        return 0;
    }
    return ctx;
}

/* from ovl/fmap/work/port/MSF_MsgSetPosition.c */
/* Sets the screen position of a message window (text position = frame position + offset) and moves its frame form there. */
s32 MSF_MsgSetPosition(s32 msg, s16 x, s16 y)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    ctx->posX = x + ctx->w;
    ctx->x = x;
    ctx->y = y;
    ctx->posY = y + ctx->h;
    if (ctx->anim.type != -1) {
        ctx->anim.form->width = x;
        ctx->anim.form->height = ctx->y;
        MSF_UpdateForm(ctx->anim.form, 0x80000000);
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgSetOffset.c */
/* Sets the text area of a message window (offset inside the frame, width, line count); negative values leave a setting unchanged. */
s32 MSF_MsgSetOffset(s32 msg, s16 x, s16 y, s16 w, s16 h)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (x >= 0) {
        ctx->w = x;
    }
    if (y >= 0) {
        ctx->h = y;
    }
    if (w >= 0) {
        ctx->unkAC = w * 2;
    }
    if (h >= 0) {
        ctx->lines = h;
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgSetColor.c */
/* Sets the text color of a message window and returns the previous one (a default color if the window is not in use). */
MsfColor MSF_MsgSetColor(s32 msg, MsfColor color)
{
    MsfMsgContext *ctx;
    MsfColor old;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return D_00593E08;
    }
    old = ctx->color;
    ctx->color = color;
    return old;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetSpeed);

/* from ovl/fmap/work/port/MSF_MsgSetPriority.c */
/* Sets the draw priority of a message window, puts its cursor forms just above the frame, and returns the previous priority. */
u16 MSF_MsgSetPriority(s32 msg, u16 priority)
{
    MsfMsgContext *ctx;
    u16 old;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    old = ctx->unk1D0;
    ctx->unk1D0 = priority;
    if (ctx->anim.type != -1) {
        ctx->anim.form->alpha = priority - 1;
        MSF_UpdateForm(ctx->anim.form, 0x08000000);
    }
    if (ctx->pgcur.obj->parts != 0) {
        ((MsfForm *)ctx->pgcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->pgcur.obj, 0x08000000);
    }
    if (ctx->edcur.obj->parts != 0) {
        ((MsfForm *)ctx->edcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->edcur.obj, 0x08000000);
    }
    if (ctx->slcur.obj->parts != 0) {
        ((MsfForm *)ctx->slcur.obj)->alpha = ctx->anim.form->alpha + 1;
        MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x08000000);
    }
    return old;
}

/* from ovl/fmap/work/port/MSF_MsgSetSpkColor.c */
/* Sets the speaker color name inside the color tag of a message window (closed with '>'). */
s32 MSF_MsgSetSpkColor(s32 msg, char *name)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    strcpy(&ctx->colorTag[5], name);
    ctx->colorTag[0xB] = '>';
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgSetSpaceSize.c */
/* Sets the character and line spacing of a message window; negative values leave a setting unchanged. */
s32 MSF_MsgSetSpaceSize(s32 msg, s32 spaceX, s32 spaceY)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (spaceX >= 0) {
        ctx->spaceX = spaceX;
    }
    if (spaceY >= 0) {
        ctx->spaceY = spaceY;
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgSetCamera.c */
/* Sets the camera of a message window, applies it to every sprite of its frame form, and returns the previous camera. */
s32 MSF_MsgSetCamera(s32 msg, s32 camera)
{
    MsfMsgContext *ctx;
    MsfForm *form;
    MsfFormElem *elem;
    s32 old;
    s32 i;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return -1;
    }
    old = ctx->unk4;
    ctx->unk4 = camera;
    if (ctx->anim.type != -1) {
        form = ctx->anim.form;
        elem = form->elems;
        for (i = 0; i < form->count; i++, elem++) {
            elem->sprite->unkC = camera;
        }
    }
    return old;
}

/* from ovl/fmap/work/port/MSF_MsgGetCamera.c */
/* Returns the camera of message window `msg`, or -1 if it is not in use. */
s32 MSF_MsgGetCamera(s32 msg)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0) {
        return -1;
    }
    return ctx->unk4;
}

/* from ovl/fmap/work/port/MSF_MsgSetFlag.c */
/* Sets or clears option flags of message window `msg` (and the matching draw bits); returns the old flags. */
s32 MSF_MsgSetFlag(s32 msg, u32 flags, s32 on)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);
    s32 old;
    s32 drawBits;

    if (ctx == 0) {
        return 0;
    }
    drawBits = (flags & 0x10000000) ? 0x1000 : 0;
    if (flags & 0x40000) {
        drawBits |= 0x6000;
    }
    old = ctx->attr;
    if (on) {
        ctx->attr = old | flags;
        ctx->unk1D4 |= drawBits;
    } else {
        ctx->attr = old & ~flags;
        ctx->unk1D4 &= ~drawBits;
    }
    return old;
}

/* from ovl/fmap/work/port/MSF_MsgTriggerAssign.c */
/* Assigns the 9 trigger buttons of message window `msg`; null list or -1 entries take the defaults. */
s32 MSF_MsgTriggerAssign(s32 msg, u32 *triggers)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);
    s32 i;

    if (ctx == 0) {
        return 0;
    }
    for (i = 0; i < 9; i++) {
        if (triggers == 0 || triggers[i] == 0xFFFFFFFF) {
            ctx->trigger[i] = D_00589EA0[i];
        } else {
            ctx->trigger[i] = triggers[i];
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgGetTrigger.c */
/* Returns trigger button `index` of message window `msg`, or 0. */
s32 MSF_MsgGetTrigger(s32 msg, u32 index)
{
    MsfMsgContext *ctx;

    if (index < 9) {
        ctx = MSF_MsgGetContext(msg);
        if (ctx != 0) {
            return ctx->trigger[index];
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgTriggerOn);

/* from ovl/fmap/work/port/MSF_MsgTriggerAutoOn.c */
/* Sets the auto-trigger time of the triggers selected by `mask` in message window `msg`. */
s32 MSF_MsgTriggerAutoOn(s32 msg, s32 mask, s16 frames)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);
    s32 i;

    if (ctx == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if ((u32)mask & (1 << i)) {
            ctx->autoTrigger[i][0] = frames;
            ctx->autoTrigger[i][1] = frames;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgSetFade.c */
/* Sets the fade-in or fade-out time of message window `msg` (0 turns that fade off). */
s32 MSF_MsgSetFade(s32 msg, s32 fadeIn, f32 time)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0) {
        return 0;
    }
    if (fadeIn) {
        ctx->fadeIn = time;
        if (time != 0.0f) {
            ctx->attr |= 0x8000;
        } else {
            ctx->attr &= 0xFFFF7FFF;
        }
    } else {
        ctx->fadeOut = time;
        if (time != 0.0f) {
            ctx->attr |= 0x4000;
        } else {
            ctx->attr &= 0xFFFFBFFF;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgGetSizeMax.c */
/* Measures the full text of message window `msg`: total width and height in pixels. */
s32 MSF_MsgGetSizeMax(s32 msg, s32 unused, s16 *width, s16 *height)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);
    s32 text;
    s32 lines;
    s32 lineWidth;
    s32 height0;

    if (ctx == 0) {
        return 0;
    }
    text = func_0056AF98(ctx);
    if (text == 0) {
        return 0;
    }
    *width = lineWidth + func_0056C980(ctx, (u8 *)text, 0xFF, &lines, D_00645730, &lineWidth, 0);
    height0 = lines * ctx->fontH;
    *height = height0;
    *height = (lines - 1) * ctx->lineGap + height0;
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgSetRegion.c */
/* Sets the display region of message window `msg`. */
s32 MSF_MsgSetRegion(s32 msg, s16 x, s16 y, s16 w, s16 h)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0) {
        return 0;
    }
    ctx->regionX = x;
    ctx->regionY = y;
    ctx->regionW = w;
    ctx->regionH = h;
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgSetRegionFlag.c */
/* Sets how message window `msg` aligns inside its region; 0 puts it back at its base position. */
s32 MSF_MsgSetRegionFlag(s32 msg, u16 flag)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0 || ctx->regionW == 0 || ctx->regionH == 0) {
        return 0;
    }
    ctx->regionFlag = flag;
    if (flag == 0) {
        MSF_MsgSetPosition(msg, ctx->x, ctx->y);
    }
    return 1;
}

/* from ovl/fmap/work/port/MSF_MsgGetLetterNum.c */
/* Counts the visible letters of the current text of message window `msg` (inserted strings included); -1 if unused. */
s32 MSF_MsgGetLetterNum(s32 msg)
{
    MsfMsgContext *ctx;
    u8 work[16];
    s32 len;
    u8 *str;
    u8 *buf;
    u8 *p;
    s32 count;
    s32 hidden = 0;
    s32 insertNo = 0;
    u32 c;
    s32 n;
    s32 ret;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return -1;
    }
    p = ctx->textPtr;
    count = 0;
    while (1) {
        c = *p;
        if (c >= 0xE9) {
            if (c == 0xFF || c == 0xFD) {
                break;
            }
            p++;
            switch (c) {
            case 0xFC:
                p += 12;
                break;
            case 0xFB:
                p += 5;
                break;
            case 0xEE:
            case 0xF0:
            case 0xFA:
                p += 4;
                break;
            case 0xF6:
                if (ctx->insertCallBack != NULL) {
                    buf = (u8 *)D_00645730;
                    ret = ((MsfInsertCallBack)ctx->insertCallBack)(ctx->msg, ctx->text, p[0] | (p[1] << 8), insertNo++, &str);
                    if (ret == 1) {
                        sprintf((char *)buf, "%d", *(s32 *)str);
                        str = buf;
                    }
                    else if (ret != 0) {
                        goto skip;
                    }
                    while (*str != 0) {
                        n = func_0056C870(ctx, str, NULL, 1, &len, NULL);
                        if (!hidden) {
                            count += n;
                        }
                        str += len;
                    }
                }
            skip:
                p += 2;
                break;
            case 0xF2:
                hidden = 1;
                break;
            case 0xF1:
                hidden = 0;
                break;
            case 0xEC:
            case 0xF8:
                p += 2;
                break;
            case 0xEA:
            case 0xF3:
            case 0xF4:
                p += 1;
                break;
            }
        } else {
            n = func_0056C870(ctx, p, work, 1, &len, NULL);
            if (!hidden) {
                count += n;
            }
            p += len;
        }
    }
    return count - ctx->unk88;
}

/* from ovl/fmap/work/port/func_0056AC60.c */
/* Message system task: starts pending texts and runs the window animation and text output of each window. */
void func_0056AC60(Task *task)
{
    MsfMsgContext *ctx = D_00589DA0.ctx;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (ctx->msg >= 0) {
            if (ctx->flags & 0x80000000) {
                ctx->flags &= 0x7FFFFFFF;
                func_0056AD30(ctx);
            }
            if ((ctx->flags & 0x40000000) && func_0056B190(ctx) == 1) {
                func_0056B270(ctx);
                func_0056DE90(ctx);
                func_0056D138(ctx);
            }
            ctx->unk114 = 0;
        }
        ctx++;
    }
}

/* from ovl/fmap/work/port/func_0056AD30.c */
/* Starts the text of a message window: finds it, resets the output state and aligns the window in its region. */
void func_0056AD30(MsfMsgContext *ctx)
{
    s16 size[2];
    s16 height;
    s16 x;
    s16 y;

    ctx->textTop = ctx->textPtr = (u8 *)func_0056AF98(ctx);
    if (ctx->textTop == NULL) {
        ctx->flags &= 0x7FFFFFFF;
        ctx->unk18A = 3;
        ctx->unk188 = 0;
        return;
    }
    ctx->unkA4 = 0;
    ctx->unk108 = 0;
    ctx->unk110 = 0;
    ctx->unk10C = 0;
    ctx->unk112 = 0;
    func_0056B0C8(ctx, 1);
    ctx->flags |= 0x40000000;
    if (ctx->anim.type != -1 && (s32)ctx->attr >= 0 && MSM_AttrForm(ctx->anim.form, 1) != 0) {
        MSF_UpdateForm(ctx->anim.form, 0x10000000);
    }
    ctx->anim.phase = 0;
    ctx->pgcur.phase = 0;
    ctx->edcur.phase = 0;
    ctx->slcur.phase = 0;
    if (!(ctx->flags & 0x02000000) && ctx->regionFlag != 0) {
        size[0] = ctx->unk1A8 + ctx->w * 2;
        height = ctx->unk1AA + ctx->h * 2;
        size[1] = height;
        x = ctx->regionX;
        y = ctx->regionY;
        if (ctx->anim.type == -1 || (s32)ctx->attr < 0) {
            MSF_MsgGetSizeMax(ctx->msg, ctx->text, &size[0], &size[1]);
            size[0] += ctx->w * 2;
            size[1] += ctx->h * 2;
        }
        if (ctx->regionFlag & 0x4000) {
            x = x + ctx->regionW - size[0];
        } else if (ctx->regionFlag & 0x2000) {
            x += (ctx->regionW - size[0]) / 2;
        }
        if (ctx->regionFlag & 0x400) {
            y = y + ctx->regionH - size[1];
        } else if (ctx->regionFlag & 0x200) {
            y += (ctx->regionH - size[1]) / 2;
        }
        ctx->posX = x + ctx->w;
        ctx->posY = y + ctx->h;
        if (ctx->anim.type != -1) {
            ctx->anim.form->width = x;
            ctx->anim.form->height = y;
            MSF_UpdateForm(ctx->anim.form, 0x80000000);
        }
    }
}

/* from ovl/fmap/work/port/func_0056AF98.c */
/* Looks up the text of a message context in its "MD2" text tables; returns the text address or 0. */
s32 func_0056AF98(MsfMsgContext *ctx)
{
    MsfMsgTable *table;
    u32 offset = 0;
    s32 text = 0;
    s32 index;
    s32 i;

    for (i = 0; i < ctx->listCount; i++) {
        table = ctx->list[i];
        if (table == NULL || table->magic != 0x32444D) {
            continue;
        }
        index = FSF_BSearchSJ_asm(ctx->text, table->data + table->count * table->width, table->count);
        if (index < 0) {
            continue;
        }
        if (table->width == 1) {
            offset = *(table->data + index);
        } else if (table->width == 2) {
            offset = ((u16 *)table->data)[index];
        } else if (table->width == 4) {
            offset = ((u32 *)table->data)[index];
        }
        text = (s32)((u8 *)table + offset);
        break;
    }
    return text;
}

/* from ovl/fmap/work/port/func_0056B0C8.c */
/* Resets the text output state of a message context; `reset` also restarts speed, fade and timers. */
void func_0056B0C8(MsfMsgContext *ctx, s32 reset)
{
    s32 i;

    ctx->unk1AC = 0;
    ctx->flags &= 0xC2000080;
    ctx->unk50 = 0;
    ctx->unk52 = 0;
    if (reset) {
        ctx->speed = ctx->unk6C;
        ctx->flags &= ~0x80;
        ctx->fade = ctx->fadeIn;
        ctx->unk53 = 0;
        ctx->unk78 = 0;
        for (i = 3; i >= 0; i--) {
            ctx->speedStack[i] = 0;
        }
        ctx->unk68 = 0;
    }
    ctx->unk48 = 0;
    if (ctx->speed < 1.0f) {
        ctx->unk48 = 1.0f;
    }
    ctx->unk84 = -1;
    ctx->unk88 = 0;
    ctx->unk100 = 0;
    ctx->unk9C = 0;
    ctx->unk9E = 0;
    ctx->unkA0 = 0;
    ctx->unkA2 = 0;
    ctx->markCount = 0;
    ctx->unk8C = 0;
    ctx->unkA8 = 0;
}

/* from ovl/fmap/work/port/func_0056B190.c */
/* Steps the open/close animation of a message window; returns 1 while its text may be output. */
s32 func_0056B190(MsfMsgContext *ctx)
{
    MsfMsgAnim *anim = &ctx->anim;
    s32 result = 1;

    if ((ctx->flags & 0x200) && anim->phase == 1) {
        anim->phase = 2;
    }
    if (anim->type != -1 && (s32)ctx->attr >= 0 && anim->unk1 == 0) {
        result = func_0056E518(ctx);
    }
    if (anim->unk4 != NULL) {
        result = anim->unk4(ctx->msg, anim->phase, result);
    }
    if (anim->phase == 0) {
        anim->phase = 1;
    }
    if (result == 1 && (ctx->flags & 0x200)) {
        MSF_MsgOff(ctx->msg);
        result = 0;
    }
    return result;
}

/* from ovl/fmap/work/port/func_0056B270.c */
/* Parses the message script from ctx->textPtr up to the current reveal position and builds the display string. */
void func_0056B270(MsfMsgContext *ctx)
{
    char *out = D_00645730;
    s32 shown = 0;
    s32 newline;
    s32 stop;
    s32 depth;
    s32 speedSp;
    f32 speed;
    s32 x;
    s32 ruby;
    s32 base;
    s32 width;
    s32 len;
    s32 limit;
    u8 *cur;
    u8 c;
    s32 count;
    s32 prevW;
    s32 pos;
    s32 total;
    char *start;
    u8 *found;

    newline = 0;
    stop = 0;
    depth = 0;
    speedSp = 0;
    speed = ctx->speed;
    x = 0;
    ruby = 0;
    base = 0;
    width = 0;
    if (ctx->flags & 0x04000000) {
        ctx->flags &= ~0x04000000;
        func_0056B0C8(ctx, 0);
    }
    if (ctx->attr & 0x02000000) {
        u16 pad = sys_pad[0];

        ctx->flags &= ~0x400000;
        if (pad & ctx->trigger[3]) {
            ctx->flags |= 0x400000;
        }
    }
    if (ctx->flags & 0x400000) {
        speed = ctx->speed * 8.0f;
    }
    if (!(ctx->flags & 0x10000000) && ctx->unk50 == 0) {
        ctx->unk48 += speed;
    }
    limit = ctx->unk48;
    if (speed == 0.0f) {
        limit = 0xFFFF;
    }
    if (ctx->flags & 0x800000) {
        limit = 0xFFFF;
    }
    cur = ctx->textPtr;
    if (ctx->unk53 != 0 && (ctx->flags & 0x80)) {
        strcpy(out, ctx->savedText);
        out += strlen(ctx->savedText);
        *out = '\n';
        ctx->unk1AC = 10;
        shown = ctx->unk8A;
        out++;
        newline = 1;
        limit += shown;
    } else {
        ctx->unk8A = 0;
    }

    while (shown < limit) {
        c = *cur;
        if (c >= 0xE9) {
            cur++;
            switch (c) {
            case 0xFF:
                ctx->flags |= 0x10000000;
                ctx->unk188 = 2;
                ctx->unk18A = 3;
                if (ctx->attr & 0x200000) {
                    ctx->flags |= 0x200000;
                }
                stop = 1;
                break;
            case 0xFE:
            put_newline:
                *out++ = '\n';
            next_line:
                x = 0;
                width = 0;
                if (func_0056C030(ctx, cur, &newline) == 1) {
                    break;
                }
            case 0xFD:
                if (shown >= ctx->unk88) {
                    ctx->flags |= 0x10000000;
                    if (func_0056C980(ctx, cur, 0xFF, NULL, NULL, NULL, NULL) == 0) {
                        break;
                    }
                    if (func_0056C980(ctx, cur, 0xFD, NULL, NULL, NULL, &found) == 0) {
                        cur = found + 1;
                    }
                    ctx->unkA4 = cur;
                    ctx->unk18A = 1;
                }
                stop = 1;
                break;
            case 0xFC:
                {
                    s32 i;
                    len = 12;
                    for (i = 0; i < len; i++) {
                        out[i] = cur[i];
                    }
                    depth++;
                }
                cur += len;
                out += len;
                break;
            case 0xFB:
                {
                    s32 i;
                    len = 5;
                    depth--;
                    for (i = 0; i < len; i++) {
                        out[i] = cur[i];
                    }
                }
                cur += len;
                out += len;
                break;
            case 0xFA:
                if (speedSp < 4) {
                    if (ctx->speedStack[speedSp] == 0.0f) {
                        ctx->speedStack[speedSp] = ctx->speed;
                    }
                    speedSp++;
                    *(u32 *)&ctx->speed = (cur[3] << 24) | (cur[2] << 16) | (cur[1] << 8) | cur[0];
                }
                cur += 4;
                break;
            case 0xF9:
                if (speedSp > 0) {
                    speedSp--;
                    if (ctx->speedStack[speedSp] != 0.0f) {
                        ctx->speed = ctx->speedStack[speedSp];
                    }
                }
                break;
            case 0xF8:
                if (shown >= ctx->unk88) {
                    if (ctx->unk50 == 0) {
                        ctx->unk50 = cur[0] | (cur[1] << 8);
                    }
                    if (ctx->speed == 0.0f && (ctx->flags & 0xC000)) {
                        stop = 1;
                    } else if (--ctx->unk50 != 0) {
                        stop = 1;
                    } else if (ctx->markCount < 20) {
                        ctx->marks[ctx->markCount].pos = shown;
                        ctx->marks[ctx->markCount].wait = ctx->unkA2;
                        ctx->unkA2 = 0;
                        ctx->markCount++;
                    }
                }
                cur += 2;
                break;
            case 0xF6:
                pos = shown;
                out = (char *)func_0056C5F0(ctx, cur, (u8 *)out, limit, ruby++, &pos, &base, &x, &width, &newline, &stop);
                cur += 2;
                shown = pos;
                break;
            case 0xF4:
                len = 12;
                strcpy(out, ctx->colorTag2);
                depth++;
                ctx->unk8D[*cur++] = shown - base;
                out += len;
                while (*cur != 0xF3) {
                    c = *cur;
                    if (c >= 0xE9) {
                        cur++;
                        if (c == 0xF6) {
                            s32 pos2 = shown;
                            out = (char *)func_0056C5F0(ctx, cur, (u8 *)out, limit, ruby++, &pos2, &base, &x, &width, &newline, &stop);
                            cur += 2;
                            shown = pos2;
                        } else if (c == 0xF5) {
                        } else if (c == 0xFC) {
                            s32 i;
                            len = 12;
                            for (i = 0; i < len; i++) {
                                out[i] = cur[i];
                            }
                            depth++;
                            cur += len;
                            out += len;
                        } else if (c == 0xFB) {
                            s32 i;
                            len = 5;
                            depth--;
                            for (i = 0; i < len; i++) {
                                out[i] = cur[i];
                            }
                            cur += len;
                            out += len;
                        }
                    } else {
                        if (stop) {
                            break;
                        }
                        count = func_0056C870(ctx, cur, (u8 *)out, x, &len, &base);
                        shown += count;
                        prevW = func_0056C0C0(ctx, cur, count, len, &x, &width);
                        cur += len;
                        out += len;
                        if ((ctx->attr & 0x10020000) == 0x10020000 && func_0056C270(ctx, cur - len, (u8 *)out, x, width) != 0) {
                            goto put_newline;
                        }
                        if (ctx->attr & 0x10000000) {
                            s32 maxW = width;


                            if (ctx->unk8A != 0) {
                                maxW = width + 10;
                            }
                            if (ctx->unk1A8 < maxW) {
                                width = prevW;
                                cur -= len;
                                out -= len;
                                goto next_line;
                            }
                        }
                        if (shown >= limit) {
                            stop = 1;
                            break;
                        }
                    }
                }
                break;
            case 0xF3:
                len = 5;
                depth--;
                strcpy(out, "</CL>");
                out += len;
                if (shown >= ctx->unk88) {
                    if (ctx->flags & 0x20000000) {
                        ctx->flags &= ~0x20000000;
                        if (ctx->fade != 0.0f) {
                            ctx->unk9C = ctx->unk9E;
                        }
                        ctx->flags &= ~0x11000000;
                    } else if (ctx->unk52 == 0) {
                        s32 wait = *cur;

                        ctx->unk104 = cur + 1;
                        ctx->unk52 = wait;
                        if ((wait & 0x7F) >= 9) {
                            ctx->unk52 = (wait & 0x80) | 8;
                        }
                    }
                    if (ctx->unk52 != 0) {
                        ctx->unk18A = 2;
                        if (ctx->fade != 0.0f && ctx->unk9E == 0) {
                            ctx->unk9E = ctx->unk9C;
                        }
                        ctx->flags |= 0x10000000;
                        stop = 1;
                    }
                }
                cur++;
                break;
            case 0xF2:
                start = out;
                if (depth == 0) {
                    len = 12;
                    strcpy(out, ctx->colorTag);
                    out += len;
                }
                total = 0;
                while (*cur != 0xF1) {
                    if (*cur == 0xF6) {
                        cur++;
                        out = (char *)func_0056C5F0(ctx, cur, (u8 *)out, limit, ruby++, &total, &base, &x, &width, &newline, NULL);
                        cur += 2;
                        if (*cur == 0xF1) {
                            break;
                        }
                    }
                    total += func_0056C870(ctx, cur, (u8 *)out, x, &len, &base);
                    cur += len;
                    out += len;
                }
                if (depth == 0) {
                    len = 5;
                    strcpy(out, "</CL>");
                    out += len;
                }
                if (ctx->attr & 0x1000) {
                    *out = 0;
                    strcpy(ctx->savedText, start);
                    ctx->flags |= 0x80;
                }
                shown += total;
                limit += total;
                ctx->unk1AC = 10;
                ctx->unk8A = total;
                break;
            case 0xF0:
                if (shown >= ctx->unk88) {
                    *(u32 *)&ctx->fade = (cur[3] << 24) | (cur[2] << 16) | (cur[1] << 8) | cur[0];
                    ctx->flags |= 0x8000;
                }
                cur += 4;
                break;
            case 0xEF:
                if (shown >= ctx->unk88 && !(ctx->flags & 0xA000)) {
                    ctx->fade = ctx->fadeIn;
                }
                break;
            case 0xEE:
                if (shown >= ctx->unk88 && ctx->unk78 == 0.0f) {
                    *(u32 *)&ctx->unk78 = (cur[3] << 24) | (cur[2] << 16) | (cur[1] << 8) | cur[0];
                }
                cur += 4;
                break;
            case 0xED:
                if (shown >= ctx->unk88 && (ctx->flags & 0x1000)) {
                    ctx->unk78 = 0.0f;
                }
                break;
            case 0xEC:
                if (shown >= ctx->unk88) {
                    u16 code = cur[0] | (cur[1] << 8);

                    if (ctx->soundCallBack != NULL) {
                        f32 oldSpeed = ctx->speed;

                        if (!(ctx->flags & 0x100)) {
                            ctx->soundCallBack(ctx->msg, ctx->text, code, 1);
                            ctx->flags |= 0x100;
                        }
                        if (oldSpeed != ctx->speed) {
                            ctx->unk48 -= oldSpeed;
                            if (ctx->unk48 == 0.0f && ctx->speed < 1.0f) {
                                ctx->unk48 = 1.0f;
                            }
                            stop = 1;
                        }
                        ctx->unk68 = code;
                    }
                } else {
                    ctx->flags &= ~0x100;
                }
                cur += 2;
                break;
            case 0xEB:
                if (shown >= ctx->unk88 && ctx->soundCallBack != NULL) {
                    f32 oldSpeed = ctx->speed;

                    ctx->soundCallBack(ctx->msg, ctx->text, ctx->unk68, 0);
                    if (oldSpeed != ctx->speed) {
                        stop = 1;
                    }
                }
                break;
            case 0xEA:
                if (shown >= ctx->unk88) {
                    u8 arg = *cur;

                    if (ctx->pakCallBack != NULL) {
                        ctx->pakCallBack(ctx->msg, ctx->text, arg);
                    }
                }
                cur++;
                break;
            case 0xE9:
                break;
            }
            if (shown >= limit) {
                stop = 1;
            }
        } else {
            count = func_0056C870(ctx, cur, (u8 *)out, x, &len, &base);
            shown += count;
            prevW = func_0056C0C0(ctx, cur, count, len, &x, &width);
            cur += len;
            out += len;
            if ((ctx->attr & 0x10020000) == 0x10020000 && func_0056C270(ctx, cur - len, (u8 *)out, x, width) != 0) {
                goto put_newline;
            }
            if (ctx->attr & 0x10000000) {
                s32 maxW = width;


                if (ctx->unk8A != 0) {
                    maxW = width + 10;
                }
                if (ctx->unk1A8 < maxW) {
                    width = prevW;
                    cur -= len;
                    out -= len;
                    goto next_line;
                }
            }
        }
        if (stop == 1) {
            break;
        }
    }
    ctx->unk88 = shown;
    *out = 0;
    while (depth > 0) {
        depth--;
        strcat(out, "</CL>");
    }
    return;
    /* Unreachable empty block after the return (e.g. a disabled debug macro in the original); its loop
       notes make the compiler fill the close-tag loop's skip branch from the epilogue, as the original does. */
    do {
    } while (0);
}

/* from ovl/fmap/work/port/func_0056C030.c */
/* Advances to the next text line; returns 1 while the window still has room, 0 when its line count is reached. */
s32 func_0056C030(MsfMsgContext *ctx, u8 *text, s32 *line)
{
    *line += 1;
    if (ctx->unk108 == NULL) {
        ctx->unk108 = text;
        ctx->unk110 = ctx->unk88 - ctx->unk110;
        ctx->unk10C = ctx->unk48 - ctx->unk10C;
    }
    if (*line < ctx->lines) {
        return 1;
    }
    if ((ctx->attr & 0x04004000) == 0x04000000 && ctx->unk112 == 0) {
        ctx->unk112 = *line;
    }
    return 0;
}

/* from ovl/fmap/work/port/func_0056C0C0.c */
/* Advances the column and pixel width counters past one character (or a tab); returns the character's width. */
s32 func_0056C0C0(MsfMsgContext *ctx, u8 *text, s32 printable, s32 len, s32 *column, s32 *width)
{
    s32 charWidth;
    s32 cells;

    charWidth = 0;
    if (printable != 0) {
        if (ctx->attr & 0x40000) {
            charWidth = func_0056D000(ctx, (len == 1) ? text[0] : ((text[0] << 8) | text[1]));
        } else {
            if (len == 1 && printable == 1) {
                if (text[0] == ' ') {
                    charWidth = ctx->spaceX;
                }
                if (ctx->attr & 0x01000000) {
                    len = 2;
                    if (text[0] == ' ') {
                        charWidth = ctx->spaceY;
                    }
                }
            } else if (((text[0] << 8) | text[1]) == 0x8140) {
                charWidth = ctx->spaceY;
            }
            if (charWidth == 0) {
                charWidth = len * ctx->fontWAS;
            }
        }
        *width += charWidth;
        *column += len;
    } else if (text[0] == '\t') {
        if (ctx->attr & 0x40000) {
            cells = (s32)((f32)*width / (f32)ctx->spaceX + 0.5f);
            *width = ctx->spaceX * (cells + (ctx->tabSize - cells % ctx->tabSize));
        }
        *column = (*column / 4) * 4 + 4;
    }
    return charWidth;
}

/* from ovl/fmap/work/port/func_0056C270.c */
/* After a line-break candidate at text, measures the following characters up to the next break point; returns 1 if they would overflow the line width. */
s32 func_0056C270(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 column, s32 width)
{
    u8 tmp[16];
    u8 *str;
    s32 len;
    s32 index;
    s32 printable;
    u8 c;
    MsfInsertCallBack callBack;
    s32 result;

    index = 0;
    if (column == 0) {
        return 0;
    }
    len = func_0056C4F0(text[0], text[1]);
    if (len == 0) {
        return 0;
    }
    text += len;
    for (;;) {
        c = *text;
        if (c >= 0xE9) {
            if (c == 0xFF) {
                break;
            }
            text++;
            switch (c) {
            case 0xFC:
                text += 12;
                break;
            case 0xFB:
                text += 5;
                break;
            case 0xEE:
            case 0xF0:
            case 0xFA:
                text += 4;
                break;
            case 0xF6:
                callBack = (MsfInsertCallBack)ctx->insertCallBack;
                if (callBack != NULL) {
                    result = callBack(ctx->msg, ctx->text, text[0] | (text[1] << 8), index++, &str);
                    if (result == 1) {
                        sprintf(buf, "%d", *(s32 *)str);
                        str = buf;
                    } else if (result != 0) {
                        goto skip_arg;
                    }
                    while (*str != 0) {
                        printable = func_0056C870(ctx, str, buf, column, &len, NULL);
                        func_0056C0C0(ctx, str, printable, len, &column, &width);
                        buf += len;
                        str += len;
                        if (ctx->attr & 0x10000000) {
                            register s32 used __asm__("$3") = width;
                            __asm__ ("" : "+r"(used));
                            if (ctx->unk1A8 < used) {
                                return 1;
                            }
                        }
                        if (func_0056C4F0(str[-len], str[1 - len]) != 0) {
                            return 0;
                        }
                    }
                }
                /* fall through */
            case 0xEC:
            case 0xF8:
            skip_arg:
                text += 2;
                break;
            case 0xEA:
            case 0xF3:
            case 0xF4:
                text += 1;
                break;
            case 0xFD:
            case 0xFE:
                return 0;
            }
        } else {
            printable = func_0056C870(ctx, text, tmp, column, &len, NULL);
            func_0056C0C0(ctx, text, printable, len, &column, &width);
            text += len;
            buf = tmp + len;
            if (ctx->attr & 0x10000000) {
                register s32 used __asm__("$3") = width;
                __asm__ ("" : "+r"(used));
                if (ctx->unk1A8 < used) {
                    return 1;
                }
            }
            if (func_0056C4F0(text[-len], text[1 - len]) != 0) {
                return 0;
            }
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056C4F0);

/* from ovl/fmap/work/port/func_0056C5F0.c */
/* Expands an insert code (text[0..1]) through the insert callback into buf, wrapping lines; returns the end of the written text. */
u8 *func_0056C5F0(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 limit, s32 index, s32 *count, s32 *blanks, s32 *column, s32 *width, s32 *line, s32 *full)
{
    u8 *str;
    u8 *cursor;
    s32 len;
    s32 result;
    s32 printable;
    s32 charWidth;
    s32 lineWidth;
    MsfInsertCallBack callBack;

    if (full != NULL) {
        *full = 0;
    }
    callBack = (MsfInsertCallBack)ctx->insertCallBack;
    if (callBack == NULL) {
        return buf;
    }
    result = callBack(ctx->msg, ctx->text, text[0] | (text[1] << 8), index, &str);
    text += 2;
    if (result == 1) {
        sprintf(buf, "%d", *(s32 *)str);
        str = buf;
    } else if (result != 0) {
        goto end;
    }
    cursor = str;
    while (*cursor != 0) {
        printable = func_0056C870(ctx, cursor, buf, *column, &len, blanks);
        *count += printable;
        charWidth = func_0056C0C0(ctx, str, printable, len, column, width);
        buf += len;
        str += len;
        if ((ctx->attr & 0x10020000) == 0x10020000 && func_0056C270(ctx, str - len, buf, *column, *width) != 0) {
            *buf++ = '\n';
            goto newline;
        }
        if (ctx->attr & 0x10000000) {
            lineWidth = *width;
            if (ctx->unk8A != 0) {
                lineWidth += 10;
            }
            if (ctx->unk1A8 < lineWidth) {
                *width = charWidth;
                str -= len;
                buf -= len;
        newline:
                *column = 0;
                *width = 0;
                if (func_0056C030(ctx, str, line) == 0) {
                    if (*count >= ctx->unk88) {
                        ctx->flags |= 0x10000000;
                        if (func_0056C980(ctx, (s32)text, 0xFF, NULL, NULL, NULL, NULL) == 0) {
                            return buf;
                        }
                        ctx->unkA4 = text;
                        ctx->unk18A = 1;
                    }
                    if (full != NULL) {
                set_full:
                        *full = 1;
                    }
                    break;
                }
            }
        }
        cursor = str;
        if (*count >= limit && full != NULL) {
            goto set_full;
        }
    }
end:
    return buf;
}

/* from ovl/fmap/work/port/func_0056C870.c */
/* Copies one character (1 byte ASCII/kana or 2 byte Shift-JIS) from src to dst, stores its length, counts blanks; returns 1 for a printable character. */
s32 func_0056C870(MsfMsgContext *ctx, u8 *src, u8 *dst, s32 x, s32 *len, s32 *blanks)
{
    u8 c = src[0];
    s32 isAnk;
    s32 isKanji;
    s32 printable;

    isAnk = 0;
    if ((c >= 0x20 && c < 0x80) || (c >= 0xA0 && c < 0xE0)) {
        isAnk = 1;
    }
    if (isAnk == 1) {
        if (dst != NULL) {
            dst[0] = c;
        }
        *len = isAnk;
        printable = 1;
        if (dst != NULL && dst[0] == ' ') {
            goto count_blank;
        }
    } else {
        isKanji = 0;
        if ((c >= 0x81 && c < 0xA0) || (c >= 0xE0 && c < 0xF0)) {
            isKanji = 1;
        }
        if (isKanji == 1) {
            if (dst != NULL) {
                dst[0] = c;
                dst[1] = src[1];
            }
            printable = 1;
            *len = 2;
            if (dst != NULL && ((dst[0] << 8) | dst[1]) == 0x8140) {
            count_blank:
                if (blanks != NULL) {
                    *blanks += 1;
                }
            }
        } else {
            if (dst != NULL) {
                dst[0] = c;
            }
            *len = 1;
            printable = 0;
        }
    }
    return printable;
}

/* from ovl/fmap/work/port/func_0056C980.c */
/* Lays out message text up to `endCode` (or 0xFF): counts lines and returns the widest line (at most 0x1EA), or the character at letter index `endCode & 0x7FFFFFFF` when the sign bit is set. */
s32 func_0056C980(MsfMsgContext *ctx, u8 *text, s32 endCode, s32 *linesOut, void *unused, s32 *indent, u8 **end)
{
    u8 buf[16];
    u8 *str;
    s32 len;
    s32 prev;
    s32 x;
    u8 *out;
    u32 c;
    u32 next;
    s32 n;
    s32 w;
    s32 limit;
    s32 extra;
    s32 lines;
    s32 page;
    s32 prevPage;
    s32 maxLines;
    s32 total;
    s32 insertIdx;
    s32 maxWidth;
    s32 counting;
    s32 count;
    s32 noCursor;
    s32 breakLine;
    s32 r;

    count = 0;
    maxLines = 0;
    prev = 0;
    insertIdx = 0;
    x = 0;
    maxWidth = 0;
    counting = 0;
    noCursor = 0;
    breakLine = 0;
    if (indent != NULL) {
        *indent = 0;
    }
    total = 0;
    page = 0;
    lines = 1;
    while (1) {
        c = *text;
        if (end != NULL) {
            *end = text;
        }
        if (c >= 0xE9) {
            if (c == endCode || c == 0xFF) {
                break;
            }
            text++;
            switch (c) {
            case 0xFC:
                text += 0xC;
                break;
            case 0xFB:
                text += 5;
                break;
            case 0xEE:
            case 0xF0:
            case 0xFA:
                text += 4;
                break;
            case 0xF6:
                if (linesOut != NULL && ctx->insertCallBack != NULL) {
                    r = ((MsfInsertFunc)ctx->insertCallBack)(ctx->msg, ctx->text, text[0] | (text[1] << 8), insertIdx++, &str);
                    out = (u8 *)&D_00645730;
                    if (r == 1) {
                        sprintf((char *)out, D_00593E10, *(s32 *)str);
                        str = out;
                    } else if (r != 0) {
                        goto skip_arg;
                    }
                    while (*str != 0) {
                        n = func_0056C870(ctx, str, out, prev, &len, 0);
                        total += n;
                        if (counting) {
                            count += n;
                        }
                        if (n != 0 && (endCode & 0x80000000) && total - n == (endCode & 0x7FFFFFFF)) {
                            if (len == 1) {
                                return str[0];
                            }
                            return (str[0] << 8) | str[1];
                        }
                        w = func_0056C0C0(ctx, str, n, len, &prev, &x);
                        out += len;
                        str += len;
                        if ((ctx->attr & 0x10020000) == 0x10020000 && func_0056C270(ctx, str - len, out, prev, x)) {
                            *out++ = '\n';
                            goto new_line;
                        }
                        if (ctx->attr & 0x10000000) {
                            limit = x;
                            if (page == 0 && indent != NULL) {
                                limit += *indent;
                            } else if ((ctx->attr & 0x1000) && indent != NULL) {
                                limit += *indent;
                            }
                            if (ctx->unk1A8 < limit) {
                                limit -= w;
                                if (maxWidth < limit) {
                                    maxWidth = limit;
                                    if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
                                        *indent = 0;
                                    }
                                }
                                x = w;
                                str -= len;
                                out -= len;
                            new_line:
                                prev = 0;
                                lines++;
                                x = 0;
                            }
                        }
                    }
                }
                goto skip_arg;
            case 0xF3:
            case 0xF4:
                text += 1;
                noCursor = 1;
                break;
            case 0xFE:
                lines++;
                /* fallthrough */
            case 0xFD:
                prev = 0;
                x = 0;
                break;
            case 0xF2:
                if (indent != NULL) {
                    *indent = 10;
                }
                count = 0;
                counting = 1;
                break;
            case 0xF1:
                counting = 0;
                break;
            case 0xEC:
            case 0xF8:
            skip_arg:
                text += 2;
                break;
            case 0xEA:
                text += 1;
                break;
            }
        } else {
            out = buf;
            n = func_0056C870(ctx, text, out, prev, &len, 0);
            total += n;
            if (counting) {
                count += n;
            }
            if (n != 0 && endCode < 0 && total - n == (endCode & 0x7FFFFFFF)) {
                if (len == 1) {
                    return text[0];
                }
                return (text[0] << 8) | text[1];
            }
            w = func_0056C0C0(ctx, text, n, len, &prev, &x);
            text += len;
            out += len;
            if ((ctx->attr & 0x10020000) == 0x10020000 && func_0056C270(ctx, text - len, out, prev, x)) {
                breakLine = 1;
                *out = '\n';
            } else if (ctx->attr & 0x10000000) {
                limit = x;
                if (page == 0 && indent != NULL) {
                    limit += *indent;
                } else if ((ctx->attr & 0x1000) && indent != NULL) {
                    limit += *indent;
                }
                if (ctx->unk1A8 < limit) {
                    limit -= w;
                    if (maxWidth < limit) {
                        maxWidth = limit;
                        if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
                            *indent = 0;
                        }
                    }
                    lines++;
                    prev = 0;
                    x = 0;
                    text -= len;
                }
            }
        }
        extra = 0;
        next = *text;
        if (ctx->edcur.type != -1 && !noCursor && (next == 0xFF || next == 0xFD)) {
            x += 0x12;
        }
        if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
            extra = *indent;
        }
        if (maxWidth + extra < x) {
            maxWidth = x;
            if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
                *indent = 0;
            }
        }
        prevPage = page;
        if (ctx->lines < lines) {
            lines = ctx->lines;
            page++;
        }
        maxLines = (maxLines < lines) ? lines : maxLines;
        if (c == 0xFD) {
            lines = 1;
            page++;
        }
        if (ctx->attr & 0x1000) {
            if (count != 0 && page != prevPage) {
                lines = 2;
            }
        }
        if (breakLine) {
            prev = 0;
            breakLine = 0;
            lines++;
            x = 0;
        }
    }
    if (linesOut != NULL) {
        *linesOut = maxLines;
    }
    return (maxWidth < 0x1EB) ? maxWidth : 0x1EA;
}

/* from ovl/fmap/work/port/func_0056D000.c */
/* Width in pixels of one character code (ASCII/kana or Shift-JIS) in the message's font, minus its kerning. */
s32 func_0056D000(MsfMsgContext *ctx, s32 code)
{
    FsfFontInfo *font = FSF_GetCurrentImage(ctx->font)->info;
    u16 *table;
    u8 *kern;
    s32 width;

    if (!(code & 0xFF00)) {
        if (code < 0x80) {
            code -= 0x20;
        } else {
            code -= 0x40;
        }
        if (ctx->attr & 0x01000000) {
            code = FSA_as2sjtbl[code];
            goto shift_jis;
        }
        width = font->widthAS;
        if (code == 0x20) {
            width = ctx->spaceX;
        } else if (ctx->attr & 0x40000) {
            if (font->kernTableASOfs != 0) {
                kern = (u8 *)font + font->kernTableASOfs + code;
                width -= (*kern & 0xF) + (*kern >> 4);
            }
        }
    } else {
    shift_jis:
        width = font->widthSJ;
        if (code == 0x8140) {
            width = ctx->spaceY;
        } else if (ctx->attr & 0x40000) {
            if (font->kernTableSJOfs != 0) {
                table = (u16 *)((u8 *)font + font->kernTableSJOfs);
                code = FSF_BSearchSJ_asm(code, table + 1, table[0]);
                if (code >= 0) {
                    kern = (u8 *)table + (table[0] * 2 + 2) + code;
                    width -= (*kern & 0xF) + (*kern >> 4);
                }
            }
        }
    }
    return width;
}

/* from ovl/fmap/work/port/func_0056D138.c */
/* Draws a message window's text for this frame: prints it, fades the characters in, and places the page/end/select cursors. */
void func_0056D138(MsfMsgContext *ctx)
{
    s32 base;
    s32 lines;
    s32 startNum;
    s32 primCount;
    s32 oldCamera;
    s32 primNo;
    s32 type;
    u32 flags;
    u32 attr;
    u16 mask;
    s16 w;
    s16 h;
    B3d2DDrawPrim *prim;
    char *buf = D_00645730;

    flags = ctx->flags;
    if (flags == 0) {
        return;
    }
    if (flags & 0x1000) {
        ctx->flags = flags & ~0x1000;
        return;
    }
    if (ctx->attr & 0x10000) {
        return;
    }
    startNum = FSF_Get2DPrimNum(&base, NULL);
    FSF_LoadCurrent((FsfDrawState *)ctx->drawState);
    oldCamera = FSF_ChangeCamera(ctx->unk4);
    if (ctx->attr & 0x2000) {
        FSF_FlagOn(0x400);
    }
    if (ctx->attr & 0x80000) {
        ((u8 (*)(s16, u16, u8))FSF_SetRegion)(0, ctx->unk1A8, 2);
        FSF_PrintRegion(buf);
    } else {
        FSF_PrintPos(0, 0, buf);
    }
    primCount = FSF_Get2DPrimNum(&base, NULL) - startNum;
    if (primCount != 0) {
        /* fade the printed characters in (or out) one step */
        if (ctx->fade != 0.0f) {
            s32 textPos;
            u8 *text;
            s32 shown;
            s32 spaces;
            s32 alphaFrom;
            s32 alphaTo;
            s32 lastSpace;
            s32 count;
            s32 prevCount;
            s32 i;
            s32 j;
            s32 code;
            s32 delay;
            u32 fadeFlags;
            u32 endFlags;
            f32 speed;
            f32 acc;
            f32 rate;
            s32 line;

            fadeFlags = ctx->flags;
            text = ctx->textPtr;
            shown = 0;
            prevCount = 0;
            speed = ctx->speed;
            spaces = 0;
            alphaFrom = 0;
            alphaTo = 0xFF;
            lastSpace = 0;
            if (fadeFlags & 0x4000000) {
                text = ctx->unkA8;
            }
            if (fadeFlags & 0x400000) {
                speed *= 8.0f;
            }
            if (fadeFlags & 0x2000) {
                alphaTo = 0;
                alphaFrom = 0xFF;
            } else {
                ctx->flags = fadeFlags | 0x4000;
            }
            acc = 0.0f;
            if (speed < 1.0f) {
                acc = 1.0f;
            }
            line = 0;
            textPos = 0;
            while (textPos < ctx->unk88) {
                acc += speed;
                count = (s32)acc - shown;
                if (line == 0) {
                    count += ctx->unk8A;
                }
                if (speed == 0.0f) {
                    count = ctx->unk88;
                }
                if (ctx->flags & 0x2000) {
                    count = ctx->unk88;
                }
                if (prevCount != 0 && (ctx->flags & 0x800000)) {
                    if (shown >= ctx->unk100 - ctx->unk8A) {
                        line = ctx->unkA0;
                        if (line == 0) {
                            line = 1;
                        }
                        count = ctx->unk88 - shown - ctx->unk8A;
                    }
                }
                for (i = 0; i < count; i++) {
                    if (line == 0 && i < ctx->unk8A) {
                        continue;
                    }
                    code = func_0056C980(ctx, text, (textPos + i) | 0x80000000, &lines, buf, NULL, NULL);
                    if (code == 0x20 || code == 0x8140) {
                        spaces++;
                        lastSpace = 1;
                        continue;
                    }
                    primNo = base + startNum + textPos + i - spaces;
                    lastSpace = 0;
                    if (ctx->unk84 < primNo) {
                        prim = B3D_Get2DDrawPrim(primNo);
                        delay = ctx->unk9C + ctx->unkA2;
                        for (j = 0; j < ctx->markCount; j++) {
                            if (textPos + i < ctx->marks[j].pos) {
                                delay += ctx->marks[j].wait;
                            }
                        }
                        rate = 1.0 - (delay - line) / (1.0 / ctx->fade);
                        if (rate < 0.0f) {
                            rate = 0.0f;
                        }
                        if (rate > 1.0f) {
                            rate = 1.0f;
                        }
                        prim->color.a = alphaFrom * rate + alphaTo * (1.0f - rate);
                        if (prim->color.a == alphaTo) {
                            ctx->unk84 = primNo;
                        }
                    }
                }
                textPos += count;
                if (line == 0) {
                    count -= ctx->unk8A;
                }
                shown += count;
                prevCount = count;
                line++;
            }
            if (B3D_Get2DDrawPrim(base + startNum + primCount - 1)->color.a != alphaTo ||
                (lastSpace = ((endFlags = ctx->flags) & 0x10000000) ? 0 : lastSpace) != 0) {
                if (ctx->unk50 == 0) {
                    ctx->unk9C++;
                } else {
                    ctx->unkA2++;
                }
            } else {
                ctx->flags = endFlags & ~0xC000;
                if (endFlags & 0x2000) {
                    ctx->flags = (ctx->flags & ~0x2000) | 0x1000;
                }
            }
        }
        FSF_SetColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_FlagOff(0x9400);

        /* page cursor */
        if (ctx->pgcur.type == 1 && MSM_AttrForm((MsfForm *)ctx->pgcur.obj, 1) == 0) {
            MSF_UpdateForm((MsfForm *)ctx->pgcur.obj, 0x10000000);
        }
        if (!(ctx->attr & 0x40000000) && ctx->pgcur.type != -1 && (ctx->unkA4 != 0 || (ctx->flags & 0x200000))) {
            MsfPgcurAnim *cur; s16 x; s16 y;
            cur = &ctx->pgcur;
            primNo = base + startNum + primCount - 1;
            prim = B3D_Get2DDrawPrim(primNo);
            if (cur->type == 0) {
                if (ctx->anim.type != -1) {
                    h = ctx->fontH;
                    if (((s8 *)&cur->unk0)[1] == 0) {
                        w = ctx->fontWAS;
                    } else {
                        w = ctx->fontW;
                    }
                    x = ctx->anim.form->width + (ctx->anim.unk1C - w - ctx->w) - ctx->posX;
                    y = ctx->anim.form->height + (ctx->anim.unk1E - h - ctx->h) - ctx->posY;
                } else {
                    x = prim->x - ctx->posX + ctx->fontW;
                    y = prim->y - ctx->posY;
                }
                if (!(ctx->flags & 0x3000)) {
                    FSF_SetFontColor(cur->color.r, cur->color.g, cur->color.b, cur->color.a);
                    FSF_SetPriority(((FsfDrawState *)ctx->drawState)->priority);
                    FSF_PrintPos(x, y, (const char *)cur);
                    prim = B3D_Get2DDrawPrim(primNo + 1);
                    if (cur->unk5 == 0) {
                        func_0056E8E8(ctx, prim);
                    }
                    if (cur->phase == 0) {
                        cur->phase = 1;
                    }
                }
            } else if (cur->type == 1) {
                MSF_UpdateForm((MsfForm *)cur->obj, 0x10000000);
                if (ctx->anim.type != -1) {
                    s16 fontW;
                    s16 fontH;
                    fontW = ctx->fontW;
                    fontH = ctx->fontH;
                    x = ctx->anim.form->width + (ctx->anim.unk1C - fontW - ctx->w);
                    y = ctx->anim.form->height + (ctx->anim.unk1E - fontH - ctx->h);
                } else {
                    x = prim->x + ctx->fontW;
                    y = prim->y;
                }
                ((MsfForm *)cur->obj)->width = x;
                ((MsfForm *)cur->obj)->height = y;
                MSF_UpdateForm((MsfForm *)cur->obj, 0x80000000);
                if (cur->unkC != 0) {
                    ((MsfCurCallBack)cur->unkC)(ctx->msg, cur->phase, 1);
                    if (cur->phase == 0) {
                        cur->phase = 1;
                    }
                }
            }
        }

        /* end cursor */
        if (ctx->edcur.type == 1 && MSM_AttrForm((MsfForm *)ctx->edcur.obj, 1) == 0) {
            MSF_UpdateForm((MsfForm *)ctx->edcur.obj, 0x10000000);
        }
        if (!(ctx->attr & 0x200800) && !(ctx->flags & 0x200) && ctx->edcur.type != -1 && ctx->unk188 == 2 &&
            !(ctx->flags & 0x40)) {
            MsfPgcurAnim *cur; s16 x; s16 y;
            cur = &ctx->edcur;
            primNo = base + startNum + primCount - 1;
            prim = B3D_Get2DDrawPrim(primNo);
            if (cur->type == 0) {
                if (ctx->anim.type != -1) {
                    h = ctx->fontH;
                    if (((s8 *)&cur->unk0)[1] == 0) {
                        w = ctx->fontWAS;
                    } else {
                        w = ctx->fontW;
                    }
                    x = ctx->anim.form->width + ((s16)(ctx->anim.unk1C - w + 4) - ctx->w) - ctx->posX;
                    y = ctx->anim.form->height + ((s16)(ctx->anim.unk1E - h + 4) - ctx->h) - ctx->posY;
                } else {
                    x = prim->x - ctx->posX + ctx->fontW;
                    y = prim->y - ctx->posY;
                }
                if (!(ctx->flags & 0x3000)) {
                    FSF_SetFontColor(cur->color.r, cur->color.g, cur->color.b, cur->color.a);
                    FSF_SetPriority(((FsfDrawState *)ctx->drawState)->priority);
                    FSF_PrintPos(x, y, (const char *)cur);
                    prim = B3D_Get2DDrawPrim(primNo + 1);
                    if (cur->unk5 == 0) {
                        func_0056E998(ctx, prim);
                    }
                    if (cur->phase == 0) {
                        cur->phase = 1;
                    }
                }
            } else if (cur->type == 1) {
                MSF_UpdateForm((MsfForm *)cur->obj, 0x10000000);
                if (ctx->anim.type != -1) {
                    s16 fontW;
                    s16 fontH;
                    fontW = ctx->fontW;
                    fontH = ctx->fontH;
                    x = ctx->anim.form->width + (ctx->anim.unk1C - fontW - ctx->w);
                    y = ctx->anim.form->height + (ctx->anim.unk1E - fontH - ctx->h);
                } else {
                    x = prim->x + ctx->fontW;
                    y = prim->y;
                }
                ((MsfForm *)cur->obj)->width = x;
                ((MsfForm *)cur->obj)->height = y;
                MSF_UpdateForm((MsfForm *)cur->obj, 0x80000000);
                if (cur->unkC != 0) {
                    ((MsfCurCallBack)cur->unkC)(ctx->msg, cur->phase, 1);
                    if (cur->phase == 0) {
                        cur->phase = 1;
                    }
                }
            }
        }

        /* select cursor */
        if (ctx->unk52 != 0 && ctx->slcur.type != -1 && !(ctx->flags & 0x3000)) {
            MsfPgcurAnim *cur; s16 x; s16 y;
            cur = &ctx->slcur;
            prim = B3D_Get2DDrawPrim(base + startNum + ctx->unk8D[ctx->unk8C]);
            type = cur->type;
            x = prim->x - ctx->posX;
            y = prim->y - ctx->posY;
            if (type == 0) {
                FSF_SetFontColor(cur->color.r, cur->color.g, cur->color.b, cur->color.a);
                FSF_PrintPos(x - ctx->fontW, y, (const char *)cur);
            } else if (type == 1) {
                if (MSM_AttrForm((MsfForm *)cur->obj, 1) != 0) {
                    MSF_UpdateForm((MsfForm *)cur->obj, 0x10000000);
                }
                ((MsfForm *)cur->obj)->width = prim->x;
                ((MsfForm *)cur->obj)->height = prim->y;
                MSF_UpdateForm((MsfForm *)cur->obj, 0x80000000);
                ((MsfForm *)cur->obj)->elems->unkC = ctx->anim.form->elems->unkC - (f32)(ctx->w * 2) - x + 2.0f;
                ((MsfForm *)cur->obj)->elems->unk10 = ctx->fontH;
                MSF_Update2D(((MsfForm *)cur->obj)->elems, 0x80000000);
                if (cur->unk5 == 0) {
                    func_0056EA50(ctx, prim);
                }
                if (cur->phase == 0) {
                    cur->phase = type;
                }
            }
        }

        attr = ctx->attr;
        mask = (attr & 0x10000000) ? 0x1000 : 0;
        if (attr & 0x40000) {
            mask |= 0x6000;
        }
        if (attr & 0x2000) {
            mask |= 0x400;
        }
        FSF_FlagOn(mask);
    }
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/fmap/work/port/func_0056DE90.c */
/* Per-frame input handling of a message window: skip/close, page advance and choice selection. */
void func_0056DE90(MsfMsgContext *ctx)
{
    s32 locked = 0;
    s32 trig = sys_padTrig[0];
    s32 repeat = sys_padRepeat[0];
    f32 speed;
    s32 i;
    s32 mask;
    s32 count;
    s32 prevKey;
    s32 nextKey;

    speed = ctx->speed;
    if (ctx->flags & 0x400000) {
        speed *= 8.0f;
    }
    if ((ctx->flags & 0x10000000) && speed == 0.0f && !(ctx->flags & 0x01000000)) {
        ctx->flags |= 0x01000000;
        return;
    }
    if (!(ctx->attr & 0x20000000)) {
        repeat = 0;
        trig = 0;
    }
    for (i = 0; i < 9; i++) {
        mask = 1 << i;
        if (ctx->unk114 & mask) {
            trig |= ctx->trigger[i];
            repeat |= ctx->trigger[i];
        }
    }
    if (ctx->unk188 == 1 && (trig & ctx->trigger[2]) && (s32)speed < ctx->unk88 - ctx->unk8A
        && ctx->unkA4 == 0 && ctx->unk52 == 0 && !(ctx->flags & 0x800000)) {
        ctx->flags |= 0x800000;
        ctx->unk100 = ctx->unk88;
        ctx->unkA0 = ctx->unk9C;
    }
    if ((ctx->attr & 0x100000) && (ctx->flags & 0x6000)) {
        locked = 1;
        repeat = 0;
        trig = 0;
    }
    if ((ctx->flags & 0x2800) == 0x800) {
        ctx->flags &= ~0x800;
        if (ctx->attr & 0x400000) {
            goto stop;
        }
        if (ctx->anim.type != -1) {
            ctx->flags |= 0x200;
            return;
        }
        goto off;
    }
    if (ctx->unk188 == 2) {
        if (ctx->flags & 0x100000) {
            ctx->flags &= ~0x100000;
        } else {
            if (!locked && ctx->autoTrigger[1][1] != 0) {
                if (--ctx->autoTrigger[1][1] == 0) {
                    ctx->autoTrigger[1][1] = ctx->autoTrigger[1][0];
                    trig |= ctx->trigger[1];
                }
            }
            if (!(trig & ctx->trigger[1])) {
                goto page;
            }
            if (!(ctx->attr & 0x400)) {
                SNDDRV_StartSound(0x13C);
            }
        }
        if (ctx->attr & 0x400000) {
            goto stop;
        }
        if (func_0056E480(ctx, 0x800) != 0) {
            return;
        }
        if (ctx->anim.type != -1) {
            ctx->flags |= 0x200;
            return;
        }
    off:
        MSF_MsgOff(ctx->msg);
        return;
    stop:
        ctx->unk188 = 0;
        ctx->unk18A = 3;
        return;
    }
page:
    if ((ctx->flags & 0x2400) == 0x400) {
        ctx->flags &= ~0x400;
        goto nextText;
    }
    if (ctx->unkA4 != 0) {
        if (ctx->flags & 0x08000000) {
            goto prevText;
        }
        if (ctx->flags & 0x100000) {
            ctx->flags &= ~0x100000;
        } else {
            if (!locked && ctx->autoTrigger[0][1] != 0) {
                if (--ctx->autoTrigger[0][1] == 0) {
                    ctx->autoTrigger[0][1] = ctx->autoTrigger[0][0];
                    trig |= ctx->trigger[0];
                }
            }
            if (!(trig & ctx->trigger[0])) {
                goto select;
            }
            if (!(ctx->attr & 0x400)) {
                SNDDRV_StartSound(0x13C);
            }
        }
        if (ctx->unk112 != 0) {
        prevText:
            ctx->flags = (ctx->flags & 0xEEFFFFFF) | 0x08000000;
            ctx->textPtr = ctx->unk108;
            ctx->unk88 -= ctx->unk110;
            ctx->unk48 -= ctx->unk10C;
            ctx->unk112--;
            ctx->unk108 = 0;
        } else {
            if (func_0056E480(ctx, 0x400) == 1) {
                return;
            }
        nextText:
            ctx->unkA8 = ctx->textPtr;
            ctx->textPtr = ctx->unkA4;
            ctx->unk53++;
            ctx->flags |= 0x04000000;
        }
        ctx->unkA4 = 0;
        ctx->unk18A = 0;
        ctx->pgcur.phase = 0;
    }
select:
    if (ctx->unk52 != 0) {
        count = ctx->unk52 & 0x7F;
        if (ctx->unk52 < 0) {
            prevKey = ctx->trigger[4];
            nextKey = ctx->trigger[5];
        } else {
            prevKey = ctx->trigger[6];
            nextKey = ctx->trigger[7];
        }
        if (repeat & (prevKey | nextKey)) {
            if (!(ctx->attr & 0x400)) {
                SNDDRV_StartSound(0xFC);
            }
            if (repeat & prevKey) {
                ctx->unk8C += count - 1;
            } else {
                ctx->unk8C++;
            }
            ctx->unk8C %= count;
        }
        if (trig & ctx->trigger[8]) {
            if (!(ctx->attr & 0x400)) {
                SNDDRV_StartSound(0xFD);
            }
            if (ctx->selectCallBack != 0) {
                ctx->selectCallBack(ctx->msg, ctx->text, ctx->unk8C);
            }
            ctx->unk52 = 0;
            ctx->flags |= 0x20000040;
            ctx->unk18A = 0;
            if (count >= ctx->lines) {
                ctx->flags |= 0x100000;
            } else if (func_0056C980(ctx, ctx->unk104, 0xFD, 0, 0, 0, 0) == 0
                       || func_0056C980(ctx, ctx->unk104, 0xFF, 0, 0, 0, 0) == 0) {
                ctx->flags |= 0x100000;
            }
            ctx->slcur.phase = 0;
            if (ctx->slcur.type == 1 && MSM_AttrForm((MsfForm *)ctx->slcur.obj, 1) == 0) {
                MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x10000000);
            }
        }
    }
}

/* from ovl/fmap/work/port/func_0056E480.c */
/* Starts closing a message window (fade-out) unless it is already closing; returns 1 when started. */
s32 func_0056E480(MsfMsgContext *ctx, s32 flag)
{
    if ((ctx->attr & 0x4000) || ctx->unk78 != 0.0f) {
        if (!(ctx->flags & 0x6000)) {
            ctx->flags |= 0x2000 | flag;
            if (ctx->unk78 == 0.0f) {
                ctx->fade = ctx->fadeOut;
            } else {
                ctx->fade = ctx->unk78;
            }
            ctx->unk9C = 0;
            ctx->unk9E = 0;
            ctx->unkA0 = 0;
            ctx->unkA2 = 0;
            ctx->markCount = 0;
            ctx->unk84 = -1;
            return 1;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/func_0056E518.c */
/* Open animation of a message window: places the window form (aligned in its region) and fades/slides it in; returns 1 when done. */
s32 func_0056E518(MsfMsgContext *ctx)
{
    MsfMsgAnim *anim = &ctx->anim;
    MsfFormElem *elem;
    s32 done = 1;
    s32 dx;
    s32 dy;
    s16 restW;
    s16 restH;
    s32 alpha;
    f32 fade;
    f32 inv;
    f32 x;
    f32 y;
    s32 i;

    switch (anim->phase) {
    case 0:
        if (ctx->flags & 0x02000000) {
            anim->fade = 0.0f;
            break;
        }
        if (ctx->attr & 0x800000) {
            MSF_MsgGetSizeMax(ctx->msg, ctx->text, &anim->unk1C, &anim->unk1E);
            anim->unk1C += ctx->w * 2;
            anim->unk1E += ctx->h * 2;
            if (ctx->regionFlag != 0) {
                dx = 0;
                dy = 0;
                restW = ctx->unk1A8 + ctx->w * 2 - anim->unk1C;
                restH = ctx->unk1AA + ctx->h * 2 - anim->unk1E;
                if (ctx->regionFlag & 0x4000) {
                    dx = restW;
                } else if (ctx->regionFlag & 0x2000) {
                    dx = restW / 2;
                }
                if (ctx->regionFlag & 0x400) {
                    dy = ctx->unk1AA + ctx->h * 2 - ctx->regionH / 3;
                    dy += 0xC;
                    if (ctx->regionY + ctx->regionH < anim->form->height + (u16)anim->unk1E + dy) {
                        dy = restH;
                    }
                } else if (ctx->regionFlag & 0x200) {
                    dy = restH / 2;
                }
                anim->form->width += dx;
                anim->form->height += dy;
                MSF_UpdateForm(anim->form, 0x80000000);
                ctx->posX += dx;
                ctx->posY += dy;
            }
        } else {
            anim->unk1C = ctx->unk1A8 + ctx->w * 2;
            anim->unk1E = ctx->unk1AA + ctx->h * 2;
        }
        anim->fade = 1.0f;
        for (i = 0; i < 4; i++) {
            anim->form->elems->colors[i].a = anim->form->parts->alpha;
        }
        anim->form->elems->unkC = 0;
        anim->form->elems->unk10 = 0;
    case 1:
        if (anim->fade != 0.0f) {
            elem = anim->form->elems;
            anim->fade -= 0.1f;
            if (anim->fade < 0.00001f) {
                anim->fade = 0.0f;
                ctx->flags |= 0x02000000;
            }
            fade = anim->fade;
            inv = 1.0f - fade;
            x = elem->unkC * fade + (u16)anim->unk1C * inv;
            y = elem->unk10 * fade + (u16)anim->unk1E * inv;
            elem->unk10 = y;
            elem->unkC = x;
            MSF_Update2D(elem, 0x80000000);
            if (anim->fade > 0.2f) {
                done = 0;
            }
        }
        break;
    case 2:
        alpha = anim->form->elems->colors[0].a;
        alpha -= 0x30;
        done = 0;
        if (alpha < 0) {
            alpha = 0;
            done = 1;
        }
        for (i = 0; i < 4; i++) {
            anim->form->elems->colors[i].a = alpha;
        }
        break;
    }
    return done;
}

/* from ovl/fmap/work/port/func_0056E8E8.c */
/* Page cursor animation: bobs the cursor prim up and down along a sine wave. */
void func_0056E8E8(MsfMsgContext *ctx, B3d2DDrawPrim *prim)
{
    MsfPgcurAnim *cur = &ctx->pgcur;

    switch (cur->phase) {
    case 0:
        cur->amp = 2;
        cur->speed = 0.1963495f;
        cur->frame = 0;
    case 1:
        prim->y += cur->amp * sinf(cur->speed * cur->frame++);
        break;
    case 2:
        break;
    }
}

/* from ovl/fmap/work/port/func_0056E998.c */
/* End cursor animation: pulses the cursor prim's alpha along a cosine wave. */
void func_0056E998(MsfMsgContext *ctx, B3d2DDrawPrim *prim)
{
    MsfPgcurAnim *cur = &ctx->edcur;

    switch (cur->phase) {
    case 0:
        cur->amp = 0x60;
        cur->speed = 0.1963495f;
        cur->frame = 0;
    case 1:
        prim->color.a = (s32)(cur->amp - cur->amp * cosf(cur->speed * cur->frame++)) + 0x3F;
        break;
    case 2:
        break;
    }
}

/* from ovl/fmap/work/port/func_0056EA50.c */
/* Select cursor animation: pulses the alpha of the cursor form's vertex colors along a cosine wave. */
void func_0056EA50(MsfMsgContext *ctx, B3d2DDrawPrim *prim)
{
    MsfPgcurAnim *cur = &ctx->slcur;
    MsfColor *colors;
    s32 alpha;
    s32 i;

    switch (cur->phase) {
    case 0:
        cur->amp = 0x60;
        cur->speed = 0.09817475f;
        cur->frame = 0;
    case 1:
        alpha = (s32)(cur->amp - cur->amp * cosf(cur->speed * cur->frame++)) + 0x3F;
        for (i = 0; i < 4; i++) {
            ((MsfForm *)cur->obj)->elems->colors[i].a = alpha;
        }
        break;
    case 2:
        break;
    }
}

/* from ovl/fmap/work/port/EVPF_PakStart.c */
/* Builds the mouth-shape table of a message (one mouth/open nibble pair per character) and starts it for a character. */
void EVPF_PakStart(s32 charaNo, u8 *text, s32 arg2)
{
    EvpfPakData *pak;
    EvpfPakShape *shape;
    EvpfPakChar *ch;
    s32 len;
    s32 i;

    if (charaNo < 0 || text == NULL) {
        return;
    }
    pak = D_00589F00;
    len = (pak->count + 1) >> 1;
    shape = (EvpfPakShape *)&pak->code[pak->count];
    /* skip the speaker name up to its terminator */
    for (i = 0; i < 64 && *text != 0xFF && *text != 0xFE; i++) {
        text++;
    }
    text++;
    for (i = 0; i < len; i++) {
        ch = (EvpfPakChar *)text;
        if (i != 0 && !(((u8 *)shape)[i - 1] & 0xF0)) {
            shape[i].mouth = 1;
        } else {
            shape[i].mouth = ch->mouth;
        }
        if (shape[i].mouth == 0) {
            shape[i].open = 1;
        } else {
            shape[i].open = ch->open;
        }
        text++;
    }
    func_0056F338(charaNo, pak, 1, arg2);
}

/* from ovl/fmap/work/port/EVPF_PakStartSnd.c */
/* Looks up sound code `code` in a pack table and starts the matching lip-sync pack for a character. */
s32 EVPF_PakStartSnd(s32 charaNo, EvpfPakSndTable *table, s32 code)
{
    s32 index;

    if (charaNo >= 0) {
        index = FSF_BSearchSJ_asm(code, &table->offset[table->count], table->count);
        if (index >= 0) {
            return func_0056F338(charaNo, (u8 *)table + table->offset[index], 0, -1);
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/EVPF_PakStop.c */
/* Stops the pack player: requests a soft stop (now == 0) or frees it at once. */
void EVPF_PakStop(s32 now)
{
    EvpfPakWork *work;

    if (D_00589ED0 != NULL) {
        work = (EvpfPakWork *)D_00589ED0->state;
        if (now == 0) {
            if (!(work->flags & 0x10000000)) {
                work->flags |= 0x20000000;
            }
        } else {
            func_0056F4D8(work->unkC);
            SYS_DelTask(D_00589ED0);
            D_00589ED0 = NULL;
        }
    }
}

/* from ovl/fmap/work/port/EVPF_PakPause.c */
/* Pauses (pause != 0) or resumes the running face/lip-sync pack player. */
void EVPF_PakPause(s32 pause)
{
    EvpfPakWork *work;

    if (D_00589ED0 != NULL) {
        work = (EvpfPakWork *)D_00589ED0->state;
        if (pause != 0) {
            work->flags |= 0x08000000;
            return;
        }
        work->flags &= ~0x08000000;
    }
}

/* from ovl/fmap/work/port/EVPF_PakQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PakQuery(void)
{
    return D_00589ED0 != NULL;
}

/* from ovl/fmap/work/port/EVPF_PachiStart.c */
/* Creates the character face animation ("pachi") task if it is not running yet. */
void EVPF_PachiStart(void)
{
    Task *task;

    if (D_00589ED4 == NULL) {
        task = SYS_RgstTask(func_005704F8, 0x6B4, 1);
        memset(task->state, 0, 0x6B4);
        D_00589ED4 = task;
        func_00570110();
    }
}

/* from ovl/fmap/work/port/EVPF_PachiStop.c */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void EVPF_PachiStop(void)
{
    if (D_00589ED4 != NULL) {
        func_00570300();
        SYS_DelTask(D_00589ED4);
        D_00589ED4 = NULL;
    }
}

/* from ovl/fmap/work/port/EVPF_PachiQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PachiQuery(void)
{
    return D_00589ED4 != NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PachiReset);

/* from ovl/fmap/work/port/EVPF_PachiCharaFaceStart.c */
/* Starts a face animation on a character: wakes it and looks up the animation for the voice code. */
void EVPF_PachiCharaFaceStart(s32 charaNo, s32 wait, s32 face, s32 code)
{
    EvpfPachiWork *work;
    s32 i;
    s32 j;

    if (D_00589ED4 == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_00589ED4->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            EVPF_PachiCharaSleep(charaNo, wait, 1);
            code += 0x1324;
            work->face[i].flags = (work->face[i].flags | 0x2000) & ~0x1000;
            work->face[i].face = face;
            work->face[i].anime = 0;
            for (j = 0; D_00589F10[j].code >= 0; j++) {
                if (D_00589F10[j].code == code) {
                    work->face[i].anime = D_00589F10[j].anime;
                    break;
                }
            }
            work->face[i].unk10 = 0;
            return;
        }
    }
}

/* from ovl/fmap/work/port/EVPF_PachiCharaSleep.c */
/* Puts a character's blink/face animation to sleep (sleep != 0, for `time`) or wakes it up. */
void EVPF_PachiCharaSleep(s32 charaNo, s32 time, s32 sleep)
{
    EvpfPachiWork *work;
    s32 i;

    if (D_00589ED4 != NULL) {
        work = (EvpfPachiWork *)D_00589ED4->state;
        for (i = 0; i < 12; i++) {
            if (charaNo == work->chara[i].charaNo) {
                if (sleep != 0) {
                    if (work->face[i].flags & 0x4000) {
                        return;
                    }
                    work->face[i].wait = time;
                    work->face[i].flags |= 0x8000;
                } else {
                    work->face[i].state = 5;
                    work->face[i].flags &= 0x3FFF;
                }
                return;
            }
        }
    }
}

/* from ovl/fmap/work/port/EVPF_PachiCharaGetStat.c */
/* Returns whether a character's face animation is busy (1 also when the character is not found). */
s32 EVPF_PachiCharaGetStat(s32 charaNo)
{
    EvpfPachiWork *work;
    s32 i;
    s32 busy;

    if (D_00589ED4 == NULL) {
        return 1;
    }
    work = (EvpfPachiWork *)D_00589ED4->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            busy = work->face[i].flags & 0x4000;
            return busy != 0;
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/EVPF_PachiGetHandle.c */
/* Returns the face-animation handle of a character, or -1. */
s32 EVPF_PachiGetHandle(s32 charaNo)
{
    EvpfPachiWork *work;
    s32 i;

    if (D_00589ED4 == NULL) {
        return -1;
    }
    work = (EvpfPachiWork *)D_00589ED4->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            return work->face[i].faceNo;
        }
    }
    return -1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056F338);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056F4D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056F518);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00570110);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00570300);

/* from ovl/fmap/work/port/func_005703A8.c */
/* Decodes key `key` of a character's face animation: a rotation (B3dQuat) or a position (B3dV3d), or NULL. */
void *func_005703A8(s32 charaNo, s32 key)
{
    EvpfPachiWork *work;
    EvpfPachiKey *entry;
    u8 *anim;
    s16 *value;
    s32 i;

    work = (EvpfPachiWork *)D_00589ED4->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            anim = (u8 *)work->face[i].face;
            if (anim == NULL) {
                return NULL;
            }
            entry = (EvpfPachiKey *)(anim + (key * 8 + 0x10));
            value = (s16 *)(anim + entry->offset + entry->index * 2);
            if (entry->isPos == 0) {
                /* the original set the quaternion through a do { } while (0) macro */
                do {
                    D_00645C00.real = value[4] * (1.0f / 16384.0f);
                    D_00645C00.imag.x = value[1] * (1.0f / 16384.0f);
                    D_00645C00.imag.y = value[2] * (1.0f / 16384.0f);
                    D_00645C00.imag.z = value[3] * (1.0f / 16384.0f);
                } while (0);
                return &D_00645C00;
            }
            D_00645C10.x = value[1] * (1.0f / 16384.0f);
            D_00645C10.y = value[2] * (1.0f / 16384.0f);
            D_00645C10.z = value[3] * (1.0f / 16384.0f);
            return &D_00645C10;
        }
    }
    return NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005704F8);

/* from ovl/fmap/work/port/func_00570B08.c */
void func_00570B08(EvpfPachiChara *chara, EvpfPachiSlot *slot)
{
    LFaceAnimBuf *face = LFaceAnimGetBuf(slot->handle);
    B3dModel *model = B3D_GetModel(face->handle);
    EvpfPachiKey *key;
    s32 i;
    s32 j;

    if (model->unk54 == 0) model->unk54 = (s32)LFaceAnimCallbackFunc;
    if (slot->frame == 0) {
        slot->time = 0.0f;
        slot->duration = 16.0f / 60.0f;
    }
    key = (EvpfPachiKey *)(slot->anim + 16);
    for (i = 0, j = 0; i < 20; j++, i++, key++) {
        if (!(slot->flags & 0x1000) || i < 16 || i >= 20) {
            s16 *value = (s16 *)(slot->anim + key->offset + 2 * key->index);
            LFaceAnimJoint *joint = &face->joint[i];
            f32 start = 0.0f;
            f32 end = slot->duration;
            if (!key->isPos) {
                s32 real;
                if (!slot->frame) {
                    joint->rotFrom = joint->rotTo;
                    real = value[4];
                    /* Preserve the retail load delay before the integer-to-float transfer. */
                    __asm__ volatile ("nop" : "+r"(real));
                } else {
                    real = value[4];
                }
                joint->rotTo.real = real * (1.0f / 16384.0f);
                joint->rotTo.imag.x = value[1] * (1.0f / 16384.0f);
                joint->rotTo.imag.y = value[2] * (1.0f / 16384.0f);
                joint->rotTo.imag.z = value[3] * (1.0f / 16384.0f);
            } else {
                if (!slot->frame) {
                    joint->posFrom.x = joint->posTo.x;
                    joint->posFrom.y = joint->posTo.y;
                    joint->posFrom.z = joint->posTo.z;
                }
                joint->posTo.x = value[1] * (1.0f / 16384.0f);
                joint->posTo.y = value[2] * (1.0f / 16384.0f);
                joint->posTo.z = value[3] * (1.0f / 16384.0f);
                if (i >= 6 && i < 14) func_00570E08(face, joint, i + 6, 0, 1);
            }
            joint->duration = end - start;
            joint->time = slot->time - start;
            if (j == 0 && joint->time == joint->duration) {
                slot->flags &= ~0x2000;
                EVPF_PachiCharaSleep(chara->charaNo, slot->sleepTime, 0);
            }
        }
    }
    slot->time += (s32)B3D_GetVSyncInterval() / 60.0f;
    if (slot->time > slot->duration) slot->time = slot->duration;
    if (!slot->frame) slot->frame++;
}

/* from ovl/fmap/work/port/func_00570E08.c */
s32 func_00570E08(LFaceAnimBuf *face, LFaceAnimJoint *joint, s32 node, s32 scaleFrom, s32 scaleTo)
{
    B3dRwFrame *frame = B3D_ModelGetFrame(face->handle, node);
    s32 count;
    s32 i;
    if (frame == NULL) return 0;
    count = RwFrameGetUserDataArrayCount(frame);
    for (i = 0; i < count; i++) {
        void *data = RwFrameGetUserDataArray(frame, i);
        if (strcmp(RpUserDataArrayGetName(data), "eyescale") == 0) {
            f32 x = RpUserDataArrayGetReal(data, 0);
            f32 y = RpUserDataArrayGetReal(data, 1);
            f32 z = RpUserDataArrayGetReal(data, 2);
            if (scaleFrom && joint->posFrom.x < 0.0f) {
                joint->posFrom.x *= x;
                joint->posFrom.y *= y;
                joint->posFrom.z *= z;
            }
            if (scaleTo && joint->posTo.x < 0.0f) {
                joint->posTo.x *= x;
                joint->posTo.y *= y;
                joint->posTo.z *= z;
            }
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/ESEF_ScreenEffectStart.c */
/* Starts screen effect `id` in a free effect slot unless it is already running. */
s32 ESEF_ScreenEffectStart(s32 id)
{
    Task *task;
    EsefWork *work;
    s32 freeSlot;
    s32 i;

    freeSlot = -1;
    if ((u32)id < 51) {
        for (i = 0; i < 5; i++) {
            if (D_00589F20[i] == NULL) {
                freeSlot = i;
            } else if (((EsefWork *)D_00589F20[i]->state)->id == id) {
                return 0;
            }
        }
        if (freeSlot >= 0) {
            task = SYS_RgstTask(func_00571D20, sizeof(EsefWork), 1);
            memset(task->state, 0, sizeof(EsefWork));
            D_00589F20[freeSlot] = task;
            work = (EsefWork *)task->state;
            work->id = id;
            work->type = -1;
            return 1;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/ESEF_ScreenEffectStop.c */
/* Stops screen effect `id` (or every running one except effect 27 when id is -1) and frees its slot. */
s32 ESEF_ScreenEffectStop(s32 id)
{
    Task **slot;
    EsefWork *work;
    s32 i;
    s32 j;

    if (id == -1) {
        for (i = 0; i < 5; i++) {
            if (D_00589F20[i] != NULL) {
                work = (EsefWork *)D_00589F20[i]->state;
                if (work->id != 27) {
                    if (work->id >= 21 && work->id <= 23) {
                        SWEF_BlurStop(1);
                    }
                    for (j = 0; j < 2; j++) {
                        MSF_Remove2D(&work->sprite[j], 1);
                    }
                    func_00571200(work);
                    SYS_DelTask(D_00589F20[i]);
                    D_00589F20[i] = NULL;
                }
            }
        }
        return 1;
    }
    slot = func_00571C58(id);
    if (slot == NULL) {
        return 0;
    }
    work = (EsefWork *)(*slot)->state;
    if (work->id == 27) {
        EVMF_SetCamera(work->camera);
    }
    if (work->id >= 21 && work->id <= 23) {
        SWEF_BlurStop(2);
    }
    for (j = 0; j < 2; j++) {
        MSF_Remove2D(&work->sprite[j], 1);
    }
    func_00571200(work);
    SYS_DelTask(*slot);
    *slot = NULL;
    return 1;
}

/* from ovl/fmap/work/port/func_00571200.c */
/* Ends the effect type of a stopping screen effect unless another running effect still uses it. */
void func_00571200(EsefWork *work)
{
    EsefWork *other;
    s32 inUse;
    s32 i;

    inUse = 0;
    for (i = 0; i < 5; i++) {
        if (D_00589F20[i] != NULL) {
            other = (EsefWork *)D_00589F20[i]->state;
            if (other->id != work->id && other->type == work->type) {
                inUse = 1;
                break;
            }
        }
    }
    if (!inUse) {
        if (work->type != 0x17 || SWEF_SwEffectState() == 5) {
            func_00571CE8(work->type);
        }
    }
}

/* from ovl/fmap/work/port/ESEF_ScreenEffectQuery.c */
/* Returns whether screen effect `id` is still running (effects 11-19 end when their sprite fades out). */
s32 ESEF_ScreenEffectQuery(s32 id)
{
    Task **slot;
    EsefWork *work;

    slot = func_00571C58(id);
    if (slot != NULL) {
        if ((u32)(id - 11) < 9) {
            work = (EsefWork *)(*slot)->state;
            if (work->sprite[0].unk2C != NULL && work->sprite[0].unk2C[3] == 0xFF) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

/* from ovl/fmap/work/port/ESEF_ScreenEffectPause.c */
/* Pauses or resumes screen effect `id` (only effects below 20 can be paused). */
s32 ESEF_ScreenEffectPause(s32 id, s32 pause)
{
    Task **slot;
    EsefWork *work;

    slot = func_00571C58(id);
    if (slot != NULL) {
        if ((u32)id < 20) {
            work = (EsefWork *)(*slot)->state;
            if (pause) {
                work->flags |= 0x8000;
            } else {
                work->flags &= 0x7FFF;
            }
            return 1;
        }
        return 0;
    }
    return 0;
}

/* from ovl/fmap/work/port/ESEF_LFilterMakeChunk.c */
/* Creates a light filter for every entry of a filter chunk (unless one is active); battle filters are also kept for the battle. */
s32 ESEF_LFilterMakeChunk(u8 *chunk)
{
    EsefLFilterData *entry;

    if (chunk == NULL) {
        return 0;
    }
    if (ESEF_LFilterQuery() != 0) {
        return 0;
    }
    entry = (EsefLFilterData *)(chunk + 4);
    if (*(f32 *)&entry->colors[3] == 0.0f) {
        return 0;
    }
    do {
        ESEF_LFilterMake(entry);
        if (entry->mode == 2) {
            SWEF_SetLFilterForBattle((SwefLFilter *)entry);
        }
    } while ((entry++)->next != 0);
    return 1;
}

/* from ovl/fmap/work/port/ESEF_LFilterMake.c */
/* Starts a light filter task in the first free slot with a copy of data; returns the slot or -1. */
s32 ESEF_LFilterMake(EsefLFilterData *data)
{
    Task *task;
    EsefLFilterWork *work;
    s32 id;

    if (data == NULL) {
        return -1;
    }
    for (id = 0; id < 7 && D_00589F38[id] != NULL; id++) {
    }
    if (id == 7) {
        return -1;
    }
    task = SYS_RgstTask(func_00572C80, sizeof(EsefLFilterWork), 1);
    memset(task->state, 0, sizeof(EsefLFilterWork));
    D_00589F38[id] = task;
    work = (EsefLFilterWork *)task->state;
    work->data = *data;
    work->prims = D_00645C40[id];
    work->index = id;
    work->mode = data->mode;
    work->unk2E = 0;
    return id;
}

/* from ovl/fmap/work/port/ESEF_LFilterRemove.c */
/* Deletes every light filter task and unlinks its draw primitives. */
void ESEF_LFilterRemove(void)
{
    EsefLFilterWork *work;
    s32 id;
    s32 count;
    s32 i;

    for (id = 0; id < 7; id++) {
        if (D_00589F38[id] != NULL) {
            work = (EsefLFilterWork *)D_00589F38[id]->state;
            count = (work->data.mode == 2) ? 1 : 32;
            for (i = 0; i < count; i++) {
                func_00574450(&work->prims[i]);
            }
            SYS_DelTask(D_00589F38[id]);
            D_00589F38[id] = NULL;
        }
    }
}

/* from ovl/fmap/work/port/ESEF_LFilterQuery.c */
/* Returns 1 when any light filter task is active. */
s32 ESEF_LFilterQuery(void)
{
    s32 id;

    for (id = 0; id < 7; id++) {
        if (D_00589F38[id] != NULL) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/fmap/work/port/ESEF_LFilterGetData.c */
/* Returns the work of light filter slot id, or NULL when the slot is free. */
EsefLFilterWork *ESEF_LFilterGetData(s32 id)
{
    if (D_00589F38[id] == NULL) {
        return NULL;
    }
    return (EsefLFilterWork *)D_00589F38[id]->state;
}

/* from ovl/fmap/work/port/ESEF_LFilterSetData.c */
/* Applies new light filter settings to filter slot id: flat (mode 0), 8-band vertical gradient (mode 1) or one quad with four corner colours. */
s32 ESEF_LFilterSetData(EsefLFilterData *data, s32 id)
{
    Task *task;
    B3d2DQuadPrim *prim;
    EsefLFilterWork *work;
    B3dRGBA quad[4];
    B3dRGBA band;
    f32 t;
    s32 row;
    s32 col;
    s32 i;
    s32 n;

    task = D_00589F38[id];
    if (task == NULL) {
        return 0;
    }
    work = (EsefLFilterWork *)task->state;
    work->data = *data;
    if (data->mode == 0) {
        for (i = 0; i < 32; i++) {
            prim = work->prims[i];
            prim->colors[0] = prim->colors[1] = data->top;
            prim->colors[2] = prim->colors[3] = data->bottom;
            if (data->blend == 0) {
                work->prims[i]->unkD = 1;
            } else if (data->blend == 1) {
                work->prims[i]->unkD = 3;
            }
        }
    } else if (data->mode == 1) {
        for (row = 0; row < 8; row++) {
            t = row * 0.125f;
            for (i = 0; i < 4; i++) {
                ((u8 *)&band)[i] = ((u8 *)&work->data.top)[i] * (1.0f - t) + ((u8 *)&work->data.bottom)[i] * t;
            }
            quad[0] = quad[1] = band;
            t = (row + 1) * 0.125f;
            for (i = 0; i < 4; i++) {
                ((u8 *)&band)[i] = ((u8 *)&work->data.top)[i] * (1.0f - t) + ((u8 *)&work->data.bottom)[i] * t;
            }
            quad[2] = quad[3] = band;
            for (col = 0; col < 4; col++) {
                n = row * 4 + col;
                for (i = 0; i < 4; i++) {
                    work->prims[n]->colors[i] = quad[i];
                }
                if (data->blend == 0) {
                    work->prims[n]->unkD = 1;
                } else if (data->blend == 1) {
                    work->prims[n]->unkD = 3;
                }
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            work->prims[0]->colors[i] = data->colors[i];
        }
        if (data->blend == 0) {
            work->prims[0]->unkD = 1;
        } else if (data->blend == 1) {
            work->prims[0]->unkD = 3;
        }
    }
    if (work->mode != data->mode) {
        work->mode = data->mode;
    }
    return 1;
}

/* from ovl/fmap/work/port/ESEF_LFilterSetDispChunk.c */
/* Shows or hides every active light filter. */
s32 ESEF_LFilterSetDispChunk(s32 show)
{
    s32 id;

    for (id = 0; id < 7; id++) {
        if (D_00589F38[id] != NULL) {
            ESEF_LFilterSetDisp(id, show);
        }
    }
    return 1;
}

/* from ovl/fmap/work/port/ESEF_LFilterSetDisp.c */
/* Shows or hides light filter slot id (bit 15 of the flags hides it); returns 0 when the slot is free. */
s32 ESEF_LFilterSetDisp(s32 id, s32 show)
{
    EsefLFilterWork *work;

    if (D_00589F38[id] == NULL) {
        return 0;
    }
    work = (EsefLFilterWork *)D_00589F38[id]->state;
    if (show) {
        work->flags &= 0x7FFF;
    } else {
        work->flags |= 0x8000;
    }
    return 1;
}

/* from ovl/fmap/work/port/ESEF_LFilterMakeForBattle.c */
/* Sets battle light filter number id (0..0x35) from the table; returns 0 for an invalid number. */
s32 ESEF_LFilterMakeForBattle(u32 id)
{
    if (id >= 0x36) {
        return 0;
    }
    func_00571BD0(&D_0058A1A0[id]);
    return 1;
}

/* from ovl/fmap/work/port/ESEF_LFilterMakeForEventBtl.c */
/* Sets event-battle light filter number id (0..3) from the table; returns 0 for an invalid number. */
s32 ESEF_LFilterMakeForEventBtl(u32 id)
{
    if (id >= 4) {
        return 0;
    }
    func_00571BD0(&D_0058A5D8[id]);
    return 1;
}

/* from ovl/fmap/work/port/func_00571BD0.c */
/* Installs a light filter definition (four corner colours and blend flag) as the battle light filter. */
void func_00571BD0(EsefLFilterDef *def)
{
    EsefLFilterSetting setting;
    s32 i;

    memset(&setting, 0, sizeof(setting));
    for (i = 0; i < 4; i++) {
        setting.colors[i] = def->colors[i];
    }
    setting.active = 1;
    setting.mode = 2;
    setting.blend = def->blend;
    setting.unk22 = 0;
    SWEF_SetLFilterForBattle((SwefLFilter *)&setting);
}

/* from ovl/fmap/work/port/func_00571C58.c */
/* Returns the slot of the running screen effect with number id, or NULL when it is not running. */
Task **func_00571C58(s32 id)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00589F20[i] != NULL && ((EsefScreenWork *)D_00589F20[i]->state)->id == id) {
            return &D_00589F20[i];
        }
    }
    return NULL;
}

/* from ovl/fmap/work/port/func_00571CA0.c */
/* Creates the screen-effect camera (number 0x17) the first time it is needed. */
void func_00571CA0(s32 camera)
{
    if (camera == 0x17) {
        if (((B3dCamera *)B3D_GetCamera(0x17))->camera == NULL) {
            B3D_CreateCamera(0x17);
            ((B3dCamera *)B3D_GetCamera(0x17))->unk20 = 3;
        }
    }
}

/* from ovl/fmap/work/port/func_00571CE8.c */
/* Deletes the screen-effect camera (number 0x17) if it exists. */
void func_00571CE8(s32 camera)
{
    if (camera == 0x17) {
        if (((B3dCamera *)B3D_GetCamera(0x17))->camera != NULL) {
            B3D_DelCamera(0x17);
        }
    }
}

/* from ovl/fmap/work/port/func_00571D20.c */
/* Screen-effect task: runs the handler of the effect number stored in its work. */
void func_00571D20(Task *task)
{
    D_0058A628[((EsefScreenWork *)task->state)->id](task);
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571D58);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571DB8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572098);

/* from ovl/fmap/work/port/func_005720F8.c */
/* Screen effect 20: captures the frame buffer into a full-screen sprite, then fades the sprite out. */
s32 func_005720F8(EsefScreenWork *work)
{
    B3dDmaPacket *dma;
    B3dDmaPacket *packet;
    B3dRwRect rect;
    s32 i;
    s32 j;
    s32 alpha;
    s32 height;
    s32 y;

    switch (work->step) {
    case 0:
        for (i = 0; i < 11; i++) {
            if (func_00571C58(i) != NULL) {
                ESEF_ScreenEffectStop(i);
            }
        }
        work->fade = D_00589F58[work->id];
        work->camera = 0x17;
        work->priority = 0x6B4;
        B3D_MakeNullTexture(0x18, 0x200, 0x1C0, 1, 1, 0x4B);
        func_00571CA0(work->camera);
        dma = (B3dDmaPacket *)B3D_GetDmaData(5);
        dma->flags |= 7;
        dma->unk4 = 3;
        dma->unk18 = D_00645FC0;
        dma->unk14 = 0x102;
        dma->callback = B3D_MakeFrameBufToTextureRasterPacketCB;
        dma->unk1C = 0x4B;
        dma->unk10 = 0;
        B3D_LinkDmaData(5);
        work->step++;
    case 1:
        if (func_00571C58(0x1B) != NULL) {
            height = 0x158;
            y = 0x34;
        } else {
            height = 0x1C0;
            y = 0;
        }
        rect.x = 0;
        rect.y = y;
        rect.w = 0x200;
        rect.h = height;
        MSF_Setup2DSprite(work->wnd, work->priority, work->camera, 0x4B, NULL, &rect, 0, y, 1, 0);
        (*(SwefSwEffectSprite **)work->wnd)->u[0] = (*(SwefSwEffectSprite **)work->wnd)->u[3] = -0.5f;
        (*(SwefSwEffectSprite **)work->wnd)->u[1] = (*(SwefSwEffectSprite **)work->wnd)->u[2] = 511.5f;
        (*(SwefSwEffectSprite **)work->wnd)->v[0] = (*(SwefSwEffectSprite **)work->wnd)->v[1] = y - 0.5f;
        (*(SwefSwEffectSprite **)work->wnd)->v[3] = (*(SwefSwEffectSprite **)work->wnd)->v[2] = (y + height - 1) + 0.5f;
        (*(SwefSwEffectSprite **)work->wnd)->unkD = 1;
        work->step++;
        break;
    case 2:
        packet = (B3dDmaPacket *)B3D_GetDmaData(5);
        packet->unk10 = 0;
        packet->callback = NULL;
        packet->flags &= ~7;
        B3D_UnLinkDmaData(5);
        work->step++;
    case 3:
        if (work->colors[0].a <= work->fade[0]) {
            ESEF_ScreenEffectStop(work->id);
        } else {
            alpha = work->colors[0].a;
            alpha -= work->fade[0];
            if (alpha < 0) {
                alpha = 0;
            }
            for (j = 0; j < 4; j++) {
                work->colors[j].a = alpha;
            }
        }
        break;
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005723C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572428);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572510);

/* from ovl/fmap/work/port/func_00572570.c */
/* Camera-shake screen effects 24, 26 and 30: jolts camera 3 by a random offset every frame (30 also blurs and ends by itself). */
s32 func_00572570(EsefScreenWork *work)
{
    B3dCamera *camera;
    B3dV3d *pos;
    B3dV3d target;
    s16 shake[3];
    f32 scale;
    s32 i;

    switch (work->step) {
    case 0:
        work->camera = 3;
        if (work->id == 30) {
            SWEF_BlurStart(1);
        }
        work->step++;
    case 1:
        camera = B3D_GetCamera(work->camera);
        if (camera->camera == NULL) {
            break;
        }
        for (i = 0; i < 3; i++) {
            shake[i] = (RND_Godo0() >> 1) % 101 - 50;
        }
        switch (work->id) {
        case 24:
            scale = 1.0f;
            break;
        case 26:
            scale = 10.0f;
            break;
        case 30:
            scale = 1.0f;
            if (work->timer % 20 < 10) {
                scale = 10.0f;
            }
            shake[1] += 30;
            break;
        }
        if (work->id == 30) {
            target.x = FMAP_glb_camera.unk30[0];
            target.y = FMAP_glb_camera.unk30[1] + shake[1] * 0.0005f * scale;
            target.z = FMAP_glb_camera.unk30[2];
            B3D_SetMatrixLookAt(camera->matrix, &target, &D_0058A718);
            if (work->timer == 10) {
                SWEF_BlurStop(2);
            }
            if (++work->timer >= 20) {
                ESEF_ScreenEffectStop(work->id);
            }
        } else {
            pos = &camera->matrix->pos;
            pos->x += shake[0] * 0.0001f * scale;
            pos->y += shake[1] * 0.0005f * scale;
            pos->z += shake[2] * 0.0001f * scale;
        }
        break;
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572818);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572878);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572980);

/* from ovl/fmap/work/port/func_005729E0.c */
/* Switch screen effects 25, 28 and 29: stops the field sounds, boots the switch effect, then ends one frame later. */
s32 func_005729E0(EsefScreenWork *work)
{
    u16 args[2];
    u16 *info;
    s32 *sound;
    s32 i;

    switch (work->step) {
    case 0:
        if (*(u8 *)0x01FFFD21 == 0) {
            sound = (s32 *)0x01FFF878;
            for (i = 0; i < 2; i++, sound++) {
                if (EvtGetHairetsu(0x66, i) == 0 && *sound >= 0) {
                    SNDDRV_StopSound(*sound);
                }
            }
        }
        SWEF_BlurRemove();
        info = CMMF_GetSwEffectInfo();
        args[0] = info[0];
        args[1] = info[1];
        if (info[0] == 0) {
            if (work->id == 28) {
                args[0] = 1;
            } else if (work->id == 29) {
                args[0] = 2;
            }
        }
        SWEF_SwEffectBoot(args);
        work->timer = 1;
        work->step++;
        break;
    case 1:
        if (--work->timer == 0) {
            ESEF_ScreenEffectStop(work->id);
        }
        break;
    }
    return 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572B10);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572B70);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572C80);

/* from ovl/fmap/work/port/func_00572CE0.c */
/* Draws a camera-facing ring of 32 2D quad segments around a 3D position (creates the quads on the first call). */
s32 func_00572CE0(BmapRingMarker *ring)
{
    B3dRGBA colors[4];
    s32 center[4];
    s32 edge[4];
    B3dV3d up;
    B3dV3d top;
    s32 offset[2];
    B3dCamera *camera;
    B3dMatrix16 *matrix;
    B3dRwFrame *frame;
    B3d2DQuadPrim **quad;
    s32 hidden;
    s32 radius;
    s32 i;
    f32 angle;
    f32 scale;
    f32 step;

    switch (ring->step) {
    case 0:
        colors[0] = colors[1] = ring->innerColor;
        colors[2] = colors[3] = ring->outerColor;
        for (i = 0; i < 32; i++) {
            func_005742B0(&ring->quads[i], (ring->index << 5) + i + 0x5E5, 3, 1, 1, colors, 0, 0, 0);
            if (ring->alphaMode == 1) {
                ring->quads[i]->unkD = 3;
            }
        }
        ring->step++;
    case 1:
        if (ring->radius != 0.0f) {
            hidden = 0;
            if (func_00574120(&ring->pos, center) == 0) {
                hidden = 1;
            }
            camera = B3D_GetCamera(3);
            if (camera != NULL && camera->camera != NULL) {
                /* project the ring's top point: offset by the radius along the camera-facing up axis */
                up.x = 0.0f;
                up.y = ring->radius;
                up.z = 0.0f;
                matrix = RwMatrixCreate();
                frame = (B3dRwFrame *)camera->camera->parent;
                /* the do/while (0) blocks are RenderWare's vector macros (RwV3dNegate, RwV3dCrossProduct) */
                do {
                    matrix->m.at.x = -RwFrameGetLTM(frame)->m.at.x;
                    matrix->m.at.y = -RwFrameGetLTM(frame)->m.at.y;
                    matrix->m.at.z = -RwFrameGetLTM(frame)->m.at.z;
                } while (0);
                do {
                    matrix->m.right.x = matrix->m.up.y * matrix->m.at.z - matrix->m.up.z * matrix->m.at.y;
                    matrix->m.right.y = matrix->m.up.z * matrix->m.at.x - matrix->m.up.x * matrix->m.at.z;
                    matrix->m.right.z = matrix->m.up.x * matrix->m.at.y - matrix->m.up.y * matrix->m.at.x;
                } while (0);
                RwV3dNormalize(&matrix->m.right, &matrix->m.right);
                do {
                    matrix->m.up.x = matrix->m.at.y * matrix->m.right.z - matrix->m.at.z * matrix->m.right.y;
                    matrix->m.up.y = matrix->m.at.z * matrix->m.right.x - matrix->m.at.x * matrix->m.right.z;
                    matrix->m.up.z = matrix->m.at.x * matrix->m.right.y - matrix->m.at.y * matrix->m.right.x;
                } while (0);
                RwV3dNormalize(&matrix->m.up, &matrix->m.up);
                step = 0.1963495f; /* pi / 16 */
                RwMatrixOrthoNormalize(&matrix->m, &matrix->m);
                RwV3dTransformVector(&top, &up, &matrix->m);
                top.x += ring->pos.x;
                top.y += ring->pos.y;
                top.z += ring->pos.z;
                RwMatrixDestroy(matrix);
                if (func_00574120(&top, edge) == 0) {
                    hidden = 1;
                }
                radius = edge[1] - center[1];
                if (radius <= -1) {
                    radius = center[1] - edge[1];
                }
                if (hidden == 0 && (ring->flags & 0x8000)) {
                    hidden = 1;
                }
                for (i = 0; i < 32; i++) {
                    quad = &ring->quads[i];
                    if (hidden != 0) {
                        (*quad)->unk8 &= ~1;
                        continue;
                    }
                    angle = step * (f32)i;
                    scale = (f32)radius;
                    (*quad)->unk8 |= 1;
                    offset[0] = sinf(angle) * scale;
                    offset[1] = cosf(angle) * scale;
                    (*quad)->x[0] = (*quad)->x[1] = (f32)center[0];
                    (*quad)->y[0] = (*quad)->y[1] = (f32)center[1];
                    (*quad)->x[3] = (f32)(center[0] + offset[0]);
                    (*quad)->y[3] = (f32)(center[1] + offset[1]);
                    /* share the edge point with the previous segment; the last one closes the ring */
                    if (i != 0) {
                        quad[-1]->x[2] = (*quad)->x[3];
                        quad[-1]->y[2] = (*quad)->y[3];
                    }
                    if (i == 31) {
                        (*quad)->x[2] = ring->quads[0]->x[3];
                        (*quad)->y[2] = ring->quads[0]->y[3];
                    }
                    func_00573188(ring, i, center, offset);
                }
            }
        }
        break;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_00573188.c */
/* When the ring centre is far off-screen, pulls the centre corners of segment seg-1 (and of the last
   segment) onto the screen edge along the segment's two edges, then updates the segments' corners. */
void func_00573188(BmapRingMarker *ring, s32 seg, s32 *center, s32 *offset)
{
    B3d2DQuadPrim **quad = &ring->quads[seg];
    s32 x;
    s32 y;
    s32 absX;
    s32 absY;
    f32 edge;
    f32 cut3;

    if (seg == 0) {
        return;
    }
    x = center[0];
    y = center[1];
    absX = (x < 0) ? -x : x;
    absY = (y < 0) ? -y : y;
    if (absX >= absY) {
        /* off the left/right side: clip against a vertical screen edge */
        if (center[0] < -512 || center[0] > 1024) {
            f32 cut2;

            if (center[0] > 1024) {
                edge = 1024.0f;
                if (quad[-1]->x[2] > 1024.0f) {
                    edge = quad[-1]->x[2];
                }
                if (quad[-1]->x[3] > 1024.0f) {
                    edge = quad[-1]->x[3];
                }
            } else {
                edge = -512.0f;
                if (quad[-1]->x[2] < -512.0f) {
                    edge = quad[-1]->x[2];
                }
                if (quad[-1]->x[3] < -512.0f) {
                    edge = quad[-1]->x[3];
                }
            }
            /* offset is still the direction of corner 2 of segment seg-1 */
            cut2 = (edge - center[0]) * offset[1] / offset[0] + center[1];
            offset[0] = quad[-1]->x[3] - center[0];
            offset[1] = quad[-1]->y[3] - center[1];
            cut3 = (edge - center[0]) * offset[1] / offset[0] + center[1];
            quad[-1]->x[0] = edge;
            quad[-1]->y[0] = cut3;
            quad[-1]->x[1] = edge;
            quad[-1]->y[1] = cut2;
            if (seg == 31) {
                offset[0] = quad[0]->x[2] - center[0];
                offset[1] = quad[0]->y[2] - center[1];
                cut2 = (edge - center[0]) * offset[1] / offset[0] + center[1];
                offset[0] = quad[0]->x[3] - center[0];
                offset[1] = quad[0]->y[3] - center[1];
                cut3 = (edge - center[0]) * offset[1] / offset[0] + center[1];
                quad[0]->x[0] = edge;
                quad[0]->y[0] = cut3;
                quad[0]->x[1] = edge;
                quad[0]->y[1] = cut2;
            }
        }
    } else {
        /* off the top/bottom: clip against a horizontal screen edge */
        if (center[1] < -448 || center[1] > 896) {
            f32 cut2;

            if (center[1] > 896) {
                edge = 896.0f;
                if (quad[-1]->y[2] > 896.0f) {
                    edge = quad[-1]->y[2];
                }
                if (quad[-1]->y[3] > 896.0f) {
                    edge = quad[-1]->y[3];
                }
            } else {
                edge = -448.0f;
                if (quad[-1]->y[2] < -448.0f) {
                    edge = quad[-1]->y[2];
                }
                if (quad[-1]->y[3] < -448.0f) {
                    edge = quad[-1]->y[3];
                }
            }
            cut2 = (edge - center[1]) * offset[0] / offset[1] + center[0];
            offset[0] = quad[-1]->x[3] - center[0];
            offset[1] = quad[-1]->y[3] - center[1];
            cut3 = (edge - center[1]) * offset[0] / offset[1] + center[0];
            quad[-1]->y[0] = edge;
            quad[-1]->x[0] = cut3;
            quad[-1]->y[1] = edge;
            quad[-1]->x[1] = cut2;
            if (seg == 31) {
                offset[0] = ring->quads[0]->x[3] - center[0];
                offset[1] = ring->quads[0]->y[3] - center[1];
                cut2 = (edge - center[1]) * offset[0] / offset[1] + center[0];
                offset[0] = quad[0]->x[3] - center[0];
                offset[1] = quad[0]->y[3] - center[1];
                cut3 = (edge - center[1]) * offset[0] / offset[1] + center[0];
                quad[0]->y[0] = edge;
                quad[0]->x[0] = cut3;
                quad[0]->y[1] = edge;
                quad[0]->x[1] = cut2;
            }
        }
    }
    func_00573F10(ring, seg - 1, center, 2);
    func_00573F10(ring, seg - 1, center, 3);
    if (seg == 31) {
        func_00573F10(ring, 31, center, 2);
        func_00573F10(ring, 31, center, 3);
    }
}

/* from ovl/fmap/work/port/func_00573740.c */
/* Draws a camera-facing, rotated panel of 8x4 2D quads with a vertical top-to-bottom color gradient (creates the quads on the first call). */
s32 func_00573740(BmapGradientPanel *panel)
{
    B3dRGBA colors[4];
    B3dRGBA mix;
    s32 center[4];
    s32 side[4];
    s32 bottom[4];
    B3dV3d offset;
    B3dV3d point;
    B3dCamera *camera;
    B3dMatrix16 *matrix;
    B3dRwFrame *frame;
    B3d2DQuadPrim **quad;
    s32 hidden;
    s32 row;
    s32 col;
    s32 c;
    s32 dist;
    f32 t;
    f32 cellW;
    f32 cellH;
    f32 angle;
    f32 cosA;
    f32 sinA;
    f32 u;
    f32 v;
    f32 dx;
    f32 dy;

    switch (panel->step) {
    case 0:
        for (row = 0; row < 8; row++) {
            t = (f32)row * 0.125f;
            for (c = 0; c < 4; c++) {
                ((u8 *)&mix)[c] = ((u8 *)&panel->topColor)[c] * (1.0f - t) + ((u8 *)&panel->bottomColor)[c] * t;
            }
            colors[0] = colors[1] = mix;
            t = (f32)(row + 1) * 0.125f;
            for (c = 0; c < 4; c++) {
                ((u8 *)&mix)[c] = ((u8 *)&panel->topColor)[c] * (1.0f - t) + ((u8 *)&panel->bottomColor)[c] * t;
            }
            colors[2] = colors[3] = mix;
            for (col = 0; col < 4; col++) {
                func_005742B0(&panel->quads[row * 4 + col], (panel->index << 5) + (row * 4 + col) + 0x5E5, 3, 16, 16, colors, 0, 0, 0);
                if (panel->alphaMode == 1) {
                    panel->quads[row * 4 + col]->unkD = 3;
                }
            }
        }
        panel->step++;
    case 1:
        if (panel->width == 0.0f) {
            break;
        }
        hidden = 0;
        if (func_00574120(&panel->pos, center) == 0) {
            hidden = 1;
        }
        camera = B3D_GetCamera(3);
        if (camera == NULL || camera->camera == NULL) {
            break;
        }
        matrix = RwMatrixCreate();
        frame = (B3dRwFrame *)camera->camera->parent;
        do {
            matrix->m.at.x = -RwFrameGetLTM(frame)->m.at.x;
            matrix->m.at.y = -RwFrameGetLTM(frame)->m.at.y;
            matrix->m.at.z = -RwFrameGetLTM(frame)->m.at.z;
        } while (0);
        do {
            matrix->m.right.x = matrix->m.up.y * matrix->m.at.z - matrix->m.up.z * matrix->m.at.y;
            matrix->m.right.y = matrix->m.up.z * matrix->m.at.x - matrix->m.up.x * matrix->m.at.z;
            matrix->m.right.z = matrix->m.up.x * matrix->m.at.y - matrix->m.up.y * matrix->m.at.x;
        } while (0);
        RwV3dNormalize(&matrix->m.right, &matrix->m.right);
        do {
            matrix->m.up.x = matrix->m.at.y * matrix->m.right.z - matrix->m.at.z * matrix->m.right.y;
            matrix->m.up.y = matrix->m.at.z * matrix->m.right.x - matrix->m.at.x * matrix->m.right.z;
            matrix->m.up.z = matrix->m.at.x * matrix->m.right.y - matrix->m.at.y * matrix->m.right.x;
        } while (0);
        RwV3dNormalize(&matrix->m.up, &matrix->m.up);
        RwMatrixOrthoNormalize(&matrix->m, &matrix->m);

        offset.z = 0.0f;
        offset.x = panel->width;
        offset.y = 0.0f;
        RwV3dTransformVector(&point, &offset, matrix);
        point.x += panel->pos.x;
        point.y += panel->pos.y;
        point.z += panel->pos.z;
        if (func_00574120(&point, side) == 0) {
            hidden = 1;
        }
        offset.z = 0.0f;
        offset.x = 0.0f;
        offset.y = -panel->height;
        RwV3dTransformVector(&point, &offset, matrix);
        point.x += panel->pos.x;
        point.y += panel->pos.y;
        point.z += panel->pos.z;
        if (func_00574120(&point, bottom) == 0) {
            hidden = 1;
        }
        RwMatrixDestroy(matrix);

        dist = side[0] - center[0];
        if (dist >= 0) {
            cellW = (f32)dist * 0.25f;
        } else {
            cellW = (f32)(center[0] - side[0]) * 0.25f;
        }
        dist = bottom[1] - center[1];
        if (dist >= 0) {
            cellH = (f32)dist * 0.125f;
        } else {
            cellH = (f32)(center[1] - bottom[1]) * 0.125f;
        }
        if (cellW > 1024.0f) {
            cellW = 1024.0f;
        }
        angle = panel->angle;
        cosA = cosf(angle);
        sinA = sinf(angle);
        if (hidden == 0 && (panel->flags & 0x8000)) {
            hidden = 1;
        }
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 4; col++) {
                quad = &panel->quads[row * 4 + col];
                if (hidden != 0) {
                    (*quad)->unk8 &= ~1;
                    continue;
                }
                u = (f32)(col - 1) * cellW;
                v = (f32)(row + 1) * cellH;
                (*quad)->unk8 |= 1;
                dx = u * cosA + v * sinA;
                dy = u * -sinA + v * cosA;
                (*quad)->x[2] = (f32)center[0] + dx;
                (*quad)->y[2] = (f32)center[1] + dy;
                if (row == 0) {
                    v = cellH * (f32)row;
                    dx = u * cosA + v * sinA;
                    dy = u * -sinA + v * cosA;
                    (*quad)->x[1] = (f32)center[0] + dx;
                    (*quad)->y[1] = (f32)center[1] + dy;
                } else {
                    (*quad)->x[1] = quad[-4]->x[2];
                    (*quad)->y[1] = quad[-4]->y[2];
                }
                if (col == 0) {
                    u = cellW * -2.0f;
                    v = (f32)(row + 1) * cellH;
                    dx = u * cosA + v * sinA;
                    dy = u * -sinA + v * cosA;
                    (*quad)->x[3] = (f32)center[0] + dx;
                    (*quad)->y[3] = (f32)center[1] + dy;
                } else {
                    (*quad)->x[3] = quad[-1]->x[2];
                    (*quad)->y[3] = quad[-1]->y[2];
                }
                if (col == 0) {
                    u = cellW * -2.0f;
                    v = (f32)row * cellH;
                    dx = u * cosA + v * sinA;
                    dy = u * -sinA + v * cosA;
                    (*quad)->x[0] = (f32)center[0] + dx;
                    (*quad)->y[0] = (f32)center[1] + dy;
                } else {
                    (*quad)->x[0] = quad[-1]->x[1];
                    (*quad)->y[0] = quad[-1]->y[1];
                }
            }
        }
        break;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_00573F10.c */
/* Sets the color of a light filter quad's edge vertex from top to bottom color by its distance ratio to a point. */
void func_00573F10(EsefLFilterWork *work, s32 index, s32 *point, s32 corner)
{
    B3d2DQuadPrim **prim;
    f32 full;
    f32 part;
    f32 ratio;
    f32 top;
    f32 bottom;
    f32 value;
    f32 dx;
    f32 dy;
    s32 other;
    s32 i;

    prim = &work->prims[index];
    other = corner == 2;
    dx = (f32)point[0] - (*prim)->x[corner];
    dy = (f32)point[1] - (*prim)->y[corner];
    full = sqrtf(dx * dx + dy * dy);
    dx = (f32)point[0] - (*prim)->x[other];
    dy = (f32)point[1] - (*prim)->y[other];
    part = sqrtf(dx * dx + dy * dy);
    if (part == 0.0f || full == 0.0f) {
        (*prim)->colors[other] = work->data.top;
        return;
    }
    ratio = part / full;
    for (i = 0; i < 4; i++) {
        top = ((u8 *)&work->data.top)[i];
        bottom = ((u8 *)&work->data.bottom)[i];
        value = top * (1.0 - ratio) + bottom * ratio;
        ((u8 *)&(*prim)->colors[other])[i] = value;
    }
}

/* from ovl/fmap/work/port/func_00574120.c */
/* Projects a world position to 512x448 screen coordinates with camera 3; returns 0 if it is behind the camera. */
s32 func_00574120(B3dV3d *pos, s32 *screen)
{
    B3dV3d view;
    B3dCamera *camera;
    s32 visible;

    camera = B3D_GetCamera(3);
    if (camera == NULL || camera->camera == NULL) {
        screen[1] = 0;
        screen[0] = 0;
        return 0;
    }
    /* the RwCamera's view matrix */
    RwV3dTransformPoint(&view, pos, (B3dMatrix *)((u8 *)camera->camera + 0x20));
    screen[0] = view.x / view.z * 512.0f;
    screen[1] = view.y / view.z * 448.0f;
    visible = 1;
    if (view.z < 0.0f) {
        visible = 0;
    }
    return visible;
}

/* from ovl/fmap/work/port/func_005741D8.c */
/* Light filter step: creates the full-screen quad on the first call, then shows or hides it by the work's flags. */
s32 func_005741D8(EsefLFilterWork *work)
{
    switch (work->unk2E) {
    case 0:
        func_005742B0(work->prims, (work->index << 5) + 0x5E5, 3, 0x200, 0x1C0, work->data.colors, 0, 0, 1);
        if (work->data.blend == 1) {
            work->prims[0]->unkD = 3;
        }
        work->unk2E++;
    case 1:
        if (work->flags & 0x8000) {
            work->prims[0]->unk8 &= ~1;
        } else {
            work->prims[0]->unk8 |= 1;
        }
        break;
    }
    return 1;
}

/* from ovl/fmap/work/port/func_005742B0.c */
/* Sets up and links a textured w x h 2D quad (prim id) at (x, y) with four vertex colors; stores it in *out. */
s32 func_005742B0(B3d2DQuadPrim **out, s32 id, s32 mode, u16 w, u16 h, B3dRGBA *colors, s16 x, s16 y, u8 blend)
{
    BmapTexQuadPrim *prim;
    s32 i;

    prim = (BmapTexQuadPrim *)B3D_Get2DDrawPrim(id);
    if (prim == NULL) {
        return 0;
    }
    prim->unk8 = 0x488D;
    prim->unkD = 1;
    prim->unkC = mode;
    prim->unkF = 3;
    prim->unk98 = -1;
    for (i = 0; i < 4; i++) {
        prim->colors[i] = colors[i];
    }
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = w;
    prim->v[0] = prim->v[1] = 0;
    prim->v[3] = prim->v[2] = h;
    prim->unkE = blend;
    prim->x[0] = prim->x[3] = x;
    prim->x[1] = prim->x[2] = x + w;
    prim->y[0] = prim->y[1] = y;
    prim->y[3] = prim->y[2] = y + h;
    prim->q[0] = prim->q[1] = prim->q[2] = prim->q[3] = 65535.0f;
    B3D_Link2DDrawPrim(id);
    *out = (B3d2DQuadPrim *)prim;
    return 1;
}

/* from ovl/fmap/work/port/func_00574450.c */
/* Unlinks the 2D quad *prim (if any); returns 1 when it was unlinked. */
s32 func_00574450(B3d2DQuadPrim **prim)
{
    if (*prim == NULL) {
        return 0;
    }
    return B3D_UnLink2DDrawPrim(((BmapTexQuadPrim *)*prim)->id) == 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __do_global_dtors);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __do_global_ctors);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __main);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __pack_d);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __unpack_d);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00574778);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", dpadd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", dpsub);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", dpmul);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", dpdiv);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __fpcmp_parts_d);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", dpcmp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", litodp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", dptoli);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", dptoul);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __negdf2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __make_dp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", dptofp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __pack_f);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __unpack_f);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00575440);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", fpadd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", fpsub);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", fpmul);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", fpdiv);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __fpcmp_parts_f);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", fpcmp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sitofp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", fptosi);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", fptoui);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __negsf2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __make_fp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", fptodp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", __muldi3);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ApplyMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0MulMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0OuterProduct);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0InnerProduct);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0Normalize);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0TransposeMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0InversMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0DivVector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0DivVectorXYZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0InterVector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0AddVector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0SubVector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0MulVector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ScaleVector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0TransMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0CopyVector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0CopyMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0FTOI4Vector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0FTOI0Vector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ITOF4Vector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ITOF0Vector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0UnitMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00576860);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0RotMatrixZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0RotMatrixX);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0RotMatrixY);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0RotMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ClampVector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0CameraMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0NormalLightMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0LightColorMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ViewScreenMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0DropShadowMatrix);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0RotTransPersN);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0RotTransPers);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0CopyVectorXYZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0InterVectorXYZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ScaleVectorXYZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ClipScreen);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ClipScreen3);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVu0ClipAll);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceVpu0Reset);
