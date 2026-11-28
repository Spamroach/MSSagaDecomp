#include "common.h"
#include "bmap_decls.h"

/* from ovl/bmap/work/port/CHARFACE_LoadStart.c */
/* Starts (or restarts) loading of the character face textures: registers the loader task, cancels a pending read and resets the work. */
void CHARFACE_LoadStart(void)
{
    CharFaceWork *work;

    if (D_00586600 != NULL) {
        work = (CharFaceWork *)D_00586600->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
    } else {
        D_00586600 = SYS_RgstTask(func_00516C20, sizeof(CharFaceWork), 0xFF);
    }
    CHARFACE_DelTexture();
    work = (CharFaceWork *)D_00586600->state;
    work->unk4 = 0;
    work->state = 0;
    work->unk8 = -1;
    work->readId = -1;
}

/* from ovl/bmap/work/port/CHARFACE_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 CHARFACE_IsEndLoad(void)
{
    return D_00586600 == 0;
}

/* from ovl/bmap/work/port/func_00516C20.c */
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
            D_00586600 = NULL;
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
            win_texHList[work->unk4 - 1] = B3D_SetImageTexture(func_69F730(file, 0), 1, 0, -1, win_texHTop + (work->unk4 - 1));
            win_texHList[work->unk4 + 5] = B3D_SetImageTexture(func_69F730(file, 1), 1, 0, -1, win_texHTop + 5 + work->unk4);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            if (work->unk4 == 6) {
                SYS_DelTask(task);
                D_00586600 = NULL;
            } else {
                work->state = 0;
            }
        }
        break;
    }
}

/* from ovl/bmap/work/port/CHARFACE_DelTexture.c */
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00516F50);

/* from ovl/bmap/work/n000/func_00517538.c */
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

/* from ovl/bmap/work/n000/func_00517688.c */
/* Updates all four MS model slots and deletes the model task once every slot is free. */
void func_00517688(void)
{
    MsModelSlot *slots;
    s16 i;

    if (D_00586610 == NULL) {
        return;
    }
    slots = (MsModelSlot *)D_00586610->state;
    for (i = 0; i < 4; i++) {
        func_00516F50(&slots[i]);
    }
    for (i = 0; i < 4; i++) {
        if (slots[i].state != -1) {
            return;
        }
    }
    SYS_DelTask(D_00586610);
    D_00586610 = NULL;
}

/* from ovl/bmap/work/n000/CALL_Test.c */
/* Test entry: sets up the MS model cameras and lights. */
void CALL_Test(s16 count, s16 texture, f32 aspect)
{
    initMsModel(count, texture, aspect);
}

/* from ovl/bmap/work/recovered/initMsModel.c */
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

    D_00586614 = count;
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
        camera->world = B3D_MakeSceneSpace(&D_00586720, &D_00586730, i + 2);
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
        def = D_00586620;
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

/* from ovl/bmap/work/n000/cameraMsModel.c */
/* Returns the camera handle of an MS model view (the index itself). */
s16 cameraMsModel(s16 index)
{
    return index;
}

/* from ovl/bmap/work/n001/endMsModel.c */
/* Deletes the scenes, cameras and lights of the MS model views and releases every model slot. */
void endMsModel(void)
{
    s16 i;
    s16 j;
    MsModelSlot *slots;

    for (i = 0; i < D_00586614; i++) {
        B3D_DelScene(((B3dCamera *)B3D_GetCamera(i + 0x11))->unk11);
        B3D_DelCamera(i + 0x11);
        for (j = 0; j < 4; j++) {
            B3D_DelLight(i * 4 + 2 + j);
        }
    }
    if (D_00586610 != NULL) {
        slots = (MsModelSlot *)D_00586610->state;
        for (i = 0; i < 3; i++) {
            func_00517538(&slots[i]);
        }
    }
}

/* from ovl/bmap/work/n001/openMsModel2.c */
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
    if (D_00586610 == NULL) {
        D_00586610 = SYS_RgstTask((void (*)(Task *))func_00517688, 0xC0, 0x18);
        if (D_00586610 == NULL) {
            return -1;
        }
        slots = (MsModelSlot *)D_00586610->state;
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
        slots = (MsModelSlot *)D_00586610->state;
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

/* from ovl/bmap/work/n001/openMsModel.c */
/* Opens an MS model slot in the scene of the given camera with the default setting. */
s32 openMsModel(s16 id, s16 msNo, s16 camera)
{
    return openMsModel2(id, msNo, ((B3dCamera *)B3D_GetCamera(camera))->unk11, 0x27);
}

/* from ovl/bmap/work/n001/waitMsModel.c */
/* Returns 1 when the MS model of a slot has finished loading (state 0x1E or 0x1F). */
s32 waitMsModel(s16 id)
{
    MsModelSlot *slot;

    if (D_00586610 == NULL) {
        return 0;
    }
    slot = &((MsModelSlot *)D_00586610->state)[id];
    if (slot->state == 0x1E) {
        return 1;
    }
    return slot->state == 0x1F;
}

/* from ovl/bmap/work/n001/cutMsModel.c */
/* Stops the animation of a slot's MS model and marks the slot idle; returns the model handle. */
s32 cutMsModel(s16 id)
{
    MsModelSlot *slot;
    B3dModelParam *model;

    if (D_00586610 == NULL) {
        return -1;
    }
    slot = &((MsModelSlot *)D_00586610->state)[id];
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

/* from ovl/bmap/work/n001/closeMsModel.c */
/* Releases the MS model of a slot; returns the slot or -1 when the task is not running. */
s32 closeMsModel(s16 id)
{
    s32 ret;

    if (D_00586610 != NULL) {
        func_00517538(&((MsModelSlot *)D_00586610->state)[id]);
        ret = id;
    } else {
        ret = -1;
    }
    return ret;
}

/* from ovl/bmap/work/n001/setMsModel.c */
/* Sets the position and/or rotation of a slot's MS model. */
s32 setMsModel(s16 id, B3dV3d *pos, B3dV3d *rot)
{
    MsModelSlot *slots;

    if (D_00586610 == NULL) {
        return -1;
    }
    slots = (MsModelSlot *)D_00586610->state;
    if (pos != NULL) {
        slots[id].pos = *pos;
    }
    if (rot != NULL) {
        slots[id].rot = *rot;
    }
    return id;
}

/* from ovl/bmap/work/n001/sceneMsModel.c */
/* Moves a slot's MS model to the scene of the given camera. */
s32 sceneMsModel(s16 id, s16 camera)
{
    MsModelSlot *slots;
    B3dCamera *cam;
    s32 ret;

    if (D_00586610 != NULL) {
        slots = (MsModelSlot *)D_00586610->state;
        cam = (B3dCamera *)B3D_GetCamera(camera);
        slots += id;
        slots->scene = cam->unk11;
        ret = id;
    } else {
        ret = -1;
    }
    return ret;
}

/* from ovl/bmap/work/port/CE_CmpData.c */
/* Packs the structure described by def from data into the bit stream; returns the number of bits written. */
s32 CE_CmpData(s32 *def, u8 *data, u8 *bits)
{
    D_005A6200.dataOfs = 0;
    D_005A6200.defIdx = 0;
    D_005A6200.bitPos = 0;
    func_00518098(def, data, bits);
    return D_005A6200.bitPos;
}

/* from ovl/bmap/work/port/CE_ExtData.c */
/* Unpacks the bit stream into the structure described by def. */
void CE_ExtData(s32 *def, u8 *bits, u8 *data)
{
    D_005A6200.dataOfs = 0;
    D_005A6200.defIdx = 0;
    D_005A6200.bitPos = 0;
    func_00518550(def, data, bits);
}

/* from ovl/bmap/work/port/func_00518098.c */
/* Packs every member of the structure described by def into the bit stream (nested structures one level deep). */
s32 func_00518098(s32 *def, u8 *data, u8 *bits)
{
    u32 type;
    s32 count;
    u32 size;
    s32 bitCount;
    s32 baseOfs;
    s32 next;
    u32 value;
    s32 i;
    s32 j;
    u8 *src;

    while ((D_005A6200.dataOfs = def[D_005A6200.defIdx]) != -1) {
        type = def[D_005A6200.defIdx + 1];
        if (func_00518AA0(type) == 0) {
            count = func_00518AA8(type, 0);
            size = func_00518AC8(type, 0);
            bitCount = func_00518AE8(type);
            for (i = 0; i < count; i++) {
                src = data + D_005A6200.dataOfs;
                switch (size) {
                case 1:
                    value = func_00518B08(*src, bitCount);
                    break;
                case 2:
                    value = func_00518B28(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_00518B48(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_00518B60(bits, D_005A6200.bitPos, (value >> (bitCount - j)) & 1);
                    D_005A6200.bitPos++;
                }
                D_005A6200.dataOfs += size;
            }
            D_005A6200.defIdx += 2;
        } else {
            baseOfs = def[D_005A6200.defIdx];
            count = func_00518AA8(type, 1);
            size = func_00518AC8(type, 1);
            D_005A6200.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_005A6200.dataOfs = def[D_005A6200.defIdx];
                next = func_00518368(def, data + baseOfs + D_005A6200.dataOfs + i * size, bits, &D_005A6200);
            }
            D_005A6200.defIdx = next + 2;
        }
    }
}

/* from ovl/bmap/work/port/func_00518368.c */
/* Packs the plain members of one nested structure element; returns the definition index after them. */
s32 func_00518368(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx;
    u32 type;
    s32 count;
    u32 size;
    s32 bitCount;
    u32 value;
    s32 i;
    s32 j;
    u8 *src;

    idx = work->defIdx;
    while ((work->dataOfs = def[idx]) != -1) {
        type = def[idx + 1];
        if (func_00518AA0(type) == 0) {
            count = func_00518AA8(type, 0);
            size = func_00518AC8(type, 0);
            bitCount = func_00518AE8(type);
            for (i = 0; i < count; i++) {
                src = data + work->dataOfs;
                switch (size) {
                case 1:
                    value = func_00518B08(*src, bitCount);
                    break;
                case 2:
                    value = func_00518B28(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_00518B48(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_00518B60(bits, work->bitPos, (value >> (bitCount - j)) & 1);
                    work->bitPos++;
                }
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}

/* from ovl/bmap/work/port/func_00518550.c */
/* Unpacks every member of the structure described by def from the bit stream (nested structures one level deep). */
s32 func_00518550(s32 *def, u8 *data, u8 *bits)
{
    u32 type;
    s32 count;
    u32 size;
    u16 bitCount;
    s32 baseOfs;
    s32 next;
    s32 value;
    s32 i;
    u8 *dst;

    while ((D_005A6200.dataOfs = def[D_005A6200.defIdx]) != -1) {
        type = def[D_005A6200.defIdx + 1];
        if (func_00518AA0(type) == 0) {
            count = func_00518AA8(type, 0);
            size = func_00518AC8(type, 0);
            bitCount = func_00518AE8(type);
            for (i = 0; i < count; i++) {
                value = func_00518C10(bits, D_005A6200.bitPos, type);
                value = func_00518CB0(func_00518AF8(type), value, bitCount);
                dst = data + D_005A6200.dataOfs;
                switch (size) {
                case 1:
                    *dst = value;
                    break;
                case 2:
                    *(u16 *)dst = value;
                    break;
                case 4:
                    *(u32 *)dst = value;
                    break;
                }
                D_005A6200.bitPos += bitCount;
                D_005A6200.dataOfs += size;
            }
            D_005A6200.defIdx += 2;
        } else {
            baseOfs = def[D_005A6200.defIdx];
            count = func_00518AA8(type, 1);
            size = func_00518AC8(type, 1);
            D_005A6200.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_005A6200.dataOfs = def[D_005A6200.defIdx];
                next = func_005187B0(def, data + baseOfs + D_005A6200.dataOfs + i * size, bits, &D_005A6200);
            }
            D_005A6200.defIdx = next + 2;
        }
    }
}

/* from ovl/bmap/work/port/func_005187B0.c */
/* Unpacks the plain members of one nested structure element; returns the definition index after them. */
s32 func_005187B0(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx = work->defIdx;

    while ((work->dataOfs = def[idx]) != -1) {
        u32 type = def[idx + 1];

        if (func_00518AA0(type) == 0) {
            s32 count = func_00518AA8(type, 0);
            u32 size = func_00518AC8(type, 0);
            u16 bitCount = func_00518AE8(type);
            s32 i;

            for (i = 0; i < count; i++) {
                s32 value = func_00518C10(bits, work->bitPos, type);
                u8 *dst;

                value = func_00518CB0(func_00518AF8(type), value, bitCount);
                dst = data + work->dataOfs;
                switch (size) {
                case 1:
                    *dst = value;
                    break;
                case 2:
                    *(u16 *)dst = value;
                    break;
                case 4:
                    *(u32 *)dst = value;
                    break;
                }
                work->bitPos += bitCount;
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}

/* from ovl/bmap/work/port/func_00518940.c */
/* Unpacks one plain member (all its elements) from the bit stream into the output record. */
void func_00518940(u8 *data, u8 *bits, u32 type, CeWork *work)
{
    s32 i;
    s32 value;
    u8 *dst;

    for (i = 0; i < func_00518AA8(type, 0); i++) {
        value = func_00518C10(bits, work->bitPos, type);
        value = func_00518CB0(func_00518AF8(type), value, func_00518AE8(type));
        dst = data + work->dataOfs;
        switch (func_00518AC8(type, 0)) {
        case 1:
            *dst = value;
            break;
        case 2:
            *(u16 *)dst = value;
            break;
        case 4:
            *(u32 *)dst = value;
            break;
        }
        work->bitPos += func_00518AE8(type);
        work->dataOfs += func_00518AC8(type, 0);
    }
}

/* from ovl/bmap/work/port/func_00518AA0.c */
/* Returns 1 when the value is negative (sign bit set). */
s32 func_00518AA0(s32 value)
{
    if (value < 0) {
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/port/func_00518AA8.c */
/* Element count of a packed field descriptor (10-bit count, or 15-bit when wide is set). */
s32 func_00518AA8(u32 desc, u8 wide)
{
    s32 count;

    if (wide == 0) {
        count = (desc >> 16) & 0x3FF;
    } else {
        count = (desc >> 16) & 0x7FFF;
    }
    return count + 1;
}

/* from ovl/bmap/work/port/func_00518AC8.c */
/* Element size in bytes of a packed field descriptor (or its raw low 16 bits when wide is set). */
u32 func_00518AC8(u32 desc, u8 wide)
{
    if (wide != 0) {
        return desc & 0xFFFF;
    }
    return ((desc & 0xC00) >> 10) + 1;
}

/* from ovl/bmap/work/port/func_00518AE8.c */
/* Number of bits each element of a packed field descriptor occupies in the bit stream. */
u16 func_00518AE8(u32 desc)
{
    return ((desc >> 26) & 0x1F) + 1;
}

/* from ovl/bmap/work/port/func_00518AF8.c */
/* Element type (sign-extension mode) of a packed field descriptor. */
u16 func_00518AF8(u32 desc)
{
    return (desc & 0x3000) >> 12;
}

/* from ovl/bmap/work/port/func_00518B08.c */
/* Sign-extends the low "bits" bits of a byte within 8 bits. */
u8 func_00518B08(u8 value, s32 bits)
{
    s32 shift = 8 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/bmap/work/port/func_00518B28.c */
/* Sign-extends the low "bits" bits of a halfword within 16 bits. */
u16 func_00518B28(u16 value, s32 bits)
{
    s32 shift = 16 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/bmap/work/port/func_00518B48.c */
/* Keeps only the low "bits" bits of a word. */
u32 func_00518B48(u32 value, s32 bits)
{
    s32 shift = 32 - bits;

    return (value << shift) >> shift;
}

/* from ovl/bmap/work/port/func_00518B60.c */
/* Clears (0) or sets (1) one bit of an MSB-first bit stream. */
void func_00518B60(u8 *buf, s32 bitPos, s32 value)
{
    s32 bit;
    s32 byteIdx;

    bit = bitPos / 8;
    byteIdx = bit;
    bit = bitPos - byteIdx * 8;
    switch (value) {
    case 0:
        buf[byteIdx] &= ~(0x80 >> bit);
        break;
    case 1:
        buf[byteIdx] |= 0x80 >> bit;
        break;
    }
}

/* from ovl/bmap/work/port/func_00518BD8.c */
/* Returns bit number bitPos (MSB first) of a byte stream. */
s32 func_00518BD8(u8 *data, s32 bitPos)
{
    return (data[bitPos / 8] >> (7 - bitPos % 8)) & 1;
}

/* from ovl/bmap/work/port/func_00518C10.c */
/* Reads a field of func_00517640(code) bits (MSB first) from a bit stream starting at bitPos. */
u32 func_00518C10(u8 *data, s32 bitPos, u32 code)
{
    s32 i;
    u32 value = 0;

    for (i = 0; i < func_00518AE8(code); i++) {
        s32 bit = func_00518BD8(data, bitPos + i);
        s32 top = func_00518AE8(code) - 1;

        value |= bit << (top - i);
    }
    return value;
}

/* from ovl/bmap/work/port/func_00518CB0.c */
/* Converts a raw bit field with the decoder selected by type (unsigned, signed, ...). */
u32 func_00518CB0(u16 type, u32 value, u16 bits)
{
    u32 (*decoders[4])(u32 value, u16 bits) = { func_00518D08, func_00518D30, func_00518D60, func_00518DC0 };

    return decoders[type](value, bits);
}

/* from ovl/bmap/work/port/func_00518D08.c */
/* Keeps the low "bits" bits of value (unsigned field). */
u32 func_00518D08(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    mask = mask << (32 - bits) >> (32 - bits);
    return value & mask;
}

/* from ovl/bmap/work/port/func_00518D30.c */
/* Sign-extends a "bits" wide field. */
u32 func_00518D30(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    if (value >> (bits - 1) == 1) {
        mask = mask >> bits << bits;
        value |= mask;
    }
    return value;
}

/* from ovl/bmap/work/port/func_00518D60.c */
/* Unsigned field where all bits set means "no value" (0xFFFFFFFF). */
u32 func_00518D60(u32 value, u16 bits)
{
    u32 i;
    s32 valid = 0;

    for (i = 0; i < bits; i++) {
        if (!((value >> i) & 1)) {
            valid = 1;
        }
    }
    if (!valid) {
        return 0xFFFFFFFF;
    }
    return func_00518D08(value, bits);
}

/* from ovl/bmap/work/port/func_00518DC0.c */
/* Unsigned field where all bits but the lowest set means 0xFFFFFFFE; otherwise as func_005178B8. */
u32 func_00518DC0(u32 value, u16 bits)
{
    s32 i;
    s32 valid = value & 1;

    for (i = 1; i < bits; i++) {
        if (!((value >> i) & 1)) {
            valid = 1;
        }
    }
    if (!valid) {
        return 0xFFFFFFFE;
    }
    return func_00518D60(value, bits);
}

/* from ovl/bmap/work/n002/TownNaibu_TopMenuSelectChk.c */
/* Builds the bit masks of a town facility's top menu: which entries exist and which can be selected now. */
s32 TownNaibu_TopMenuSelectChk(s8 kind, s8 shopNo, u8 *exist, u8 *enable)
{
    s32 cost[3];
    s32 i;
    s32 credit;

    *exist = 0;
    *enable = 0;
    switch (kind) {
    case 0:
        credit = glb_yadoya[shopNo].stayCredit;
        *exist = 0x20;
        *enable = 0x20;
        if (credit >= 0) {
            *exist |= 1;
            if (GLB_DATA->unk0 >= credit) {
                *enable |= 1;
            }
        }
        credit = glb_yadoya[shopNo].restCredit;
        if (credit >= 0) {
            *exist |= 2;
            if (GLB_DATA->unk0 >= credit) {
                *enable |= 2;
            }
        }
        if (glb_yadoya[shopNo].unk4 != 0) {
            *exist |= 0x18;
            for (i = 0; i < 11; i++) {
                if (TownNaibu_AddGuestChk(i) == 1) {
                    *enable |= 8;
                }
                if (TownNaibu_SubPtMemberChk(i) == 1) {
                    *enable |= 0x10;
                }
            }
        }
        *exist |= 4;
        *enable |= 4;
        return 0;
    case 1:
        *exist = 7;
        *enable = 5;
        for (i = 0; i < 983; i++) {
            if (i >= 0x10C && i < 0x15F) {
                continue;
            }
            if (i >= 0x23D && i < 0x354) {
                continue;
            }
            if ((s8)GLB_DATA->unk7B2[i] != sobiChuItemCnt(i)) {
                *enable |= 2;
                break;
            }
        }
        return 0;
    case 2:
        *exist = 7;
        *enable = 5;
        for (i = 0; i < 983; i++) {
            if (i >= 0x10C && i < 0x15F) {
                continue;
            }
            if (i >= 0x23D && i < 0x354) {
                continue;
            }
            if ((s8)GLB_DATA->unk7B2[i] != sobiChuItemCnt(i)) {
                *enable |= 2;
                break;
            }
        }
        return 0;
    case 3:
        *exist = 0x20;
        *enable = 0x20;
        if (glb_garage[shopNo].unk0 != 0) {
            *exist |= 1;
            for (i = 0; i < 6; i++) {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    s32 charaNo = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;

                    if (GLB_DATA->unk1DA8[charaNo].unk12 < 8) {
                        TownNaibu_MsKyokaCostLevel(charaNo, shopNo, cost);
                        if (cost[0] <= GLB_DATA->unk0) {
                            *enable |= 1;
                            break;
                        }
                    }
                    if (GLB_DATA->unk1DA8[charaNo].unk13 < 8) {
                        TownNaibu_MsKyokaCostLevel(charaNo, shopNo, cost);
                        if (cost[1] <= GLB_DATA->unk0) {
                            *enable |= 1;
                            break;
                        }
                    }
                    if (GLB_DATA->unk1DA8[charaNo].unk14 < 8) {
                        TownNaibu_MsKyokaCostLevel(charaNo, shopNo, cost);
                        if (cost[2] <= GLB_DATA->unk0) {
                            *enable |= 1;
                            break;
                        }
                    }
                }
            }
            if (!(*enable & 1)) {
                for (i = 0; GLB_DATA->unkBD8[i].unk20[0] != 0xFFFF && i < 45; i++) {
                    if (GLB_DATA->unkBD8[i].unk12 < 8) {
                        TownNaibu_MsKyokaCostLevel(-(i + 1), shopNo, cost);
                        if (cost[0] <= GLB_DATA->unk0) {
                            *enable |= 1;
                            break;
                        }
                    }
                    if (GLB_DATA->unkBD8[i].unk13 < 8) {
                        TownNaibu_MsKyokaCostLevel(-(i + 1), shopNo, cost);
                        if (cost[1] <= GLB_DATA->unk0) {
                            *enable |= 1;
                            break;
                        }
                    }
                    if (GLB_DATA->unkBD8[i].unk14 < 8) {
                        TownNaibu_MsKyokaCostLevel(-(i + 1), shopNo, cost);
                        if (cost[2] <= GLB_DATA->unk0) {
                            *enable |= 1;
                            break;
                        }
                    }
                }
            }
        }
        if (glb_garage[shopNo].unk2 != 0) {
            *exist |= 2;
            for (i = 0; i < 983; i++) {
                if ((s8)GLB_DATA->unk7B2[i] > 0 && GLB_DATA->unk22FC[i].unk1F == 2) {
                    *enable |= 2;
                    break;
                }
            }
        }
        if (glb_garage[shopNo].unk4 != 0) {
            *exist |= 4;
            *enable |= 4;
        }
        if (glb_garage[shopNo].unk6 != 0) {
            *exist |= 8;
            *enable |= 8;
        }
        if (glb_garage[shopNo].unk8 != 0) {
            *exist |= 0x10;
            *enable |= 0x10;
        }
        return 0;
    case 5:
        if (EvtGetHensu(6) >= 0xFB) {
            if (glb_yadoya[shopNo].unk4 != 0) {
                *exist |= 6;
                for (i = 0; i < 11; i++) {
                    if (TownNaibu_AddGuestChk(i) == 1) {
                        *enable |= 2;
                    }
                    if (TownNaibu_SubPtMemberChk(i) == 1) {
                        *enable |= 4;
                    }
                }
            }
        }
        *exist |= 9;
        *enable |= 9;
        return 0;
    default:
        return -1;
    }
}

/* from ovl/bmap/work/n002/TownNaibu_GetSellPrice.c */
/* Returns the price a shop pays for an item (half its value), or -1 when it cannot be sold. */
s32 TownNaibu_GetSellPrice(s16 itemNo, s16 shopNo)
{
    s32 price = GLB_DATA->unk22FC[itemNo].unk24;

    if (price < 0) {
        return -1;
    }
    return price / 2;
}

/* from ovl/bmap/work/n002/TownNaibu_GetStockUnitSellPrice.c */
/* Returns the selling price of a stocked unit (3/4 of its value raised by its three upgrade levels), or -1 when it cannot be sold. */
s32 TownNaibu_GetStockUnitSellPrice(u8 stockNo)
{
    GlbRecBD8 *unit = &GLB_DATA->unkBD8[stockNo];
    u8 *levels;
    s32 price;
    s32 total;
    s32 i;

    if (unit->unk20[0] == 0x11 || unit->unk20[0] == 4) {
        return -1;
    }
    price = GLB_DATA->unk22FC[unit->unk20[0]].unk24;
    if (price < 0) {
        return -1;
    }
    levels = &unit->unk12;
    total = price;
    for (i = 0; i < 3; i++) {
        s32 level = levels[i];

        total += (price * (level * level) + price) / 40;
    }
    return total * 3 / 4;
}

/* from ovl/bmap/work/n002/TownNaibu_GetBuyPrice.c */
/* Returns the price of an item in a shop: its value scaled by the shop's price rate (percent). */
s32 TownNaibu_GetBuyPrice(s16 itemNo, s16 shopNo)
{
    return GLB_DATA->unk22FC[itemNo].unk24 * glb_shop[shopNo].priceRate / 100;
}

/* from ovl/bmap/work/n002/TownNaibu_BuyItem.c */
/* Adds the bought items to the item box and pays for them. */
void TownNaibu_BuyItem(s32 item, s8 num, s32 price)
{
    u16 itemNo = (u16)item;
    func_694CE0(itemNo, num);
    GLB_DATA->unk0 -= price;
    if (GLB_DATA->unk0 < 0) {
        GLB_DATA->unk0 = 0;
    }
}

/* from ovl/bmap/work/n002/TownNaibu_SellItem.c */
/* Removes the sold items from the item box and adds the money (capped at 999999). */
void TownNaibu_SellItem(s16 itemNo, s8 num, s32 price)
{
    func_694CE0((u16)itemNo, -num);
    GLB_DATA->unk0 += price;
    if (GLB_DATA->unk0 >= 999999) {
        GLB_DATA->unk0 = 999999;
    }
}

/* from ovl/bmap/work/n002/TownNaibu_SellStokcUnit.c */
/* Sells a stocked unit: adds the money (capped at 999999), removes its item and clears the stock slot. */
void TownNaibu_SellStokcUnit(u8 stockNo)
{
    GlbRecBD8 *unit = &GLB_DATA->unkBD8[stockNo];

    GLB_DATA->unk0 += TownNaibu_GetStockUnitSellPrice(stockNo);
    if (GLB_DATA->unk0 >= 999999) {
        GLB_DATA->unk0 = 999999;
    }
    func_694CE0(unit->unk20[0], -1);
    unit->unk0 = 0;
    unit->unk12 = 0;
    unit->unk13 = 0;
    unit->unk14 = 0;
    unit->unk15 = 0;
    unit->unk16[0] = 0;
    unit->unk16[1] = 0;
    unit->unk16[2] = 0;
    unit->unk16[3] = 0;
    unit->unk16[4] = 0;
    unit->unk20[0] = 0xFFFF;
    unit->unk20[1] = 0xFFFF;
    unit->unk20[2] = 0xFFFF;
    unit->unk20[3] = 0xFFFF;
    unit->unk20[4] = 0xFFFF;
    unit->unk20[5] = 0xFFFF;
    unit->unk20[6] = 0xFFFF;
    unit->unk20[7] = 0xFFFF;
    unit->unk20[8] = 0xFFFF;
    unit->unk20[9] = 0xFFFF;
    unit->unk34[0] = 0;
    unit->unk34[1] = 0;
    unit->unk34[2] = 0;
    unit->unk34[3] = 0;
    unit->unk34[4] = 0;
    unit->unk34[5] = 0;
    unit->unk40 = 0;
    unit->unk44 = 0;
}

/* from ovl/bmap/work/n002/TownNaibu_KonyujiSobiChk.c */
/* Checks whether an equipment item's shape (8x8 bit pattern) fits the character's equipment grid when bought. */
s32 TownNaibu_KonyujiSobiChk(u8 charaNo, s16 itemNo)
{
    u8 shape[8];
    s32 shapeNo;
    u8 gridW;
    u8 gridH;
    s32 i;
    s32 bit;
    s32 run;
    s32 used;
    u8 width;
    u8 height;
    shapeNo = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20].unk1C;
    for (i = 0; i < 8; i++) {
        shape[i] = D_6C2BF0[shapeNo][i];
    }
    width = 0;
    height = 0;
    for (i = 0; i < 8; i++) {
        run = 0;
        used = 0;
        for (bit = 0; bit < 8; bit++) {
            if ((D_6C2BF0[shapeNo][i] >> bit) & 1) {
                run++;
                used = 1;
            } else {
                if (width < run) {
                    width = run;
                }
                run = 0;
            }
        }
        if (width < run) {
            width = run;
        }
        if (!used) {
            break;
        }
        height++;
    }
    gridW = GLB_DATA->unk1DA8[charaNo].unk20;
    gridH = GLB_DATA->unk1DA8[charaNo].unk21;
    if (gridW < width) {
        return 0;
    }
    return gridH >= height;
}

/* from ovl/bmap/work/n003/TownNaibu_GetYadoyaCredit.c */
/* Returns the inn's two prices (stay and rest) for inn number no. */
s32 TownNaibu_GetYadoyaCredit(u8 no, s32 *credit)
{
    s32 stayCredit = glb_yadoya[no].stayCredit;
    s32 restCredit = glb_yadoya[no].restCredit;

    credit[0] = stayCredit;
    credit[1] = restCredit;
    return 0;
}

/* from ovl/bmap/work/n003/TownNaibu_ShukuhakuShuri.c */
/* Inn stay with repair: restores HP/EN of every party member, clears their status and pays. */
void TownNaibu_ShukuhakuShuri(s32 credit)
{
    s32 i;
    GlbRecB90 *member;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            member = &GLB_DATA->unkB90[GLB_DATA->unkB89[i]];
            member->unk2 = GLB_DATA->unk1880[member->unk0].unk14[0];
            member->unk4 = GLB_DATA->unk1DA8[member->unk0].unk16[0];
            member->unk8 = 0;
            member->unk6 = 0;
        }
    }
    GLB_DATA->unk0 -= credit;
}

/* from ovl/bmap/work/n003/TownNaibu_Kyukei.c */
/* Inn rest: restores the HP of every party member that is not flagged 0x40 and pays. */
void TownNaibu_Kyukei(s32 credit)
{
    s32 i;
    GlbRecB90 *member;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            member = &GLB_DATA->unkB90[GLB_DATA->unkB89[i]];
            if (!(member->unk8 & 0x40)) {
                member->unk2 = GLB_DATA->unk1880[member->unk0].unk14[0];
                member->unk6 = 0;
            }
        }
    }
    GLB_DATA->unk0 -= credit;
}

/* from ovl/bmap/work/n003/TownNaibu_AddGuestChk.c */
/* Returns 1 when character no can join the party as a guest, -1 when not (already in, party full, not available). */
s32 TownNaibu_AddGuestChk(u8 no)
{
    s32 i;
    u8 slot;

    for (i = 0; i < 6 && (slot = GLB_DATA->unkB89[i]) != 0xFF; i++) {
        if (GLB_DATA->unkB90[slot].unk0 == no) {
            return -1;
        }
    }
    if (i == 6) {
        return -1;
    }
    if (!(GLB_DATA->unk1880[no].unk76 & 1)) {
        return -1;
    }
    return 1;
}

/* from ovl/bmap/work/n003/TownNaibu_AddGuest.c */
/* Adds character no to the party, passing on the character's four state flags. */
void TownNaibu_AddGuest(u8 no)
{
    u16 flags = GLB_DATA->unk1880[no].unk76;
    s32 flag2;
    s32 flag4;
    s32 flag8;

    if (flags & 2) {
        flag2 = 1;
    } else {
        flag2 = 0;
    }
    if (flags & 4) {
        flag4 = 1;
    } else {
        flag4 = 0;
    }
    if (flags & 8) {
        flag8 = 1;
    } else {
        flag8 = 0;
    }
    func_6984E0(no, flags & 1, flag2, flag4, flag8);
}

/* from ovl/bmap/work/n003/TownNaibu_SubPtMemberChk.c */
/* Returns 1 when character no may be taken out of the party, -1 when not. */
s32 TownNaibu_SubPtMemberChk(u8 no)
{
    if (GLB_DATA->unk1880[no].unk76 & 1) {
        return 1;
    }
    return -1;
}

/* from ovl/bmap/work/n003/TownNaibu_SubGuest.c */
/* Takes character no out of the party: clears the member slot and closes the gap in the party order. */
void TownNaibu_SubGuest(u8 no)
{
    s32 slot;
    s32 i;

    for (slot = 0; slot < 6; slot++) {
        if (GLB_DATA->unkB90[slot].unk0 == no) {
            func_698FD0(no, slot);
            func_6990B0(no, slot);
            GLB_DATA->unkB90[slot].unk0 = 0xFF;
            GLB_DATA->unkB90[slot].unk1 = 0;
            GLB_DATA->unkB90[slot].unk2 = 0;
            GLB_DATA->unkB90[slot].unk4 = 0;
            GLB_DATA->unkB90[slot].unk8 = 0;
            GLB_DATA->unkB90[slot].unk6 = 0;
            for (i = 0; i < 6; i++) {
                if (GLB_DATA->unkB89[i] == slot) {
                    for (; i < 5; i++) {
                        GLB_DATA->unkB89[i] = GLB_DATA->unkB89[i + 1];
                    }
                    GLB_DATA->unkB89[i] = 0xFF;
                }
            }
        }
    }
}

/* from ovl/bmap/work/n003/TownNaibu_MakeGuestAddList.c */
/* Lists the available characters that are not in the party; returns how many. */
s32 TownNaibu_MakeGuestAddList(u8 *list, u8 *flags)
{
    s32 count = 0;
    s32 no;
    s32 slot;
    s32 found;

    for (no = 0; no < 11; no++) {
        found = 0;
        for (slot = 0; slot < 6; slot++) {
            if (GLB_DATA->unkB90[slot].unk0 != 0xFF && GLB_DATA->unkB90[slot].unk0 == no) {
                found = 1;
                break;
            }
        }
        if (!found) {
            if (GLB_DATA->unk1880[no].unk76 & 1) {
                list[count] = no;
                flags[count] = 0;
                count++;
            }
        }
    }
    return count;
}

/* from ovl/bmap/work/n004/TownNaibu_MakeGuestSubList.c */
/* Lists the mobile suits of the six party slots, flags which may not be swapped out, and returns the count. */
s32 TownNaibu_MakeGuestSubList(u8 *msList, u8 *lockFlag, u8 *selFlag)
{
    s32 i;
    s32 count = 0;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            u8 msNo = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;

            if (TownNaibu_SubPtMemberChk(msNo) == 1) {
                lockFlag[i] = 0;
            } else {
                lockFlag[i] = 1;
            }
            msList[i] = msNo;
            count++;
            selFlag[i] = 0;
        }
    }
    return count;
}

/* from ovl/bmap/work/n004/TownNaibu_MsKyokaCostLevel.c */
/* Fills cost[3] with the upgrade prices of a unit (no >= 0) or stocked MS (~no) from its three upgrade levels. */
s32 TownNaibu_MsKyokaCostLevel(s16 no, s32 unused, s32 *cost)
{
    u8 *level;
    s32 price;
    s32 i;

    if (no >= 0) {
        level = &GLB_DATA->unk1DA8[no].unk12;
        price = GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]].unk24;
    } else {
        /* stock MS ~no: price first, then its level bytes (&unkBD8[-no - 1].unk12) */
        price = GLB_DATA->unk22FC[GLB_DATA->unkBD8[~no].unk20[0]].unk24;
        level = &GLB_DATA->unkBD8[-1].unk12 + -sizeof(GlbRecBD8) * no;
    }
    for (i = 0; i < 3; i++) {
        switch (level[i]) {
        case 0:
            cost[i] = price / 20;
            break;
        case 1:
            cost[i] = price * 3 / 40;
            break;
        case 2:
            cost[i] = price / 10;
            break;
        case 3:
            cost[i] = price * 3 / 20;
            break;
        case 4:
            cost[i] = price / 5;
            break;
        case 5:
            cost[i] = price / 4;
            break;
        case 6:
            cost[i] = price * 6 / 20;
            break;
        case 7:
            cost[i] = price * 8 / 20;
            break;
        default:
            cost[i] = -1;
            break;
        }
    }
    return 24;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_GetMsKaizoParam);

/* from ovl/bmap/work/n004/TownNaibu_HpKaizo.c */
/* Raises the HP upgrade level of a unit's MS (stock == 0, also adjusting the party slot's current HP) or a stocked MS; returns the new max HP (max 9999) or -1. */
s32 TownNaibu_HpKaizo(s16 no, s8 stock)
{
    GlbRecB90 *slot = NULL;
    u16 partNo;
    s32 i;

    if (stock == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[no];
        s16 add;
        s16 hp;

        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF && GLB_DATA->unkB90[i].unk0 == no) {
                slot = &GLB_DATA->unkB90[i];
                break;
            }
        }
        if (slot == NULL) {
            return -1;
        }
        partNo = ms->unk52[0];
        add = func_699198((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk2, ms->unk12, 0);
        slot->unk4 = func_6992A0(slot->unk4, ms->unk16[0], add);
        ms->unk16[0] = add + (s16)ms->unk16[0];
        ms->unk12++;
        hp = ms->unk16[0];
        if (hp >= 10000) {
            hp = 9999;
        }
        return hp;
    } else {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[no];
        s16 hp;

        partNo = ms->unk20[0];
        ms->unk16[0] += func_699198((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk2, ms->unk12, 0);
        ms->unk12++;
        hp = ms->unk16[0];
        return (hp > 9999) ? 9999 : hp;
    }
}

/* from ovl/bmap/work/n004/TownNaibu_SokoKaizo.c */
/* Raises the armour upgrade level of a unit's MS (stock == 0) or a stocked MS by one and returns the new armour (max 999). */
s32 TownNaibu_SokoKaizo(s16 no, s8 stock)
{
    u16 partNo;

    if (stock == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[no];
        s16 armor;

        partNo = ms->unk52[0];
        ms->unk16[3] += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkA / 10;
        ms->unk13++;
        armor = ms->unk16[3];
        if (armor >= 1000) {
            armor = 999;
        }
        return armor;
    } else {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[no];
        s16 armor;

        partNo = ms->unk20[0];
        ms->unk16[3] += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkA / 10;
        ms->unk13++;
        armor = ms->unk16[3];
        return (armor > 999) ? 999 : armor;
    }
}

/* from ovl/bmap/work/n004/TownNaibu_UndoKaizo.c */
/* Raises the mobility upgrade level of a unit's MS (stock == 0) or a stocked MS by one and returns the new mobility (max 999). */
s32 TownNaibu_UndoKaizo(s16 no, s8 stock)
{
    u16 partNo;

    if (stock == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[no];
        s16 speed;

        partNo = ms->unk52[0];
        ms->unk16[4] += func_699198((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkC, ms->unk14, 2);
        ms->unk14++;
        speed = ms->unk16[4];
        if (speed >= 1000) {
            speed = 999;
        }
        return speed;
    } else {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[no];
        s16 speed;

        partNo = ms->unk20[0];
        ms->unk16[4] += func_699198((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkC, ms->unk14, 2);
        ms->unk14++;
        speed = ms->unk16[4];
        return (speed > 999) ? 999 : speed;
    }
}

/* from ovl/bmap/work/n004/TownNaibu_KogekiKaizo.c */
/* Raises the attack upgrade level of a unit's MS (stock == 0) or a stocked MS and returns its two new attack values in out[2]. */
void TownNaibu_KogekiKaizo(s16 no, s8 stock, s32 *out)
{
    u8 level;
    s16 base1;
    s16 base2;
    u16 partNo;

    if (stock == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[no];

        level = ms->unk13;
        partNo = ms->unk52[0];
        base1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk6;
        base2 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk8;
        ms->unk16[1] += func_699198(base1, level, 1);
        ms->unk16[2] += func_699198(base2, level, 1);
        ms->unk13++;
        out[0] = (s16)ms->unk16[1];
        out[1] = (s16)ms->unk16[2];
    } else {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[no];

        level = ms->unk13;
        partNo = ms->unk20[0];
        base1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk6;
        base2 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk8;
        ms->unk16[1] += func_699198(base1, level, 1);
        ms->unk16[2] += func_699198(base2, level, 1);
        ms->unk13++;
        out[0] = (s16)ms->unk16[1];
        out[1] = (s16)ms->unk16[2];
    }
}

/* from ovl/bmap/work/n004/TownNaibu_PartsColorNameChangeChk.c */
/* Returns 1 when the character in party slot may have parts colour and name changed (flag 4 clear). */
s32 TownNaibu_PartsColorNameChangeChk(u8 slot)
{
    if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk76 & 4) {
        return 0;
    }
    return 1;
}

/* from ovl/bmap/work/n005/TownNaibu_GetPartsHenkaryo.c */
/* Works out the MS status values after swapping one part: current values plus the difference between the new and the old part. */
void TownNaibu_GetPartsHenkaryo(TownPartsHenkoParam *param, s32 *out)
{
    TownMsStatus now;
    TownMsStatus oldParts;
    TownMsStatus newParts;
    u16 i;

    func_0051B700(param->msNo, &now, param->kind);
    if (param->kind == 0) {
        func_0051B828(param->msNo, &now.val[3], param->unk8);
    }
    func_0051BA90(func_0051B980(param->msNo, param->slot, param->kind), &oldParts);
    func_0051BA90(param->newItemNo, &newParts);
    out[0] = now.val[0] + (newParts.val[0] - oldParts.val[0]) * now.val[7] / 10000;
    out[1] = now.val[1] + (newParts.val[0] - oldParts.val[0]);
    out[2] = now.val[2] + (newParts.val[1] - oldParts.val[1]);
    out[3] = now.val[3] + (newParts.val[2] - oldParts.val[2]);
    out[4] = now.val[4] + (newParts.val[3] - oldParts.val[3]);
    out[5] = now.val[5] + (newParts.val[4] - oldParts.val[4]);
    out[6] = now.val[6] + (newParts.val[5] - oldParts.val[5]);
    out[0] = func_698D80(out[0], 1);
    out[1] = func_698D80(out[1], 1);
    for (i = 2; i < 7; i++) {
        out[i] = func_698D80(out[i], 0);
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", TownNaibu_MsPartsHenko);

/* from ovl/bmap/work/n005/TownNaibu_MsNorikaeKanoChk.c */
/* Returns whether the MS of the party member at this position in the party order may be changed. */
s32 TownNaibu_MsNorikaeKanoChk(u8 order)
{
    if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[order]].unk0].unk76 & 8) {
        return 0;
    }
    return 1;
}

/* from ovl/bmap/work/n006/TownNaibu_MsNorikae.c */
/* Changes the MS of a party unit: mode 0 swaps the MS data of two units (and their party slots' data), otherwise the unit's MS goes to stock slot otherNo and the stocked MS (with its stats recomputed for the stock) is mounted instead. */
void TownNaibu_MsNorikae(s16 msNo, s8 mode, s16 otherNo)
{
    GlbRec1DA8 msA;
    GlbRec1DA8 msB;
    GlbRecBD8 oldMs;
    s32 parts[6];
    s32 options[4];
    GlbRec1DA8 *ms;
    GlbRecBD8 *stock;
    u16 slotA;
    u16 slotB;
    s32 partNum;
    s32 optionNum;
    s32 sum0;
    s32 sum1;
    s32 sum2;
    s32 sum3;
    s32 sum4;
    s32 base0;
    s32 base1;
    s32 base2;
    s32 base4;
    s32 i;
    s32 tmp;
    u16 wsetNo;
    u8 wset0;
    u8 wset1;

    if (mode == 0) {
        /* 0x01FDEDA8 = &GLB_DATA->unk1DA8[0]: the swap copies address the MS table directly */
        msA = ((GlbRec1DA8 *)0x01FDEDA8)[msNo];
        msB = ((GlbRec1DA8 *)0x01FDEDA8)[otherNo];
        ((GlbRec1DA8 *)0x01FDEDA8)[otherNo] = msA;
        ((GlbRec1DA8 *)0x01FDEDA8)[msNo] = msB;
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
                if (GLB_DATA->unkB90[i].unk0 == msNo) {
                    slotA = i;
                } else if (GLB_DATA->unkB90[i].unk0 == otherNo) {
                    slotB = i;
                }
            }
        }
        tmp = (s16)GLB_DATA->unkB90[slotA].unk4;
        GLB_DATA->unkB90[slotA].unk4 = GLB_DATA->unkB90[slotB].unk4;
        GLB_DATA->unkB90[slotB].unk4 = tmp;
        GLB_DATA->unkB90[slotA].unk1 = msB.unk15;
        GLB_DATA->unkB90[slotB].unk1 = msA.unk15;
        tmp = GLB_DATA->unkB90[slotA].unk6;
        GLB_DATA->unkB90[slotA].unk6 = GLB_DATA->unkB90[slotB].unk6;
        GLB_DATA->unkB90[slotB].unk6 = tmp;
        tmp = GLB_DATA->unkB90[slotA].unk8;
        GLB_DATA->unkB90[slotA].unk8 = GLB_DATA->unkB90[slotB].unk8;
        GLB_DATA->unkB90[slotB].unk8 = tmp;
    } else {
        ms = &GLB_DATA->unk1DA8[msNo];
        stock = &GLB_DATA->unkBD8[otherNo];
        optionNum = 0;
        partNum = 0;
        parts[partNum] = ms->unk52[0];
        partNum++;
        if (ms->unk52[1] != 0xFFFF) {
            parts[partNum] = ms->unk52[1];
            partNum++;
        }
        if (ms->unk52[2] != 0xFFFF) {
            parts[partNum] = ms->unk52[2];
            partNum++;
        }
        if (ms->unk52[3] != 0xFFFF) {
            parts[partNum] = ms->unk52[3];
            partNum++;
        }
        if (ms->unk52[4] != 0xFFFF) {
            parts[partNum] = ms->unk52[4];
            partNum++;
        }
        if (ms->unk52[5] != 0xFFFF) {
            parts[partNum] = ms->unk52[5];
            partNum++;
        }
        if (ms->unk52[6] != 0xFFFF) {
            options[optionNum] = ms->unk52[6];
            optionNum++;
        }
        if (ms->unk52[7] != 0xFFFF) {
            options[optionNum] = ms->unk52[7];
            optionNum++;
        }
        if (ms->unk52[8] != 0xFFFF) {
            options[optionNum] = ms->unk52[8];
            optionNum++;
        }
        if (ms->unk52[9] != 0xFFFF) {
            options[optionNum] = ms->unk52[9];
            optionNum++;
        }
        sum0 = 0;
        sum1 = 0;
        sum2 = 0;
        sum3 = 0;
        sum4 = 0;
        for (i = 0; i < partNum; i++) {
            sum0 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk2;
            sum1 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk6;
            sum2 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk8;
            sum3 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unkA;
            sum4 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unkC;
        }
        for (i = 0; i < optionNum; i++) {
            sum0 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unk2;
            sum1 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unk6;
            sum2 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unk8;
            sum3 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unkA;
            sum4 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unkC;
        }
        base0 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unk2;
        base1 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unk6;
        base2 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unk8;
        base4 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unkC;
        for (i = 0; i < ms->unk12; i++) {
            sum0 += func_699198(base0, i, 0);
        }
        for (i = 0; i < ms->unk13; i++) {
            sum1 += func_699198(base1, i, 1);
            sum2 += func_699198(base2, i, 1);
        }
        for (i = 0; i < ms->unk14; i++) {
            sum4 += func_699198(base4, i, 2);
        }
        strcpy((char *)&oldMs.unk0, (char *)&ms->unk0);
        oldMs.unk12 = ms->unk12;
        oldMs.unk13 = ms->unk13;
        oldMs.unk14 = ms->unk14;
        oldMs.unk15 = ms->unk15;
        oldMs.unk16[0] = sum0;
        oldMs.unk16[1] = sum1;
        oldMs.unk16[2] = sum2;
        oldMs.unk16[3] = sum3;
        oldMs.unk16[4] = sum4;
        oldMs.unk20[0] = ms->unk52[0];
        oldMs.unk20[1] = ms->unk52[1];
        oldMs.unk20[2] = ms->unk52[2];
        oldMs.unk20[3] = ms->unk52[3];
        oldMs.unk20[4] = ms->unk52[4];
        oldMs.unk20[5] = ms->unk52[5];
        oldMs.unk20[6] = ms->unk52[6];
        oldMs.unk20[7] = ms->unk52[7];
        oldMs.unk20[8] = ms->unk52[8];
        oldMs.unk20[9] = ms->unk52[9];
        oldMs.unk34[0] = ms->unk66[0];
        oldMs.unk34[1] = ms->unk66[1];
        oldMs.unk34[2] = ms->unk66[2];
        oldMs.unk34[3] = ms->unk66[3];
        oldMs.unk34[4] = ms->unk66[4];
        oldMs.unk34[5] = ms->unk66[5];
        oldMs.unk40 = ms->unk74;
        oldMs.unk44 = ms->unk78;
        oldMs.unk34[6] = ms->unk66[6];
        oldMs.unk34[7] = ms->unk66[7];
        oldMs.unk34[8] = 0;
        oldMs.unk34[9] = 0;
        oldMs.unk34[10] = 0;
        strcpy((char *)&ms->unk0, (char *)&stock->unk0);
        ms->unk12 = stock->unk12;
        ms->unk13 = stock->unk13;
        ms->unk14 = stock->unk14;
        ms->unk15 = stock->unk15;
        ms->unk16[0] = stock->unk16[0];
        ms->unk16[1] = stock->unk16[1];
        ms->unk16[2] = stock->unk16[2];
        ms->unk16[3] = stock->unk16[3];
        ms->unk16[4] = stock->unk16[4];
        ms->unk52[0] = stock->unk20[0];
        ms->unk52[1] = stock->unk20[1];
        ms->unk52[2] = stock->unk20[2];
        ms->unk52[3] = stock->unk20[3];
        ms->unk52[4] = stock->unk20[4];
        ms->unk52[5] = stock->unk20[5];
        ms->unk52[6] = stock->unk20[6];
        ms->unk52[7] = stock->unk20[7];
        ms->unk52[8] = stock->unk20[8];
        ms->unk52[9] = stock->unk20[9];
        ms->unk66[0] = stock->unk34[0];
        ms->unk66[1] = stock->unk34[1];
        ms->unk66[2] = stock->unk34[2];
        ms->unk66[3] = stock->unk34[3];
        ms->unk66[4] = stock->unk34[4];
        ms->unk66[5] = stock->unk34[5];
        ms->unk66[6] = stock->unk34[6];
        ms->unk66[7] = stock->unk34[7];
        ms->unk66[8] = 0;
        ms->unk66[9] = 0;
        ms->unk66[10] = 0;
        ms->unk74 = stock->unk40;
        ms->unk78 = stock->unk44;
        ms->unk22[0].type = 0xFFFF;
        ms->unk22[0].part = 0xFFFF;
        ms->unk22[1].type = 0xFFFF;
        ms->unk22[1].part = 0xFFFF;
        ms->unk22[2].type = 0xFFFF;
        ms->unk22[2].part = 0xFFFF;
        ms->unk22[3].type = 0xFFFF;
        ms->unk22[3].part = 0xFFFF;
        ms->unk22[4].type = 0xFFFF;
        ms->unk22[4].part = 0xFFFF;
        ms->unk22[5].type = 0xFFFF;
        ms->unk22[5].part = 0xFFFF;
        wsetNo = GLB_DATA->unk22FC[ms->unk52[0]].unk20;
        wset0 = glb_wset[wsetNo][0];
        wset1 = glb_wset[wsetNo][1];
        ms->unk21 = wset1;
        ms->unk20 = wset0;
        *stock = oldMs;
        func_697B40(msNo, -1);
        func_698348(func_698DB8(msNo), &ms->unk74);
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF && GLB_DATA->unkB90[i].unk0 == msNo) {
                GLB_DATA->unkB90[i].unk4 = ms->unk16[0];
                GLB_DATA->unkB90[i].unk1 = ms->unk15;
            }
        }
    }
}

/* from ovl/bmap/work/n007/func_0051B700.c */
/* Reads the current status values of an MS (kind 0) or of a stock unit (kind 1). */
void func_0051B700(u16 msNo, TownMsStatus *status, s8 kind)
{
    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
        s32 memberNo = func_699458(msNo);

        status->val[0] = (s16)GLB_DATA->unkB90[memberNo].unk4;
        status->val[1] = (s16)ms->unk16[0];
        status->val[2] = (s8)ms->unk15;
        status->val[3] = (s16)ms->unk16[1];
        status->val[4] = (s16)ms->unk16[2];
        status->val[5] = (s16)ms->unk16[3];
        status->val[6] = (s16)ms->unk16[4];
        status->val[7] = (s16)GLB_DATA->unkB90[memberNo].unk4 * 10000 / (s16)ms->unk16[0];
    } else if (kind == 1) {
        GlbRecBD8 *unit = &GLB_DATA->unkBD8[msNo];

        status->val[0] = (s16)unit->unk16[0];
        status->val[1] = (s16)unit->unk16[0];
        status->val[2] = (s8)unit->unk15;
        status->val[3] = (s16)unit->unk16[1];
        status->val[4] = (s16)unit->unk16[2];
        status->val[5] = (s16)unit->unk16[3];
        status->val[6] = (s16)unit->unk16[4];
        status->val[7] = 100;
    }
}

/* from ovl/bmap/work/n007/func_0051B828.c */
/* Status values of an MS without the bonuses of the listed equipment items it has fitted. */
void func_0051B828(u16 msNo, s32 *out, s32 arg2)
{
    u16 *itemList = (u16 *)arg2;
    GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
    s32 sumC = 0;
    s32 sumA = 0;
    s32 sum8 = 0;
    s32 i;
    s32 j;
    s32 found;

    for (i = 0; i < 4 && itemList[i] != 0xFFFF; i++) {
        found = 0;
        for (j = 0; j < 6; j++) {
            if (ms->unk22[j].part == itemList[i]) {
                found = 1;
                break;
            }
        }
        if (found) {
            GlbRecBFA8 *equip = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemList[i]].unk20];

            sum8 += (s16)equip->unk8;
            sumA += (s16)equip->unkA;
            sumC += (s16)equip->unkC;
        }
    }
    out[0] = (s16)ms->unk16[1] - sum8;
    out[1] = (s16)ms->unk16[2];
    out[2] = (s16)ms->unk16[3] - sumA;
    out[3] = (s16)ms->unk16[4] - sumC;
}

/* from ovl/bmap/work/n007/func_0051B980.c */
/* Item number fitted in a parts slot of an MS (kind 0) or of a stock unit (kind 1); -1 if there is no such slot. */
s32 func_0051B980(u16 msNo, s8 slot, s8 kind)
{
    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];

        switch (slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            return ((GlbWeaponSlots *)&ms->unk52[6])->item[slot];
        case 4:
            return ms->unk52[1];
        case 5:
            return ms->unk52[2];
        case 6:
            return ms->unk52[3];
        case 7:
            return ms->unk52[4];
        case 8:
            return ms->unk52[5];
        }
    } else if (kind == 1) {
        GlbRecBD8 *unit = &GLB_DATA->unkBD8[msNo];

        switch (slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            return ((GlbWeaponSlots *)&unit->unk20[6])->item[slot];
        case 4:
            return unit->unk20[1];
        case 5:
            return unit->unk20[2];
        case 6:
            return unit->unk20[3];
        case 7:
            return unit->unk20[4];
        case 8:
            return unit->unk20[5];
        }
    }
    return -1;
}

/* from ovl/bmap/work/n007/func_0051BA90.c */
/* Status bonuses of a parts item (all zero for no item). */
void func_0051BA90(u16 itemNo, TownMsStatus *param)
{
    if (itemNo == 0xFFFF) {
        s32 i;

        for (i = 5; i >= 0; i--) {
            param->val[i] = 0;
        }
    } else {
        GlbRecF6A8 *parts = &GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20];

        param->val[0] = (s16)parts->unk2;
        param->val[1] = (s8)parts->unk4;
        param->val[2] = (s16)parts->unk6;
        param->val[3] = (s16)parts->unk8;
        param->val[4] = (s16)parts->unkA;
        param->val[5] = (s16)parts->unkC;
    }
}

/* from ovl/bmap/work/n007/func_0051BB30.c */
/* Writes new status values back to an MS (kind 0) or a stock unit (kind 1). */
void func_0051BB30(s16 msNo, TownPartsHenkoWork *work, s8 kind)
{
    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
        s16 memberNo = func_699458(msNo);

        if (memberNo != 0xFF) {
            GLB_DATA->unkB90[memberNo].unk4 = work->val[0];
            ms->unk16[0] = work->val[1];
            ms->unk15 = work->val[2];
            ms->unk16[1] = work->val[3];
            ms->unk16[2] = work->val[4];
            ms->unk16[3] = work->val[5];
            ms->unk16[4] = work->val[6];
        }
    } else if (kind == 1) {
        GlbRecBD8 *unit = &GLB_DATA->unkBD8[msNo];

        unit->unk16[0] = work->val[1];
        unit->unk15 = work->val[2];
        unit->unk16[1] = work->val[3];
        unit->unk16[2] = work->val[4];
        unit->unk16[3] = work->val[5];
        unit->unk16[4] = work->val[6];
    }
}

/* from ovl/bmap/work/n007/func_0051BC40.c */
/* Puts an item into a parts slot of an MS (kind 0) or a stock unit (kind 1); removing one of the four option parts closes the gap. */
void func_0051BC40(s16 msNo, u16 itemNo, s8 slot, s8 kind)
{
    s32 i;

    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];

        switch (slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (itemNo == 0xFFFF) {
                for (i = slot; i < 3; i++) {
                    ms->unk52[i + 6] = ms->unk52[i + 7];
                }
                ms->unk52[9] = 0xFFFF;
            } else {
                ((GlbWeaponSlots *)&ms->unk52[6])->item[slot] = itemNo;
            }
            break;
        case 4:
            ms->unk52[1] = itemNo;
            break;
        case 5:
            ms->unk52[2] = itemNo;
            break;
        case 6:
            ms->unk52[3] = itemNo;
            break;
        case 7:
            ms->unk52[4] = itemNo;
            break;
        case 8:
            ms->unk52[5] = itemNo;
            break;
        }
    } else if (kind == 1) {
        GlbRecBD8 *unit = &GLB_DATA->unkBD8[msNo];

        switch (slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (itemNo == 0xFFFF) {
                for (i = slot; i < 3; i++) {
                    unit->unk20[i + 6] = unit->unk20[i + 7];
                }
                unit->unk20[9] = 0xFFFF;
            } else {
                ((GlbWeaponSlots *)&unit->unk20[6])->item[slot] = itemNo;
            }
            break;
        case 4:
            unit->unk20[1] = itemNo;
            break;
        case 5:
            unit->unk20[2] = itemNo;
            break;
        case 6:
            unit->unk20[3] = itemNo;
            break;
        case 7:
            unit->unk20[4] = itemNo;
            break;
        case 8:
            unit->unk20[5] = itemNo;
            break;
        }
    }
}

/* from ovl/bmap/work/n007/func_0051BDE0.c */
/* Finds the equipment entry of an MS that holds the given part (for slots 6 and 7 only an entry of type 3 or 4); -1 if none. */
s32 func_0051BDE0(s16 msNo, u16 infoNo, u8 slot)
{
    GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
    s32 i;

    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].type == 0xFFFF) {
            return -1;
        }
        if (ms->unk22[i].part == infoNo) {
            if (slot == 6) {
                if (ms->unk22[i].type == 3) {
                    return i;
                }
            } else if (slot == 7) {
                if (ms->unk22[i].type == 4) {
                    return i;
                }
            } else {
                return i;
            }
        }
    }
    return -1;
}

/* from ovl/bmap/work/n007/func_0051BE88.c */
/* Works out the status values of an MS after one part is swapped (current values plus new part minus old part). */
void func_0051BE88(TownPartsHenkoParam *param, TownPartsHenkoWork *work)
{
    TownMsStatus now;
    TownMsStatus oldParts;
    TownMsStatus newParts;

    func_0051B700(param->msNo, &now, param->kind);
    func_0051BA90(func_0051B980(param->msNo, param->slot, param->kind), &oldParts);
    func_0051BA90(param->newItemNo, &newParts);
    work->val[0] = now.val[0] + (newParts.val[0] - oldParts.val[0]) * now.val[7] / 10000;
    work->val[1] = now.val[1] + (newParts.val[0] - oldParts.val[0]);
    work->val[2] = now.val[2] + (newParts.val[1] - oldParts.val[1]);
    work->val[3] = now.val[3] + (newParts.val[2] - oldParts.val[2]);
    work->val[4] = now.val[4] + (newParts.val[3] - oldParts.val[3]);
    work->val[5] = now.val[5] + (newParts.val[4] - oldParts.val[4]);
    work->val[6] = now.val[6] + (newParts.val[5] - oldParts.val[5]);
}

/* from ovl/bmap/work/n008/ECAPW_WinOpen.c */
/* Opens the small window that shows how many of an item the player holds. */
void ECAPW_WinOpen(u16 itemNo)
{
    EcapwWork *work;

    if (D_005A62B8 != NULL) {
        func_0051C310();
    }
    D_005A62B8 = SYS_RgstTask(func_0051C140, sizeof(EcapwWork), 0xFE);
    work = (EcapwWork *)D_005A62B8->state;
    work->itemNo = itemNo;
    work->step = 0;
    work->count = (s8)GLB_DATA->unk7B2[itemNo];
    work->fade = 4;
    work->camera = 3;
    work->closing = 0;
    D_005A6278.unk1C = 0xFF;
    D_005A6278.unk0 = 3;
    D_005A6278.unk4 = 0x300;
    D_005A6278.unk8 = 0x153;
    D_005A6278.unkC = 0x38;
    D_005A6278.unk10 = 0xA5;
    D_005A6278.unk14 = 0x1E;
    D_005A6278.unk18 = 0xFF;
    D_005A6278.unk20 = 0x80;
    D_005A6278.unk38 = D_005A6210;
    D_005A6278.unk3C = D_005A6258;
    D_005A6278.unk24 = 0;
    D_005A6278.unk28 = 0;
    D_005A6278.unk2C = 0;
    D_005A6278.unk30 = 0;
    D_005A6278.unk34 = 0;
    func_6A1410(&D_005A6278);
}

/* from ovl/bmap/work/recovered/ECAPW_WinSuspendON.c */
void ECAPW_WinSuspendON(void)
{
    ((s8 *)D_005A62B8->state)[2] = 1;
}

/* from ovl/bmap/work/recovered/ECAPW_WinSuspendOFF.c */
void ECAPW_WinSuspendOFF(void)
{
    ((s8 *)D_005A62B8->state)[2] = 0;
}

/* from ovl/bmap/work/recovered/ECAPW_WinClose.c */
void ECAPW_WinClose(void)
{
    ((s8 *)D_005A62B8->state)[0] = 4;
}

/* from ovl/bmap/work/port/ECAPW_WinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 ECAPW_WinIsEnd(void)
{
    return D_005A62B8 == 0;
}

/* from ovl/bmap/work/n008/ECAPW_WinUpdate.c */
/* Refreshes the count shown in the item-count window from the save data. */
void ECAPW_WinUpdate(void)
{
    EcapwWork *work = (EcapwWork *)D_005A62B8->state;

    work->count = (s8)GLB_DATA->unk7B2[work->itemNo];
}

/* from ovl/bmap/work/n008/func_0051C140.c */
/* Task of the item-count window: fades it in or out, draws the frame, the label and the count. */
void func_0051C140(Task *task)
{
    EcapwWork *work = (EcapwWork *)task->state;
    s32 alpha;
    s32 oldCamera;

    switch (work->step) {
    case 0:
        work->step = 2;
    case 2:
        break;
    case 4:
        func_0051C310();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else if (work->fade < 4) {
        work->fade++;
    }
    alpha = work->fade * 0x7F / 4 + 0x80;
    D_005A6278.unk18 = alpha;
    func_6A1AB0(&D_005A6278);
    FSF_SetDispArea(0x153, 0x38, 0xA5, 0x1E, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x81);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 4.0f, 7.0f);
    if (work->itemNo == 0x37B) {
        FSF_Print(D_0059B918);
    } else {
        FSF_Print(D_0059B928);
    }
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x83, 0x1E, 1);
    FSF_MoveFocus(1, 131.0f, 7.0f);
    FSF_PrintNum(work->count, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/bmap/work/n008/func_0051C310.c */
/* Closes the item-count window: unlinks its 2D prims and deletes its task. */
void func_0051C310(void)
{
    s32 id;

    for (id = 0x300; id < 0x305; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
    SYS_DelTask(D_005A62B8);
    D_005A62B8 = NULL;
}

/* from ovl/bmap/work/recovered/EvtScene_SetSceneAdr.c */
void EvtScene_SetSceneAdr(s32 arg0) {
    D_005A62C8 = arg0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EvtScene_Init);

/* from ovl/bmap/work/recovered/EvtScene_EndChk.c */
s8 EvtScene_EndChk(void)
{
    return D_005A62C4;
}

/* from ovl/bmap/work/n010/func_0051D180.c */
/* Event scene task: waits for the scene's stream, runs the scene frame by frame, then tears it down and gives control back to the field. */
void func_0051D180(Task *task)
{
    EvtSceneWork *work;
    EvtScene *scene;
    B3dCamera *camera;
    B3dModel *model;
    B3dLightSlot *light;
    s32 handle;
    s32 stat;
    s32 i;

    work = (EvtSceneWork *)D_005A62C0->state;
    scene = D_005A62CC;
    if (work->unk26 == 0) {
        if (func_0051EB10(D_005A6BA8) != 0) {
            work->unk26 = 1;
        }
        return;
    }
    if (work->unk26 == 1 && D_005A6BA8 >= 0) {
        if (SNDDRV_IsReadyPlayStart(D_005A6BA8) != 0) {
            work->unk26 = 2;
        }
        return;
    }
    func_0051EB68(scene, work);
    if (work->unk26 == 3) {
        if (func_0051D9E8(scene, work) != 0) {
            work->unk26 = 4;
        }
        return;
    }
    if (D_00586750 == 1) {
        return;
    }
    if ((u16)work->unk1C == 0) {
        camera = B3D_GetCamera(3);
        camera->unk20 |= 1;
        FMAP_TaskDispOn();
    }
    if ((u16)work->unk1C < scene->unk8) {
        func_0051D740(scene, work);
        func_0051DBC8(scene, work);
        func_0051DE48(scene, work);
        handle = -1;
        func_0051DEF8(scene, work, &handle);
        func_0051EA90(handle);
        func_0051E0F0(scene, work);
        func_0051E288(scene, work);
        func_0051E500(scene, work);
        func_0051E5C8(scene, work);
    } else if ((u16)work->unk1C == scene->unk8) {
        for (i = 0; i < D_005A6364; i++) {
            B3D_GetParticle(D_005A6350[i])->unkA = 0;
        }
        for (i = 0; i < D_005A63B8; i++) {
            MEFFECT_EffectGetWork(D_005A6368[i])->unk0 = 0xFE;
        }
        for (i = 0; i < D_005A6BA0; i++) {
            MEFFECT_EffectGetWork(D_005A6B78[i])->unk0 = 0xFE;
        }
        for (i = 0; i < D_005A6348; i++) {
            model = B3D_GetModel(D_005A62D0[i]);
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
        func_0051F1F0();
        FMAP_TaskDispOff();
        if (D_005A6BA4 >= 0) {
            SNDDRV_StopSound(D_005A6BA4);
        }
        if (D_005A6BA8 >= 0) {
            SNDDRV_StopSound(D_005A6BA8);
        }
        work->unk27 = 1;
    } else if (work->unk27 != 0) {
        for (i = 0; i < D_005A63B8; i++) {
            if (D_005A6368[i] >= 0) {
                if (MEFFECT_EffectGetWork(D_005A6368[i])->unk0 != 0xFF) {
                    return;
                }
                MEFFECT_EffectDel(D_005A6368[i]);
                D_005A6368[i] = -1;
            }
        }
        for (i = 0; i < D_005A6BA0; i++) {
            if (D_005A6B78[i] >= 0) {
                if (MEFFECT_EffectGetWork(D_005A6B78[i])->unk0 != 0xFF) {
                    return;
                }
                MEFFECT_EffectDel(D_005A6B78[i]);
                D_005A6B78[i] = -1;
            }
        }
        if (D_005A6BA4 >= 0) {
            stat = SNDDRV_GetStat(D_005A6BA4);
            if (stat != 0 && stat != 4) {
                return;
            }
            D_005A6BA4 = -1;
        }
        if (D_005A6BA8 >= 0) {
            stat = SNDDRV_GetStat(D_005A6BA8);
            if (stat != 0 && stat != 4) {
                return;
            }
            D_005A6BA8 = -1;
        }
        for (i = 0; i < scene->lightCount; i++) {
            if (D_005A63C0[i] >= 0) {
                B3D_DelLight(D_005A63C0[i]);
                D_005A63C0[i] = -1;
            }
        }
        if (scene->unk10 > 0) {
            for (i = 0; i < 2; i++) {
                B3D_DelLight(D_005A6458[i]);
            }
        }
        FMAP_CameraMode(0);
        light = B3D_GetLight(0);
        light->unkA |= 1;
        light = B3D_GetLight(1);
        light->unkA |= 1;
        FMAP_TaskSleepOff();
        SYS_DelTask(D_005A62C0);
        D_005A62C0 = NULL;
        D_005A62C4 = 1;
        D_00586750 = 0;
        return;
    }
    if ((u16)work->unk1C <= 0xFFFE) {
        work->unk1C++;
    }
}

/* from ovl/bmap/work/n010/func_0051D740.c */
/* Runs the scene's sound commands due on the current frame: stops, starts, pauses or fades the sounds they name. */
void func_0051D740(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneCommand *cmd;
    s32 mode;
    s8 stop;

    for (; work->unk1E < (s16)scene->commandCount; work->command++, work->unk1E++) {
        cmd = work->command;
        if ((u16)work->unk1C != cmd->frame) {
            return;
        }
        mode = func_0051EA38(cmd->type);
        if (mode == 0) {
            if (cmd->code == D_005A6BA8) {
                D_005A6BA8 = -1;
            } else if (cmd->code == *(s32 *)0x01FFF878 || cmd->code == *(s32 *)0x01FFF87C) {
            } else if (cmd->code == D_005A6BA4) {
                D_005A6BA4 = -1;
            } else {
                for (;;) {
                }
            }
            if (SNDDRV_StopSound(cmd->code) < 0) {
                for (;;) {
                }
            }
        } else if (mode == 1) {
            if (cmd->code == D_005A6BA8) {
                if (SNDDRVN_StreamPause(D_005A6BA8, 0) < 0) {
                    for (;;) {
                    }
                }
            } else {
                if (SNDDRV_StartSound(cmd->code) < 0) {
                    for (;;) {
                    }
                }
                if (cmd->type == 1) {
                    D_005A6BA4 = cmd->code;
                } else {
                    *(s32 *)0x01FFF878 = cmd->code;
                }
            }
        } else if (mode == 2) {
            SNDDRV_StreamFade(cmd->code, cmd->unkA, cmd->unk6, cmd->unk8, 0);
            if (cmd->type == 2) {
                D_005A6BA4 = cmd->code;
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

/* from ovl/bmap/work/n010/func_0051D9E8.c */
/* Runs the scene's remaining sound commands at scene end (stops, starts or fades the sounds they name); returns 0 if a sound could not be started. */
s32 func_0051D9E8(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneCommand *cmd;
    s32 mode;

    for (; work->unk1E < (s16)scene->commandCount; work->command++, work->unk1E++) {
        cmd = work->command;
        mode = func_0051EA38(cmd->type);
        if (mode == 0) {
            if (cmd->code == *(s32 *)0x01FFF878 || cmd->code == *(s32 *)0x01FFF87C) {
                SNDDRV_EndSound(cmd->code);
            } else if (cmd->code == D_005A6BA4) {
                SNDDRV_EndSound(cmd->code);
                D_005A6BA4 = -1;
            } else if (cmd->code == D_005A6BA8) {
                SNDDRV_EndSound(cmd->code);
                D_005A6BA8 = -1;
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
            } else if (cmd->code == D_005A6BA4) {
                SNDDRV_EndSound(cmd->code);
                D_005A6BA4 = -1;
            } else if (cmd->code == D_005A6BA8) {
                SNDDRV_EndSound(cmd->code);
                D_005A6BA8 = -1;
            }
        }
    }
    return 1;
}

/* from ovl/bmap/work/n011/func_0051DBC8.c */
/* Runs the scene's sound commands due at the current frame: stop, start, set the volume or fade each named sound. */
void func_0051DBC8(EvtScene *scene, EvtSceneWork *work)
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

/* from ovl/bmap/work/n011/func_0051DD78.c */
/* At scene end, stops every remaining plain sound command's sound that is still playing. */
void func_0051DD78(EvtScene *scene, EvtSceneWork *work)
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

/* from ovl/bmap/work/n011/func_0051DE48.c */
/* Shows the scene message that starts at the current frame and removes the ones that end at it. */
void func_0051DE48(EvtScene *scene, EvtSceneWork *work)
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

/* from ovl/bmap/work/n011/func_0051DEF8.c */
/* Starts or stops the screen effects scheduled for the current frame; a started fade effect (11..19) is stored in *fade. */
void func_0051DEF8(EvtScene *scene, EvtSceneWork *work, s32 *fade)
{
    s32 id;

    while (work->unk21 < D_005A6B60) {
        if ((u16)work->unk1C != D_005A6A20[work->unk21].frame) {
            return;
        }
        id = D_005A6A20[work->unk21].id;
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

/* from ovl/bmap/work/n011/func_0051DFE8.c */
/* Applies the scene's first scheduled screen effect of kind 0..4 (searches the sorted effect list until one is found). */
void func_0051DFE8(EvtScene *scene)
{
    s32 i;
    s32 id;

    for (i = 0; ; i++) {
        id = D_005A6A20[i].id;
        if (id < 100) {
            id--;
            if ((u32)id < 5) {
                func_0051EA90(id);
                break;
            }
        }
    }
}

/* from ovl/bmap/work/n011/func_0051E040.c */
/* At scene end, applies every remaining scheduled fade screen effect (kinds 11..19) at once. */
void func_0051E040(EvtScene *scene, EvtSceneWork *work)
{
    s32 id;

    for (; work->unk21 < D_005A6B60; work->unk21++) {
        id = D_005A6A20[work->unk21].id;
        if (id < 100) {
            id--;
            if ((u32)(id - 11) < 9) {
                func_0051EA90(id);
            }
        }
    }
}

/* from ovl/bmap/work/n011/func_0051E0F0.c */
/* Swaps between the scene's own lights and the two default lights during the light-switch periods that start or end at the current frame. */
void func_0051E0F0(EvtScene *scene, EvtSceneWork *work)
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
                if (D_005A63C0[i] >= 0) {
                    light = B3D_GetLight(D_005A63C0[i]);
                    light->unkA = (u16)light->unkA & 0xFFFE;
                }
            }
            for (i = 0; i < 2; i++) {
                if (D_005A6458[i] >= 0) {
                    light = B3D_GetLight(D_005A6458[i]);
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
            if (D_005A6458[i] >= 0) {
                light = B3D_GetLight(D_005A6458[i]);
                light->unkA = (u16)light->unkA & 0xFFFE;
            }
        }
        for (i = 0; i < 5; i++) {
            if (D_005A63C0[i] >= 0) {
                light = B3D_GetLight(D_005A63C0[i]);
                light->unkA |= 7;
            }
        }
        state = 2;
        work->unk10 = (EvtSceneLightSwitch *)work->unk10 + 1;
        work->unk22++;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051E288);

/* from ovl/bmap/work/n012/func_0051E500.c */
/* Starts the next camera field-of-view interpolation key of the event scene when its frame is reached. */
void func_0051E500(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneFovKey *key;
    f32 start;
    f32 end;
    u16 length;

    if (work->unk24 < scene->fovKeyCount) {
        key = (EvtSceneFovKey *)work->unk18;
        if ((u16)work->unk1C == key->frame) {
            if (D_005A6B72 != 0) {
                for (;;) {
                }
            }
            start = key->start;
            end = key->end;
            length = key->length;
            D_005A6B70 = length;
            D_005A6B68 = start;
            D_005A6B6C = end;
            D_005A6B72 = 1;
            D_005A6B64 = (end - start) * 100.0f / (f32)D_005A6B70;
            work->unk18 = (EvtSceneFovKey *)work->unk18 + 1;
            work->unk24++;
        }
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0051E5C8);

/* from ovl/bmap/work/n012/func_0051E988.c */
/* Light update callback: copies the world matrix of the model node the light is attached to into the light's matrix. */
void func_0051E988(s32 handle)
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

/* from ovl/bmap/work/n012/func_0051EA38.c */
/* Maps an event scene command type to its group (0-3), or -1 for an unknown type. */
s32 func_0051EA38(s16 type)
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

/* from ovl/bmap/work/n012/func_0051EA90.c */
/* Sets the screen fade colour of the event camera (black, white or red) for fade mode `mode`. */
void func_0051EA90(s32 mode)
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

/* from ovl/bmap/work/n012/func_0051EB10.c */
/* Registers sound `code`, pauses its stream and starts it; returns 1 when everything succeeded. */
s32 func_0051EB10(s32 code)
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

/* from ovl/bmap/work/n013/func_0051EB68.c */
/* Event scene pause: START pauses sounds, particles, effects and screen effects and shows the pause panel; while paused, triangle skips the scene and circle resumes it. */
void func_0051EB68(EvtScene *scene, EvtSceneWork *work)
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
    if (D_00586750 == 0) {
        if (!(sys_padTrig[0] & 0x800)) {
            return;
        }
        if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
            SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 1);
        }
        if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
            SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 1);
        }
        if (D_005A6BA4 >= 0) {
            SNDDRVN_StreamPause(D_005A6BA4, 1);
        }
        if (D_005A6BA8 >= 0) {
            SNDDRVN_StreamPause(D_005A6BA8, 1);
        }
        for (i = 0; i < D_005A6364; i++) {
            particle = B3D_GetParticle(D_005A6350[i]);
            particle->unkA = (u16)particle->unkA & ~0x10;
        }
        for (i = 0; i < D_005A63B8; i++) {
            MEFFECT_EffectGetWork(D_005A6368[i])->unk0 = 2;
        }
        for (i = 0; i < 19; i++) {
            if (ESEF_ScreenEffectQuery(i) != 0) {
                ESEF_ScreenEffectPause(i, 1);
            }
        }
        CPT_PauseOnEffectModelAnime();
        D_00586750 = 1;
        func_0051F128();
    } else if (D_00586750 == 1) {
        if (sys_padTrig[0] & 0x10) {
            if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 0);
            }
            if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 0);
            }
            if (D_005A6BA4 >= 0) {
                SNDDRVN_StreamPause(D_005A6BA4, 0);
            }
            if (D_005A6BA8 >= 0) {
                SNDDRVN_StreamPause(D_005A6BA8, 0);
                SNDDRV_SetVolume(D_005A6BA8, 0);
            }
            func_0051E040(scene, work);
            if (func_0051D9E8(scene, work) != 0) {
                work->unk26 = 4;
            } else {
                work->unk26 = 3;
            }
            for (i = 0; i < D_005A6364; i++) {
                particle = B3D_GetParticle(D_005A6350[i]);
                particle->unkA = (u16)particle->unkA & ~0x10;
            }
            CPT_PauseOffEffectModelAnime();
            func_0051DD78(scene, work);
            work->unk1C = scene->unk8;
            D_00586750 = 2;
        } else if (sys_padTrig[0] & 0x20) {
            if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 0);
            }
            if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 0);
            }
            if (D_005A6BA4 >= 0) {
                SNDDRVN_StreamPause(D_005A6BA4, 0);
            }
            if (D_005A6BA8 >= 0) {
                SNDDRVN_StreamPause(D_005A6BA8, 0);
            }
            for (i = 0; i < D_005A6364; i++) {
                particle = B3D_GetParticle(D_005A6350[i]);
                particle->unkA |= 0x10;
            }
            for (i = 0; i < D_005A63B8; i++) {
                MEFFECT_EffectGetWork(D_005A6368[i])->unk0 = 1;
            }
            for (i = 0; i < 19; i++) {
                if (ESEF_ScreenEffectQuery(i) != 0) {
                    ESEF_ScreenEffectPause(i, 0);
                }
            }
            CPT_PauseOffEffectModelAnime();
            func_0051F1F0();
            D_00586750 = 0;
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

/* from ovl/bmap/work/n013/func_0051F128.c */
/* Sets up and links the translucent black full-screen 2D prim (0x6BE) shown behind the event scene's pause text. */
void func_0051F128(void)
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

/* from ovl/bmap/work/n013/func_0051F1F0.c */
/* Removes the event scene's pause screen overlay (2D prim 0x6BE) while the scene is paused. */
void func_0051F1F0(void)
{
    if (D_00586750 != 0) {
        B3D_UnLink2DDrawPrim(0x6BE);
    }
}

/* from ovl/bmap/work/n013/func_0051F218.c */
/* Builds a rotation matrix from a quaternion given as (w, x, y, z). */
void func_0051F218(f32 m[4][4], f32 q[4])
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

/* from ovl/bmap/work/n013/func_0051F2F0.c */
/* Rotates the vector D_0058DB90 by the quaternion q (w, x, y, z) into out. */
void func_0051F2F0(f32 out[4], f32 q[4])
{
    f32 m[4][4];

    func_0051F218(m, q);
    sceVu0ApplyMatrix(out, m, D_0058DB90);
}

/* from ovl/bmap/work/n014/func_0051F330.c */
/* Converts a quaternion (x, y, z, w) into Euler angles; each output pointer may be NULL. */
void func_0051F330(f32 *outX, f32 *outY, f32 *outZ, f32 qx, f32 qy, f32 qz, f32 qw)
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

/* from ovl/bmap/work/n014/func_0051F8A0.c */
/* Returns 1 when the two strings are equal, else 0. */
s32 func_0051F8A0(u8 *a, u8 *b)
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

/* from ovl/bmap/work/n014/FMAP_PlayerWorkGet.c */
/* Returns the field map player work. */
FmapPlayerWork *FMAP_PlayerWorkGet(void)
{
    return &FMAP_glb_player;
}

/* from ovl/bmap/work/n014/FMAP_PlayerSet.c */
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

/* from ovl/bmap/work/n014/FMAP_ChengSet.c */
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

/* from ovl/bmap/work/n014/FMAP_ChengGet.c */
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_PlayerMode);

/* from ovl/bmap/work/n014/FMAP_TaskModeSet.c */
/* Sets mode bits in the field map task's state. */
void FMAP_TaskModeSet(s16 mode)
{
    if (FMAP_glb_task_info != NULL) {
        FMAP_glb_task_info->state[1] |= mode;
    }
}

/* from ovl/bmap/work/n014/FMAP_TaskModeReset.c */
/* Clears mode bits in the field map task's state. */
void FMAP_TaskModeReset(s16 mode)
{
    if (FMAP_glb_task_info != NULL) {
        FMAP_glb_task_info->state[1] &= ~mode;
    }
}

/* from ovl/bmap/work/n015/FMAP_TaskOpen.c */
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
        task = SYS_RgstTask(func_00531600, sizeof(FmapTaskWork), 0x18);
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
        func_00533B48(0x80000, 0x80);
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
        func_00538CA0();
    }
    return FMAP_TaskStatusChk();
}

/* from ovl/bmap/work/n015/FMAP_TaskClose.c */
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

/* from ovl/bmap/work/n015/FMAP_TaskReset.c */
/* Releases the field map resources and deletes its task at once. */
void FMAP_TaskReset(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        func_0052FCA0(0);
        func_00534BE0();
        func_00532F68();
        func_00533CF0(work->unk6);
        func_00533BE8();
        work->state = 0xFF;
        SYS_DelTask(FMAP_glb_task_info);
        FMAP_glb_task_info = NULL;
    }
}

/* from ovl/bmap/work/n015/FMAP_TaskStatusChk.c */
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

/* from ovl/bmap/work/n015/FMAP_TaskSuspend.c */
/* Suspends the field map task and returns its status. */
s32 FMAP_TaskSuspend(void)
{
    if (FMAP_glb_task_info != NULL) {
        ((FmapTaskWork *)FMAP_glb_task_info->state)->flags |= 1;
    }
    return FMAP_TaskStatusChk();
}

/* from ovl/bmap/work/port/FMAP_TaskSleep.c */
/* Removes the fade task and its resources. */
void FMAP_TaskSleep(void)
{
    FMAP_TaskStatusChk();
}

/* from ovl/bmap/work/n015/FMAP_TaskWakeup.c */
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

/* from ovl/bmap/work/n015/FMAP_TaskDispOff.c */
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

/* from ovl/bmap/work/n015/FMAP_TaskDispOn.c */
/* Shows the field map again: camera and effects. */
void FMAP_TaskDispOn(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        ((B3dCamera *)B3D_GetCamera(work->camera[0]))->unk11 = work->unk58[D_0058DB40];
        FMAP_effect_DispOn();
        work->flags &= ~8;
    }
}

/* from ovl/bmap/work/n016/FMAP_CameraMode.c */
/* Sets the field camera mode and restarts its movement. */
void FMAP_CameraMode(s32 mode)
{
    FMAP_glb_camera.mode = mode;
    FMAP_glb_camera.moved = 0;
}

/* from ovl/bmap/work/n016/FMAP_CameraAngle.c */
/* Sets the field camera distance, angle and speed with the default field of view. */
void FMAP_CameraAngle(s16 dist, s16 angle, s16 speed)
{
    FMAP_CameraAngle2(dist, angle, speed, 10);
}

/* from ovl/bmap/work/n016/FMAP_CameraAngle2.c */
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MsReload);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005203F8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkMsReloadIsEnd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MsFree);

/* from ovl/bmap/work/n016/FMAP_TaskPad.c */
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

/* from ovl/bmap/work/recovered/FMAP_TaskTrg.c */
s32 FMAP_TaskTrg(void)
{
    if (FMAP_glb_task_info == NULL) return 0;
    return ((s32 *)FMAP_glb_task_info->state)[4];
}

/* from ovl/bmap/work/port/FMAP_TaskInit.c */
/* Clears the info window task pointer. */
void FMAP_TaskInit(void)
{
    FMAP_glb_task_info = NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_Encount);

/* from ovl/bmap/work/n017/FMAP_EncountTeam.c */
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
        if (func_00534038(work->unk68)) {
            return 0;
        }
        handle = FMAP_maddress(work->unk68)->unk90;
        while (!func_00534038(handle)) {
            area = func_00533FF8(handle);
            if (area->tag == 0x434E45 &&
                FMAP_glb_player.pos[1] <= area->yMax && area->yMin <= FMAP_glb_player.pos[1] &&
                area->x <= FMAP_glb_player.pos[0] && FMAP_glb_player.pos[0] < area->x + area->width &&
                area->z <= FMAP_glb_player.pos[2] && FMAP_glb_player.pos[2] < area->z + area->depth) {
                /* skip the area's variable-size tables (2-byte aligned) to its team list */
                data = (u8 *)(((((u32)area + area->unk38 * area->unk3A * 0x18 + 0x6D) & ~1) + area->unk1A * 0x14 + 1) & ~1);
                team->unk0 = func_00523580(zokusei);
                src = (u16 *)(data + 2);
                for (i = 0; i < 5; i++) {
                    team->unk2[i] = src[teamNo * 6 + i];
                }
                team->unkC = 0;
                return 1;
            }
            handle = func_00534040(handle);
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_EncountChk);

/* from ovl/bmap/work/n017/FMAP_EncountHendou.c */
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

/* from ovl/bmap/work/n017/FMAP_EncountRitsu.c */
/* Returns the field map's current encounter rate (0 without a field map work). */
f32 FMAP_EncountRitsu(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work == NULL) {
        return 0.0f;
    }
    return work->unk88;
}

/* from ovl/bmap/work/n017/func_00520BD0.c */
/* Returns a random number in [0, range). */
s32 func_00520BD0(s32 range)
{
    if (range <= 0x100) {
        return ((RND_Godo0() >> 8) * range) >> 24;
    }
    return (s32)((RND_Godo0() >> 16) * range) >> 16;
}

/* from ovl/bmap/work/port/func_00520C28.c */
/* Turns on the slot operation guide display. */
void func_00520C28(void)
{
    D_006591BA = 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00520C38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00520C78);

/* from ovl/bmap/work/n019/func_005217E0.c */
/* Returns 1 when the party's best level reaches the strongest pending enemy's level plus the signed 7-bit level offset at 0x01FFFD20. */
s32 func_005217E0(void)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00521910);

/* from ovl/bmap/work/n019/func_00521B50.c */
/* Returns the height of the face's plane (plane: a*x + b*y + c*z + d = 0) at the x/z of pos. */
f32 func_00521B50(f32 *pos, FmapHitFace *face)
{
    return (-face->plane[0] * pos[0] - face->plane[2] * pos[2] - face->plane[3]) / face->plane[1];
}

/* from ovl/bmap/work/n019/func_00521B88.c */
/* Returns 1 when the x/z of pos lies inside the face's triangle (on the inner side of all three edges). */
s32 func_00521B88(f32 *pos, FmapHitFace *face)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00521C80);

/* from ovl/bmap/work/n020/func_005227C8.c */
/* Moves a position against the map collision with mode 0 (wrapper of func_005227E8). */
s32 func_005227C8(f32 *pos, void *obj, f32 *move, f32 *out, u8 flags)
{
    return func_005227E8(pos, obj, move, out, flags, 0);
}

/* from ovl/bmap/work/recovered/func_005227E8.c */
/* Moves pos by move against the map's ground; when blocked, finds the last free point and slides sideways (out = result, returns 1 when blocked). */
s32 func_005227E8(f32 *out, f32 *move, f32 *pos, void *obj, u8 flags, s8 retry)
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
    if ((flags & 1) && retry == 0 && func_00521910(obj, pos[0], pos[1], pos[2])) {
        flags &= 0xFE;
    }
    ng[0] = pos[0] + move[0];
    ng[1] = pos[1] + move[1];
    ng[2] = pos[2] + move[2];
    ng[3] = 1.0f;
    if (func_00521C80(ng, obj, &y, flags)) {
        out[0] = ng[0];
        out[1] = y;
        out[2] = ng[2];
        out[3] = 1.0f;
        if (map->type == 0) {
            while (D_00630BE0 < out[0]) {
                out[0] -= D_00630BE0;
            }
            while (out[0] < 0.0) {
                out[0] += D_00630BE0;
            }
            while (D_00630BE4 < out[2]) {
                out[2] -= D_00630BE4;
            }
            while (out[2] < 0.0) {
                out[2] += D_00630BE4;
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
        if (func_00521C80(mid, obj, &y, flags)) {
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
            if (func_00521C80(mid, obj, &y, flags)) {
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
        return func_005227E8(out, move, pos, obj, 0, 0);
    }
    out[0] = ok[0];
    out[1] = ok[1];
    out[2] = ok[2];
    out[3] = ok[3];
    if (map->type == 0) {
        while (D_00630BE0 < out[0]) {
            out[0] -= D_00630BE0;
        }
        while (out[0] < 0.0) {
            out[0] += D_00630BE0;
        }
        while (D_00630BE4 < out[2]) {
            out[2] -= D_00630BE4;
        }
        while (out[2] < 0.0) {
            out[2] += D_00630BE4;
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_GetTikeiZokusei);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005232F0);

/* from ovl/bmap/work/n022/func_00523580.c */
/* Maps a terrain attribute to its terrain kind (table for the first 12, attribute - 4 otherwise). */
u16 func_00523580(u8 zokusei)
{
    if (zokusei >= 12) {
        return zokusei - 4;
    }
    return D_0058DBA0[zokusei];
}

/* from ovl/bmap/work/n022/FMAP_GetPlayerTikei.c */
/* Returns the terrain kind under the player (attribute 1 when none was found). */
u16 FMAP_GetPlayerTikei(void)
{
    s16 zokusei = FMAP_GetTikeiZokusei(FMAP_glb_player.pos);

    if (zokusei < 0) {
        zokusei = 1;
    }
    return func_00523580(zokusei);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_GetPlayerIriguchiPosition);

/* from ovl/bmap/work/recovered/FMAP_GetSavePointPosition.c */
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

    for (handle = map->unk88; !func_00534038(handle); handle = func_00534040(handle)) {
        block = (FmapPointBlock *)func_00533FF8(handle);
        func_00532248(block->cond);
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00523820);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00523BF8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00523C68);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005242B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005244B8);

/* from ovl/bmap/work/recovered/func_005245C0.c */
/* Finds the nearest NPC inside the player's 120-degree front cone and in reach, and stores its id as the talk target. */
s32 func_005245C0(void)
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
    if (func_00534038(work->unk68) != 0) {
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
    sceVu0ApplyMatrix(left, rot, D_00587770);
    angle = FMAP_glb_player.rot[1] + 1.0471975511965976 + 1.5707963267948966;
    while (angle > 3.141592653589793) {
        angle = angle - 6.283185307179586;
    }
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixY(rot, rot, angle);
    sceVu0ApplyMatrix(right, rot, D_00587770);

    map = FMAP_maddress(work->unk68);
    self = (FmapNpcEntry *)func_0052A270(map->unk88, -1, FMAP_glb_player.unk10, -1, -1);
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
    for (handle = map->unk88; func_00534038(handle) == 0; handle = func_00534040(handle)) {
        block = (FmapNpcBlock *)func_00533FF8(handle);
        if (func_00532248(block->cond) == 0) {
            continue;
        }
        npc = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
                if (func_00532248(&npc->cond) == 0) {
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00524C68);

/* from ovl/bmap/work/n025/FMAP_IventChk.c */
/* Copies the field map's pending event info into *info; returns whether an event is pending. */
s32 FMAP_IventChk(FmapIventInfo *info)
{
    FmapIventInfo *ivent = (FmapIventInfo *)(FMAP_glb_task_info->state + 0x18);

    *info = *ivent;
    return ivent->active != 0;
}

/* from ovl/bmap/work/n025/FMAP_ChkID.c */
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

/* from ovl/bmap/work/n025/FMAP_getMapAreaNo.c */
/* Splits a map number into its field map number, area number and map kind using the area start table. */
void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind)
{
    s16 i;
    s16 no;
    s16 area;
    s16 type;

    for (i = 1; mapNo >= D_0058DBB0[i]; i++) {
    }
    no = i;
    area = mapNo - D_0058DBB0[no - 1] + 1;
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

/* from ovl/bmap/work/n025/FMAP_getFmapNo.c */
/* Inverse of FMAP_getMapAreaNo: builds the map number of an area of a field map of the given kind. */
s16 FMAP_getFmapNo(s16 fmapNo, s16 areaNo, s16 kind)
{
    s16 index = fmapNo - 1;
    s16 start;

    switch (kind) {
    case 0:
        start = D_0058DBB0[index];
        areaNo = 1;
        break;
    case 1:
        start = D_0058DBB0[index + 2];
        break;
    case 2:
        start = D_0058DBB0[index + 16];
        break;
    }
    return start + areaNo - 1;
}

/* from ovl/bmap/work/n025/func_005256F8.c */
/* Starts sound 0x10D unless it is already playing. */
void func_005256F8(void)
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

/* from ovl/bmap/work/n025/func_00525740.c */
/* Stops sound 0x10D if it is playing. */
void func_00525740(void)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventOpenDoor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventCloseDoor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventOpenDoor2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventOpenBox);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventCloseBox);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventMoveElevator);

/* from ovl/bmap/work/n026/FMAP_IventStatElevator.c */
/* Returns 1 while an elevator ride started by FMAP_IventMoveElevator is running. */
s32 FMAP_IventStatElevator(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work->flags & 0x10) {
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/n026/func_00525EC8.c */
/* Clears the player's stick latch once the left stick is released or turned away from the latched direction. */
void func_00525EC8(void)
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

/* from ovl/bmap/work/n027/FMAP_getHoukouKeyVector.c */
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

/* from ovl/bmap/work/n027/func_00526300.c */
/* Builds a rotation matrix (yaw, then pitch) that turns the +Z axis toward `dir`; returns 0 for a zero vector. */
s32 func_00526300(f32 m[4][4], f32 dir[4])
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

/* from ovl/bmap/work/n027/func_005264F0.c */
/* Builds in `m` the rotation (yaw, then pitch) that turns the +Z axis toward `dir`; returns 0 for a zero vector. */
s32 func_005264F0(f32 m[4][4], f32 dir[4])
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

/* from ovl/bmap/work/n027/FMAP_MoveVectorCamera_calc.c */
/* Builds the camera's movement matrix from its horizontal view direction and latches the analog stick. */
void FMAP_MoveVectorCamera_calc(void)
{
    f32 dir[4];

    dir[0] = FMAP_glb_camera.unk20[0] - FMAP_glb_camera.unk30[0];
    dir[1] = 0.0f;
    dir[2] = FMAP_glb_camera.unk20[2] - FMAP_glb_camera.unk30[2];
    dir[3] = 1.0f;
    func_00526300(FMAP_glb_camera.moveMatrix, dir);
    FMAP_glb_player.stickX = D_003C9890;
    FMAP_glb_player.stickY = D_003C9898;
}

/* from ovl/bmap/work/n027/FMAP_MoveVectorCamera.c */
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

/* from ovl/bmap/work/n027/func_00526790.c */
/* Advances the sway of map object `id` (0x2E4/0x2E5): eases the amplitude toward its target and returns the sine offset. */
f32 func_00526790(s16 id)
{
    s16 i = id - 0x2E4;

    D_0058DD18[i] += 1.0f;
    while (D_0058DD10[i] < D_0058DD18[i]) {
        D_0058DD18[i] -= D_0058DD10[i];
    }
    if (D_0058DD00[i] < D_0058DD08[i]) {
        D_0058DD00[i] = D_0058DD00[i] + 0.02;
        if (D_0058DD08[i] < D_0058DD00[i]) {
            D_0058DD00[i] = D_0058DD08[i];
        }
    }
    if (D_0058DD00[i] > D_0058DD08[i]) {
        D_0058DD00[i] = D_0058DD00[i] - 0.1;
        if (D_0058DD00[i] < D_0058DD08[i]) {
            D_0058DD00[i] = D_0058DD08[i];
        }
    }
    return (D_0058DD00[i] != 0.0) ? sinf(D_0058DD18[i] * 6.283185307179586 / D_0058DD10[i]) * D_0058DD00[i] : 0.0f;
}

/* from ovl/bmap/work/n027/func_005269E8.c */
/* Sets the target sway amplitude of the swaying map object 0x2E4 or 0x2E5. */
void func_005269E8(s16 id)
{
    switch (id) {
    case 0x2E4:
        D_0058DD08[0] = 0.5f;
        break;
    case 0x2E5:
        D_0058DD08[1] = 1.0f;
        break;
    }
}

/* from ovl/bmap/work/n027/func_00526A30.c */
/* Clears the target sway amplitude of swaying map object `id` (0x2E4 or 0x2E5). */
void func_00526A30(s16 id)
{
    D_0058DD08[(s16)(id - 0x2E4)] = 0.0f;
}

/* from ovl/bmap/work/recovered/func_00526A58.c */
/* Per-frame player movement on the field map: walking with the stick, climbing/landing states and syncing the MS object. */
void func_00526A58(s16 mode)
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
    msNo = func_00537E60();
    obj = (FmapMsObj *)func_0052A270(map->unk88, -1, msNo, -1, -1);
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
    if (D_00587F2F & 2) {
        return;
    }

    switch ((s16)FMAP_glb_player.movementState) {
    case 1:
        if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 4) != 0) {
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
                func_005269E8(msNo);
                FMAP_glb_player.movementState = 2;
            }
        }
        break;
    case 2:
        if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 4) != 0) {
            FMAP_glb_player.pos[1] = groundY;
        }
        func_005269E8(msNo);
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
                func_005227C8(FMAP_glb_player.pos, vec, FMAP_glb_player.pos, (f32 *)obj, 4);
                angle = func_00527DE8(D_00587770, vec);
                FMAP_glb_player.rot[1] = func_00528010(FMAP_glb_player.rot[1], angle, len / speed * 0.25f * 3.141592653589793);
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
            if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 8) != 0) {
                work->unk40[0] = 0x12B9;
            } else {
                work->unk48[0] = 0x12BA;
            }
        }
        break;
    case 3:
        func_00526A30(msNo);
        FMAP_glb_player.rot[1] = func_00528010(FMAP_glb_player.rot[1], 0.0f, 0.083f);
        if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 10) != 0) {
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
            if (func_0052FD20() != 0 && FMAP_glb_player.pos[1] == groundY) {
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
        func_00526A30(msNo);
        if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 10) != 0) {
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
        FMAP_glb_player.rot[0] = func_00528010(FMAP_glb_player.rot[0], -0.785f, 0.008f);
        FMAP_glb_player.rot[1] = func_00528010(FMAP_glb_player.rot[1], 1.57f, 0.083f);
        FMAP_glb_player.pos[1] += 0.1f;
        FMAP_glb_player.pos[0] += 0.5f;
        if (FMAP_glb_player.pos[1] >= 45.0f) {
            FMAP_CameraMode(-1);
            FMAP_glb_player.movementState = 6;
        }
        break;
    case 6:
        FMAP_glb_player.rot[0] = func_00528010(FMAP_glb_player.rot[0], -0.785f, 0.008f);
        FMAP_glb_player.rot[1] = func_00528010(FMAP_glb_player.rot[1], 1.57f, 0.083f);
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005272D0);

/* from ovl/bmap/work/n030/func_00527DE8.c */
/* Signed angle on the XZ plane from vector a to vector b (radians). */
f32 func_00527DE8(B3dV3d *a, B3dV3d *b)
{
    f32 angle;

    angle = acos((f32)((a->x * b->x + a->z * b->z)
                       / (sqrt(a->x * a->x + a->z * a->z) * sqrt(b->x * b->x + b->z * b->z))));
    if (a->z * b->x + -a->x * b->z < 0.0) {
        return -angle;
    }
    return angle;
}

/* from ovl/bmap/work/n030/func_00527F10.c */
/* Difference of two angles wrapped into [-pi, pi]. */
f32 func_00527F10(f32 from, f32 to)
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

/* from ovl/bmap/work/n030/func_00528010.c */
/* Turns angle cur toward target by at most step, result wrapped into [-pi, pi). */
f32 func_00528010(f32 cur, f32 target, f32 step)
{
    f32 diff;

    diff = func_00527F10(cur, target);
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

/* from ovl/bmap/work/n031/func_00528180.c */
/* Per-frame update of one field NPC: turning, walking and moving toward targets, ground following, animation, face animation and syncing its models. */
void func_00528180(s16 mapNo, FmapNpc *npc, s32 active)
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

    if (active == 0 || func_00532248(npc->cond) == 0 || npc->model == -1) {
        if (npc->unk82 >= 0) {
            for (slot = 0; slot < npc->unk83; slot++) {
                func_0052F780(npc->unk82 + slot, -1);
            }
            npc->unk82 = -1;
        }
        return;
    }
    if (npc->model != FMAP_NPC_ANIM(npc)->model) {
        if (npc->unk82 >= 0) {
            for (slot = 0; slot < npc->unk83; slot++) {
                func_0052F780(npc->unk82 + slot, -1);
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
    if ((D_00587F2F & 2) && mdl != NULL && mdl->model != -1) {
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
            angle = func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec);
            break;
        case -2:
            angle = npc->target[1];
            break;
        default:
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->linkNo, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                angle = func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec);
            }
            break;
        }
        npc->rot[1] = func_00528010(npc->rot[1], angle, npc->turnSpeed);
        if (oldRot == npc->rot[1]) {
            npc->flags &= ~2;
        }
        angle = func_00527F10(npc->rot[1], angle);
        if (angle > -0.3490658503988659 && angle < 0.3490658503988659) {
            switch (FMAP_ChkID(npc->model)) {
            case 0:
                if (npc->animeIdle != -1) {
                    anim = npc->animeIdle;
                } else if (npc->anime != -1) {
                    anim = npc->anime;
                } else {
                    anim = func_0052E240(other->model, 2);
                }
                tbl = NULL;
                break;
            case 1:
                if (npc->animeIdle == -1) {
                    anim = func_0052E240(npc->model, 1);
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
                anim = func_0052E240(npc->model, 8);
                break;
            case 1:
                tbl = NULL;
                anim = func_0052E240(npc->model, 9);
                break;
            }
        }
        if (anim != -1) {
            if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                func_0052E820(npc->animWork, anim, 0, 1.0f, 0.2f);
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
                other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
                if (other != NULL) {
                    vec[0] = other->pos[0] - npc->pos[0];
                    vec[1] = 0.0f;
                    vec[2] = other->pos[2] - npc->pos[2];
                    vec[3] = 1.0f;
                    npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
                }
            } else {
                vec[0] = npc->movePos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = npc->movePos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
            }
            if (npc->moveLink != -1) {
                other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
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
                        func_005227C8(vec, vec, pos, (f32 *)npc, 0);
                    } else {
                        func_005227C8(vec, vec, pos, (f32 *)npc, 1);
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
                        func_005227C8(vec, vec, pos, (f32 *)npc, 0);
                    } else {
                        func_005227C8(vec, vec, pos, (f32 *)npc, 1);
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
                    anim = func_0052E240(npc->model, 8);
                    break;
                case 2:
                    tbl = NULL;
                    anim = func_0052E240(npc->model, 9);
                    break;
                }
                if (npc->model >= 1 && npc->model < 60) {
                    switch (mode) {
                    case 0:
                        tbl = NULL;
                        break;
                    case 1:
                        tbl = D_00587780;
                        break;
                    case 2:
                        tbl = D_00587798;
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
                    anim = func_0052E240(npc->model, 1);
                }
                    tbl = NULL;
                    func_00525740();
                    break;
                case 1:
                    anim = func_0052E240(npc->model, 9);
                    tbl = D_005877B0;
                    break;
                case 2:
                    anim = func_0052E240(npc->model, 10);
                    tbl = D_005877C8;
                    break;
                }
                break;
            }
            if (anim != -1) {
                if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                    func_0052E820(npc->animWork, anim, 0, 1.0f, 0.2f);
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
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
        }
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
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
                func_005227C8(vec, vec, pos, (f32 *)npc, 1);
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
                func_005227C8(vec, vec, pos, (f32 *)npc, 1);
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
                func_005227C8(vec, vec, pos, (f32 *)npc, 1);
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
                    anim = func_0052E240(npc->model, 2);
                    break;
                case 1:
                    tbl = NULL;
                    anim = func_0052E240(npc->model, 1);
                    break;
                }
            }
        }
        if (anim != -1) {
            if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                func_0052E820(npc->animWork, anim, 0, 1.0f, 0.2f);
                FMAP_NPC_ANIM(npc)->se = tbl;
                FMAP_NPC_ANIM(npc)->nextSpeed = 1.0f;
            }
        }
    }

    /* move straight toward the move target in 3D (no collision) */
    if (npc->flags & 0x10) {
        npc->flags |= 0x200;
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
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
        func_005269E8(npc->model);
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
        }
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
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
                    func_005227C8(vec, vec, pos, (f32 *)npc, 4);
                } else {
                    func_005227C8(vec, vec, pos, (f32 *)npc, 5);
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
                    func_005227C8(vec, vec, pos, (f32 *)npc, 4);
                } else {
                    func_005227C8(vec, vec, pos, (f32 *)npc, 5);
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
        func_00526A30(npc->model);
        pos[0] = npc->pos[0];
        pos[1] = npc->pos[1];
        pos[2] = npc->pos[2];
        if (func_00521C80(pos, npc, &groundY, 4) != 0) {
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
            func_005269E8(npc->model);
            npc->flags &= ~0x140;
        }
        npc->pos[1] = pos[1];
    }

    /* settle onto the ground */
    if (npc->flags & 0x80) {
        npc->flags |= 0x200;
        func_00526A30(npc->model);
        pos[0] = npc->pos[0];
        pos[1] = npc->pos[1];
        pos[2] = npc->pos[2];
        if (func_00521C80(pos, npc, &groundY, 10) != 0) {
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
        slot = func_0052F120(1);
        if (slot != -1) {
            npc->unk83 = 1;
            switch (FMAP_ChkID(npc->model)) {
            case 0:
            case 4:
                func_0052F780(slot, D_0059BB00[npc->model - 1]);
                break;
            case 12:
                func_0052F750(slot, 0x637C, npc->model);
                break;
            case 10:
                func_0052F780(slot, D_0059BAB8[npc->model - 0x2E4]);
                break;
            case 1:
                func_0052F7A8(slot, npc->model);
                break;
            case 5:
                func_0052F750(slot, 0x4ED3, npc->model);
                break;
            case 9:
                func_0052F750(slot, 0x4EDF, npc->model);
                break;
            case 3:
                val = -1;
                for (i = 0; D_00586A18[i].id != -1; i++) {
                    if (D_00586A18[i].id == npc->model) {
                        val = D_00586A18[i].no;
                        break;
                    }
                }
                if (val == -1) {
                    val = npc->model > 0x86A;
                }
                func_0052F750(slot, D_0059BFE0[val], npc->model);
                break;
            case 8:
                if (D_0059BFF0[FMAP_getCokpitID(npc->model)].face1 != -1) {
                    slot = func_0052F120(2);
                    if (slot >= 0) {
                        func_0052F750(slot, D_0059BFF0[FMAP_getCokpitID(npc->model)].face0, npc->model);
                        func_0052F750(slot + 1, D_0059BFF0[FMAP_getCokpitID(npc->model)].face1, npc->model + 0x16);
                        npc->unk83 = 2;
                    }
                } else {
                    func_0052F750(slot, D_0059BFF0[FMAP_getCokpitID(npc->model)].face0, npc->model);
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
        func_0052E820(npc->animWork, npc->anime, 0, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
        npc->animeNext = npc->anime;
    }
    if (npc->animeIdle != -1 && FMAP_chkNpcAnimeIsEnd(npc) != 0
        && FMAP_NPC_ANIM(npc)->cur != npc->animeIdle && !(FMAP_NPC_ANIM(npc)->no & 0x8000)) {
        func_0052E820(npc->animWork, npc->animeIdle, 1, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
        npc->animeNext = npc->anime = npc->animeIdle;
    }
    func_0052E308(npc->animWork);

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
            if (D_00626BE0[0] == 'N' && D_00626BE0[1] == 'A' && D_00626BE0[2] == 'C') {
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
                            data = D_00626BE0 + ((s32 *)(D_00626BE0 + 12))[npc->faceAnime];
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
                        data = D_00626BE0 + ((s32 *)(D_00626BE0 + 12))[npc->faceAnimeIdle];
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
            if (D_0062E3E0[0] == 'F' && D_0062E3E0[1] == 'A' && D_0062E3E0[2] == 'C'
                && EVPF_PachiGetHandle(npc->model) != -1) {
                if (npc->faceHandle == -1) {
                    for (n = 0; n < 24 && FMAP_get_faceHandl[n] != 0; n++) {
                    }
                    FMAP_get_faceHandl[n] = 1;
                    npc->faceHandle = n;
                }
                if (npc->face != npc->faceCur) {
                    EVPF_PachiCharaFaceStart(npc->model, npc->faceHandle, D_0062E3E0 + ((s32 *)(D_0062E3E0 + 12))[npc->face], npc->face);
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
            mdl = (FmapMdlObj *)func_00534040((s32)mdl);
        }
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00529F98);

/* from ovl/bmap/work/recovered/FMAP_NpcDelete.c */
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
                    func_0052F780(j + npc->objStart, -1);
                }
                {
                    register s32 emptySlot __asm__("$2") = -1;
                    __asm__ ("" : "+r"(emptySlot));
                    npc->objStart = emptySlot;
                }
            }
            if (npc->obj0 != -1) {
                func_0052F780(npc->obj0, -1);
            }
            if (npc->obj1 != -1) {
                func_0052F780(npc->obj1, -1);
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

/* from ovl/bmap/work/n032/func_0052A270.c */
/* Searches the NPC lists from `handle` on for an NPC matching flags/msNo/id/objStart (-1 = any); returns it or 0. */
s32 func_0052A270(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart)
{
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    s16 i;

    for (; !func_00534038(handle); handle = func_00534040(handle)) {
        block = func_00533FF8(handle);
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

/* from ovl/bmap/work/n032/func_0052A3B8.c */
/* Searches the gate points (stored after the NPCs of each list) for one matching gate/id (-1 = any). */
FmapGatePoint *func_0052A3B8(s32 handle, s32 gate, s32 id)
{
    FmapNpcBlock *block;
    FmapGatePoint *gates;
    s16 i;

    for (; !func_00534038(handle); handle = func_00534040(handle)) {
        block = func_00533FF8(handle);
        gates = (FmapGatePoint *)&block->entry[block->entryNum];
        for (i = 0; i < block->gateNum; i++) {
            if ((gate == -1 || gates[i].gate == gate) && (id == -1 || gates[i].id == id)) {
                return &gates[i];
            }
        }
    }
    return NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getNpcData);

/* from ovl/bmap/work/n032/FMAP_setNpcDisp.c */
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

/* from ovl/bmap/work/recovered/FMAP_setNpcLink.c */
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

/* from ovl/bmap/work/n032/FMAP_setNpcXYZ.c */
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

/* from ovl/bmap/work/n032/FMAP_setNpcXZ.c */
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

/* from ovl/bmap/work/n033/FMAP_setNpcY.c */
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

/* from ovl/bmap/work/n033/FMAP_setNpcZmode.c */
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

/* from ovl/bmap/work/n033/FMAP_getNpcXYZ.c */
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

/* from ovl/bmap/work/n033/FMAP_setNpcRoteto.c */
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

/* from ovl/bmap/work/recovered/FMAP_setNpcRotetoY.c */
void FMAP_setNpcRotetoY(FmapNpc *npc, f32 angle)
{
    if (npc != NULL) {
        s32 type = npc->type;
        if (type < 3) {
            if (type >= 0) {
                npc->rot[1] = angle;
            }
        }
    }
}

/* from ovl/bmap/work/n033/FMAP_calcNpcRotetoYV.c */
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
            rotY = func_00528010(npc->rot[1], func_00527DE8(D_00587770, dir), rate);
            if (npc->rot[1] != rotY) {
                npc->rot[1] = rotY;
                return 1;
            }
            return 0;
        }
    }
    return 1;
}

/* from ovl/bmap/work/n033/FMAP_calcNpcRotetoYR.c */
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
            rotY = func_00528010(npc->rot[1], angle, rate);
            if (npc->rot[1] != rotY) {
                npc->rot[1] = rotY;
                return 1;
            }
            return 0;
        }
    }
    return 1;
}

/* from ovl/bmap/work/recovered/FMAP_getNpcRoteto.c */
s32 FMAP_getNpcRoteto(FmapNpc *npc, f32 *x, f32 *y, f32 *z)
{
    s32 type;
    if (npc == NULL) return 0;
    type = npc->type;
    if (type < 3) {
        if (type >= 0) {
            if (x != NULL) *x = npc->rot[0];
            if (y != NULL) *y = npc->rot[1];
            if (z != NULL) *z = npc->rot[2];
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getNpcRoteto2);

/* from ovl/bmap/work/n033/FMAP_setNpcAnime.c */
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
            func_0052E820(npc->animWork, anime, mode, speed, start);
            npc->animeNext = anime;
        }
    }
    return prev;
}

/* from ovl/bmap/work/n034/FMAP_getNpcAnime.c */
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

/* from ovl/bmap/work/n034/FMAP_chkNpcAnimeIsEnd.c */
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

/* from ovl/bmap/work/n034/FMAP_setNpcModel.c */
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

/* from ovl/bmap/work/n034/FMAP_getNpcModel.c */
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_chkNpcLoadIsEnd);

/* from ovl/bmap/work/n034/FMAP_chkNpcAtari.c */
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
    return func_00521C80(pos, npc, outY, 3) != 0;
}

/* from ovl/bmap/work/n034/func_0052ACC0.c */
/* Steps over one command of a map event stream (0x14, 0xC, 4 or 8 bytes); returns the next command. */
u16 *func_0052ACC0(u16 *cmd)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052AD10);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052AE28);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052AF58);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052B798);

/* from ovl/bmap/work/n035/FMAP_chkNpcIdoHosei.c */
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
    return func_005227C8(hit, move, pos, (f32 *)npc, 3);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcLookAtNpc);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcLookAtNpc2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcLookAtPos);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcLook);

/* from ovl/bmap/work/n036/FMAP_chkNpcLookAtIsEnd.c */
/* Returns 1 when the NPC has finished turning. */
s32 FMAP_chkNpcLookAtIsEnd(FmapNpc *npc)
{
    if (npc->flags & 2) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcMoveXZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcSlidXZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcShiftXYZ);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcMoveNPC);

/* from ovl/bmap/work/n037/FMAP_setNpcStop.c */
/* Stops the NPC's current move (clears the moving flag). */
s32 FMAP_setNpcStop(FmapNpc *npc)
{
    if (npc == NULL) {
        return 0;
    }
    npc->flags &= ~4;
    return 1;
}

/* from ovl/bmap/work/n037/FMAP_chkNpcMoveIsEnd.c */
/* Returns 1 when the NPC has no move or turn in progress. */
s32 FMAP_chkNpcMoveIsEnd(FmapNpc *npc)
{
    return (npc->flags & 0xFC) == 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setNpcMoveOFF);

/* from ovl/bmap/work/n037/FMAP_setNpcMoveAUTO.c */
/* Gives the NPC back to its automatic movement (clears the scripted-move flag). */
s32 FMAP_setNpcMoveAUTO(FmapNpc *npc)
{
    if (npc == NULL) {
        return 0;
    }
    npc->flags &= ~0x800;
    return 1;
}

/* from ovl/bmap/work/recovered/FMAP_getCokpitID.c */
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
        for (i = 0; D_0058DD30[i].msNo != -1 && D_0058DD30[i].msNo != key; i++) {
        }
        {
            register s32 rank __asm__("$5");
            register s32 base __asm__("$3");
            register s32 cockpit __asm__("$2");

            rank = D_0058DD20[id - 0x453];
            base = D_0058DD30[i].cokpit;
            __asm__ ("" : "+r"(rank), "+r"(base));
            cockpit = base + rank * 2;
            return cockpit;
        }
    }
    if ((u16)(id - 0x45E) < 29) {
        key = GLB_DATA->unk1DA8[id - 0x45E].unk52[0];
        for (i = 0; D_0058DD30[i].msNo != -1 && D_0058DD30[i].msNo != key; i++) {
        }
        {
            register s32 rank __asm__("$5");
            register s32 base __asm__("$3");
            register s32 cockpit __asm__("$2");

            rank = D_0058DD20[id - 0x453];
            base = D_0058DD30[i].cokpit;
            __asm__ ("" : "+r"(rank), "+r"(base));
            cockpit = base + rank * 2;
            __asm__ ("" : "+r"(cockpit));
            return cockpit + 10;
        }
    }
    return (s16)(id - 0x47B);
}

/* from ovl/bmap/work/n037/func_0052C458.c */
/* Sets up a map model object from its data block (animation, textures, then the model, particle or scene) and attaches its shadow model. */
void func_0052C458(FmapModelObj *obj, u8 *data)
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
            obj->texHandle = func_00533588(data + (obj->animSize + 0x84), -1);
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
        obj->handle = func_005333A0(data + (obj->animSize + obj->texSize + 0x84), tex, -1);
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
        obj->handle = func_005330B0(data + (obj->animSize + obj->texSize + 0x84), tex, -1);
    } else {
        obj->handle = func_005331F0(kage, -1);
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
    func_0052E820((FmapAnimBlend *)&obj->animWork, obj->animeInit, 1, 1.0f, ((FmapB3dModelAnim *)model)->time);

    /* shadow model: a per-id table entry first, else by character kind */
    for (i = 0; D_005875E8[i].id != -1; i++) {
        if (D_005875E8[i].id == obj->id) {
            break;
        }
    }
    if (D_005875E8[i].id == -1) {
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
            obj->kage = func_005331F0(kage, -1);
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
        switch (D_005875E8[i].type) {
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
            obj->kage = func_005331F0(kage, -1);
            obj->node = D_005875E8[i].node;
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

/* from ovl/bmap/work/recovered/func_0052CAC8.c */
/* Updates a map model object: places its model/particle/effect at the object's position (wrapping on loop maps), its shadow and its animation. */
void func_0052CAC8(FmapModelObj *obj, u8 noAnim)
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
        if (D_00587F2F & 2) {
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
            if (obj->pos[0] - FMAP_glb_player.pos[0] > D_00630BE8) {
                v->x = obj->pos[0] - D_00630BE0;
            } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_00630BE8) {
                v->x = D_00630BE0 + obj->pos[0];
            } else {
                v->x = obj->pos[0];
            }
            v->y = obj->pos[1];
            if (obj->pos[2] - FMAP_glb_player.pos[2] > D_00630BEC) {
                v->z = obj->pos[2] - D_00630BE4;
            } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_00630BEC) {
                v->z = D_00630BE4 + obj->pos[2];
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
        if (func_00532248(obj->cond)) {
            if (obj->handle == -1) {
                id = obj->id;
                if (obj->id >= 0x779) {
                    obj->handle = -2;
                    break;
                }
                for (i = 0; D_00586FF8[i].id != -1 && D_00586FF8[i].id != (s16)id; i++) {
                }
                if ((u16)(D_00586FF8[i].param + 1) < 2) {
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
                    eff->unk1 = D_00586FF8[i].param - 1;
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
        if (func_00532248(obj->cond)) {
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
                    for (i = 0; D_00587510[i].id != -1 && D_00587510[i].id != obj->id; i++) {
                    }
                    obj->handle = MEFFECT_EffectStart(4);
                    smoke = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
                    smoke->unk14 = D_00587510[i].param;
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

            if (obj->handle != -1 && !(obj->kage & 0x8000) && func_00532248(obj->cond)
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
                    while (kage->matrix->pos.x - obj->pos[0] > D_00630BE0) {
                        kage->matrix->pos.x -= D_00630BE0;
                    }
                    while (kage->matrix->pos.x - obj->pos[0] < -D_00630BE0) {
                        kage->matrix->pos.x += D_00630BE0;
                    }
                    while (kage->matrix->pos.z - obj->pos[2] > D_00630BE4) {
                        kage->matrix->pos.z -= D_00630BE4;
                    }
                    while (kage->matrix->pos.z - obj->pos[2] < -D_00630BE4) {
                        kage->matrix->pos.z += D_00630BE4;
                    }
                }
                sceVu0UnitMatrix(m);
                if (obj->node == -1 || !(obj->node & 0x4000)) {
                    pos[0] = kage->matrix->pos.x;
                    pos[1] = height;
                    alt = NULL;
                    pos[2] = kage->matrix->pos.z;
                    face = func_005232F0(pos, &height);
                    if (face == NULL) {
                        pos[0] = obj->pos[0];
                        pos[1] = obj->pos[1];
                        pos[2] = obj->pos[2];
                        face = alt = func_005232F0(pos, &height);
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
                            face2 = func_005232F0(pos, NULL);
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
                    if (obj->pos[0] - FMAP_glb_player.pos[0] > D_00630BE8) {
                        kage->matrix->pos.x = kage->matrix->pos.x - D_00630BE0;
                    } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_00630BE8) {
                        kage->matrix->pos.x = kage->matrix->pos.x + D_00630BE0;
                    }
                    if (obj->pos[2] - FMAP_glb_player.pos[2] > D_00630BEC) {
                        kage->matrix->pos.z = kage->matrix->pos.z - D_00630BE4;
                    } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_00630BEC) {
                        kage->matrix->pos.z = kage->matrix->pos.z + D_00630BE4;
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
        if (D_00587F2F & 2) {
            if (!(noAnim & 1) && obj->handle != -1
                && ((u16)obj->id - 0x491 < 10U || (u16)obj->id - 0x469 < 11U)) {
                model = (FmapB3dModel *)B3D_GetModel(obj->handle);
                func_0052E308(&obj->animWork);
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
            if (func_00532248(obj->cond)) {
                if (!(noAnim & 1)) {
                    func_0052E308(&obj->animWork);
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
                        if (obj->pos[0] - FMAP_glb_player.pos[0] > D_00630BE8) {
                            v->x = obj->pos[0] - D_00630BE0;
                        } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_00630BE8) {
                            v->x = D_00630BE0 + obj->pos[0];
                        } else {
                            v->x = obj->pos[0];
                        }
                        v->y = obj->pos[1];
                        switch (obj->id) {
                        case 0x2E4:
                        case 0x2E5:
                            v->y += func_00526790(obj->id);
                            break;
                        }
                        if (obj->pos[2] - FMAP_glb_player.pos[2] > D_00630BEC) {
                            v->z = obj->pos[2] - D_00630BE4;
                        } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_00630BEC) {
                            v->z = D_00630BE4 + obj->pos[2];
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052DD68);

/* from ovl/bmap/work/recovered/func_0052DDE0.c */
/* Releases the map's finished effects and their unused sozai; returns whether any effect slot was in use. */
s32 func_0052DDE0(void)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052DF90);

/* from ovl/bmap/work/n039/func_0052E240.c */
/* Returns the animation number of animation kind `kind` for map model id `id` (-1 when the id has no animations). */
s16 func_0052E240(s16 id, s16 kind)
{
    switch (FMAP_ChkID(id)) {
    case 1:
        return kind + 5000;
    case 0:
    case 4:
        if (id >= 60) {
            return D_005868D8[id - 1] * 86 + (s16)(kind + 5020);
        }
        return D_0059BAC0[id - 1] * 86 + kind + 5794;
    default:
        return -1;
    }
}

/* from ovl/bmap/work/n039/func_0052E308.c */
/* Advances an animation blend slot by one frame: finishes the blend into the next animation, resolves animation handles, plays sound cues and wraps or clamps the animation times. */
void func_0052E308(FmapAnimBlend *anim)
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
                    slot = func_0052F120(1);
                    if (slot != -1) {
                        func_0052F780(slot, D_0059C058[anim->next - 5000]);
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
                slot = func_0052F120(1);
                if (slot != -1) {
                    func_0052F780(slot, D_0059C058[anim->cur - 5000]);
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

/* from ovl/bmap/work/n040/func_0052E820.c */
/* Requests animation `id` on an animation blend slot: mode 1 forces a restart, a blend time of 999 means "use the table default", short blends switch at once; returns the current animation. */
s32 func_0052E820(FmapAnimBlend *anim, s32 id, s32 mode, f32 speed, f32 blendTime)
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
            blendTime = D_00586780[(id - 5020) % 86];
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052EA70);

/* from ovl/bmap/work/n040/func_0052F120.c */
/* Finds the first run of `num` free split-model slots (from slot 6 on); returns its first slot or -1. */
s16 func_0052F120(s16 num)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F200);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F6F8);

/* from ovl/bmap/work/n041/func_0052F750.c */
/* Sets split-load slot `no` to file `fileNo` (no MS model). */
void func_0052F750(s16 no, s32 fileNo, s16 arg2)
{
    func_0052F7D8(no, fileNo, -1, arg2);
}

/* from ovl/bmap/work/n041/func_0052F780.c */
/* Sets split-load slot `no` to file `fileNo` (no MS model, no extra parameter). */
void func_0052F780(s16 no, s32 fileNo)
{
    func_0052F7D8(no, fileNo, -1, -1);
}

/* from ovl/bmap/work/n041/func_0052F7A8.c */
/* Sets split-load slot `no` to MS model `msNo` (no file). */
void func_0052F7A8(s16 no, s16 msNo)
{
    func_0052F7D8(no, -1, msNo, -1);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052F7D8);

/* from ovl/bmap/work/n041/func_0052FCA0.c */
/* Releases split-load slots 63 down to 0 (mode 0) or down to 1 (mode 1). */
void func_0052FCA0(u8 mode)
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
        func_0052F780(i, -1);
    }
}

/* from ovl/bmap/work/n041/func_0052FD20.c */
/* Returns 1 when no split load is busy (every slot idle, loaded or finished). */
s32 func_0052FD20(void)
{
    u32 i;

    if (D_00587F2E) {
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052FD90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0052FDC8);

/* from ovl/bmap/work/n042/func_00530258.c */
/* Per-frame camera update of the field map: runs the camera mode's handler once the map is ready. */
void func_00530258(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s8 mode;
    s32 unused[4];   /* unused local of the original: gives the 0x30 stack frame */

    if (func_00534038(work->unk68) != 0) {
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
        func_005302E0();
    } else {
        func_00530F40();
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005302E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00530F40);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00531600);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00532248);

/* from ovl/bmap/work/n046/func_00532400.c */
/* Returns the handle of the first model in the list whose number (cond[1] without bit 15) is no, or 0. */
s32 func_00532400(s32 handle, s32 no)
{
    FmapModelObj *obj;

    for (; func_00534038(handle) == 0; handle = func_00534040(handle)) {
        obj = func_00533FF8(handle);
        if ((obj->cond[1] & ~0x8000) == no) {
            return handle;
        }
    }
    return 0;
}

/* from ovl/bmap/work/n046/FMAP_MdlSerch.c */
/* Finds the model in the list matching number, model id and kind (-1 = any); NULL if none. */
u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind)
{
    FmapModelObj *obj;

    for (; func_00534038(list) == 0; list = func_00534040(list)) {
        obj = func_00533FF8(list);
        if ((no == -1 || (obj->cond[1] & ~0x8000) == no) && (id == -1 || obj->id == id)
            && (kind == -1 || (s16)obj->cond[2] == kind)) {
            return (u8 *)obj;
        }
    }
    return NULL;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_AnHandleSerch);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_TxHandleSerch);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_MlHandleSerch);

/* from ovl/bmap/work/n046/FMAP_getModelTaikei.c */
/* Returns the body type (taikei) of model id, or -1 when the id is not a plain model id. */
s32 FMAP_getModelTaikei(s16 id)
{
    if (FMAP_ChkID(id) != 0) {
        return -1;
    }
    return D_005868D8[id - 1];
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00532750);

/* from ovl/bmap/work/n047/func_00532F68.c */
/* Deletes the field map's lights (3 on maps 0x298-0x2CC, else 2), its camera and its scene. */
s32 func_00532F68(void)
{
    FmapTaskWork *work;
    s16 lightCount;
    s16 i;

    lightCount = 2;
    if (D_00587F34 >= 0x298 && D_00587F34 <= 0x2CC) {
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

/* from ovl/bmap/work/n047/func_005330B0.c */
/* Registers a model in a B3D model slot: the given slot, or (slot == -1) the first free one of the slot bitmap; marks the slot used and counts it. */
s32 func_005330B0(B3dChunkHeader *data, s32 texDicHandle, s32 slot)
{
    s16 i;
    s16 bit;

    if (slot == -1) {
        for (i = 0; i < 16; i++) {
            if (D_00630C70[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C70[i] >> bit) & 1)) {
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
    D_00587E60[slot]++;
    D_00630C70[(s16)(slot / 8)] |= 1 << (slot % 8);
    return B3D_SetModel(data, texDicHandle, slot + 0x1A);
}

/* from ovl/bmap/work/n048/func_005331F0.c */
/* Clones model id into a free (or the given) model handle from the 0x1A.. pool and returns the result. */
s32 func_005331F0(s32 id, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 16; i++) {
            if (D_00630C70[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C70[i] >> bit) & 1)) {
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
    D_00587E60[handle]++;
    D_00630C70[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_CloneModel(id, handle + 0x1A);
}

/* from ovl/bmap/work/n048/func_00533320.c */
/* Frees a model handle of the 0x1A.. pool (clears its bitmap bit, drops its use count) and deletes the model. */
s32 func_00533320(s32 handle)
{
    handle -= 0x1A;
    D_00630C70[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_00587E60[handle]--;
    return B3D_DelModel(handle + 0x1A);
}

/* from ovl/bmap/work/n048/func_005333A0.c */
/* Sets up a particle under a free (or the given) handle from the 0xC.. pool, resets its frame and returns the handle. */
s32 func_005333A0(B3dChunkHeader *data, s32 texDicHandle, s32 handle)
{
    s16 i;
    s16 bit;
    B3dParticle *particle;
    B3dMatrix *matrix;

    if (handle == -1) {
        for (i = 0; i < 1; i++) {
            if (D_00630C80[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C80[i] >> bit) & 1)) {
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
    D_00630C80[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    handle += 0xC;
    B3D_SetParticle(data, texDicHandle, handle);
    particle = B3D_GetParticle(handle);
    particle->unkC = ((FmapTaskWork *)FMAP_glb_task_info->state)->unk58[D_0058DB40];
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

/* from ovl/bmap/work/n048/func_00533560.c */
/* Deletes a particle and returns its handle. */
s32 func_00533560(s32 handle)
{
    B3D_DelParticle(handle);
    return handle;
}

/* from ovl/bmap/work/n048/func_00533588.c */
/* Registers a texture dictionary under a free (or the given) handle from the 0x42.. pool. */
s32 func_00533588(B3dChunkHeader *data, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 5; i++) {
            if (D_00630C88[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C88[i] >> bit) & 1)) {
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
    D_00587E20[handle]++;
    D_00630C88[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_SetTextureDictionary(data, handle + 0x42);
}

/* from ovl/bmap/work/recovered/func_005336B8.c */
s32 func_005336B8(s32 handle)
{
    handle -= 0x42;
    D_00630C88[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_00587E20[handle]--;
    return B3D_DelTextureDictionary(handle + 0x42);
}

/* from ovl/bmap/work/n048/FMAP_B3D_SetAnimation.c */
/* Registers an animation under a free (or the given) handle from the 0x17.. pool. */
s32 FMAP_B3D_SetAnimation(B3dChunkHeader *chunk, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 8; i++) {
            if (D_00630C90[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_00630C90[i] >> bit) & 1)) {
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
    D_00587EE0[handle]++;
    D_00630C90[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_SetAnimation(chunk, handle + 0x17);
}

/* from ovl/bmap/work/n048/FMAP_B3D_DelAnimation.c */
/* Frees an animation handle of the 0x17.. pool and deletes the animation. */
s32 FMAP_B3D_DelAnimation(s32 handle)
{
    handle &= 0x7FFF;
    handle -= 0x17;
    D_00630C90[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_00587EE0[handle]--;
    return B3D_DelAnimation(handle + 0x17);
}

/* from ovl/bmap/work/n048/FMAP_LDMS_SetModel.c */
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
    D_0058EBD8[no] = result;
    D_0058EBE8[no] = modelId;
    D_0058EBF0[no] = flags;
    D_0058EBF8[no] = 0xFF;
    return result;
}

/* from ovl/bmap/work/n049/FMAP_LDMS_RemoveModel.c */
/* Removes field model slot no and resets its cached flags, light id and light mode. */
void FMAP_LDMS_RemoveModel(u8 no)
{
    LDMS_RemoveModel(no, D_0058EBF0[no]);
    D_0058EBF0[no] = 7;
    D_0058EBE8[no] = 0xFF;
    D_0058EBF8[no] = 0xFF;
}

/* from ovl/bmap/work/n049/FMAP_LDMS_LightModelDisp.c */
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
    if (D_0058EBE8[no] != lightNo || D_0058EBF8[no] != mode) {
        LDMS_LightModelDisp(no, lightNo, disp, mode);
        D_0058EBF8[no] = mode;
    }
}

/* from ovl/bmap/work/n049/func_00533B48.c */
/* Initialises the field memory pool: handle table of handleNum entries, then one free block and an end marker. */
void func_00533B48(s32 size, s16 handleNum)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    s32 *table = D_005A6BB0;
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

void func_00533BE8(void) {
}

/* from ovl/bmap/work/n049/func_00533BF0.c */
/* Allocates size bytes from the field memory pool (first fit, splitting the free block) and returns its handle; hangs when full. */
u16 func_00533BF0(u32 size, s16 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap = (u8 *)&D_005A6BB0[work->handleNum];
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
                block->handle = func_00533F18(offset, handle);
                return block->handle;
            }
            if (freeSize == size) {
                block->handle = func_00533F18(offset, handle);
                return block->handle;
            }
        }
        offset = block->next;
        block = (FmapMemBlock *)(heap + offset);
    }
    while (1) {
    }
}

/* from ovl/bmap/work/n049/func_00533CF0.c */
/* Frees a field memory block given by handle or by data address, merging it with free neighbours; returns 0 if unused. */
s32 func_00533CF0(s32 handle)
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
    heap = (u8 *)D_005A6BB0;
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

/* from ovl/bmap/work/n049/func_00533E18.c */
/* Compacts the field memory pool by one step: moves the first used block that follows a free block down into it. */
void func_00533E18(void)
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

    heap = (u8 *)&D_005A6BB0[work->handleNum];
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
                D_005A6BB0[block->handle] = offset;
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

/* from ovl/bmap/work/n049/func_00533F18.c */
/* Stores a block offset in the field memory handle table; handle -1 takes the first free handle from 1 on. */
u16 func_00533F18(s32 offset, s16 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    s32 *table = D_005A6BB0;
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

/* from ovl/bmap/work/n049/FMAP_maddress.c */
/* Returns the data address of field memory handle no (just after its block header), or -1 if unused. */
FmapMapData *FMAP_maddress(s16 no)
{
    s32 *table = D_005A6BB0;
    s32 offset = table[no];
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap;

    if (offset == -1) {
        return (FmapMapData *)offset;
    }
    heap = (u8 *)&table[work->handleNum];
    return (FmapMapData *)(heap + offset + sizeof(FmapMemBlock));
}

/* from ovl/bmap/work/n050/func_00533FF8.c */
/* Resolves a list handle: a small number is a map number (looked up), anything else is already a pointer. */
void *func_00533FF8(s32 handle)
{
    if ((u32)(handle - 1) < 0xFFFFF) {
        return FMAP_maddress(handle);
    }
    return (void *)handle;
}

/* from ovl/bmap/work/n050/func_00534038.c */
/* Returns 1 if a list handle is the end of the list (0). */
s32 func_00534038(s32 handle)
{
    return handle == 0;
}

/* from ovl/bmap/work/n050/func_00534040.c */
/* Returns the handle of the next element after `handle`. */
s32 func_00534040(s32 handle)
{
    return ((FmapListNode *)func_00533FF8(handle))->next;
}

/* from ovl/bmap/work/n050/func_00534060.c */
/* Inserts element `handle` at the head of the doubly linked list `*list`. */
void func_00534060(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_00533FF8(handle);
    if (*list != 0) {
        ((FmapListNode *)func_00533FF8(*list))->prev = handle;
    }
    node->prev = 0;
    node->next = *list;
    *list = handle;
}

/* from ovl/bmap/work/n050/func_005340C8.c */
/* Unlinks element `handle` from the doubly linked list `*list`. */
void func_005340C8(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_00533FF8(handle);
    if (node->prev != 0) {
        ((FmapListNode *)func_00533FF8(node->prev))->next = node->next;
    } else {
        *list = node->next;
    }
    if (node->next != 0) {
        ((FmapListNode *)func_00533FF8(node->next))->prev = node->prev;
    }
}

/* from ovl/bmap/work/n050/FMAP_DISC_RegistReadFile.c */
/* Starts reading file `fileId` unless a read or cancel of the same file is still pending (then returns -1). */
s8 FMAP_DISC_RegistReadFile(u16 fileId, u8 type, u32 arg2)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if ((D_00626BB0[i] != -1 || D_00626BC0[i] != -1) && fileId == D_00626BD0[i]) {
            return -1;
        }
    }
    return _DISC_RegistReadFile(fileId, type, arg2);
}

/* from ovl/bmap/work/n050/func_005341D8.c */
/* Clears the table of pending read cancels. */
void func_005341D8(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        D_00626BB0[i] = -1;
        D_00626BC0[i] = -1;
    }
}

/* from ovl/bmap/work/n050/func_00534228.c */
/* Advances the pending read cancels: issues cancels that the disc accepted, and drops the ones that have finished. */
void func_00534228(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if (D_00626BB0[i] != -1 && DISC_ReadCancel(D_00626BB0[i]) != -2) {
            D_00626BC0[i] = D_00626BB0[i];
            D_00626BB0[i] = -1;
        }
        if (D_00626BC0[i] != -1) {
            if ((s16)DISC_CancelChk(D_00626BC0[i]) != 0) {
                D_00626BC0[i] = -1;
            }
        }
    }
}

/* from ovl/bmap/work/n051/FMAP_DISC_ReadCancelIsEnd.c */
/* Returns 1 when no cancelled disc read is still pending in either cancel list. */
s32 FMAP_DISC_ReadCancelIsEnd(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if (D_00626BB0[i] != -1 || D_00626BC0[i] != D_00626BB0[i]) {
            return 0;
        }
    }
    return 1;
}

/* from ovl/bmap/work/n051/FMAP_DISC_ReadCancel.c */
/* Cancels a disc read; if the cancel is deferred, remembers the read id and file in a free slot. */
void FMAP_DISC_ReadCancel(s16 readId, s16 fileNo)
{
    s16 i;

    switch (DISC_ReadCancel(readId)) {
    case -1:
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (D_00626BB0[i] == -1 && D_00626BC0[i] == -1) {
                D_00626BC0[i] = readId;
                D_00626BD0[i] = fileNo;
                return;
            }
        }
        break;
    case -2:
        for (i = 0; i < 8; i++) {
            if (D_00626BB0[i] == -1 && D_00626BC0[i] == -1) {
                D_00626BB0[i] = readId;
                D_00626BD0[i] = fileNo;
                return;
            }
        }
        break;
    }
}

/* from ovl/bmap/work/n051/FMAP_sakiyomi_open.c */
/* Starts the preload ("sakiyomi") task and clears its request tables. */
void FMAP_sakiyomi_open(void)
{
    Task *task;

    task = SYS_RgstTask(func_00534810, 0x90, 0x18);
    task->state[0] = 0;
    FMAP_glb_task_saki_info = (s32)task;
    func_005341D8();
    func_00534568();
}

/* from ovl/bmap/work/n051/FMAP_sakiyomi_close.c */
/* Stops the preload task: deletes it now if no cancelled read is pending, else asks it to finish. */
void FMAP_sakiyomi_close(void)
{
    u8 *state;

    state = ((Task *)FMAP_glb_task_saki_info)->state;
    func_00534BE0();
    if (FMAP_DISC_ReadCancelIsEnd()) {
        *state = 0xFF;
        SYS_DelTask((Task *)FMAP_glb_task_saki_info);
        FMAP_glb_task_saki_info = 0;
    } else {
        *state = 0xFE;
    }
}

/* from ovl/bmap/work/port/FMAP_sakiyomi_closeIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 FMAP_sakiyomi_closeIsEnd(void)
{
    return FMAP_glb_task_saki_info == 0;
}

/* from ovl/bmap/work/n051/func_00534568.c */
/* Empties the preload task's request list. */
void func_00534568(void)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005345C0);

/* from ovl/bmap/work/n051/func_00534810.c */
/* Preload task: services the next pending request round-robin and handles the close request. */
void func_00534810(Task *task)
{
    FmapSakiWork *work;
    s16 i;

    func_00534228();
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        s16 cur = work->cur;

        if (work->fileNo[cur] != -1 && work->readId[cur] != -2) {
            func_005345C0(cur);
            break;
        }
        work->cur++;
        if (work->cur >= 20) {
            work->cur = 0;
        }
    }
    switch (work->state) {
    case 0xFE:
        func_00534BE0();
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

/* from ovl/bmap/work/n051/func_00534920.c */
/* Queues a file for preloading unless it is already loaded/split or already queued. */
void func_00534920(s16 fileNo, s16 mode)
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

/* from ovl/bmap/work/recovered/func_00534A38.c */
/* Removes a file from the preload list, finishing (open/expand) or cancelling its disc read. */
void func_00534A38(s16 fileNo)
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

/* from ovl/bmap/work/n052/func_00534BE0.c */
/* Removes every file from the preload list. */
void func_00534BE0(void)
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
            func_00534A38(work->fileNo[i]);
        }
    }
}

/* from ovl/bmap/work/n052/func_00534C68.c */
/* Returns 1 while a file of the preload list is still loading; finishes and frees a loaded entry. */
s32 func_00534C68(s16 fileNo)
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

/* from ovl/bmap/work/n052/func_00534DA0.c */
/* Returns 1 when every request of the preload list has finished loading (or the list is empty). */
s32 func_00534DA0(void)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00534E18);

/* from ovl/bmap/work/n052/func_00534F98.c */
/* Projects vec onto the direction of axis: out = normalize(axis) * dot(vec, normalize(axis)). */
void func_00534F98(f32 out[4], f32 vec[4], f32 axis[4])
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00535010);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00535298);

/* from ovl/bmap/work/n053/FMAP_MoveAutoOFF.c */
/* Turns automatic player movement off (sets flag 0x40 of the field map task). */
void FMAP_MoveAutoOFF(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->flags |= 0x40;
}

/* from ovl/bmap/work/n053/FMAP_MoveAutoON.c */
/* Turns automatic player movement back on (clears flag 0x40 of the field map task). */
void FMAP_MoveAutoON(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->flags &= ~0x40;
}

/* from ovl/bmap/work/n053/FMAP_PreloadObj.c */
/* Starts preloading the model file(s) of map object `id` (file chosen by the id's group). */
void FMAP_PreloadObj(s16 id, s8 mode)
{
    s16 no;
    s16 i;

    switch (FMAP_ChkID(id)) {
    case 0:
    case 4:
        func_00534920(D_0059BB00[id - 1], mode);
        break;
    case 12:
        func_00534920(0x637C, mode);
        break;
    case 10:
        func_00534920(D_0059BAB8[id - 0x2E4], mode);
        break;
    case 5:
        func_00534920(0x4ED3, mode);
        break;
    case 3:
        no = -1;
        for (i = 0; D_00586A18[i].id != -1; i++) {
            if (D_00586A18[i].id == id) {
                no = D_00586A18[i].no;
                break;
            }
        }
        if (no == -1) {
            no = 1;
            if (id <= 0x86A) {
                no = 0;
            }
        }
        func_00534920(D_0059BFE0[no], mode);
        break;
    case 8:
        func_00534920(D_0059BFF0[FMAP_getCokpitID(id)].face0, mode);
        if (D_0059BFF0[FMAP_getCokpitID(id)].face1 != -1) {
            func_00534920(D_0059BFF0[FMAP_getCokpitID(id)].face1, mode);
        }
        break;
    case 7:
        func_00534920(D_0059C058[id - 0x1388], mode);
        break;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005357D8);

/* from ovl/bmap/work/n053/FMAP_CreateObj.c */
/* Creates map object `id` now if the field map is loaded, otherwise queues it for later creation. */
void FMAP_CreateObj(s16 id)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        if (work != NULL && FMAP_maddress(work->unk68) != NULL) {
            func_005357D8(id);
            return;
        }
    }
    D_00630BF0[D_00587F2C++] = id;
}

/* from ovl/bmap/work/n053/FMAP_CreateObjStatAll.c */
/* Returns 1 once every requested map object has been created (nothing left loading). */
s32 FMAP_CreateObjStatAll(void)
{
    FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    return func_0052FD20() == 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00535A28);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_DeleteObj);

/* from ovl/bmap/work/port/FMAP_PreloadObjCancelAll.c */
/* Removes the fade task and its resources. */
void FMAP_PreloadObjCancelAll(void)
{
    func_00534BE0();
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setSceneModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setLocateModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setLocateModelXYZ);

/* from ovl/bmap/work/recovered/FMAP_setRotetoModelXYZ.c */
/* Rotates NPC/model `id` of the current field map to angles (x, y, z). */
void FMAP_setRotetoModelXYZ(s16 id, f32 x, f32 y, f32 z)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapModelObj *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_0052A270(map->unk88, -1, id, -1, -1);
    if (npc != NULL) {
        npc->rot[0] = x;
        npc->rot[1] = y;
        npc->rot[2] = z;
        npc->flags |= 0xA00;
    }
    mdl = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        mdl->rot[0] = x;
        mdl->rot[1] = y;
        mdl->rot[2] = z;
        func_0052CAC8(mdl, 1);
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setRotetoModelQut);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setTurnModel1);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setTurnModel2);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setTurnModel3);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setTurnModel4);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_statTurnModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_playMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_playKihonMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_seekMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_cancelMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_taikiMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_statMotionModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_playNeckModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_cancelNeckModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_statNeckModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setWalkModel);

/* from ovl/bmap/work/recovered/FMAP_setRunModel.c */
/* Makes NPC `model` run to gate point `gate` at the running speed of its area. */
void FMAP_setRunModel(s16 model, s16 gate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapGatePoint *point;
    f32 speed;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_0052A270(map->unk88, -1, model, -1, -1);
    if (npc == NULL) {
        return;
    }
    point = func_0052A3B8(map->unk88, gate, -1);
    if (point == NULL) {
        return;
    }
    switch (FMAP_ChkID(model)) {
    case 0:
        speed = 0.180000007f;
        break;
    case 1:
    case 10:
        speed = 1.48114276f;
        break;
    }
    FMAP_setNpcMoveXZ(npc, point->pos[0], point->pos[2], speed);
    npc->flags |= 0x300;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setFlyModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setFlyModel4);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_statMoveModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setFaceModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setKageModel);

/* from ovl/bmap/work/recovered/FMAP_TaskSleepOn.c */
void FMAP_TaskSleepOn(void)
{
    D_00587F2F |= 2;
}

/* from ovl/bmap/work/n056/FMAP_TaskSleepOff.c */
/* Clears the field map task's sleep flag (bit 1). */
void FMAP_TaskSleepOff(void)
{
    D_00587F2F &= ~2;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_DisebleKorijyon);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005378D0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_worldMoveLimit);

/* from ovl/bmap/work/n057/FMAP_worldMoveLimitCancel.c */
/* Removes the world move limit. */
void FMAP_worldMoveLimitCancel(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    work->unkF6 = -1;
    work->unkF5 = 0;
}

/* from ovl/bmap/work/n057/FMAP_worldTimeLimit.c */
/* Sets a world time limit of `sec` seconds (stored in frames). */
void FMAP_worldTimeLimit(s16 sec)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    work->unk104 = sec * 60 / SYS_GetVsyncVal();
}

/* from ovl/bmap/work/n057/FMAP_worldTimeLimitCancel.c */
/* Removes the world time limit. */
void FMAP_worldTimeLimitCancel(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->unk104 = -1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00537A60);

/* from ovl/bmap/work/n057/FMAP_getCharaALL.c */
/* Collects the ids of all characters on the current map into `list` (ended by -1). */
void FMAP_getCharaALL(s16 *list)
{
    func_00537A60(list, NULL);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getModelHandle);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getModelHandle2);

/* from ovl/bmap/work/n058/FMAP_getAnimeHandle.c */
/* Returns the animation handle of animation `id` (without the flag bit). */
s32 FMAP_getAnimeHandle(s16 id)
{
    return FMAP_AnHandleSerch(id) & 0x7FFF;
}

/* from ovl/bmap/work/n058/FMAP_CameraClearColor.c */
/* Sets the field camera's clear (background) color. */
void FMAP_CameraClearColor(u8 r, u8 g, u8 b)
{
    D_00587F20 = r;
    D_00587F21 = g;
    D_00587F22 = b;
}

/* from ovl/bmap/work/n058/FMAP_setIdoScriptModel.c */
/* Attaches model `id` to the move script `script` (-1 detaches it from every script). */
void FMAP_setIdoScriptModel(s16 id, s16 script)
{
    if (script == -1) {
        func_0052AD10(-1, id);
    } else {
        func_0052AE28(script, id);
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_setEyeLightModel);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_getSpeed);

/* from ovl/bmap/work/recovered/FMAP_setNomalCameraTarget.c */
void FMAP_setNomalCameraTarget(s16 bgNo)
{
    D_006591F8 = bgNo;
}

/* from ovl/bmap/work/n058/func_00537E60.c */
/* Returns the message number for the current game mode in the save data (-1 for none). */
s16 func_00537E60(void)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventSetTyakuriku);

/* from ovl/bmap/work/recovered/FMAP_IventStatTyakuriku.c */
/* Returns 1 once the landing event started by FMAP_IventSetTyakuriku has finished. */
s32 FMAP_IventStatTyakuriku(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00537E60();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        if (func_0052FD20() == 0) {
            return 0;
        }
        return FMAP_statMoveModel(msNo) == 0;
    case 0x81:
    case 0x82:
        return D_00587F32 != 3;
    default:
        return 0;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventSetOriru);

/* from ovl/bmap/work/n059/FMAP_IventStatOriru.c */
/* Returns 1 once the ship sent off by FMAP_IventSetOriru has stopped moving. */
s32 FMAP_IventStatOriru(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00537E60();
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventSetToujyo);

/* from ovl/bmap/work/n059/FMAP_IventStatToujyo.c */
/* Returns 1 once the ship called by FMAP_IventSetToujyo has arrived (and removes the temporary ship model). */
s32 FMAP_IventStatToujyo(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00537E60();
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

/* from ovl/bmap/work/recovered/FMAP_IventSetRiriku.c */
void FMAP_IventSetRiriku(s16 msNo)
{
    FmapNpc *npc;

    if (msNo == -1) {
        msNo = func_00537E60();
    }
    switch (GLB_DATA->unkB8F) {
    case 0x81:
    case 0x82:
        D_00587F32 = 1;
        break;
    case 0:
    case 1:
    case 2:
    default:
        npc = (FmapNpc *)func_0052A270(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, msNo, -1, -1);
        if (npc != NULL) {
            npc->flags |= 0xa40;
        }
        break;
    }
}

/* from ovl/bmap/work/recovered/FMAP_IventStatRiriku.c */
/* Returns 1 once the take-off of ship `msNo` (default: the current ship) has finished. */
s32 FMAP_IventStatRiriku(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_00537E60();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(msNo) == 0;
    case 0x81:
    case 0x82:
        return D_00587F32 != 1;
    default:
        return 1;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_IventSetUtyuido);

/* from ovl/bmap/work/recovered/FMAP_IventStatUtyuido.c */
/* Event status check for the space-move event: returns 1 when the event may proceed. */
s32 FMAP_IventStatUtyuido(s16 model)
{
    if (model == -1) {
        model = func_00537E60();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(model) == 0;
    case 0x81:
    case 0x82:
        return D_00587F32 != 5;
    }
    return 1;
}

/* from ovl/bmap/work/n060/FMAP_mapMsFree.c */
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

/* from ovl/bmap/work/n060/FMAP_MS_close.c */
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

/* from ovl/bmap/work/n060/FMAP_getTargetColor.c */
/* Looks up the target color of an id in the effect table (0 when it has none). */
s32 FMAP_getTargetColor(s16 id)
{
    s16 i;
    s16 color;

    for (i = 0; D_00586FF8[i].id != -1 && D_00586FF8[i].id != id; i++) {
    }
    color = D_00586FF8[i].param;
    if (color == -1) {
        return 0;
    }
    return color;
}

/* from ovl/bmap/work/n060/func_005388F0.c */
/* Placement check for a character: only some characters go through CharaHaichiCheck, others are always placed. */
s32 func_005388F0(s32 chara, s32 arg1)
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

/* from ovl/bmap/work/n060/FMAP_chkShagewki.c */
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

/* from ovl/bmap/work/n060/func_00538AD0.c */
/* Creates the objects of all NPCs of the map whose model file is not split-loaded and has no animation handle yet. */
void func_00538AD0(void)
{
    s16 ids[32];
    s16 i;
    s16 j;
    s16 msNo;
    s16 fileNo;

    func_00537A60(NULL, ids);
    for (i = 0; ids[i] != -1; i++) {
        if (FMAP_ChkID(ids[i]) == 0) {
            msNo = func_0052E240(ids[i], 8);
            fileNo = D_0059C058[msNo];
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

/* from ovl/bmap/work/n060/FMAP_setNpcFollowOnNpc.c */
/* Makes an NPC turn to follow the NPC targetId. */
void FMAP_setNpcFollowOnNpc(FmapNpc *npc, s16 targetId)
{
    func_00538D40(npc->model, targetId);
}

/* from ovl/bmap/work/n061/FMAP_setNpcFollowOffNpc.c */
/* Ends the follow (look-at) behaviour of an NPC. */
void FMAP_setNpcFollowOffNpc(FmapNpcEntry *npc)
{
    func_00538E08(npc->id);
}

/* from ovl/bmap/work/n061/FMAP_chkNpcFollowIsEnd.c */
/* Returns 1 when the NPC's follow slot has finished turning (or there is none). */
s32 FMAP_chkNpcFollowIsEnd(FmapNpcEntry *npc)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].npcId == npc->id) {
            if (D_00630C98[i].state < 3) {
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

/* from ovl/bmap/work/n061/func_00538CA0.c */
/* Clears all NPC follow slots. */
void func_00538CA0(void)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        D_00630C98[i].npcId = -1;
    }
}

/* from ovl/bmap/work/n061/func_00538CE0.c */
/* Returns 1 while the NPC has an active (not ended) follow slot. */
s32 func_00538CE0(s16 npcId)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].npcId == npcId) {
            if (D_00630C98[i].state == 4) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

/* from ovl/bmap/work/n061/func_00538D40.c */
/* Makes NPC npcId turn to follow targetId: retargets its slot (restarting the turn) or takes a free one. */
void func_00538D40(s16 npcId, s16 targetId)
{
    s16 i;

    if (npcId < 1 || npcId > 0x139) {
        return;
    }
    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].npcId == npcId) {
            D_00630C98[i].targetId = targetId;
            switch (D_00630C98[i].state) {
            case 1:
                break;
            default:
                D_00630C98[i].neckAnim = -1;
                D_00630C98[i].state = 2;
                break;
            }
            return;
        }
    }
    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].npcId == -1) {
            D_00630C98[i].npcId = npcId;
            D_00630C98[i].targetId = targetId;
            D_00630C98[i].neckAnim = -1;
            D_00630C98[i].state = 1;
            return;
        }
    }
}

/* from ovl/bmap/work/n061/func_00538E08.c */
/* Marks the follow slot of NPC npcId as ending (state 4). */
void func_00538E08(s16 npcId)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_00630C98[i].npcId == npcId) {
            break;
        }
    }
    D_00630C98[i].state = 4;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00538E78);

/* from ovl/bmap/work/n061/func_00539250.c */
/* Model callback of a following NPC: tilts its node 1 by the slot's angle and refreshes the skin matrices. */
void func_00539250(s32 handle)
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
        if (D_00630C98[i].model == handle) {
            slot = &D_00630C98[i];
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00539468);

/* from ovl/bmap/work/recovered/func_00539610.c */
/* Per-frame water animation: scrolls the water textures, keeps the water planes centred on the camera's 105-unit cell, and cycles the wave textures wt100j17..26. */
void func_00539610(void)
{
    FmapMapData *map;
    FmapMdlObj *mdl;
    FmapMdlObj *next;
    FmapCamera *cam;
    s16 cellX;
    s16 cellZ;
    f32 posX;
    f32 posZ;
    register f32 u __asm__("$f12");
    register f32 v __asm__("$f13");
    register f32 zero __asm__("$f20");
    register f32 speed __asm__("$f21");
    register s32 handle __asm__("$4");
    register s32 channel __asm__("$5");
    s32 alpha;
    s32 texDic;
    const char *texName;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    if (map->type == 1) {
        return;
    }
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x30C9, -1), !func_0053CB90(mdl)) {
        zero = 0.0f;
        speed = 0.01f;
        B3D_TransformGeometryTextureUV(mdl->model, 1, zero, 0.005f);
        handle = mdl->model;
        __asm__ ("mov.s %0, %2\n\tmov.s %1, %3" : "=f"(u), "=f"(v) : "f"(zero), "f"(speed));
        channel = 2;
        B3D_TransformGeometryTextureUV(handle, channel, u, v);
        B3D_TransformGeometryTextureUV(mdl->model, 3, zero, speed);
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }

    cam = &FMAP_glb_camera;
    cellX = cam->unk20[0] * 8400.0f / 8400.0f;
    cellZ = cam->unk20[2] * 4725.0f / 4800.0f;
    posX = (f32)(cellX - cellX % 105) + (cam->unk20[0] * 0.0f) / 8400.0 + 52.5;
    posZ = (f32)(cellZ - cellZ % 105) + (cam->unk20[2] * 75.0f) / 4800.0 + 24.0 + 10.0 + 32.0 + 10.0;

    if (++D_0058ECE0 >= 120) {
        D_0058ECE0 = 0;
    }

    alpha = ((D_0058ECE0 < 60) ? D_0058ECE0 : 120 - D_0058ECE0) / 60;
    alpha = 200;
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x3011, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(mdl->model, 1, 0.0f, 1.0f / 900.0f);
        B3D_ModelSetMaterialAlpha(alpha, mdl->model, -1);
        mdl->pos[0] = posX;
        mdl->pos[1] = 3.5f;
        mdl->pos[2] = posZ;
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }
    alpha = ((D_0058ECE0 < 60) ? D_0058ECE0 : 120 - D_0058ECE0) / 60;
    alpha = 1;
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x3012, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(mdl->model, 1, 0.0f, 1.0f / 990.0f);
        B3D_ModelSetMaterialAlpha(alpha, mdl->model, -1);
        mdl->pos[0] = posX;
        mdl->pos[1] = 3.5f;
        mdl->pos[2] = posZ;
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }
    alpha = ((D_0058ECE0 < 60) ? D_0058ECE0 : 120 - D_0058ECE0) / 60;
    alpha = 1;
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x3013, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(mdl->model, 1, 0.0f, 1.0f / 1080.0f);
        B3D_ModelSetMaterialAlpha(alpha, mdl->model, -1);
        mdl->pos[0] = posX;
        mdl->pos[1] = 3.5f;
        mdl->pos[2] = posZ;
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }
    alpha = ((D_0058ECE0 < 60) ? D_0058ECE0 : 120 - D_0058ECE0) / 60;
    alpha = 1;
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x3014, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(mdl->model, 1, 0.0f, 1.0f / 1170.0f);
        B3D_ModelSetMaterialAlpha(alpha, mdl->model, -1);
        mdl->pos[0] = posX;
        mdl->pos[1] = 3.5f;
        mdl->pos[2] = posZ;
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }

    texDic = FMAP_TxHandleSerch(0x3000);
    if (texDic == -1) {
        return;
    }
    if (++D_00630D38 < 6) {
        return;
    }
    D_00630D38 = 0;
    if (++D_00630D3A >= 5) {
        D_00630D3A = 0;
    }
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, 0x3001, -1, -1), !func_0053CB90(mdl)) {
        switch (D_00630D3A) {
        case 0:
            texName = "wt100j17";
            break;
        case 1:
        case 7:
            texName = "wt100j18";
            break;
        case 2:
        case 6:
            texName = "wt100j19";
            break;
        case 3:
        case 5:
            texName = "wt100j20";
            break;
        case 4:
            texName = "wt100j21";
            break;
        }
        B3D_ModelSetTexture(texDic, texName, mdl->model, 0);
        switch (D_00630D3A) {
        case 0:
            texName = "wt100j22";
            break;
        case 1:
        case 7:
            texName = "wt100j23";
            break;
        case 2:
        case 6:
            texName = "wt100j24";
            break;
        case 3:
        case 5:
            texName = "wt100j25";
            break;
        case 4:
            texName = "wt100j26";
            break;
        }
        B3D_ModelSetTexture(texDic, texName, mdl->model, 5);
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00539CA8);

/* from ovl/bmap/work/n062/FMAP_effect_woldMSalphaStart.c */
/* Starts the map MS fade: mode 1 fades in from alpha 0, mode 2 fades out from alpha 255. */
void FMAP_effect_woldMSalphaStart(s16 mode)
{
    D_0058ECE2 = mode;
    switch (D_0058ECE2) {
    case 1:
        D_0058ECE4 = 0;
        break;
    case 2:
        D_0058ECE4 = 0xFF;
        break;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00539E28);

/* from ovl/bmap/work/n063/func_0053A0A0.c */
/* Clears the town-event camera shake mode and its velocity, target and offset vectors. */
void func_0053A0A0(void)
{
    s16 i;

    D_0058ECEC = 0;
    for (i = 0; i < 3; i++) {
        D_00630D40[i] = D_00630D50[i] = D_00630D60[i] = 0.0f;
    }
}

/* from ovl/bmap/work/n063/FMAP_effect_town_ev_camera_set.c */
/* Starts a town-event camera shake: sets the shake mode and its initial vertical velocity. */
void FMAP_effect_town_ev_camera_set(s32 mode)
{
    switch (mode) {
    case 1:
        D_0058ECEC = mode;
        D_00630D40[0] = 0.0f;
        D_00630D40[1] = -0.01f;
        D_00630D40[2] = 0.0f;
        break;
    case 2:
        D_0058ECEC = 2;
        D_00630D40[0] = 0.0f;
        D_00630D40[1] = 0.002f;
        D_00630D40[2] = 0.0f;
        break;
    case 3:
        D_0058ECEC = mode;
        D_00630D40[0] = 0.0f;
        D_00630D40[1] = 0.01f;
        D_00630D40[2] = 0.0f;
        break;
    case 4:
        D_0058ECEC = 2;
        D_00630D40[0] = 0.0f;
        D_00630D40[1] = -0.002f;
        D_00630D40[2] = 0.0f;
        break;
    }
}

/* from ovl/bmap/work/n063/func_0053A1C8.c */
/* Steps the town-event camera shake spring and adds the shake offset to the field camera position. */
void func_0053A1C8(void)
{
    FmapTaskWork *work;
    B3dCamera *camera;
    B3dV3d *pos;
    s16 i;

    if (D_0058ECEC == 0) {
        return;
    }
    if (D_0058ECEC < 0) {
        return;
    }
    if (D_0058ECEC >= 5) {
        return;
    }
    for (i = 0; i < 3; i++) {
        D_00630D60[i] += D_00630D40[i];
        D_00630D40[i] += (D_00630D50[i] - D_00630D60[i]) * 0.5f;
        D_00630D40[i] *= 0.75;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work->camera[0] != -1) {
        camera = B3D_GetCamera(work->camera[0]);
        pos = &camera->matrix->pos;
        pos->x += D_00630D60[0];
        pos->y += D_00630D60[1];
        pos->z += D_00630D60[2];
        B3D_MatrixUpdate(camera->matrix);
    }
}

/* from ovl/bmap/work/n063/func_0053A328.c */
/* Sets up and links the full-screen gradient quad (2D prim 0x6A6) of the town effect. */
void func_0053A328(void)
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

/* from ovl/bmap/work/recovered/func_0053A410.c */
void func_0053A410(void) {
    B3D_UnLink2DDrawPrim(0x6A6);
}

/* from ovl/bmap/work/n063/func_0053A430.c */
/* Shows the town-effect gradient quad (sets the draw bit of 2D prim 0x6A6). */
void func_0053A430(void)
{
    B3D_Get2DDrawPrim(0x6A6)->unk8 |= 1;
}

/* from ovl/bmap/work/n063/func_0053A458.c */
/* Hides the town-effect gradient quad (clears the draw bit of 2D prim 0x6A6). */
void func_0053A458(void)
{
    B3D_Get2DDrawPrim(0x6A6)->unk8 &= ~1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053A480);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053AE08);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053B860);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053B9D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053BB38);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053BCE0);

/* from ovl/bmap/work/n066/FMAP_effect_task.c */
/* Per-frame map effects: runs the animated-model/particle effect routine that belongs to the current map. */
void FMAP_effect_task(void)
{
    switch ((s16)D_00587F34) {
    case 0:
        func_00539610();
        func_00539CA8();
        func_00539E28();
        break;
    case 0xCE ... 0xD3:
        func_0053B860();
        break;
    case 0x10F ... 0x116:
        func_0053AE08();
    case 0x160 ... 0x162:
        func_0053C738();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11B:
    case 0x11D ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053C920();
        break;
    case 0xE3:
        func_0053BB38();
        break;
    case 0xF9 ... 0xFB:
    case 0xFD:
    case 0x100 ... 0x101:
        func_0053BCE0();
        break;
    default:
        func_0053A480();
        func_0053AE08();
        func_0053A1C8();
        break;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", FMAP_effect_init);

/* from ovl/bmap/work/n067/FMAP_effect_close.c */
/* Shuts down the field-map effects of the current map. */
void FMAP_effect_close(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_0053A410();
        break;
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_0053C7D8();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053CA10();
        break;
    }
}

/* from ovl/bmap/work/n067/FMAP_effect_DispOff.c */
/* Hides the field-map effects of the current map. */
void FMAP_effect_DispOff(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_0053A458();
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_0053C898();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053CAD0();
        break;
    }
}

/* from ovl/bmap/work/recovered/FMAP_effect_DispOn.c */
void FMAP_effect_DispOn(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_0053A430();
        break;
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_0053C8E0();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053CB10();
        break;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C738);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C7D8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C898);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C8E0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053C920);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0053CA10);

/* from ovl/bmap/work/recovered/func_0053CAD0.c */
void func_0053CAD0(void)
{
    s16 handle = *(s16 *)(FMAP_glb_task_info->state + 0xF2);
    if (handle != -1) MEFFECT_EffectGetWork(handle)->unk1 = 0xff;
}

/* from ovl/bmap/work/n068/func_0053CB10.c */
/* Clears the flag byte of the field-map task's attached effect, if it has one. */
void func_0053CB10(void)
{
    s16 handle = ((FmapTaskEffWork *)FMAP_glb_task_info->state)->effect;

    if (handle != -1) {
        MEFFECT_EffectGetWork(handle)->unk1 = 0;
    }
}

/* from ovl/bmap/work/recovered/func_0053CB50.c */
void *func_0053CB50(s32 handle)
{
    if ((u32)(handle - 1) < 0xFFFFF) {
        return FMAP_maddress(handle);
    }
    return (void *)handle;
}

/* from ovl/bmap/work/recovered/func_0053CB90.c */
s32 func_0053CB90(s32 arg0) {
    return arg0 == 0;
}

/* from ovl/bmap/work/recovered/func_0053CB98.c */
s32 func_0053CB98(s32 handle)
{
    return ((FmapListNode *)func_0053CB50(handle))->next;
}

/* from ovl/bmap/work/recovered/func_0053CBB8.c */
void func_0053CBB8(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_0053CB50(handle);
    if (*list != 0) {
        ((FmapListNode *)func_0053CB50(*list))->prev = handle;
    }
    node->prev = 0;
    node->next = *list;
    *list = handle;
}

/* from ovl/bmap/work/recovered/func_0053CC20.c */
void func_0053CC20(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_0053CB50(handle);
    if (node->prev != 0) {
        ((FmapListNode *)func_0053CB50(node->prev))->next = node->next;
    } else {
        *list = node->next;
    }
    if (node->next != 0) {
        ((FmapListNode *)func_0053CB50(node->next))->prev = node->prev;
    }
}

/* from ovl/bmap/work/port/GLB_SetCharaUnitStatus.c */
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

/* from ovl/bmap/work/port/GLB_SetCharaUnitSobiIchi.c */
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

/* from ovl/bmap/work/port/GLB_SetCharaUnitExSobi.c */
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

/* from ovl/bmap/work/port/GLB_CheckItemAdd.c */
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

/* from ovl/bmap/work/n068/GMENU_GetNeedECAP.c */
/* Returns how many E-CAPs item itemNo costs in menu kind 'kind' (0 if it is not on that list). */
u16 GMENU_GetNeedECAP(s32 kind, u16 itemNo)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_0058ED38[D_0058EEC8[kind] * 7 + i].itemNo == itemNo) {
            return D_0058ED38[D_0058EEC8[kind] * 7 + i].need;
        }
    }
    return 0;
}

/* from ovl/bmap/work/n068/GMENU_WinOpen.c */
/* Opens the E-CAP exchange list window for menu kind 'kind' (kind < 0: the player's own item list). */
void GMENU_WinOpen(s32 kind)
{
    GmenuWinWork *work;
    GmenuListParam param;

    if (D_00630EA8 != NULL) {
        func_0053E998();
    }
    D_00630EA8 = SYS_RgstTask(func_0053DED0, sizeof(GmenuWinWork), 0xFE);
    work = (GmenuWinWork *)D_00630EA8->state;
    work->kind = kind;
    work->state = 0;
    work->updated = 0;
    work->unk4 = 0;
    work->top = 0;
    work->unkC = 0;
    work->cursor = 0;
    work->unk10 = 0;
    work->suspend = 0;
    work->unk7 = 1;
    work->ecapMode = kind >= 0;
    work->fade = 4;
    work->result = -1;
    work->camera = 3;
    GMENU_WinUpdate();
    func_0053E8B8();
    param.camera = work->camera;
    param.prio = 0x2F2;
    param.title = D_0058EEC0[work->ecapMode];
    param.y = 0xF6 - (8 - work->dispLines) * 0x18;
    param.x = 9;
    param.unk14 = D_0058EEB0;
    param.unk18 = D_0058EDE0;
    param.unk1C = 0;
    param.unk20 = D_0058EDF0[work->ecapMode];
    param.unk24 = D_0058EE30;
    param.unk28 = 0;
    func_6A22F8(&param);
}

/* from ovl/bmap/work/n068/GMENU_WinSuspendON.c */
/* Suspends the E-CAP exchange window: a running window goes to the suspended state. */
void GMENU_WinSuspendON(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;

    if (work->state != 0) {
        work->state = 2;
    }
    work->suspend = 1;
}

/* from ovl/bmap/work/recovered/GMENU_WinSuspendOFF.c */
void GMENU_WinSuspendOFF(void)
{
    SelectBusoWinWork *work = (SelectBusoWinWork *)D_00630EA8->state;

    work->state = 1;
    *(s8 *)((u8 *)work + 0x3) = 0;
    *(s32 *)((u8 *)work + 0x14) = -1;
}

/* from ovl/bmap/work/recovered/GMENU_WinDispON_OFF.c */
void GMENU_WinDispON_OFF(s32 display)
{
    ((s8 *)D_00630EA8->state)[7] = display;
}

/* from ovl/bmap/work/recovered/GMENU_WinClose.c */
void GMENU_WinClose(void)
{
    ((s8 *)D_00630EA8->state)[0] = 4;
}

/* from ovl/bmap/work/port/GMENU_WinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 GMENU_WinIsEnd(void)
{
    return D_00630EA8 == 0;
}

/* from ovl/bmap/work/n068/GMENU_WinGetInfo.c */
/* Reports the window's result, the item under the cursor and whether that item is locked now. */
void GMENU_WinGetInfo(GmenuWinInfo *info)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;

    info->result = work->result;
    info->itemNo = D_00630EB0[work->top + work->cursor];
    if ((u32)(EvtGetHensu(6) - 0xBA) < 3 && info->itemNo != 0x38E && info->itemNo != 0xFFFF) {
        info->locked = -1;
    } else {
        info->locked = 0;
    }
}

/* from ovl/bmap/work/n068/GMENU_WinUpdate.c */
/* Rebuilds the window's item list (held items or the kind's exchange list) and clamps scroll/cursor. */
void GMENU_WinUpdate(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;
    s32 count = 0;
    s32 i;

    if (work->ecapMode == 0) {
        for (i = 0; i < 983; i++) {
            u16 itemNo = GLB_DATA->unk4[i];

            if (itemNo != 0xFFFF && GLB_DATA->unk22FC[itemNo].unk1F == 0
                && GLB_DATA->unkBC94[GLB_DATA->unk22FC[itemNo].unk20].unk1 == 7
                && itemNo != 0x37B && itemNo != 0x37C && (s8)GLB_DATA->unk7B2[itemNo] != 0) {
                D_00630EB0[count] = itemNo;
                D_00630F00[count] = GLB_DATA->unk7B2[itemNo];
                if ((s8)GLB_DATA->unk7B2[itemNo] < 50) {
                    D_00630F28[count] = 0;
                } else {
                    D_00630F28[count] = 1;
                }
                count++;
            }
        }
        if (count == 0) {
            D_00630F28[0] = 0;
            D_00630EB0[0] = 0xFFFE;
            count = 1;
        }
    } else {
        for (i = 0; i < 7; i++) {
            u16 itemNo = D_0058ED38[D_0058EEC8[work->kind] * 7 + i].itemNo;

            if (itemNo == 0xFFFF) {
                break;
            }
            D_00630EB0[count] = itemNo;
            D_00630F00[count] = D_0058ED38[D_0058EEC8[work->kind] * 7 + i].need;
            if ((s8)GLB_DATA->unk7B2[D_00630EB0[count]] == 99) {
                D_00630F28[count] = 0;
            } else {
                D_00630F28[count] = 1;
            }
            count++;
        }
    }
    D_00630EB0[count] = 0xFFFF;
    D_00630F28[count] = 1;
    count++;
    for (i = count; i < 40; i++) {
        D_00630EB0[i] = 0xFFFF;
        D_00630F00[i] = 0;
        D_00630F28[i] = 0;
    }
    if (count >= 9) {
        work->dispLines = 8;
    } else {
        work->dispLines = count;
    }
    work->itemCount = count;
    if ((s16)count < work->top + work->dispLines) {
        work->unkC = work->top = count - work->dispLines;
    }
    if (work->dispLines - 1 < work->cursor) {
        work->unk10 = work->cursor = work->dispLines - 1;
    }
    work->updated = 1;
}

/* from ovl/bmap/work/n069/func_0053DED0.c */
/* Task of the E-CAP exchange window: list input, then draws the MS list (or the create-item list), frame and cursor. */
void func_0053DED0(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;
    WincmnFT4Param ft4;
    WinCursorParam cursor;
    WinDrawParam frame;
    s32 top;
    s32 last;
    s32 oldCamera;
    s32 ret;
    s32 alpha;
    s32 i = 0;    /* dead initializers: they change the GCSE hash table size, which orders the */
    s32 row = 0;  /* spill slots (bright, &cursor, &frame) as in the original */
    s32 rank;
    s32 prim;
    u8 num;
    f32 y;
    B3d2DDrawPrim *p;

    switch (work->state) {
    case 0:
        if (work->suspend != 0) {
            work->state = 2;
        } else {
            work->state = 1;
        }
        break;
    case 1:
        ret = func_6A2758((WinPadWork *)&work->dispLines);
        if (ret == 1) {
            if (D_00630F28[work->top + work->cursor] == ret) {
                work->result = ret;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (ret == 2) {
            work->state = 2;
            work->result = ret;
            SNDDRV_StartSound(0xFE);
        }
        break;
    case 2:
        break;
    case 4:
        func_0053E998();
        return;
    }

    if (work->suspend == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->unk4 = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->unk4 = (work->unk4 + 1) % 64;
    }
    alpha = work->fade * 0x7F / 4 + 0x80;

    /* the original prototype takes the size as u16 (lhu, no sign extension) */
    ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(8, 0x38, D_0058EEC0[work->ecapMode], 0xF6, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    oldCamera = FSF_ChangeCamera(work->camera);

    if (work->unk7 == 1) {
        if (work->ecapMode == 0) {
            FSF_SetPriority(0x84);
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            FSF_MoveFocus(1, 9.0f, 9.0f);
            FSF_Print("Mobile Suit");
            FSF_MoveFocus(1, 163.0f, 9.0f);
            FSF_Print("Data");
            top = work->top;
            last = top + work->dispLines - 1;
            row = 0;
            for (i = top; i <= last; i++) {
                if (D_00630F28[i] == 1) {
                    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
                } else {
                    FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
                }
                y = (f32)(row * 24 + 39);
                FSF_MoveFocus(1, 4.0f, y);
                if (D_00630EB0[i] == 0xFFFF) {
                    FSF_Print("Cancel");
                } else if (D_00630EB0[i] == 0xFFFE) {
                    FSF_Print("No MS data available");
                } else {
                    FSF_Print("%s", &GLB_DATA->unk22FC[D_00630EB0[i]]);
                    FSF_SetRegion(0xB2, 0xE, 1);
                    FSF_MoveFocus(1, 178.0f, y);
                    FSF_PrintNum(D_00630F00[i], 0x4000);
                    FSF_SetRegion(0, 0, 0);
                    num = D_00630F00[i];
                    if (num < 50) {
                        rank = 0;
                    } else if (num >= 50 && num < 60) {
                        rank = 1;
                    } else if (num >= 60 && num < 70) {
                        rank = 2;
                    } else if (num >= 70 && num < 80) {
                        rank = 3;
                    } else if (num >= 80 && num < 90) {
                        rank = 4;
                    } else if (num >= 90 && num < 99) {
                        rank = 5;
                    } else {
                        rank = 6;
                    }
                    FSF_MoveFocus(1, 203.0f, (f32)(row * 24 + 39));
                    FSF_Print("%s", D_0058EED8[rank]);
                }
                row++;
            }
        } else {
            FSF_SetPriority(0x84);
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            FSF_MoveFocus(1, 12.0f, 9.0f);
            FSF_Print("Create Item");
            FSF_MoveFocus(1, 196.0f, 9.0f);
            FSF_Print("ECAP Cost");
            FSF_SetPriority(0x82);
            for (i = 0; i < 8; i++) {
                p = B3D_Get2DDrawPrim(i + 0x2F3);
                p->unk8 &= ~1;
            }
            top = work->top;
            last = top + work->dispLines - 1;
            i = top;
            ft4.unk1C = 1.0f;
            ft4.alpha = 0xFF;
            ft4.x = D_0058EEC0[work->ecapMode] / 2 + 8;
            ft4.y = 0xB3;
            ft4.prio = 0x81;
            ft4.bright = alpha;
            prim = 0x2F3;
            row = 0;
            for (; i <= last - 1; i++) {
                if (D_00630F28[i] == 1) {
                    ft4.bright = alpha;
                } else {
                    ft4.bright = alpha / 2;
                }
                ft4.data = &D_0058EE30[row];
                ft4.primId = prim;
                FSF_SetFontColor(ft4.bright, ft4.bright, ft4.bright, 0xFF);
                p = B3D_Get2DDrawPrim(prim);
                prim++;
                p->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[D_00630EB0[i]].unk1E + 12]];
                func_6A0708(&ft4);
                y = (f32)(row * 24 + 39);
                row++;
                FSF_MoveFocus(1, 35.0f, y);
                FSF_Print("%s", &GLB_DATA->unk22FC[D_00630EB0[i]]);
                FSF_FlagOn(0x8000);
                FSF_SetRegion(0xE8, 0x1E, 1);
                FSF_MoveFocus(1, 232.0f, y);
                FSF_PrintNum(D_00630F00[i], 0x4000);
                FSF_SetRegion(0, 0, 0);
                FSF_FlagOff(0x8000);
            }
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            FSF_MoveFocus(1, 35.0f, (f32)(row * 24 + 39));
            FSF_Print("Cancel");
        }
    }

    if (work->updated == 1) {
        for (prim = 0x2E7; prim < 0x2F2; prim++) {
            B3D_UnLink2DDrawPrim(prim);
        }
        func_0053E8B8();
        work->updated = 0;
    }
    D_00630E68.unk34 = work->top;
    D_00630E68.unk18 = alpha;
    func_6A14A0(&D_00630E68);

    frame.unk0 = 0x2F2;
    frame.unk4 = 1;
    frame.unk8 = 8;
    frame.unkC = 0x38;
    frame.unk10 = D_0058EEC0[work->ecapMode];
    frame.unk14 = 0xF6;
    frame.unk18 = alpha;
    frame.unk1C = 0xFF;
    frame.unk20 = 0x80;
    frame.unk24 = 0;
    frame.unk28 = (s32)D_0058EDF0[work->ecapMode];
    frame.unk2C = 0;
    frame.unk30 = 0;
    frame.unk34 = 0;
    frame.unk38 = D_0058EEB0;
    func_6A24F0(&frame);

    cursor.x = 8;
    cursor.prim = 0x2F2;
    cursor.y = 0x38;
    cursor.w = D_0058EEC0[work->ecapMode];
    cursor.h = 0xF6 - (8 - work->dispLines) * 0x18;
    cursor.alpha = alpha;
    cursor.cursor = work->cursor;
    cursor.lineHeight = 0x18;
    cursor.anim = work->unk4;
    cursor.unk24 = D_0058EDF0[work->ecapMode];
    func_6A2E58(&cursor);

    if (work->unk7 == 0) {
        for (i = 0; i < 9; i++) {
            switch (D_0058EEB0[i]) {
            case 1:
                B3D_Get2DDrawPrim(i + 0x2F2)->unk8 &= ~1;
                break;
            case 2:
                p = B3D_Get2DDrawPrim(i + 0x2F2);
                p->unk8 &= ~1;
                break;
            }
        }
        func_6A1C30(&D_00630E68, 0);
    }
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/bmap/work/n069/func_0053E8B8.c */
/* Sets up the scrolling list frame of the E-CAP exchange window from its line count. */
void func_0053E8B8(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;

    D_00630E68.unk0 = work->camera;
    D_00630E68.unk4 = 0x2E7;
    D_00630E68.unk8 = 8;
    D_00630E68.unkC = 0x38;
    D_00630E68.unk10 = D_0058EEC0[work->ecapMode];
    D_00630E68.unk14 = 0xF6 - (8 - work->dispLines) * 0x18;
    D_00630E68.unk1C = 0xFF;
    D_00630E68.unk18 = 0xFF;
    D_00630E68.unk20 = 0x80;
    D_00630E68.unk24 = 0x27;
    D_00630E68.unk28 = 0xB6;
    D_00630E68.unk2C = work->dispLines;
    D_00630E68.unk30 = work->itemCount;
    D_00630E68.unk34 = 0;
    D_00630E68.unk38 = D_00630D70;
    D_00630E68.unk3C = D_00630DF0;
    func_6A1200(&D_00630E68);
}

/* from ovl/bmap/work/n069/func_0053E998.c */
/* Closes the window: unlinks its 2D prims 0x2E7..0x2FA and deletes its task. */
void func_0053E998(void)
{
    s32 prim;

    for (prim = 0x2E7; prim < 0x2FB; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
    SYS_DelTask((Task *)D_00630EA8);
    D_00630EA8 = 0;
}

/* from ovl/bmap/work/n070/GM_SetFGMap.c */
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
        D_00630F64 = 0;
    } else {
        D_00630F64 = 1;
    }
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 4);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 6);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 5);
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
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF20, 0.25f, 0);
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF40, 0.5f, 0);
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
    if (D_00630F64 == 0) {
        func_005415D0(data);
    } else {
        func_00541CB8(data);
    }
    player = FMAP_PlayerWorkGet();

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 0), -1, 0x52);
    model = B3D_GetModel(0x52);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = player->pos[0];
    pos->y = 0.0f;
    pos->z = player->pos[2];

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 1), -1, 0x53);
    model = B3D_GetModel(0x53);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = SL_FIELD_POS->playerPos[0];
    pos->y = 0.0f;
    pos->z = SL_FIELD_POS->playerPos[2];

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 2), -1, 0x54);
    model = B3D_GetModel(0x54);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = SL_FIELD_POS->playerPos[0];
    pos->y = 0.0f;
    pos->z = SL_FIELD_POS->playerPos[2];

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 5), -1, 0x4A);
    model = B3D_GetModel(0x4A);
    pos = &model->matrix->pos;
    model->unk8 = 6;
    pos->x = 3590.0f;
    pos->y = 4.0f;
    pos->z = 2240.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &mapScale, 0);
    for (i = 1; i < 4; i++) {
        handle = i + 0x4A;
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 5)), -1, handle);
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
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 9)), -1, handle);
        model = B3D_GetModel(handle);
        pos = &model->matrix->pos;
        model->unk8 = 5;
        pos->x = 3610.0f;
        pos->y = 2.0f;
        pos->z = 5000.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &markerScale, 0);
    }

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 0xB), -1, 0x50);
    model = B3D_GetModel(0x50);
    pos = &model->matrix->pos;
    model->unk8 = 4;
    pos->x = 3590.0f;
    pos->y = 4.0f;
    pos->z = 2290.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &mapScale, 0);

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 0xC), -1, 0x51);
    model = B3D_GetModel(0x51);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    if (D_00630F64 == 0) {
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

/* from ovl/bmap/work/n070/GM_EndFGMap.c */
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
    if (D_00630F64 == 0) {
        func_005418F8();
    } else {
        func_00542068();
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

/* from ovl/bmap/work/n070/GM_OpenBigFGMap.c */
/* Starts the task that shows the big field map window. */
void GM_OpenBigFGMap(void)
{
    BigFGMapWork *work;

    D_00630F50 = SYS_RgstTask(func_00542330, 0xC, 0xFF);
    work = (BigFGMapWork *)D_00630F50->state;
    work->isOtherMap = D_00630F64;
    work->state = 0;
    work->unk2 = 0;
    work->unk3 = 0;
}

/* from ovl/bmap/work/n070/GM_CloseBigFGMap.c */
/* Closes the big field map window: frees its texture, hides its cameras and models and ends the task. */
void GM_CloseBigFGMap(void)
{
    B3dV3d scale = { 0.1f, 1.0f, 0.1f };
    B3dCameraParam *camera;
    B3dModel *model;
    s32 i;

    B3D_DelTexture(((BigFGMapWork *)D_00630F50->state)->texture);
    camera = B3D_GetCamera(0x13);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x15);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x14);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x16);
    camera->flags &= ~1;
    if (D_00630F64 == 0) {
        func_005419B0(1, 0, &scale);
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
    func_005415A0();
    SYS_DelTask(D_00630F50);
    D_00630F50 = NULL;
}

/* from ovl/bmap/work/recovered/GM_GetJotaiBigFGMap.c */
s32 GM_GetJotaiBigFGMap(void)
{
    return ((s8 *)D_00630F50->state)[2];
}

/* from ovl/bmap/work/recovered/GM_SetPadBigFGMap.c */
void GM_SetPadBigFGMap(void)
{
    ((s8 *)D_00630F50->state)[2] = 2;
}

/* from ovl/bmap/work/n070/GM_OpenSmallFGMap.c */
/* Starts the task that shows the small field map window. */
void GM_OpenSmallFGMap(void)
{
    BigFGMapWork *work;

    D_00630F54 = SYS_RgstTask(func_00542C58, 0xC, 0xFF);
    work = (BigFGMapWork *)D_00630F54->state;
    work->state = 0;
    work->isOtherMap = D_00630F64;
    work->unk2 = 0;
}

/* from ovl/bmap/work/n070/GM_CloseSmallFGMap.c */
/* Closes the small field map window: frees its texture, hides its camera and models and ends the task. */
void GM_CloseSmallFGMap(void)
{
    B3dV3d scale = { 0.5f, 1.0f, 0.5f };
    B3dModel *model;

    B3D_DelTexture(((BigFGMapWork *)D_00630F54->state)->texture);
    ((B3dCameraParam *)B3D_GetCamera(0x13))->flags &= ~1;
    if (D_00630F64 == 0) {
        func_005419B0(1, 1, &scale);
    } else {
        func_00542100(1, 1, &scale);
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
    SYS_DelTask(D_00630F54);
    D_00630F54 = NULL;
}

/* from ovl/bmap/work/n071/GM_SetDGMap.c */
/* Sets up the dungeon map from a "DGM" chunk: scene spaces, map cameras 0x13-0x16, marker table and the map/grid models. */
void GM_SetDGMap(f32 *src, s32 mapId)
{
    B3dV3d planeScale = { 1585.0f, 1.0f, 1460.0f };
    B3dV3d lineXScale = { 0.5f, 1.0f, 5.0f };
    B3dV3d lineZScale = { 5.0f, 1.0f, 0.5f };
    B3dV3d frameScale = { 1750.0f, 1.0f, 1435.0f };
    B3dV3d baseScale = D_0059FF98;
    u8 *data;
    B3dCameraParam *camera;
    B3dModel *model;
    B3dV3d *pos;
    s32 mapIndex;
    s32 i;

    D_006312C8 = mapId;
    D_006312CC = *(s16 *)0x01FFF874;
    mapIndex = func_005473E0(mapId);
    src++; /* skip the "DGM" chunk tag */
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 4);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 6);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 5);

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
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF20, 0.25f, 0);
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF40, 0.5f, 0);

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
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF20, 0.25f, 0);
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF40, 0.5f, 0);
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

    for (i = 0; i < 36 && D_0058F328[mapIndex][i] != -1; i++) {
        D_00630F68[i].unk0 = *src++;
        D_00630F68[i].unk4 = *src++;
        D_00630F68[i].unk8 = *src++;
        D_00630F68[i].unkC = *src++;
        D_00630F68[i].unk10 = *src++;
        D_00630F68[i].unk14 = *src++;
    }
    data = (u8 *)src;

    for (i = 0; i < 36 && D_0058F328[mapIndex][i] != -1; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 20)), -1, i + 0xAC);
        model = B3D_GetModel(i + 0xAC);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    for (i = 0; i < 5; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 15)), -1, i + 0xA7);
        model = B3D_GetModel(i + 0xA7);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 0), -1, 0x9C);
    B3D_GetModel(0x9C)->unk8 = 4;
    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 1), -1, 0x9D);
    B3D_GetModel(0x9D)->unk8 = 4;

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 2), -1, 0x4A);
    model = B3D_GetModel(0x4A);
    model->unk8 = 6;
    pos = &model->matrix->pos;
    pos->x = 3603.0f;
    pos->y = 5.0f;
    pos->z = 2202.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    for (i = 1; i < 4; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 2)), -1, i + 0x4A);
        model = B3D_GetModel(i + 0x4A);
        model->unk8 = 6;
        pos = &model->matrix->pos;
        pos->x = 3603.0f;
        pos->y = 6.0f;
        pos->z = 2190.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    }
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 6)), -1, i + 0x4E);
        model = B3D_GetModel(i + 0x4E);
        model->unk8 = 5;
        pos = &model->matrix->pos;
        pos->x = 3610.0f;
        pos->y = 0.0f;
        pos->z = 5000.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &frameScale, 0);
    }

    data = func_00540E00(src, 8);
    for (i = 0; i < D_00591378[mapIndex].countX; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x50);
        model = B3D_GetModel(i + 0x50);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_00591378[mapIndex].x0 + (f32)(i * 200);
        pos->y = 0.0f;
        pos->z = 0.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineXScale, 0);
    }
    data = func_00540E00(src, 9);
    for (i = 0; i < D_00591378[mapIndex].countZ; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x7D);
        model = B3D_GetModel(i + 0x7D);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = D_00591378[mapIndex].z0 + (f32)(i * 200);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineZScale, 0);
    }

    B3D_SetModel((B3dChunkHeader *)func_00540E00(src, 10), -1, 0x9B);
    model = B3D_GetModel(0x9B);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &baseScale, 0);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(src, (u8)(i + 11)), -1, i + 0x9E);
        B3D_GetModel(i + 0x9E)->unk8 = 4;
    }
    data = func_00540E00(src, 14);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA5);
        B3D_GetModel(i + 0xA5)->unk8 = 4;
    }
    data = func_00540E00(src, 13);
    for (i = 0; i < 3; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA0);
        B3D_GetModel(i + 0xA0)->unk8 = 4;
    }
    D_0058EEF8 = 1;
}

/* from ovl/bmap/work/n072/GM_EndDGMap.c */
/* Frees the dungeon map's scenes, cameras and models. */
void GM_EndDGMap(void)
{
    s32 i;
    s32 floor;

    i = 0;
    floor = func_005473E0(D_006312C8);
    B3D_DelScene(4);
    B3D_DelScene(6);
    B3D_DelScene(5);
    B3D_DelCamera(0x13);
    B3D_DelCamera(0x15);
    B3D_DelCamera(0x14);
    B3D_DelCamera(0x16);
    for (; i < 36 && D_0058F328[floor][i] != -1; i++) {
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
    for (i = 0; i < (D_00591378 + floor)->countX; i++) {
        B3D_DelModel(i + 0x50);
    }
    for (i = 0; i < (D_00591378 + floor)->countZ; i++) {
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
    D_0058EEF8 = 0;
}

/* from ovl/bmap/work/n072/GM_OpenBigDGMap.c */
/* Starts the task that shows the big dungeon map; on multi-level maps the player's height picks the level shown. */
void GM_OpenBigDGMap(s32 mapNo)
{
    BigDGMapWork *work;
    FmapPlayerWork *player;

    if (D_0058EEF8 == 0) {
        return;
    }
    D_00630F50 = SYS_RgstTask(func_00543588, 0x2C, 0xFF);
    work = (BigDGMapWork *)D_00630F50->state;
    work->mapNo = mapNo;
    work->state = 2;
    work->floor = func_005473E0(mapNo);
    work->unk28 = func_005473E0(mapNo);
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

/* from ovl/bmap/work/n072/GM_CloseBigDGMap.c */
/* Closes the big dungeon map window: frees its texture, hides its cameras and models and ends the task. */
void GM_CloseBigDGMap(void)
{
    BigDGMapWork *work;
    B3dCameraParam *camera;
    B3dModel *model;
    s32 i;

    if (D_0058EEF8 == 0) {
        return;
    }
    i = 0;
    work = (BigDGMapWork *)D_00630F50->state;
    B3D_DelTexture(work->texture);
    camera = B3D_GetCamera(0x13);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x15);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x14);
    camera->flags &= ~1;
    camera = B3D_GetCamera(0x16);
    camera->flags &= ~1;
    for (; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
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
    for (i = 0; i < (D_00591378 + work->floor)->countX; i++) {
        model = B3D_GetModel(i + 0x50);
        model->unkE = (u16)model->unkE & ~1;
    }
    for (i = 0; i < (D_00591378 + work->floor)->countZ; i++) {
        model = B3D_GetModel(i + 0x7D);
        model->unkE = (u16)model->unkE & ~1;
    }
    func_005415A0();
    SYS_DelTask(D_00630F50);
    D_00630F50 = NULL;
}

/* from ovl/bmap/work/n072/GM_GetJotaiBigDGMap.c */
/* Returns the big dungeon map's state, or 4 when no dungeon map is loaded. */
s32 GM_GetJotaiBigDGMap(void)
{
    if (D_0058EEF8 == 0) {
        return 4;
    }
    return ((BigDGMapWork *)D_00630F50->state)->jotai;
}

/* from ovl/bmap/work/n072/GM_SetPadBigDGMap.c */
/* Tells the big dungeon map that a button was pressed (state 2: closing). */
void GM_SetPadBigDGMap(void)
{
    if (D_0058EEF8 != 0) {
        ((BigDGMapWork *)D_00630F50->state)->jotai = 2;
    }
}

/* from ovl/bmap/work/n072/GM_OpenSmallDGMap.c */
/* Starts the task that shows the small dungeon map window. */
void GM_OpenSmallDGMap(s32 mapNo)
{
    SmallDGMapWork *work;

    if (D_0058EEF8 != 0) {
        D_00630F54 = SYS_RgstTask(func_00545EC0, 0xC, 0xFF);
        work = (SmallDGMapWork *)D_00630F54->state;
        work->state = 0;
        work->mapNo = mapNo;
        work->floor = func_005473E0(mapNo);
        work->unk1 = 0;
    }
}

/* from ovl/bmap/work/n073/GM_CloseSmallDGMap.c */
/* Closes the small dungeon map window: frees its texture, hides its camera and models and ends its tasks. */
void GM_CloseSmallDGMap(void)
{
    SmallDGMapWork *work;
    B3dModel *model;
    s32 i;

    if (D_0058EEF8 == 0) {
        return;
    }
    work = (SmallDGMapWork *)D_00630F54->state;
    B3D_DelTexture(work->texture);
    ((B3dCameraParam *)B3D_GetCamera(0x13))->flags &= 0xFFFE;
    for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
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
    SYS_DelTask(D_00630F54);
    D_00630F54 = NULL;
    if (D_00630F5C != NULL) {
        SYS_DelTask(D_00630F5C);
        D_00630F5C = NULL;
    }
}

/* from ovl/bmap/work/n073/func_00540CF8.c */
/* Sets up and links a map window 2D prim at (x, y) with the given size. */
void func_00540CF8(s32 id, s32 layer, s16 x, s16 y, s16 width, s16 height)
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

/* from ovl/bmap/work/port/func_00540E00.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_00540E00(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

/* from ovl/bmap/work/recovered/func_00540E20.c */
void func_00540E20(f32 *outX, f32 *outY, f32 *outZ, f32 qx, f32 qy, f32 qz, f32 qw)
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

/* from ovl/bmap/work/n073/func_00541390.c */
/* Starts the fade task of the map overlay prim: fades out from black if fromBlack, else fades in. */
void func_00541390(s8 fromBlack)
{
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    D_00630F58 = SYS_RgstTask(func_005414B8, 0xC, 0xFF);
    work = (SlFadeWork *)D_00630F58->state;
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

/* from ovl/bmap/work/n073/func_005414B8.c */
/* Task: fades the map overlay prim in (state 0) or out (state 1), then flags the fade as done. */
void func_005414B8(Task *task)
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

/* from ovl/bmap/work/port/func_00541558.c */
/* Returns 1 (and deletes the task) once the memory card check has finished. */
s32 func_00541558(void)
{
    McCheckWork *work = (McCheckWork *)D_00630F58->state;

    if (work->isEnd == 1) {
        SYS_DelTask(D_00630F58);
        D_00630F58 = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/n073/func_005415A0.c */
/* Hides the map fade camera and unlinks the fade overlay prim. */
void func_005415A0(void)
{
    ((B3dCameraParam *)B3D_GetCamera(0x16))->flags &= 0xFFFE;
    B3D_UnLink2DDrawPrim(0x6B8);
}

/* from ovl/bmap/work/n073/func_005415D0.c */
/* Creates the field map grid models from the map data file: tiles with their border pieces, then the markers. */
void func_005415D0(u8 *data)
{
    B3dChunkHeader *clump;
    B3dModel *model;
    B3dV3d *pos;
    s32 i;
    s32 border;

    border = 0;
    for (i = 0; i < 57; i++) {
        clump = (B3dChunkHeader *)func_00540E00(data, (u8)(i + 0xE));
        B3D_SetModel(clump, -1, i + 0x80);
        model = B3D_GetModel(i + 0x80);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058EF90[i][0] * 600 + 300;
        pos->y = 0.0f;
        pos->z = D_0058EF90[i][1] * 600 + 300;
        if (D_0058EF90[i][0] == 0) {
            B3D_SetModel(clump, -1, border + 0xB9);
            model = B3D_GetModel(border + 0xB9);
            border++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = 8700.0f;
            pos->y = 0.0f;
            pos->z = D_0058EF90[i][1] * 600 + 300;
        }
        if (D_0058EF90[i][1] == 0) {
            B3D_SetModel(clump, -1, border + 0xB9);
            model = B3D_GetModel(border + 0xB9);
            border++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = D_0058EF90[i][0] * 600 + 300;
            pos->y = 0.0f;
            pos->z = 5100.0f;
        }
    }
    clump = (B3dChunkHeader *)func_00540E00(data, 3);
    for (i = 0; i < 14; i++) {
        B3D_SetModel(clump, -1, i + 0x55);
        model = B3D_GetModel(i + 0x55);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F008[i][0];
        pos->y = 0.0f;
        pos->z = D_0058F008[i][1];
    }
    clump = (B3dChunkHeader *)func_00540E00(data, 4);
    border = 0;
    for (i = 0; i < 27; i++) {
        B3D_SetModel(clump, -1, i + 0x63);
        model = B3D_GetModel(i + 0x63);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F078[i][0];
        pos->y = 0.0f;
        pos->z = D_0058F078[i][1];
        if (D_0058F078[i][2] != -1.0f) {
            B3D_SetModel(clump, -1, border + 0x7E);
            model = B3D_GetModel(border + 0x7E);
            border++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = D_0058F078[i][2];
            pos->y = 0.0f;
            pos->z = D_0058F078[i][3];
        }
    }
}

/* from ovl/bmap/work/n073/func_005418F8.c */
/* Deletes all models of the field map grid (tiles, borders, markers). */
void func_005418F8(void)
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

/* from ovl/bmap/work/n074/func_005419B0.c */
/* Shows or hides the large field map's models (scaled to the map size), dimmed or not. */
void func_005419B0(s8 hide, s8 dim, B3dV3d *scale)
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
            if (((*(s32 *)0x01FFFB30 >> i) & 1) && D_0058F078[i][0] != -1.0f) {
                model->unkE |= 1;
            }
        } else {
            *(u16 *)&model->unkE &= 0xFFFE;
        }
        if (D_0058F078[i][2] != -1.0f) {
            model = B3D_GetModel(sub + 0x7E);
            B3D_ScaleObject((B3dMatrix *)model->matrix, scale, 0);
            if (hide == 0) {
                if (((*(s32 *)0x01FFFB30 >> i) & 1) && D_0058F078[i][0] != -1.0f) {
                    model->unkE |= 1;
                }
            } else {
                *(u16 *)&model->unkE &= 0xFFFE;
            }
            sub++;
        }
    }
}

/* from ovl/bmap/work/n074/func_00541CB8.c */
/* Creates the large field map's models from the map's model pack and places them on the grid. */
void func_00541CB8(void *pack)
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
        data = func_00540E00(pack, (u8)(i + 14));
        B3D_SetModel((B3dChunkHeader *)data, -1, handle);
        model = B3D_GetModel(handle);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F228[i][0] * 600 + 300;
        pos->y = 0;
        pos->z = D_0058F228[i][1] * 600 + 300;
        if (D_0058F228[i][0] == 0) {
            B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
            model = B3D_GetModel(edge + 0x94);
            edge++;
            model->unk8 = 4;
            pos = &model->matrix->pos;
            pos->x = 2700.0f;
            pos->y = 0;
            pos->z = D_0058F228[i][1] * 600 + 300;
        }
    }

    data = func_00540E00(pack, 14);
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

    data = func_00540E00(pack, 25);
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = -300.0f;
    pos->y = 0;
    pos->z = 1500.0f;
    data = func_00540E00(pack, 25);
    B3D_SetModel((B3dChunkHeader *)data, -1, edge + 0x94);
    model = B3D_GetModel(edge + 0x94);
    edge++;
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 2100.0f;
    pos->y = 0;
    pos->z = -300.0f;

    data = func_00540E00(pack, 4);
    for (i = 0; i < 27; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x63);
        model = B3D_GetModel(i + 0x63);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F250[i][0];
        pos->y = 0;
        pos->z = D_0058F250[i][1];
    }

    data = func_00540E00(pack, 13);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x55);
        model = B3D_GetModel(i + 0x55);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_0058F240[i][0];
        pos->y = 0;
        pos->z = D_0058F240[i][1];
    }
}

/* from ovl/bmap/work/n074/func_00542068.c */
/* Frees the models of the large field map (unit, marker and icon model ranges). */
void func_00542068(void)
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

/* from ovl/bmap/work/n074/func_00542100.c */
/* Shows or hides the small field map's models (scaled to the map size), dimmed or not. */
void func_00542100(s8 hide, s8 dim, B3dV3d *scale)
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
            if (((*(s32 *)0x01FFFB30 >> i) & 1) && D_0058F250[i][0] != -1.0f) {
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

/* from ovl/bmap/work/n075/func_00542330.c */
/* Task of the big field map window: sets up cameras, player/ship markers and map models, then runs the open/scroll/close states. */
void func_00542330(Task *task)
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
        if (D_00630F64 == 0) {
            func_005419B0(0, 0, &scale);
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
        func_00540CF8(0x6B9, 0x13, 0, 0, 0x200, 0x1C0);
        model = B3D_GetModel(0x4A);
        model->unkE |= 1;
        if (D_00630F64 == 0) {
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
        func_00541390(1);
        work->unk2 = 1;
        work->state = 1;
        break;
    case 1:
        if (work->isOtherMap == 1) {
            func_00543518(work);
        }
        if (func_00541558() == 1) {
            func_005415A0();
            work->state = 2;
        }
        break;
    case 2:
        if (work->isOtherMap == 1) {
            func_00543518(work);
        }
        if (work->unk2 == 2) {
            work->state = 3;
        }
        break;
    case 3:
        if (D_003C98C0 & 0x20) {
            func_00541390(0);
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
            func_00543518(work);
        }
        break;
    case 4:
        if (work->isOtherMap == 1) {
            func_00543518(work);
        }
        if (func_00541558() == 1) {
            work->unk2 = 4;
            work->state = 5;
        }
        break;
    case 5:
        break;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00542C58);

/* from ovl/bmap/work/n076/func_00543518.c */
/* Blinks the big field map's "other map" marker: visible for 10 of every 20 frames. */
void func_00543518(BigFGMapWork *work)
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

/* from ovl/bmap/work/n077/func_00543588.c */
/* Task of the big dungeon map window: loads the floor, places the room, door, object and player markers, then runs the zoom/scroll/close states. */
void func_00543588(Task *task)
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
        func_00547518(FIFO_GetAddress(fifo), work->floor, work->mapNo);
        FIFO_UnLockMemory(fifo);
        FIFO_OpenMemory(fifo);
        work->unk2B = ret;
        work->state = 2;
    case 2:
        work->texture = B3D_MakeSubRaster(5, 5, 0x1F6, 0x1B6, 0xAF);
        D_00593368.x = 1.0f;
        D_00593368.y = 1.0f;
        D_00593368.z = 1.0f;
        work->xMin = D_00590D98[work->floor].xMin;
        work->xMax = D_00590D98[work->floor].xMax;
        work->zMin = D_00590D98[work->floor].zMin;
        work->zMax = D_00590D98[work->floor].zMax;
        player = FMAP_PlayerWorkGet();

        /* rooms already visited */
        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            FMAP_getMapAreaNo(D_0058F328[work->floor][i], &fmapNo, &areaNo, NULL);
            fmapNo--;
            areaNo--;
            /* visited-area bits of the save data (three words per field map at 0x01FFFB34) */
            if ((*(s32 *)(0x01FFFB34 + (areaNo / 32) * 4 + fmapNo * 12) >> areaNo) & 1) {
                handle = i + 0xAC;
                model = B3D_GetModel(handle);
                model->unkE |= 1;
                B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00630F68[i].unk8, D_00630F68[i].unkC,
                                        D_00630F68[i].unk10, D_00630F68[i].unk14);
                pos = &model->matrix->pos;
                pos->x = D_00630F68[i].unk0;
                pos->y = 0.0f;
                pos->z = D_00630F68[i].unk4;
                B3D_ModelSetNodeZMask(handle, -1, 3);
                B3D_ModelSetNodeBlend(handle, -1, 3);
                B3D_ModelSetMaterialAlpha(0x50, handle, -1);
            }
        }

        /* player marker */
        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            if (D_0058F328[work->floor][i] == work->mapNo) {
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
                func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[i].unk14, D_00630F68[i].unk8, D_00630F68[i].unkC,
                              D_00630F68[i].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                pos->x += D_00630F68[i].unk0;
                pos->z += D_00630F68[i].unk4;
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
        step = (D_00590D98[work->floor].yMax - D_00590D98[work->floor].yMin) * 0.25f;
        pos->y = D_00590D98[work->floor].yMin;
        pos->z = src->z;
        if (pos->z < work->zMin) {
            pos->z = work->zMin;
        } else if (pos->z > work->zMax) {
            pos->z = work->zMax;
        }
        while (pos->y < D_00590D98[work->floor].yMax - step) {
            pos->y += 5.0f;
            if (pos->y > D_00590D98[work->floor].yMax) {
                pos->y = D_00590D98[work->floor].yMax;
            } else {
                D_00593368.x += 0.1;
                D_00593368.z += 0.1;
            }
            if (pos->y == D_00590D98[work->floor].yMax) {
                work->xMin = D_00590D98[work->floor].xNear;
                work->xMax = D_00590D98[work->floor].xNear;
                work->zMin = D_00590D98[work->floor].zNear;
                work->zMax = D_00590D98[work->floor].zNear;
            } else {
                rate = (pos->y - D_00590D98[work->floor].yMin) /
                       (D_00590D98[work->floor].yMax - D_00590D98[work->floor].yMin) * 100.0f;
                work->xMin = D_00590D98[work->floor].xMin +
                             (D_00590D98[work->floor].xNear - D_00590D98[work->floor].xMin) * rate / 100.0f;
                work->xMax = D_00590D98[work->floor].xMax -
                             (D_00590D98[work->floor].xMax - D_00590D98[work->floor].xNear) * rate / 100.0f;
                work->zMin = D_00590D98[work->floor].zMin +
                             (D_00590D98[work->floor].zNear - D_00590D98[work->floor].zMin) * rate / 100.0f;
                work->zMax = D_00590D98[work->floor].zMax -
                             (D_00590D98[work->floor].zMax - D_00590D98[work->floor].zNear) * rate / 100.0f;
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
        B3D_ScaleObject((B3dMatrix *)B3D_GetModel(0x9C)->matrix, &D_00593368, 0);
        for (i = 0; i < 2; i++) {
            camera = B3D_GetCamera(i + 0x14);
            camera->texture = work->texture;
            camera->flags |= 3;
        }
        func_00540CF8(0x6B9, 0x13, 0, 0, 0x200, 0x1C0);
        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0x4E);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x4E, -1, 3);
            B3D_ModelSetMaterialAlpha(0xFA, i + 0x4E, -1);
        }

        /* grid lines */
        for (i = 0; i < D_00591378[work->floor].countX; i++) {
            model = B3D_GetModel(i + 0x50);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x50, -1, 3);
            B3D_ModelSetMaterialAlpha(0x20, i + 0x50, -1);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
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
        for (i = 0; i < D_00591378[work->floor].countZ; i++) {
            model = B3D_GetModel(i + 0x7D);
            model->unkE |= 1;
            B3D_ModelSetNodeBlend(i + 0x7D, -1, 3);
            B3D_ModelSetMaterialAlpha(0x20, i + 0x7D, -1);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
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
        if (D_00591B38[work->floor].door[0].mapNo != -1) {
            for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
                if (D_0058F328[work->floor][i] == D_00591B38[work->floor].door[0].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0x9E);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00591B38[work->floor].door[0].quat[0], D_00591B38[work->floor].door[0].quat[1],
                                                D_00591B38[work->floor].door[0].quat[2], D_00591B38[work->floor].door[0].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00591B38[work->floor].door[0].x;
                        pos->y = 0.0f;
                        pos->z = D_00591B38[work->floor].door[0].z;
                    }
                    break;
                }
            }
        }
        if (D_00591B38[work->floor].door[1].mapNo != -1) {
            for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
                if (D_0058F328[work->floor][i] == D_00591B38[work->floor].door[1].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0x9F);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00591B38[work->floor].door[1].quat[0], D_00591B38[work->floor].door[1].quat[1],
                                                D_00591B38[work->floor].door[1].quat[2], D_00591B38[work->floor].door[1].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00591B38[work->floor].door[1].x;
                        pos->y = 0.0f;
                        pos->z = D_00591B38[work->floor].door[1].z;
                    }
                    break;
                }
            }
        }

        /* stairs of the visited rooms */
        if (D_00592580[work->floor].door[0].mapNo != -1) {
            for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
                if (D_0058F328[work->floor][i] == D_00592580[work->floor].door[0].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0xA5);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00592580[work->floor].door[0].quat[0], D_00592580[work->floor].door[0].quat[1],
                                                D_00592580[work->floor].door[0].quat[2], D_00592580[work->floor].door[0].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00592580[work->floor].door[0].x;
                        pos->y = 0.0f;
                        pos->z = D_00592580[work->floor].door[0].z;
                        B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
                    }
                    break;
                }
            }
        }
        if (D_00592580[work->floor].door[1].mapNo != -1) {
            for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
                if (D_0058F328[work->floor][i] == D_00592580[work->floor].door[1].mapNo) {
                    if (B3D_GetModel(i + 0xAC)->unkE & 1) {
                        model = B3D_GetModel(0xA6);
                        model->unkE |= 1;
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00592580[work->floor].door[1].quat[0], D_00592580[work->floor].door[1].quat[1],
                                                D_00592580[work->floor].door[1].quat[2], D_00592580[work->floor].door[1].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00592580[work->floor].door[1].x;
                        pos->y = 0.0f;
                        pos->z = D_00592580[work->floor].door[1].z;
                        B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
                    }
                    break;
                }
            }
        }

        /* objects in the visited rooms */
        count = 0;
        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            for (j = 0; D_00593140[j].mapNo != -1; j++) {
                if (D_0058F328[work->floor][i] == D_00593140[j].mapNo && (B3D_GetModel(i + 0xAC)->unkE & 1)) {
                    model = B3D_GetModel(count + 0xA0);
                    count++;
                    model->unkE |= 1;
                    pos = &model->matrix->pos;
                    pos->x = D_00593140[j].x;
                    pos->y = 0.0f;
                    pos->z = D_00593140[j].z;
                    func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[i].unk14, D_00630F68[i].unk8, D_00630F68[i].unkC,
                                  D_00630F68[i].unk10);
                    rotY = -rotY;
                    sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                    pos->x += D_00630F68[i].unk0;
                    pos->z += D_00630F68[i].unk4;
                    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                    model->matrix->right = D_0058EF60;
                    model->matrix->up = D_0058EF70;
                    model->matrix->at = D_0058EF80;
                    B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
                }
            }
        }

        /* entrance marker */
        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            if (D_0058F328[work->floor][i] == work->mapNo) {
                model = B3D_GetModel(0x9D);
                model->unkE |= 1;
                if (D_006312CC == 0x305C || D_006312CC == 0x305E) {
                    if (D_00592580[work->floor].door[0].mapNo == work->mapNo) {
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00592580[work->floor].door[0].quat[0], D_00592580[work->floor].door[0].quat[1],
                                                D_00592580[work->floor].door[0].quat[2], D_00592580[work->floor].door[0].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00592580[work->floor].door[0].x;
                        pos->y = 0.0f;
                        pos->z = D_00592580[work->floor].door[0].z;
                    } else {
                        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_00592580[work->floor].door[1].quat[0], D_00592580[work->floor].door[1].quat[1],
                                                D_00592580[work->floor].door[1].quat[2], D_00592580[work->floor].door[1].quat[3]);
                        pos = &model->matrix->pos;
                        pos->x = D_00592580[work->floor].door[1].x;
                        pos->y = 0.0f;
                        pos->z = D_00592580[work->floor].door[1].z;
                    }
                } else {
                    FMAP_GetPlayerIriguchiPosition(D_006312CC, &entX, &entY, &entZ);
                    pos = &model->matrix->pos;
                    pos->x = entX;
                    pos->y = 0.0f;
                    pos->z = entZ;
                    func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[i].unk14, D_00630F68[i].unk8, D_00630F68[i].unkC,
                                  D_00630F68[i].unk10);
                    rotY = -rotY;
                    sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                    pos->x += D_00630F68[i].unk0;
                    pos->z += D_00630F68[i].unk4;
                    B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                }
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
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
        func_00541390(1);
        work->jotai = 1;
        work->state = 3;
        break;
    case 3:
        func_00547440(work->floor);
        for (i = 0; i < D_00591378[work->floor].countX; i++) {
            model = B3D_GetModel(i + 0x50);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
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
        for (i = 0; i < D_00591378[work->floor].countZ; i++) {
            model = B3D_GetModel(i + 0x7D);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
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
        if (func_00541558() == 1) {
            func_005415A0();
            work->state = 4;
        }
        break;
    case 4:
        func_00547440(work->floor);
        if (work->jotai == 2) {
            work->state = 5;
        }
        break;
    case 5:
        if (sys_padTrig[0] & 0x20) {
            func_00547440(work->floor);
            func_00541390(0);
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
            if (pos->y < D_00590D98[work->floor].yMin) {
                pos->y = D_00590D98[work->floor].yMin;
            } else {
                D_00593368.x -= 0.1;
                D_00593368.z -= 0.1;
            }
            if (pos->y == D_00590D98[work->floor].yMin) {
                work->xMin = D_00590D98[work->floor].xMin;
                work->xMax = D_00590D98[work->floor].xMax;
                work->zMin = D_00590D98[work->floor].zMin;
                work->zMax = D_00590D98[work->floor].zMax;
            } else {
                rate = (pos->y - D_00590D98[work->floor].yMin) /
                       (D_00590D98[work->floor].yMax - D_00590D98[work->floor].yMin) * 100.0f;
                work->xMin = D_00590D98[work->floor].xMin +
                             (D_00590D98[work->floor].xNear - D_00590D98[work->floor].xMin) * rate / 100.0f;
                work->xMax = D_00590D98[work->floor].xMax -
                             (D_00590D98[work->floor].xMax - D_00590D98[work->floor].xNear) * rate / 100.0f;
                work->zMin = D_00590D98[work->floor].zMin +
                             (D_00590D98[work->floor].zNear - D_00590D98[work->floor].zMin) * rate / 100.0f;
                work->zMax = D_00590D98[work->floor].zMax -
                             (D_00590D98[work->floor].zMax - D_00590D98[work->floor].zNear) * rate / 100.0f;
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
            if (pos->y > D_00590D98[work->floor].yMax) {
                pos->y = D_00590D98[work->floor].yMax;
            } else {
                D_00593368.x += 0.1;
                D_00593368.z += 0.1;
            }
            if (pos->y == D_00590D98[work->floor].yMax) {
                work->xMin = D_00590D98[work->floor].xNear;
                work->xMax = D_00590D98[work->floor].xNear;
                work->zMin = D_00590D98[work->floor].zNear;
                work->zMax = D_00590D98[work->floor].zNear;
            } else {
                rate = (pos->y - D_00590D98[work->floor].yMin) /
                       (D_00590D98[work->floor].yMax - D_00590D98[work->floor].yMin) * 100.0f;
                work->xMin = D_00590D98[work->floor].xMin +
                             (D_00590D98[work->floor].xNear - D_00590D98[work->floor].xMin) * rate / 100.0f;
                work->xMax = D_00590D98[work->floor].xMax -
                             (D_00590D98[work->floor].xMax - D_00590D98[work->floor].xNear) * rate / 100.0f;
                work->zMin = D_00590D98[work->floor].zMin +
                             (D_00590D98[work->floor].zNear - D_00590D98[work->floor].zMin) * rate / 100.0f;
                work->zMax = D_00590D98[work->floor].zMax -
                             (D_00590D98[work->floor].zMax - D_00590D98[work->floor].zNear) * rate / 100.0f;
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

        for (i = 0; i < D_00591378[work->floor].countX; i++) {
            model = B3D_GetModel(i + 0x50);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearX, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidX, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarX, 0);
            }
        }
        for (i = 0; i < D_00591378[work->floor].countZ; i++) {
            model = B3D_GetModel(i + 0x7D);
            model->matrix->right = D_0058EF60;
            model->matrix->up = D_0058EF70;
            model->matrix->at = D_0058EF80;
            B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            if (pos->y < 100.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridNearZ, 0);
            } else if (pos->y < 200.0f) {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridMidZ, 0);
            } else {
                B3D_ScaleObject((B3dMatrix *)model->matrix, &gridFarZ, 0);
            }
        }

        for (i = 0; i < 36 && D_0058F328[work->floor][i] != -1; i++) {
            if (D_0058F328[work->floor][i] == work->mapNo) {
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
                func_00540E20(&rotX, &rotY, &rotZ, D_00630F68[i].unk14, D_00630F68[i].unk8, D_00630F68[i].unkC,
                              D_00630F68[i].unk10);
                rotY = -rotY;
                sceVu0RotMatrixY((f32 (*)[4])model->matrix, (f32 (*)[4])model->matrix, rotY);
                pos->x += D_00630F68[i].unk0;
                pos->z += D_00630F68[i].unk4;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
                break;
            }
        }
        for (i = 0; i < 2; i++) {
            model = B3D_GetModel(i + 0xA5);
            if (model->unkE & 1) {
                model->matrix->right = D_0058EF60;
                model->matrix->up = D_0058EF70;
                model->matrix->at = D_0058EF80;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
            }
        }
        for (i = 0; i < 3; i++) {
            model = B3D_GetModel(i + 0xA0);
            if (model->unkE & 1) {
                model->matrix->right = D_0058EF60;
                model->matrix->up = D_0058EF70;
                model->matrix->at = D_0058EF80;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);
            }
        }
        model = B3D_GetModel(0x9D);
        model->matrix->right = D_0058EF60;
        model->matrix->up = D_0058EF70;
        model->matrix->at = D_0058EF80;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &D_00593368, 0);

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
        func_00547440(work->floor);
        break;
    case 6:
        func_00547440(work->floor);
        work->readId = _DISC_RegistReadFile(work->unk8, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 7;
        }
        break;
    case 7:
        func_00547440(work->floor);
        if (func_00541558() == 1) {
            if ((s8)work->unk2B == 1) {
                func_00547EC8(work->floor);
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
            func_00547518(FIFO_GetAddress(fifo), work->floor, work->mapNo);
            FIFO_UnLockMemory(fifo);
            FIFO_OpenMemory(fifo);
            work->jotai = 4;
            work->state = 9;
        }
        break;
    case 9:
        func_00547440(work->floor);
        break;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00545EC0);

/* from ovl/bmap/work/n079/func_005473E0.c */
/* Returns the dungeon floor whose model list contains map id, or -1. */
s16 func_005473E0(s16 mapId)
{
    s32 floor;
    s32 i;

    for (floor = 0; floor < 47; floor++) {
        for (i = 0; i < 36; i++) {
            if (D_0058F328[floor][i] == mapId) {
                return floor;
            }
        }
    }
    return -1;
}

/* from ovl/bmap/work/n079/func_00547440.c */
/* Prints the dungeon floor's name centred at the bottom of the map screen. */
void func_00547440(s16 floor)
{
    s32 oldCamera;
    char *name;

    oldCamera = FSF_ChangeCamera(21);
    FSF_SetFont(1);
    FSF_SetDispArea(0, 0, 512, 448, 0);
    FSF_SetPriority(200);
    FSF_SetFontColor(255, 255, 255, 255);
    name = D_005915B0[floor];
    FSF_MoveFocus(1, 130 - strlen(name) / 2 * 8, 409.0f);
    FSF_Print(name);
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/bmap/work/n079/func_00547518.c */
/* Sets up the dungeon map display for a given floor index: scene spaces, map cameras 0x13-0x16, markers and models. */
void func_00547518(f32 *src, s16 floor, s16 mapNo)
{
    B3dV3d planeScale = { 1585.0f, 1.0f, 1460.0f };
    B3dV3d lineXScale = { 0.5f, 1.0f, 5.0f };
    B3dV3d lineZScale = { 5.0f, 1.0f, 0.5f };
    B3dV3d frameScale = { 1750.0f, 1.0f, 1435.0f };
    B3dV3d baseScale = D_0059FF98;
    u8 *data;
    B3dCameraParam *camera;
    B3dModel *model;
    B3dV3d *pos;
    s32 i;

    D_006312CC = *(s16 *)0x01FFF874;
    src++;
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 4);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 6);
    B3D_MakeSceneSpace(&D_0058EF00, &D_0058EF10, 5);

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
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF20, 0.25f, 0);
    B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF40, 0.5f, 0);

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
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF20, 0.25f, 0);
        B3D_RotateObject((B3dRwMatrix *)camera->matrix, &D_0058EF50, &D_0058EF40, 0.5f, 0);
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

    for (i = 0; i < 36 && D_0058F328[floor][i] != -1; i++) {
        D_00630F68[i].unk0 = *src++;
        D_00630F68[i].unk4 = *src++;
        D_00630F68[i].unk8 = *src++;
        D_00630F68[i].unkC = *src++;
        D_00630F68[i].unk10 = *src++;
        D_00630F68[i].unk14 = *src++;
    }
    data = (u8 *)src;

    for (i = 0; i < 36 && D_0058F328[floor][i] != -1; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 20)), -1, i + 0xAC);
        model = B3D_GetModel(i + 0xAC);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    for (i = 0; i < 5; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 15)), -1, i + 0xA7);
        model = B3D_GetModel(i + 0xA7);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = 0.0f;
    }
    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 0), -1, 0x9C);
    B3D_GetModel(0x9C)->unk8 = 4;
    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 1), -1, 0x9D);
    B3D_GetModel(0x9D)->unk8 = 4;

    B3D_SetModel((B3dChunkHeader *)func_00540E00(data, 2), -1, 0x4A);
    model = B3D_GetModel(0x4A);
    model->unk8 = 6;
    pos = &model->matrix->pos;
    pos->x = 3603.0f;
    pos->y = 5.0f;
    pos->z = 2202.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    for (i = 1; i < 4; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 2)), -1, i + 0x4A);
        model = B3D_GetModel(i + 0x4A);
        model->unk8 = 6;
        pos = &model->matrix->pos;
        pos->x = 3603.0f;
        pos->y = 6.0f;
        pos->z = 2190.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &planeScale, 0);
    }
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(data, (u8)(i + 6)), -1, i + 0x4E);
        model = B3D_GetModel(i + 0x4E);
        model->unk8 = 5;
        pos = &model->matrix->pos;
        pos->x = 3610.0f;
        pos->y = 0.0f;
        pos->z = 5000.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &frameScale, 0);
    }

    data = func_00540E00(src, 8);
    for (i = 0; i < D_00591378[floor].countX; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x50);
        model = B3D_GetModel(i + 0x50);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = D_00591378[floor].x0 + (f32)(i * 200);
        pos->y = 0.0f;
        pos->z = 0.0f;
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineXScale, 0);
    }
    data = func_00540E00(src, 9);
    for (i = 0; i < D_00591378[floor].countZ; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0x7D);
        model = B3D_GetModel(i + 0x7D);
        model->unk8 = 4;
        pos = &model->matrix->pos;
        pos->x = 0.0f;
        pos->y = 0.0f;
        pos->z = D_00591378[floor].z0 + (f32)(i * 200);
        B3D_ScaleObject((B3dMatrix *)model->matrix, &lineZScale, 0);
    }

    B3D_SetModel((B3dChunkHeader *)func_00540E00(src, 10), -1, 0x9B);
    model = B3D_GetModel(0x9B);
    model->unk8 = 4;
    pos = &model->matrix->pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    B3D_ScaleObject((B3dMatrix *)model->matrix, &baseScale, 0);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)func_00540E00(src, (u8)(i + 11)), -1, i + 0x9E);
        B3D_GetModel(i + 0x9E)->unk8 = 4;
    }
    data = func_00540E00(src, 14);
    for (i = 0; i < 2; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA5);
        B3D_GetModel(i + 0xA5)->unk8 = 4;
    }
    data = func_00540E00(src, 13);
    for (i = 0; i < 3; i++) {
        B3D_SetModel((B3dChunkHeader *)data, -1, i + 0xA0);
        B3D_GetModel(i + 0xA0)->unk8 = 4;
    }
    D_0058EEF8 = 1;
}

/* from ovl/bmap/work/n080/func_00547EC8.c */
/* Frees the scenes, cameras and models of the dungeon map of one floor. */
void func_00547EC8(s16 floor)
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
    for (; i < 36 && D_0058F328[floor][i] != -1; i++) {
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
    for (i = 0; i < (D_00591378 + floor)->countX; i++) {
        B3D_DelModel(i + 0x50);
    }
    for (i = 0; i < (D_00591378 + floor)->countZ; i++) {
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

/* from ovl/bmap/work/n080/func_005480E8.c */
/* Shows one dungeon map model half transparent on top and hides up to two others. */
void func_005480E8(s32 near, s32 mid, s32 far)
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
    D_00630F60 = near;
}

/* from ovl/bmap/work/n080/func_005481B8.c */
/* Starts (or reverses) the cross fade between two dungeon map models. */
void func_005481B8(s32 from, s32 to)
{
    BmapDgFadeWork *work;
    B3dModel *model;
    s16 alpha;

    if (D_00630F60 == from) {
        return;
    }
    if (D_00630F5C == NULL) {
        D_00630F5C = SYS_RgstTask(func_00548390, sizeof(BmapDgFadeWork), 0xFF);
        work = (BmapDgFadeWork *)D_00630F5C->state;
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
        work = (BmapDgFadeWork *)D_00630F5C->state;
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
    D_00630F60 = from;
}

/* from ovl/bmap/work/n080/func_00548390.c */
/* Task: fades one dungeon map model in and the other out, then hides the old one. */
void func_00548390(Task *task)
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
        SYS_DelTask(D_00630F5C);
        D_00630F5C = NULL;
    } else {
        B3D_ModelSetMaterialAlpha(work->fromAlpha, work->fromModel, -1);
        B3D_ModelSetMaterialAlpha(work->toAlpha, work->toModel, -1);
    }
}

/* from ovl/bmap/work/n080/MapNaibu_AcidJikko.c */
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

/* from ovl/bmap/work/port/BIT_ADDSUM.c */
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

/* from ovl/bmap/work/port/BIT_CHKSUM.c */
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

/* from ovl/bmap/work/port/SL_StartGameDataLoad.c */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_00632448 = SYS_RgstTask(func_0054BF50, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_00632448->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00632458 = 0;
    D_0063245C = 0;
    D_00633108 = 0;
    SYS_SetValResetKyokaFlag(0);
}

/* from ovl/bmap/work/port/SL_GetGameDataLoadStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataLoadStat(void)
{
    return ((SlLoadWork *)D_00632448->state)->stat;
}

/* from ovl/bmap/work/port/SL_GameDataLoadPadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataLoadPadOn(void)
{
    ((ItemSortWinWork *)D_00632448->state)->closing = 1;
}

/* from ovl/bmap/work/port/SL_EndGameDataLoad.c */
/* Deletes the game-data load task and allows soft reset again. */
void SL_EndGameDataLoad(void)
{
    SYS_DelTask(D_00632448);
    D_00632448 = NULL;
    SYS_SetValResetKyokaFlag(1);
}

/* from ovl/bmap/work/port/SL_StartSaveKakunin.c */
/* Registers the save confirmation task, forbids soft reset and stops the play-time counter. */
void SL_StartSaveKakunin(void)
{
    SlKakuninWork *work;

    D_00632444 = SYS_RgstTask(func_0054C8B0, sizeof(SlKakuninWork), 0xFF);
    work = (SlKakuninWork *)D_00632444->state;
    work->unkC = 1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00633108 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

/* from ovl/bmap/work/recovered/SL_SaveKakuninPadOn.c */
void SL_SaveKakuninPadOn(void)
{
    *(s32 *)((u8 *)D_00632444->state + 0x8) = 1;
}

/* from ovl/bmap/work/recovered/SL_GetSaveKakuninStat.c */
s32 SL_GetSaveKakuninStat(void)
{
    return *(s32 *)((u8 *)D_00632444->state + 0x4);
}

/* from ovl/bmap/work/port/SL_EndSaveKakunin.c */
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
    SYS_DelTask(D_00632444);
    D_00632444 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/bmap/work/port/SL_StartGameDataSave.c */
/* Starts the save-game screen task and stops the play-time counter while it runs. */
void SL_StartGameDataSave(s16 arg0, s16 arg1)
{
    SlSaveWork *work;
    Task *task;

    task = SYS_RgstTask(func_0054CF08, sizeof(SlSaveWork), 0xFF);
    work = (SlSaveWork *)task->state;
    D_00632448 = task;
    work->unk22 = arg1;
    work->unk20 = arg0;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->unk0 = 0;
    D_00632458 = 0;
    D_0063245C = 0;
    D_00633108 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

/* from ovl/bmap/work/port/SL_GetGameDataSaveStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataSaveStat(void)
{
    return ((SlLoadWork *)D_00632448->state)->stat;
}

/* from ovl/bmap/work/port/SL_GameDataSavePadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataSavePadOn(void)
{
    ((ItemSortWinWork *)D_00632448->state)->closing = 1;
}

/* from ovl/bmap/work/port/SL_EndGameDataSave.c */
/* Deletes the save screen task and restarts the play-time counter. */
void SL_EndGameDataSave(void)
{
    SYS_DelTask(D_00632448);
    D_00632448 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/bmap/work/port/SL_SlotSosaDispOn.c */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00633108 = 1;
}

/* from ovl/bmap/work/port/func_00548B70.c */
/* Starts the black full-screen fade panel (prim 0x71C): fadeOut != 0 starts opaque and fades out, 0 fades in. */
void func_00548B70(s8 fadeOut)
{
    Task *task;
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    task = SYS_RgstTask(func_00548C80, sizeof(SlFadeWork), 0xFF);
    work = (SlFadeWork *)task->state;
    D_00632454 = task;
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

/* from ovl/bmap/work/recovered/func_00548C80.c */
void func_00548C80(Task *task)
{
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (SlFadeWork *)task->state;
    prim = B3D_Get2DDrawPrim(0x71C);
    if (work->mode != 0) {
        if (work->mode != 1) {
            return;
        }
        work->alpha += 50;
        if (work->alpha >= 0xFF) {
            work->alpha = 0xFF;
            work->mode = 2;
            work->done = 1;
        }
    } else {
        work->alpha -= 50;
        if (work->alpha <= 0) {
            work->mode = 2;
            work->done = 1;
            work->alpha = 0;
        }
    }
    prim->color.a = work->alpha;
}

/* from ovl/bmap/work/port/func_00548D18.c */
/* If the fade has finished, removes the fade panel and its task and returns 1; otherwise returns 0. */
s32 func_00548D18(void)
{
    if (((SlFadeWork *)D_00632454->state)->done != 1) {
        return 0;
    }
    B3D_UnLink2DDrawPrim(0x71C);
    SYS_DelTask(D_00632454);
    D_00632454 = NULL;
    return 1;
}

/* from ovl/bmap/work/port/func_00548D68.c */
/* Loads the save screen's three textures from file fileNo and sets up the background quad and the bar/line prims. */
void func_00548D68(u16 fileNo)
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
    B3D_SetImageTexture(func_0054BF30(data, 0), 1, 0, -1, 0x40);
    B3D_SetImageTexture(func_0054BF30(data, 1), 1, 0, -1, 0x41);
    B3D_SetImageTexture(func_0054BF30(data, 2), 1, 0, -1, 0x42);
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

/* from ovl/bmap/work/port/func_00549118.c */
/* Removes the save screen background prims (0x6CA-0x6CE) and deletes its three textures. */
void func_00549118(void)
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

/* from ovl/bmap/work/port/func_00549190.c */
/* Marks all 16 save file entries as unused (slot 0xFF). */
void func_00549190(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_00632760[i].slot = 0xFF;
    }
}

/* from ovl/bmap/work/recovered/func_005491C8.c */
void func_005491C8(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_00632480[i].unk0 = 0xFE;
    }
}

/* from ovl/bmap/work/port/func_00549200.c */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_00549200(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_005937F8) {
    case 0:
        func_00549190();
        func_005491C8();
        D_00632C70 = 0;
        strcpy(D_00632C30, "/BASLUS-21270G*");
        D_005937F8 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_00632C30, 0x10, D_00631300);
        if (ret > 0) {
            D_00632C70 = ret;
            for (i = 0; i < D_00632C70; i++) {
                strcpy(D_00632760[i].path, "/");
                strcat(D_00632760[i].path, D_00631300[i].name);
                D_00632760[i].year = D_00631300[i].modified.year;
                D_00632760[i].month = D_00631300[i].modified.month;
                D_00632760[i].day = D_00631300[i].modified.day;
                D_00632760[i].hour = D_00631300[i].modified.hour;
                D_00632760[i].min = D_00631300[i].modified.min;
                D_00632760[i].sec = D_00631300[i].modified.sec;
                D_00632760[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_00631B40 = 0;
            D_005937F8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_005937F8 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_005937F8 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_00631B00, D_00632760[D_00631B40].path);
        strcat((char *)D_00631B00, "/*");
        slot = (D_00631B00[0x10] - '0') * 10 + (D_00631B00[0x11] - '0');
        D_005937F8 = 3;
        D_00632760[D_00631B40].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_00631B00, 6, D_00631700);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_00631700[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00632480[D_00631B40].unk0 = 0xFF;
                D_00631B40++;
                if (D_00631B40 >= D_00632C70) {
                    D_005937F8 = 0;
                    return 1;
                }
                D_005937F8 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_00631700[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_00631700[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_00631700[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_00631700[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_00631700[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_00631B00, D_00632760[D_00631B40].path);
                    strcat((char *)D_00631B00, "/");
                    strcat((char *)D_00631B00, "pad.bin");
                    D_005937F8 = 4;
                } else {
                    D_00632480[D_00631B40].unk0 = 0xFF;
                    D_00631B40++;
                    if (D_00631B40 >= D_00632C70) {
                        D_005937F8 = 0;
                        return 1;
                    }
                    D_005937F8 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00632480[D_00631B40].unk0 = 0xFF;
            D_00631B40++;
            if (D_00631B40 >= D_00632C70) {
                D_005937F8 = 0;
                return 1;
            }
            D_005937F8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005937F8 = 0;
            D_00632C70 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_00631B00, (u8 *)&D_00632480[D_00631B40], sizeof(SlFileHead));
        if (ret == 1) {
            D_00631B40++;
            if (D_00631B40 >= D_00632C70) {
                D_005937F8 = 0;
                return 1;
            }
            D_005937F8 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00632480[D_00631B40].unk0 = 0xFF;
            D_00631B40++;
            if (D_00631B40 >= D_00632C70) {
                D_005937F8 = 0;
                return 1;
            }
            D_005937F8 = 2;
        } else if (ret == -2 || ret == -1) {
            D_005937F8 = 0;
            D_00632C70 = 0;
            return -1;
        }
        break;
    }
    return 0;
}

/* from ovl/bmap/work/port/func_00549748.c */
/* Sorts the save file entries and their headers by save slot number; unused slots become empty. */
void func_00549748(void)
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
            if (D_00632760[j].slot == i) {
                entries[i] = D_00632760[j];
                headers[i] = D_00632480[j];
            }
        }
    }
    for (i = 0; i < 16; i++) {
        D_00632760[i] = entries[i];
        D_00632480[i] = headers[i];
    }
}

/* from ovl/bmap/work/port/func_00549A80.c */
/* Registers the memory card slot selection task and sets up its work. */
void func_00549A80(void)
{
    SlPortSelWork *work;

    D_0063244C = SYS_RgstTask(func_00549B30, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_0063244C->state;
    work->cursor = D_00632458;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_0063245C;
}

/* from ovl/bmap/work/port/func_00549AD8.c */
/* When the memory card slot selection task is done, returns its result in *result, deletes the task and returns 1. */
s32 func_00549AD8(s32 *result)
{
    SlPortSelWork *work;

    work = (SlPortSelWork *)D_0063244C->state;
    if (work->done == 1) {
        *result = work->result;
        SYS_DelTask(D_0063244C);
        D_0063244C = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/port/func_00549B30.c */
/* Task of the memory card slot selection: two windows and a cursor quad, up/down moves, circle picks the port, cross cancels. */
void func_00549B30(Task *task)
{
    SlPortSelWork *work = (SlPortSelWork *)task->state;
    B3d2DQuadPrim *prim;
    s32 i;

    switch (work->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_00632C78[i].unk0 = 3;
            D_00632C78[i].unk4 = i * 5 + 0x6CF;
            D_00632C78[i].unkC = i * 0x40 + 0x50;
            D_00632C78[i].unk8 = 0x28;
            D_00632C78[i].unk10 = 0xCE;
            D_00632C78[i].unk14 = 0x28;
            D_00632C78[i].unk18 = 0xFF;
            D_00632C78[i].unk1C = 0xFF;
            D_00632C78[i].unk20 = 1;
            D_00632C78[i].unk38 = D_00632CF8[i];
            D_00632C78[i].unk3C = D_00632D88[i];
            func_6A1410(&D_00632C78[i]);
            func_6A1AB0(&D_00632C78[i]);
        }
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6D9);
        prim->unk8 = 0x4F85;
        prim->unkD = 2;
        prim->unkE = 0xA;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = D_005937A8[i].r;
            prim->colors[i].g = D_005937A8[i].g;
            prim->colors[i].b = D_005937A8[i].b;
            prim->colors[i].a = D_005937A8[i].a;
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
            D_00632458 = work->cursor;
            D_0063245C = work->slot;
            MC_SetPort(D_00632458);
            MC_SetSlot(D_0063245C);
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
        if ((s8)D_00633108 == 1) {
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

/* from ovl/bmap/work/port/func_0054A018.c */
/* Starts the save-file list task and puts the cursor on the newest file (or, when saving, on the file last used). */
void func_0054A018(s32 mode)
{
    SlFileListWork *work;
    s32 file;
    s32 i;

    D_00632450 = SYS_RgstTask(func_0054A918, sizeof(SlFileListWork), 0xFF);
    work = (SlFileListWork *)D_00632450->state;
    work->unk18 = 0xFF;
    work->state = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    work->result = -1;
    work->mode = mode;
    if (mode == 0) {
        file = func_0054E8A0();
    } else {
        file = func_0054E8A0();
        if ((s8)SL_LAST_SAVE->slot != -1) {
            for (i = 0; i < 16; i++) {
                if (D_00632760[i].slot == (s8)SL_LAST_SAVE->slot) {
                    SlFileHead *head = &D_00632480[i];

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
        if (file + 1 < D_00632C71) {
            work->top++;
            work->cursor--;
        }
    } else {
        work->top = 0;
        work->cursor = file;
        if (file == 4 && file + 1 < D_00632C71) {
            work->top++;
            work->cursor--;
        }
    }
}

/* from ovl/bmap/work/port/func_0054A1D8.c */
/* Closes the save-file list: ends its five windows, unlinks its draw prims and deletes the task. */
void func_0054A1D8(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        func_6A1DE0(&D_00632DC8[i]);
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
    SYS_DelTask(D_00632450);
    D_00632450 = NULL;
}

/* from ovl/bmap/work/recovered/func_0054A2C0.c */
s32 func_0054A2C0(void)
{
    McCheckWork *work = (McCheckWork *)D_00632450->state;

    if ((*(s32 *)work) == 4) {
        SYS_DelTask(D_00632450);
        D_00632450 = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/recovered/func_0054A308.c */
s32 func_0054A308(void)
{
    return *(s32 *)((u8 *)D_00632450->state + 0x14);
}

/* from ovl/bmap/work/port/func_0054A320.c */
/* Returns the index of the file under the cursor of the save-file list. */
s32 func_0054A320(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00632450->state;

    return work->top + work->cursor;
}

/* from ovl/bmap/work/port/func_0054A340.c */
/* Makes the save-file list active again: clears its result and redraws its windows and prims at full brightness. */
void func_0054A340(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00632450->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 1;
    work->result = -1;
    work->unk18 = 0xFF;
    for (i = 0; i < 5 && i < D_00632C71; i++) {
        D_00632DC8[i].unk18 = work->unk18;
        func_6A1AB0(&D_00632DC8[i]);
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
                quad->colors[k].r = D_005937B8[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_005937B8[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_005937B8[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_005937A8[i].r * work->unk18 / 255;
        quad->colors[i].g = D_005937A8[i].g * work->unk18 / 255;
        quad->colors[i].b = D_005937A8[i].b * work->unk18 / 255;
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

/* from ovl/bmap/work/port/func_0054A630.c */
/* Makes the save-file list inactive: redraws its windows and prims at half brightness. */
void func_0054A630(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00632450->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 2;
    work->unk18 = 0x80;
    for (i = 0; i < 5 && i < D_00632C71; i++) {
        D_00632DC8[i].unk18 = work->unk18;
        func_6A1AB0(&D_00632DC8[i]);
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
                quad->colors[k].r = D_005937B8[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_005937B8[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_005937B8[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_005937A8[i].r * work->unk18 / 255;
        quad->colors[i].g = D_005937A8[i].g * work->unk18 / 255;
        quad->colors[i].b = D_005937A8[i].b * work->unk18 / 255;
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

/* from ovl/bmap/work/recovered/func_0054A918.c */
#define SL_FILE_LIST_DRAW_ROWS() \
    for (i = 0; i < 5; i++) { \
        prim = B3D_Get2DDrawPrim(i + 0x70D); \
        prim->unk8 &= ~1; \
        prim = B3D_Get2DDrawPrim(i * 2 + 0x712); \
        prim->unk8 &= ~1; \
        prim = B3D_Get2DDrawPrim(i * 2 + 0x713); \
        prim->unk8 &= ~1; \
        if (i >= D_00632C71) { \
            break; \
        } \
        if ((work->top + i + 1) / 10 != 0) { \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 27.0f, i * 0x40 + 0x54); \
            FSF_Print("\x82\x50"); \
        } \
        FSF_SetFont(0); \
        FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
        FSF_FlagOn(0x8000); \
        FSF_SetPriority(5); \
        FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
        FSF_MoveFocus(1, 47.0f, i * 0x40 + 0x54); \
        FSF_Print("%d", (work->top + i + 1) % 10); \
        FSF_FlagOff(0x8000); \
        head = &D_00632480[work->top + i]; \
        if (head->unk0 == 0xFF) { \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 196.0f, i * 0x40 + 0x60); \
            FSF_Print("Corrupt data"); \
        } else if (head->unk0 == 0xFE) { \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_MoveFocus(1, 196.0f, i * 0x40 + 0x60); \
            if (work->mode == 0) { \
                FSF_SetFontColor(work->unk18 / 2, work->unk18 / 2, work->unk18 / 2, 0xFF); \
                FSF_Print("Unused file"); \
            } else { \
                FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
                FSF_Print("New data"); \
            } \
        } else { \
            prim = B3D_Get2DDrawPrim(i + 0x70D); \
            prim->unk8 |= 1; \
            if (head->unk0 / 10 != 0) { \
                prim = B3D_Get2DDrawPrim(i * 2 + 0x712); \
                prim->unk8 |= 1; \
                prim->unk2A = head->unk0 / 10 % 6 * 10; \
                if (head->unk0 / 10 < 6) { \
                    prim->unk2C = 0; \
                } else { \
                    prim->unk2C = 0x11; \
                } \
            } \
            prim = B3D_Get2DDrawPrim(i * 2 + 0x713); \
            prim->unk8 |= 1; \
            prim->unk2A = head->unk0 % 10 % 6 * 10; \
            if (head->unk0 % 10 < 6) { \
                prim->unk2C = 0; \
            } else { \
                prim->unk2C = 0x11; \
            } \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 120.0f, i * 0x40 + 0x54); \
            FSF_Print("%s", head->unk1); \
            FSF_SetFont(1); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 121.0f, i * 0x40 + 0x6D); \
            FSF_Print("\x82\x6C\x82\x72\x81\x46%s", head->unkF); \
            FSF_SetFont(1); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18 * 9 / 255, work->unk18 * 200 / 255, work->unk18 * 102 / 255, 0xFF); \
            FSF_MoveFocus(1, 378.0f, i * 0x40 + 0x6D); \
            FSF_Print("TIME %2d:%02d", head->unk21, head->unk22); \
            FSF_SetFont(0); \
            FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0); \
            FSF_SetPriority(5); \
            FSF_SetFontColor(work->unk18, work->unk18, work->unk18, 0xFF); \
            FSF_MoveFocus(1, 264.0f, i * 0x40 + 0x54); \
            if (head->unk24 == 1) { \
                FSF_Print("%s", D_003B77E8[head->unk26]); \
            } else if (head->unk24 == 2) { \
                FSF_Print("%s", D_003B7B90[head->unk26]); \
            } \
        } \
    }

/* Task of the save-file list: builds its windows and prims, moves the cursor and scrolls, and prints the rows. */
void func_0054A918(Task *task)
{
    SlFileListWork *work = (SlFileListWork *)task->state;
    B3d2DDrawPrim *prim;
    B3d2DQuadPrim *quad;
    SlFileHead *head;
    s32 i;
    s32 j;
    s32 k;
    f32 right;

    switch (work->state) {
    case 0:
        /* one window per row */
        for (i = 0; i < 5; i++) {
            D_00632DC8[i].unk0 = 3;
            D_00632DC8[i].unk4 = i * 5 + 0x6DA;
            D_00632DC8[i].unk8 = 0x18;
            D_00632DC8[i].unkC = i * 0x40 + 0x50;
            D_00632DC8[i].unk10 = 0x1C0;
            D_00632DC8[i].unk14 = 0x30;
            D_00632DC8[i].unk18 = 0xFF;
            D_00632DC8[i].unk1C = 0xFF;
            D_00632DC8[i].unk20 = 3;
            D_00632DC8[i].unk38 = D_00632F08[i];
            D_00632DC8[i].unk3C = D_00633070[i];
            func_6A1410(&D_00632DC8[i]);
            func_6A1AB0(&D_00632DC8[i]);
        }
        for (i = 0; i < 5; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x6F3);
            prim->unk8 = 0xF80;
            prim->unkC = 3;
            prim->unkD = 1;
            prim->unkE = 1;
            prim->unkF = 3;
            prim->color.r = 5;
            prim->color.g = 5;
            prim->color.b = 5;
            prim->color.a = 0x80;
            prim->unk28 = -1;
            prim->unk2A = 0;
            prim->unk2C = 0;
            prim->unk2E = 0x200;
            prim->unk30 = 0x2E;
            prim->unk32 = 0;
            prim->unk34 = 0;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            prim->x = 0.0f;
            prim->y = i * 0x40 + 0x58;
            prim->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x6F3);
        }
        /* four gradient panels per row */
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 4; j++) {
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
                quad->unk8 = 0x4F84;
                quad->unkC = 3;
                quad->unkD = 1;
                quad->unkE = 2;
                quad->unkF = 3;
                for (k = 0; k < 4; k++) {
                    quad->colors[k].r = D_005937B8[j][k].r;
                    quad->colors[k].g = D_005937B8[j][k].g;
                    quad->colors[k].b = D_005937B8[j][k].b;
                    quad->colors[k].a = D_005937B8[j][k].a;
                }
                quad->x[0] = D_00593768[j].x;
                right = quad->x[0] + D_00593768[j].w;
                quad->x[3] = quad->x[0];
                quad->x[1] = right;
                quad->x[2] = right;
                quad->y[1] = quad->y[0] = i * 0x40 + 0x4A + D_00593768[j].y;
                quad->y[3] = quad->y[2] = quad->y[0] + D_00593768[j].h;
                quad->q[0] = 0.0f;
                quad->q[1] = 0.0f;
                quad->q[2] = 0.0f;
                quad->q[3] = 0.0f;
                quad->unk98 = -1;
                B3D_Link2DDrawPrim(i * 4 + 0x6F8 + j);
            }
        }
        /* cursor bar */
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x70C);
        quad->unk8 = 0x4F85;
        quad->unkC = 3;
        quad->unkD = 2;
        quad->unkE = 0xA;
        quad->unkF = 3;
        for (i = 0; i < 4; i++) {
            quad->colors[i].r = D_005937A8[i].r;
            quad->colors[i].g = D_005937A8[i].g;
            quad->colors[i].b = D_005937A8[i].b;
            quad->colors[i].a = D_005937A8[i].a;
        }
        quad->x[3] = quad->x[0] = 26.0f;
        quad->x[2] = quad->x[1] = 470.0f;
        quad->y[1] = quad->y[0] = work->cursor * 0x40 + 0x52;
        quad->y[3] = quad->y[2] = quad->y[0] + 44.0f;
        quad->q[0] = 0.0f;
        quad->q[1] = 0.0f;
        quad->q[2] = 0.0f;
        quad->q[3] = 0.0f;
        quad->unk98 = -1;
        B3D_Link2DDrawPrim(0x70C);
        for (i = 0; i < 5; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x70D);
            prim->unk8 = 0xF80;
            prim->unkC = 3;
            prim->unkD = 1;
            prim->unkE = 5;
            prim->unkF = 3;
            prim->color.r = 0xFF;
            prim->color.g = 0xFF;
            prim->color.b = 0xFF;
            prim->color.a = 0xFF;
            prim->unk28 = 0x42;
            prim->unk2A = 0;
            prim->unk2C = 0;
            prim->unk2E = 0x14;
            prim->unk30 = 0x11;
            prim->unk32 = 0;
            prim->unk34 = 0;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            prim->x = 69.0f;
            prim->y = i * 0x40 + 0x54;
            prim->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x70D);
        }
        for (i = 0; i < 10; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x712);
            prim->unk8 = 0xF80;
            prim->unkC = 3;
            prim->unkD = 1;
            prim->unkE = 5;
            prim->unkF = 3;
            prim->color.r = 0xFF;
            prim->color.g = 0xFF;
            prim->color.b = 0xFF;
            prim->color.a = 0xFF;
            prim->unk28 = 0x41;
            prim->unk2A = 0;
            prim->unk2C = 0;
            prim->unk2E = 0xA;
            prim->unk30 = 0x11;
            prim->unk32 = 0;
            prim->unk34 = 0;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            prim->x = i % 2 * 10 + 0x59;
            prim->y = i / 2 * 0x40 + 0x54;
            prim->unk48 = 0.0f;
            B3D_Link2DDrawPrim(i + 0x712);
        }
        /* hide the rows that have no file */
        if (D_00632C71 < 5) {
            for (i = D_00632C71; i < 5; i++) {
                func_6A1D08(&D_00632DC8[i], 0);
            }
        }
        for (i = 0; i < 5 && i < D_00632C71; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x6F3);
            prim->unk8 |= 1;
            for (j = 0; j < 4; j++) {
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
                quad->unk8 |= 1;
            }
        }
        work->state = 1;
        break;
    case 1:
        if (sys_padRepeat[0] & 0x1000) {
            /* up */
            work->cursor--;
            if (work->top > 0) {
                if (work->cursor <= 0) {
                    work->cursor = 1;
                    work->top--;
                }
                SNDDRV_StartSound(0xFC);
            } else if (work->cursor < 0) {
                if (sys_padTrig[0] & 0x1000) {
                    if (D_00632C71 >= 5) {
                        work->cursor = 4;
                        work->top = D_00632C71 - 5;
                    } else {
                        work->cursor = D_00632C71 - 1;
                    }
                    if (work->cursor != 0) {
                        SNDDRV_StartSound(0xFC);
                    }
                } else {
                    work->cursor = 0;
                    work->top = 0;
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            /* down */
            work->cursor++;
            if (work->top < D_00632C71 - 5) {
                if (work->cursor >= 4) {
                    work->cursor = 3;
                    work->top++;
                }
                SNDDRV_StartSound(0xFC);
            } else if (work->cursor >= 5) {
                if (sys_padTrig[0] & 0x4000) {
                    work->cursor = 0;
                    work->top = 0;
                } else {
                    work->cursor = 4;
                    work->top = D_00632C71 - 5;
                }
                if (work->cursor != 4) {
                    SNDDRV_StartSound(0xFC);
                }
            } else if (work->cursor >= D_00632C71) {
                if (sys_padTrig[0] & 0x4000) {
                    work->cursor = 0;
                    work->top = 0;
                } else {
                    work->cursor = D_00632C71 - 1;
                }
                if (work->cursor != D_00632C71 - 1) {
                    SNDDRV_StartSound(0xFC);
                }
            } else {
                SNDDRV_StartSound(0xFC);
            }
        }
        if (sys_padTrig[0] & 0x20) {
            work->result = 1;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            work->result = 0;
        } else {
            work->result = -1;
        }
        SL_FILE_LIST_DRAW_ROWS();
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x70C);
        quad->y[1] = quad->y[0] = work->cursor * 0x40 + 0x52;
        quad->y[3] = quad->y[2] = quad->y[0] + 44.0f;
        break;
    case 2:
        SL_FILE_LIST_DRAW_ROWS();
        break;
    case 3:
        work->state = 4;
        break;
    }
}

/* from ovl/bmap/work/port/func_0054BF30.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_0054BF30(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

/* from ovl/bmap/work/port/func_0054BF50.c */
/* Game-data load screen task: loads the screen, asks for confirmation, checks the memory card, lists the files, reads the chosen one and closes. */
void func_0054BF50(Task *task)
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
            func_00548D68(0x6489);
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_00548B70(1);
            func_6A97A0(-1, NULL);
            work->state = 2;
        }
        break;
    case 2:
        if (func_00548D18() == 1) {
            work->state = 3;
        }
        break;
    case 3:
        if (work->padOn == 1) {
            work->state = 4;
        }
        break;
    case 4:
        func_00549A80();
        func_6A9B10(0x56, NULL);
        work->state = 5;
        break;
    case 5:
        if (func_00549AD8(&result) == 1) {
            if (result == 1) {
                func_6A9B10(-1, NULL);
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
        ret = MC_GetInfo(&D_00632460, &D_00632464, &D_00632468);
        if (ret == 1) {
            if (D_00632460 == 2) {
                if (D_00632468 == 1) {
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
        if (MC_GetInfo(&D_00632460, NULL, NULL) == 1 && D_00632460 == 2) {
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
        ret = func_00549200();
        if (ret == 1) {
            if (D_00632C70 == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 2;
                work->nextState = 0xB;
                work->state = 0x14;
            } else {
                func_00549748();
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
        D_00632C71 = 0x10;
        func_0054A018(0);
        func_6A9B10(0x57, NULL);
        work->state = 0xD;
        break;
    case 13:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_0054A308();

            if (sel == 0) {
                file = func_0054A320();
                if (D_00632480[file].unk0 == 0xFF) {
                    SNDDRV_StartSound(0xFD);
                    func_0054A630();
                    MCW_OpenMcWindow(0xF);
                    work->nextState = 0xE;
                    work->state = 0x13;
                } else if (D_00632480[file].unk0 != 0xFE) {
                    SNDDRV_StartSound(0xFD);
                    func_0054A630();
                    D_00633107 = file;
                    strcpy(D_00631B48, D_00632760[file].path);
                    strcat(D_00631B48, D_00632760[file].path);
                    MC_InitSLSize();
                    MCW_OpenMcWindow(3);
                    work->nextState = 0xF;
                    work->state = 0x13;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            } else if (sel == 1) {
                func_0054A1D8();
                func_6A9B10(-1, NULL);
                work->state = 4;
            }
        } else if (ret == -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x12;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 8;
            work->state = 0x13;
        }
        break;
    case 14:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                func_0054A340();
                MCW_CloseMcWindow();
                work->nextState = 0xD;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 15:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Read(D_00631B48, FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            func_0054E7B0();
            SL_LAST_SAVE->slot = D_00632760[D_00633107].slot;
            head = &D_00632480[D_00633107];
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
            func_0054A1D8();
            func_6A9B10(-1, NULL);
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
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x16;
            work->state = 0x14;
        }
        break;
    case 17:
        if (MCW_GetMcWindowKey() != -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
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
        func_00548B70(0);
        func_6AA008();
        work->state = 0x17;
        break;
    case 23:
        if (func_00548D18() == 1 && func_6AA020() == 1) {
            func_00549118();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 1;
            work->state = 0x1A;
        }
        break;
    case 24:
        func_00548B70(0);
        func_6AA008();
        work->state = 0x19;
        break;
    case 25:
        if (func_00548D18() == 1 && func_6AA020() == 1) {
            func_00549118();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->state = 0x1A;
        }
        break;
    }
}

/* from ovl/bmap/work/port/func_0054C8B0.c */
/* Task of the "save your progress?" confirmation: builds its bars, lines and cursor, moves the cursor and reports Yes/No. */
void func_0054C8B0(Task *task)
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

/* from ovl/bmap/work/port/func_0054CF08.c */
/* Game-data save screen task: loads the screen, asks for confirmation, checks/formats the memory card, lists the files, writes the chosen one and closes. */
void func_0054CF08(Task *task)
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
            func_00548D68(0x6489);
            FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(0x648A)));
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_0054E660();
            func_00548B70(1);
            func_6A97A0(-1, NULL);
            work->unk0 = 3;
        }
        break;
    case 3:
        if (func_00548D18() == 1) {
            work->unk0 = 4;
        }
        break;
    case 4:
        if (work->padOn == 1) {
            work->unk0 = 5;
        }
        break;
    case 5:
        func_00549A80();
        func_6A9B10(0x32, NULL);
        work->unk0 = 6;
        break;
    case 6:
        if (func_00549AD8(&result) == 1) {
            if (result == 1) {
                func_6A9B10(-1, NULL);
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
        ret = MC_GetInfo(&D_00632460, &D_00632464, &D_00632468);
        if (ret == 1) {
            if (D_00632460 == 2) {
                if (D_00632468 == 1) {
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
        if (MC_GetInfo(&D_00632460, NULL, NULL) == 1 && D_00632460 == 2) {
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
        ret = func_00549200();
        if (ret == 1) {
            func_00549748();
            MCW_CloseMcWindow();
            work->nextState = 0x10;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            work->unk0 = 8;
        }
        break;
    case 14:
        if (MC_GetInfo(&D_00632460, &D_00632464, &D_00632468) == 1) {
            work->unk0 = 0xF;
        }
        break;
    case 15:
        ret = func_00549200();
        if (ret == 1) {
            func_00549748();
            work->unk0 = 0x10;
        } else if (ret == -1) {
            work->unk0 = 0xE;
        }
        break;
    case 16:
        D_00632C71 = 0x10;
        func_0054A018(1);
        func_6A9B10(0x33, NULL);
        work->unk0 = 0x12;
        break;
    case 17:
        func_0054A340();
        work->unk0 = 0x12;
        break;
    case 18:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_0054A308();

            if (sel == 0) {
                SNDDRV_StartSound(0xFD);
                MC_InitSLSize();
                file = func_0054A320();
                D_00633107 = file;
                if (D_00632480[file].unk0 == 0xFE) {
                    if (D_00632464 >= 0x5EU) {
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
                func_0054A630();
            } else if (sel == 1) {
                func_0054A1D8();
                func_6A9B10(-1, NULL);
                work->unk0 = 5;
            }
        } else if (ret == -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_OpenMcWindow(0);
            work->nextState = 8;
            work->unk0 = 0x1C;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 9;
            work->unk0 = 0x1C;
        }
        break;
    case 19:
        if (MCW_GetMcWindowKey() != -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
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
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 21:
        ret = func_0054DA38(0, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            D_00633107 = D_00633106;
            SL_LAST_SAVE->slot = D_00632760[D_00633107].slot;
            head = &D_00632480[D_00633107];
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
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 22:
        if (MCW_GetMcWindowKey() != -1) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x1F;
            work->unk0 = 0x1D;
        }
        break;
    case 23:
    case 24:
        if (MCW_GetMcWindowKey() != -1) {
            func_0054A1D8();
            MCW_CloseMcWindow();
            func_6A9B10(-1, NULL);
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
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0054A1D8();
            func_6A9B10(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 26:
        ret = func_0054DA38(1, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            SL_LAST_SAVE->slot = D_00632760[D_00633107].slot;
            head = &D_00632480[D_00633107];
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
            func_0054A1D8();
            func_6A9B10(-1, NULL);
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
        func_00548B70(0);
        func_6AA008();
        work->unk0 = 0x20;
        break;
    case 32:
        ret = func_00548D18();
        if (ret == 1) {
            s32 end = func_6AA020();

            if (end == ret) {
                func_00549118();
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
        func_00548B70(0);
        func_6AA008();
        work->unk0 = 0x22;
        break;
    case 34:
        if (func_00548D18() == 1 && func_6AA020() == 1) {
            func_00549118();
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

/* from ovl/bmap/work/recovered/func_0054DA38.c */
s32 func_0054DA38(s32 overwrite, s16 arg1, s16 arg2)
{
    s32 bgColor[4][4] = {
        { 0x80, 0, 0, 0 },
        { 0, 0x80, 0, 0 },
        { 0, 0, 0x80, 0 },
        { 0x80, 0x80, 0x80, 0 },
    };
    f32 lightDir[3][4] = {
        { 0.5f, 0.5f, 0.5f, 0.0f },
        { 0.0f, -0.4f, -0.1f, 0.0f },
        { -0.5f, -0.5f, 0.5f, 0.0f },
    };
    f32 lightColor[3][4] = {
        { 0.48f, 0.48f, 0.03f, 0.0f },
        { 0.5f, 0.33f, 0.2f, 0.0f },
        { 0.14f, 0.14f, 0.38f, 0.0f },
    };
    f32 ambient[4] = { 0.5f, 0.5f, 0.5f, 0.0f };
    char *digits[10] = {
        "\x82\x4F", "\x82\x50", "\x82\x51", "\x82\x52", "\x82\x53",
        "\x82\x54", "\x82\x55", "\x82\x56", "\x82\x57", "\x82\x58",
    };
    sceCdCLOCK clock;
    char number[16];
    s32 ret;
    s32 handle;
    s32 file;
    u8 *data;

    switch (D_005937FC) {
    case 0:
        if (overwrite == 0) {
            D_00633106 = D_00632040 = func_0054A320();
            sprintf(number, "%04d", D_00632040);
            strcpy(D_00632C30, "/");
            strcat(D_00632C30, "BASLUS-21270G");
            strcat(D_00632C30, number);
            D_005937FC = 7;
        } else {
            file = func_0054A320();
            D_00632040 = D_00632760[(u8)file].slot;
            sprintf(number, "%04d", D_00632040);
            strcpy(D_00632C30, "/");
            strcat(D_00632C30, "BASLUS-21270G");
            strcat(D_00632C30, number);
            strcpy(D_00632000, D_00632C30);
            strcat(D_00632000, "/*");
            D_005937FC = 1;
        }
        break;
    case 1:
        ret = MC_GetDir(D_00632000, 6, D_00631C00);
        if (ret > 0) {
            D_005937FC = 8;
        } else if (ret == -3) {
            D_005937FC = 7;
        } else if (ret == -4) {
            strcpy(D_00632000, D_00632C30);
            strcat(D_00632000, "/");
            strcat(D_00632000, "icon.sys");
            D_005937FC = 2;
        } else if (ret == -1) {
            D_005937FC = 0;
            return -1;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        }
        break;
    case 2:
        ret = MC_Delete(D_00632000);
        if (ret == -2) {
            D_005937FC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00632000, D_00632C30);
            strcat(D_00632000, "/");
            strcat(D_00632000, "user.ico");
            D_005937FC = 3;
        }
        break;
    case 3:
        ret = MC_Delete(D_00632000);
        if (ret == -2) {
            D_005937FC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00632000, D_00632C30);
            strcat(D_00632000, D_00632C30);
            D_005937FC = 4;
        }
        break;
    case 4:
        ret = MC_Delete(D_00632000);
        if (ret == -2) {
            D_005937FC = 0;
            return -2;
        }
        if (ret != 0) {
            strcpy(D_00632000, D_00632C30);
            strcat(D_00632000, "/");
            strcat(D_00632000, "pad.bin");
            D_005937FC = 5;
        }
        break;
    case 5:
        ret = MC_Delete(D_00632000);
        if (ret == -2) {
            D_005937FC = 0;
            return -2;
        }
        if (ret != 0) {
            D_005937FC = 6;
        }
        break;
    case 6:
        ret = MC_Delete(D_00632C30);
        if (ret == 1) {
            D_005937FC = 7;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    case 7:
        ret = MC_MkDir(D_00632C30);
        if (ret == 1) {
            D_005937FC = 8;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    case 8:
        memset(&D_00632080, 0, 0x3C4);
        strcpy(D_00632080.Head, "PS2D");
        strcpy(D_00632080.TitleName, "\x82\x6C\x82\x72\x81\x40\x82\x72\x82\x60\x82\x66\x82\x60");
        strcat(D_00632080.TitleName, "\x82\x65\x82\x68\x82\x6B\x82\x64\x81\x40\x81\x6D");
        strcat(D_00632080.TitleName, digits[(D_00632040 + 1) / 10]);
        strcat(D_00632080.TitleName, digits[(D_00632040 + 1) % 10]);
        strcat(D_00632080.TitleName, "\x81\x6E\x81\x40");
        if ((u8)(GAME_SYS_WORK->playHour / 10) != 0) {
            strcat(D_00632080.TitleName, digits[GAME_SYS_WORK->playHour / 10]);
        }
        strcat(D_00632080.TitleName, digits[GAME_SYS_WORK->playHour % 10]);
        strcat(D_00632080.TitleName, "\x81\x46");
        strcat(D_00632080.TitleName, digits[GAME_SYS_WORK->playMinute / 10]);
        strcat(D_00632080.TitleName, digits[GAME_SYS_WORK->playMinute % 10]);
        D_00632080.OffsLF = 0xE;
        D_00632080.TransRate = 0x60;
        memcpy(D_00632080.BgColor, bgColor, sizeof(bgColor));
        memcpy(D_00632080.LightDir, lightDir, sizeof(lightDir));
        memcpy(D_00632080.LightColor, lightColor, sizeof(lightColor));
        memcpy(D_00632080.Ambient, ambient, sizeof(ambient));
        strcpy(D_00632080.FnameView, "user.ico");
        strcpy(D_00632080.FnameCopy, "user.ico");
        strcpy(D_00632080.FnameDel, "user.ico");
        strcpy(D_00632000, D_00632C30);
        strcat(D_00632000, "/");
        strcat(D_00632000, "icon.sys");
        D_005937FC = 9;
        break;
    case 9:
        ret = MC_GetDir(D_00632000, 1, D_00631BC0);
        if (ret == 1) {
            D_005937FC = 0xA;
        } else if (ret == -4 || ret == -3) {
            D_005937FC = 0xB;
        } else if (ret == -1) {
            D_005937FC = 0;
            return -1;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        }
        break;
    case 10:
        ret = MC_Delete(D_00632000);
        if (ret == 1) {
            D_005937FC = 0xB;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    case 11:
        ret = MC_Write(D_00632000, (u8 *)&D_00632080, 0x3C4);
        if (ret == 1) {
            strcpy(D_00632000, D_00632C30);
            strcat(D_00632000, "/");
            strcat(D_00632000, "user.ico");
            D_005937FC = 0xC;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    case 12:
        ret = MC_GetDir(D_00632000, 1, D_00631BC0);
        if (ret == 1) {
            D_005937FC = 0xD;
        } else if (ret == -4 || ret == -3) {
            D_005937FC = 0xE;
        } else if (ret == -1) {
            D_005937FC = 0;
            return -1;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        }
        break;
    case 13:
        ret = MC_Delete(D_00632000);
        if (ret == 1) {
            D_005937FC = 0xE;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    case 14:
        handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
        ret = MC_Write(D_00632000, data = FIFO_GetAddress(handle), 0x6A96);
        if (ret == 1) {
            strcpy(D_00632000, D_00632C30);
            strcat(D_00632000, D_00632C30);
            D_005937FC = 0xF;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    case 15:
        ret = MC_GetDir(D_00632000, 1, D_00631BC0);
        if (ret == 1) {
            D_005937FC = 0x10;
        } else if (ret == -4 || ret == -3) {
            D_005937FC = 0x11;
        } else if (ret == -1) {
            D_005937FC = 0;
            return -1;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        }
        break;
    case 16:
        ret = MC_Delete(D_00632000);
        if (ret == 1) {
            D_005937FC = 0x11;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    case 17:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Write(D_00632000, data = FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            D_00632C00.unk0 = *(u8 *)0x01FDE88E;
            strcpy(D_00632C00.unk1, (char *)0x01FDE880);
            strcpy(D_00632C00.unkF, (char *)0x01FDEDA8);
            D_00632C00.unk21 = GAME_SYS_WORK->playHour;
            D_00632C00.unk22 = GAME_SYS_WORK->playMinute;
            D_00632C00.unk23 = GAME_SYS_WORK->playSecond;
            D_00632C00.unk26 = arg2;
            D_00632C00.unk24 = arg1;
            sceCdReadClock(&clock);
            D_00632C00.unk28 = clock.year;
            D_00632C00.unk29 = clock.month;
            D_00632C00.unk2A = clock.day;
            D_00632C00.unk2B = clock.hour;
            D_00632C00.unk2C = clock.minute;
            D_00632C00.unk2D = clock.second;
            strcpy(D_00632000, D_00632C30);
            strcat(D_00632000, "/");
            strcat(D_00632000, "pad.bin");
            D_005937FC = 0x12;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    case 18:
        ret = MC_GetDir(D_00632000, 1, D_00631BC0);
        if (ret == 1) {
            D_005937FC = 0x13;
        } else if (ret == -4 || ret == -3) {
            D_005937FC = 0x14;
        } else if (ret == -1) {
            D_005937FC = 0;
            return -1;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        }
        break;
    case 19:
        ret = MC_Delete(D_00632000);
        if (ret == 1) {
            D_005937FC = 0x14;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    case 20:
        ret = MC_Write(D_00632000, (u8 *)&D_00632C00, 0x400);
        if (ret == 1) {
            D_005937FC = 0;
            return 1;
        } else if (ret == -2) {
            D_005937FC = 0;
            return -2;
        } else if (ret != 0) {
            D_005937FC = 0;
            return -1;
        }
        break;
    }
    return 0;
}

/* from ovl/bmap/work/port/func_0054E660.c */
/* Builds the save file image: compresses the global data, then scrambles it with a key made from the clock; returns the image. */
u8 *func_0054E660(void)
{
    sceCdCLOCK clock;
    s32 handle;
    u8 *packed;
    u8 *image;
    u8 *work;

    handle = FIFO_GetMemory(0xD836, 0xF066);
    FIFO_LockMemory(handle);
    packed = FIFO_GetAddress(handle);
    memset(packed, 0, 0xF066);
    CE_CmpData(D_00593378, (u8 *)0x01FDD000, packed);
    image = FIFO_GetAddress(FIFO_GetHandle(0xD837));
    handle = FIFO_GetMemory(0xD838, 0xF200);
    FIFO_LockMemory(handle);
    work = FIFO_GetAddress(handle);
    sceCdReadClock(&clock);
    BIT_ADDSUM((u16 *)packed, work, image, 0xF066,
               clock.second + (clock.year + (clock.month + (clock.day + (clock.hour + (clock.minute + clock.second * 60) * 24) * 30) * 12) * 100));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD836));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD838));
    return image;
}

/* from ovl/bmap/work/port/func_0054E7B0.c */
/* Unpacks the loaded save file image: unscrambles it, expands it into the global data and fixes up a few fields. */
void func_0054E7B0(void)
{
    s32 handle;
    u8 *image;
    u8 *packed;

    image = FIFO_GetAddress(FIFO_GetHandle(0xD837));
    handle = FIFO_GetMemory(0xD836, 0xF066);
    FIFO_LockMemory(handle);
    packed = FIFO_GetAddress(handle);
    handle = FIFO_GetMemory(0xD838, 0xF200);
    FIFO_LockMemory(handle);
    BIT_CHKSUM(image, FIFO_GetAddress(handle), (u16 *)packed, 0xF066);
    CE_ExtData(D_00593378, packed, (u8 *)0x01FDD000);
    SL_LAST_SAVE->unk25AE = SL_LAST_SAVE->unk25AD;
    SL_LAST_SAVE->unk2870 = -1;
    SL_LAST_SAVE->unk2D22 = 1;
    FIFO_UnLockMemory(FIFO_GetHandle(0xD836));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD838));
}

/* from ovl/bmap/work/port/func_0054E8A0.c */
/* Returns the index of the valid save file with the newest time stamp. */
s32 func_0054E8A0(void)
{
    s32 newest;
    s32 i;

    newest = 0;
    for (i = 1; i < 16; i++) {
        if (D_00632760[i].slot == 0xFF) {
            continue;
        }
        if (D_00632480[i].unk0 == 0xFF) {
            continue;
        }
        if (D_00632760[newest].year < D_00632760[i].year) {
            newest = i;
        } else if (D_00632760[newest].year == D_00632760[i].year) {
            if (D_00632760[newest].month < D_00632760[i].month) {
                newest = i;
            } else if (D_00632760[newest].month == D_00632760[i].month) {
                if (D_00632760[newest].day < D_00632760[i].day) {
                    newest = i;
                } else if (D_00632760[newest].day == D_00632760[i].day) {
                    if (D_00632760[newest].hour < D_00632760[i].hour) {
                        newest = i;
                    } else if (D_00632760[newest].hour == D_00632760[i].hour) {
                        if (D_00632760[newest].min < D_00632760[i].min) {
                            newest = i;
                        } else if (D_00632760[newest].min == D_00632760[i].min) {
                            if (D_00632760[newest].sec < D_00632760[i].sec) {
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

/* from ovl/bmap/work/port/MCW_OpenMcWindow.c */
/* Opens the memory card message window for the given message. */
void MCW_OpenMcWindow(s32 message)
{
    McWinWork *work;

    D_00633180 = SYS_RgstTask(func_0054EB68, 0x20, 0xFF);
    work = (McWinWork *)D_00633180->state;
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

/* from ovl/bmap/work/port/MCW_OpenMcWindowIsEnd.c */
/* Returns 1 once the memory card window has finished opening. */
s32 MCW_OpenMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00633180->state;

    return work->unk1D == 1;
}

/* from ovl/bmap/work/port/MCW_CloseMcWindow.c */
/* Starts closing the memory card window. */
void MCW_CloseMcWindow(void)
{
    McWinWork *work = (McWinWork *)D_00633180->state;

    work->state = 2;
    work->unk1D = 2;
}

/* from ovl/bmap/work/recovered/MCW_CloseMcWindowIsEnd.c */
s32 MCW_CloseMcWindowIsEnd(void)
{
    McCheckWork *work = (McCheckWork *)D_00633180->state;

    if ((*(s32 *)work) == 3) {
        SYS_DelTask(D_00633180);
        D_00633180 = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/recovered/MCW_GetMcWindowKey.c */
s32 MCW_GetMcWindowKey(void)
{
    return *(s32 *)((u8 *)D_00633180->state + 0x8);
}

/* from ovl/bmap/work/port/func_0054EB68.c */
/* Task of the memory card message window: builds the frame, the Yes/No cursor and the progress bar, prints the
   message, handles the confirm / Yes-No input or advances the progress bar, and removes the prims on close. */
void func_0054EB68(Task *task)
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
        D_00633188.unk0 = 3;
        D_00633188.unk4 = 0x6BF;
        D_00633188.unk8 = 0x50;
        D_00633188.unkC = work->unk10;
        D_00633188.unk10 = 0x160;
        D_00633188.unk14 = work->unk14;
        D_00633188.unk18 = 0xFF;
        D_00633188.unk1C = 0xFF;
        D_00633188.unk20 = 0xD;
        D_00633188.unk38 = D_006331C8;
        D_00633188.unk3C = D_00633210;
        func_6A1410(&D_00633188);
        func_6A1AB0(&D_00633188);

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

/* from ovl/bmap/work/recovered/SNTEND_LoadStart.c */
void SNTEND_LoadStart(void)
{
    Task *task = SYS_RgstTask(func_0054F6E0, 12, 255);
    u8 *state = task->state;
    D_00594CFC = task;
    ((s32 *)state)[2] = -1;
    state[0] = 0;
}

/* from ovl/bmap/work/port/SNTEND_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEndLoad(void)
{
    return D_00594CFC == 0;
}

/* from ovl/bmap/work/recovered/SNTEND_LoadReset.c */
void SNTEND_LoadReset(void)
{
    if (win_texHList[70] != -1) {
        B3D_DelTexture(win_texHList[70]);
        win_texHList[70] = -1;
        if (D_00594CFC != NULL) {
            s32 *state = (s32 *)D_00594CFC->state;
            if (state[2] != -1) {
                DISC_ReadCancel(state[2]);
                state[2] = -1;
            }
            SYS_DelTask(D_00594CFC);
            D_00594CFC = NULL;
        }
    }
}

/* from ovl/bmap/work/recovered/func_0054F6E0.c */
void func_0054F6E0(Task *task)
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
        D_00594CFC = NULL;
        break;
    }
}

/* from ovl/bmap/work/port/SMENU_LoadInit.c */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_00594CFC = NULL;
}

/* from ovl/bmap/work/recovered/SMENU_LoadStart.c */
void SMENU_LoadStart(s32 mode)
{
    Task *task;
    MenuTextureLoad *load;
    s32 texture = win_texHList[D_00594C18[0]];
    if (texture != -1) return;
    if (D_00594CFC != NULL) {
        load = (MenuTextureLoad *)D_00594CFC->state;
        load->mode = mode;
    } else {
        task = SYS_RgstTask(func_0054F890, 12, 255);
        load = (MenuTextureLoad *)task->state;
        D_00594CFC = task;
        load->readId = texture;
        load->mode = mode;
        load->state = 0;
    }
}

/* from ovl/bmap/work/port/SMENU_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SMENU_IsEndLoad(void)
{
    return D_00594CFC == 0;
}

/* from ovl/bmap/work/recovered/func_0054F890.c */
/* Load the menu texture archive and process the six party portrait slots. */
void func_0054F890(Task *task)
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
                    win_texHList[D_00594C18[i]] = B3D_SetImageTexture(func_69F730(file, i), 1, 0, -1, win_texHTop + D_00594C18[i]);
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
            D_00594CFC = NULL;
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
                win_texHList[work->index - 1] = B3D_SetImageTexture(func_69F730(file, 0), 1, 0, -1, win_texHTop + (work->index - 1));
                win_texHList[work->index + 5] = B3D_SetImageTexture(func_69F730(file, 1), 1, 0, -1, win_texHTop + 5 + work->index);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            if (work->index == 6) {
                SYS_DelTask(task);
                D_00594CFC = NULL;
            } else {
                work->state = 2;
            }
        }
        break;
    }
}

/* from ovl/bmap/work/recovered/SMENU_LoadReset.c */
void SMENU_LoadReset(void)
{
    if (D_00594CFC != NULL) {
        s32 *state = (s32 *)D_00594CFC->state;
        if (state[2] != -1) {
            DISC_ReadCancel(state[2]);
            state[2] = -1;
        }
        SYS_DelTask(D_00594CFC);
        D_00594CFC = NULL;
    }
}

/* from ovl/bmap/work/n080/TMENU_StatusWinInit.c */
/* Initialises the status screen and the info windows it uses (sub module's PilotInfo/MSInfo/SobiInfo/KaizoLvInfo/MSWin/PartsInfo inits). */
void TMENU_StatusWinInit(void)
{
    D_00633230 = NULL;
    func_6A5CA0();
    func_6ACFD0();
    func_6B2E18();
    func_6AB2A0();
    func_6AE240();
    func_6AE7F8();
}

/* from ovl/bmap/work/n080/TMENU_StatusWinOpen.c */
/* Opens the status screen for a character (chara < 0: a stock MS, ~chara), or re-shows it when it is already open. */
void TMENU_StatusWinOpen(s32 chara)
{
    TmenuStatusWinWork *work;
    s32 param[8];

    if (D_00633230 != NULL) {
        work = (TmenuStatusWinWork *)D_00633230->state;
        work->state = 2;
        work->unk4 = -1;
        return;
    }
    D_00633230 = SYS_RgstTask(func_0054FF90, sizeof(TmenuStatusWinWork), 0xFF);
    work = (TmenuStatusWinWork *)D_00633230->state;
    if (chara >= 0) {
        work->charaNo = chara;
    }
    func_6ACFE0(chara, 0x101, 0x38, 0);
    if (chara >= 0) {
        func_6A5CB0(work->charaNo);
        func_698B48(chara, param, 0);
    } else {
        func_6AE250(chara);
        func_698B48(~chara, param, 1);
    }
    func_6AD0B0((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
    func_6B2E28(chara);
    func_6AB2B0(chara, 0x101, 0x15D);
    work = (TmenuStatusWinWork *)D_00633230->state;
    work->unk4 = -1;
    work->chara = chara;
    work->page = 0;
    work->unk3 = 0;
    work->state = 0;
}

/* from ovl/bmap/work/n080/TMENU_StatusWinClose.c */
/* Starts closing the status screen: closes the info windows of the page that is shown. */
void TMENU_StatusWinClose(void)
{
    TmenuStatusWinWork *work = (TmenuStatusWinWork *)D_00633230->state;

    work->state = 4;
    if (work->chara >= 0) {
        switch (work->page) {
        case 0:
            func_6A5E20();
            func_6AD128();
            func_6B2F30();
            func_6AB3B0();
            break;
        case 1:
            func_6AE3A0();
            func_6AD128();
            func_6AEB98();
            break;
        }
    } else {
        switch (work->page) {
        case 0:
            func_6AE3A0();
            func_6AD128();
            func_6B2F30();
            func_6AB3B0();
            break;
        case 1:
            func_6AE3A0();
            func_6AD128();
            func_6AEB98();
            break;
        }
    }
}

/* from ovl/bmap/work/recovered/TMENU_StatusWinGetInfo.c */
void TMENU_StatusWinGetInfo(KakuninWinInfo *info)
{
    KakuninWinWork *work = (KakuninWinWork *)D_00633230->state;

    info->result = *(s32 *)((u8 *)work + 0x4);
    info->type = work->type;
}

/* from ovl/bmap/work/port/TMENU_StatusWinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 TMENU_StatusWinIsEnd(void)
{
    return D_00633230 == 0;
}

/* from ovl/bmap/work/port/TMENU_StatusWinReset.c */
/* Kills the status window task and all of its sub-windows at once. */
void TMENU_StatusWinReset(void)
{
    if (D_00633230 != NULL) {
        func_6A5E48();
        func_6AD150();
        func_6B2F58();
        func_6AB3D8();
        func_6AEBC0();
        func_6AE3C8();
        SYS_DelTask(D_00633230);
        D_00633230 = NULL;
    }
}

/* from ovl/bmap/work/n081/func_0054FF90.c */
/* Status window task: switches between the pilot and MS pages, flips the parts page and closes on cancel. */
void func_0054FF90(Task *task)
{
    TMenuStatusWinWork *work = (TMenuStatusWinWork *)task->state;
    s32 next;

    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        if (func_6AE210()) {
            if (D_003C98C0 & 0x20) {
                work->state = work->unk4 = 2;
                SNDDRV_StartSound(0xFE);
            } else if (D_003C98C0 & 0x40) {
                next = (work->page + 1) & 1;
                func_00550260(work->page, next);
                SNDDRV_StartSound(0xFD);
                work->page = next;
            } else if (D_003C98C8 & 0x8000) {
                next = (work->page + 1) & 1;
                func_00550260(work->page, next);
                work->page = next;
                SNDDRV_StartSound(0xFD);
            } else if (D_003C98C8 & 0x2000) {
                next = (work->page + 1) & 1;
                func_00550260(work->page, next);
                work->page = next;
                SNDDRV_StartSound(0xFD);
            } else if (D_003C98C0 & 0x10) {
                if (work->page == 1) {
                    SNDDRV_StartSound(0xFD);
                    work->partsPage = 1 - work->partsPage;
                    func_6AE900(work->partsPage);
                }
            }
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        TMENU_StatusWinReset();
    }
}

/* from ovl/bmap/work/n081/TMENU_StatusWinChangeChara.c */
/* Status window: switches all sub-windows to another party member (chara < 0: a unit given as ~msNo). */
void TMENU_StatusWinChangeChara(s32 chara)
{
    TMenuStatusWinWork *work = (TMenuStatusWinWork *)D_00633230->state;
    s32 param[8];

    if (chara == work->chara) {
        return;
    }
    if (chara >= 0) {
        work->memberNo = chara;
    }
    if (work->page == 0) {
        if (work->chara >= 0) {
            if (chara < 0) {
                func_6A5E20();
                func_6AE250(chara);
            }
        } else if (chara >= 0) {
            func_6AE3A0();
            func_6A5CB0(work->memberNo);
        }
    }
    work->chara = chara;
    switch (work->page) {
    case 0:
        if (chara >= 0) {
            func_6A5D48(work->memberNo);
        } else {
            func_6AE310(chara);
        }
        func_6AD0E0(work->chara);
        func_6B2EC0(work->chara);
        func_6AB368(work->chara);
        break;
    case 1:
        func_6AE310(chara);
        func_6AD0E0(work->chara);
        func_6AE8D8(work->chara);
        break;
    }
    if (work->chara >= 0) {
        func_698B48(chara, param, 0);
    } else {
        func_698B48(~chara, param, 1);
    }
    func_6AD0B0((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
}

/* from ovl/bmap/work/n081/func_00550260.c */
/* Status window: closes the sub-windows of the old page (pilot or MS) and opens the ones of the new page. */
void func_00550260(u8 oldPage, u8 newPage)
{
    TMenuStatusWinWork *work = (TMenuStatusWinWork *)D_00633230->state;

    if (work->chara >= 0) {
        switch (oldPage) {
        case 0:
            func_6A5E20();
            func_6B2F30();
            func_6AB3B0();
            break;
        case 1:
            func_6AE3A0();
            func_6AEB98();
            break;
        }
        switch (newPage) {
        case 0:
            func_6A5CB0(work->memberNo);
            func_6B2E28(work->chara);
            func_6AB2B0(work->chara, 0x101, 0x15D);
            break;
        case 1:
            func_6AE250(work->chara);
            func_6AE808(work->chara, 0x101, 0xB1, 0);
            func_6AE900(work->partsPage);
            break;
        }
    } else {
        switch (oldPage) {
        case 0:
            func_6B2F30();
            func_6AB3B0();
            break;
        case 1:
            func_6AEB98();
            break;
        }
        switch (newPage) {
        case 0:
            func_6B2E28(work->chara);
            func_6AB2B0(work->chara, 0x101, 0x15D);
            break;
        case 1:
            func_6AE808(work->chara, 0x101, 0xB1, 0);
            func_6AE900(work->partsPage);
            break;
        }
    }
}

/* from ovl/bmap/work/port/SUBGAMEN_LoadStart.c */
/* Registers the sub screen loading task and clears its pending read. */
void SUBGAMEN_LoadStart(void)
{
    SubBgWork *work;

    D_00633234 = SYS_RgstTask(func_00550540, 12, 0xFF);
    if (D_00633234 == NULL) {
        PS2_SysError2("SUBGAMEN_LOADSTART::RGST TASK FAILED\n");
    }
    work = (SubBgWork *)D_00633234->state;
    work->readId = -1;
    work->state = 0;
}

/* from ovl/bmap/work/port/SUBGAMEN_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SUBGAMEN_IsEndLoad(void)
{
    return D_00633234 == 0;
}

/* from ovl/bmap/work/n081/SUBGAME_LoadReset.c */
/* Frees the sub screen's window and face textures and stops its loader task. */
void SUBGAME_LoadReset(void)
{
    SubBgWork *work;
    s32 i;

    for (i = 0; i < 43; i++) {
        if (win_texHList[D_00594D00[i]] != -1) {
            B3D_DelTexture(win_texHList[D_00594D00[i]]);
            win_texHList[D_00594D00[i]] = -1;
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
    if (D_00633234 != NULL) {
        work = (SubBgWork *)D_00633234->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        SYS_DelTask(D_00633234);
        D_00633234 = NULL;
    }
}

/* from ovl/bmap/work/n081/func_00550540.c */
/* Sub screen loader task: loads the window textures, then the face textures of every party member. */
void func_00550540(Task *task)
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
                win_texHList[D_00594D00[i]] = B3D_SetImageTexture(func_69F730(file, i), 1, 0, -1, win_texHTop + D_00594D00[i]);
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
            D_00633234 = NULL;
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
            win_texHList[work->index - 1] = B3D_SetImageTexture(func_69F730(file, 0), 1, 0, -1, win_texHTop + (work->index - 1));
            win_texHList[work->index + 5] = B3D_SetImageTexture(func_69F730(file, 1), 1, 0, -1, win_texHTop + 5 + work->index);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            if (work->index == 6) {
                SYS_DelTask(task);
                D_00633234 = NULL;
            } else {
                work->state = 2;
            }
        }
        break;
    }
}

/* from ovl/bmap/work/n081/BMMF_BMapMainBoot.c */
/* Starts the sub-screen main task in battle-map mode unless it is already running. */
void BMMF_BMapMainBoot(void)
{
    if (CMMV_taskcmain == NULL) {
        CMMF_CMapMainBoot(2);
    }
}

/* from ovl/bmap/work/port/BMMF_BMapMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 BMMF_BMapMainQuery(void)
{
    return CMMV_taskcmain != NULL;
}

/* from ovl/bmap/work/n081/CharaHaichiCheck.c */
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

/* from ovl/bmap/work/n081/CMMF_CMapMainBoot.c */
/* Registers the sub-screen main task with a cleared work area and remembers the boot mode. */
void CMMF_CMapMainBoot(s32 mode)
{
    Task *task;

    task = SYS_RgstTask(func_00550C78, 0x94, 0x64);
    memset(task->state, 0, 0x94);
    CMMV_taskcmain = task;
    D_00594DB8 = mode;
}

/* from ovl/bmap/work/n082/CMMF_CMapMainSetVisitFlag.c */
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

/* from ovl/bmap/work/n082/CMMF_Rand.c */
/* Returns a random number in the inclusive range [lo, hi]. */
s32 CMMF_Rand(s32 lo, s32 hi)
{
    return (RND_Godo0() >> 1) % (u32)(hi - lo + 1) + lo;
}

/* from ovl/bmap/work/port/func_00550C78.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_00550C78(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_00596290[work->unk0](work) != 1);
}

/* from ovl/bmap/work/n082/func_00550CD8.c */
/* Loading task of the field map: loads the DLL, map files, sub game data and messages, then sets up the map. */
s32 func_00550CD8(CmmvMainWork *work)
{
    FmapChengInfo *cheng;

    switch (work->step) {
    case 0:
        SYS_RgstDLL(D_00596288, 1, 0);
        work->bgFileId = -1;
        work->sceneFileId = -1;
        work->bgReadId = -1;
        work->sceneReadId = -1;
        work->loadFlags = 0;
        work->step = 1;
        break;
    case 1:
        if (!SYS_IsReadyDLL(D_00596288, 1)) {
            break;
        }
        work->step = 2;
    case 2:
        func_00551D68(work);
        work->step = 3;
        break;
    case 3:
        if (!func_00551E10(work)) {
            break;
        }
        work->step = 4;
    case 4:
        if (func_00550F18(work, D_00594DB8)) {
            work->step = 5;
        }
        break;
    case 5:
        if (!func_00550FF0(work)) {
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
        work->msgNo = func_00551390(D_00594DB8);
        if (!EVMF_InitMsg(work->msgNo)) {
            break;
        }
        work->step = 9;
    case 9:
        work->unk7C = func_00551580(D_00594DB8, -1);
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
        func_00551710(D_00594DB8);
        MEFFECT_Init();
        EvtSet_EvtFunc(EVENT_funcM);
        LFaceAnimInit();
        MNMF_MapMenuMsgInit();
        func_005555B8();
        func_00555270(cheng, D_00594DB8);
        FMAP_ChengSet(cheng);
        EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
        work->flags |= 0x80000000;
        work->flags |= 0x06000000;
        CMMV_hbgm_map = func_00551150(D_00594DB8, 0);
        work->unk0 = 7;
        work->step = 0;
        return 0;
    }
    return 1;
}

/* from ovl/bmap/work/n082/func_00550F18.c */
/* Starts reading the current field map's background and scene files; returns 0 when a read cannot be registered. */
s32 func_00550F18(CmmvMainWork *work, s32 kind)
{
    BmapMapFileInfo *info;

    info = func_00551098(kind);
    if (info->bgFileId < 0) {
        work->bgReadId = -1;
        return 1;
    }
    if (work->bgReadId < 0) {
        work->bgReadId = _DISC_RegistReadFile(info->bgFileId, 4, (u32)D_00633248);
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
        work->sceneReadId = _DISC_RegistReadFile(info->sceneFileId, 4, (u32)D_0063D248);
        if (work->sceneReadId < 0) {
            return 0;
        }
        work->sceneFileId = info->sceneFileId;
    }
    return 1;
}

/* from ovl/bmap/work/n082/func_00550FF0.c */
/* Waits for the field map's background and scene reads; returns 1 when both are done (and sets the scene). */
s32 func_00550FF0(CmmvMainWork *work)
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
        EvtScene_SetSceneAdr(D_0063D248);
    }
    return 1;
}

/* from ovl/bmap/work/n082/func_00551098.c */
/* Returns the file info entry of the current field map from the table of the given kind. */
BmapMapFileInfo *func_00551098(s32 kind)
{
    BmapMapFileInfo *table;
    s16 fmapNo;
    s16 mapNo;

    if (kind == 0) {
        table = D_00594DF0;
        mapNo = *(s16 *)0x01FFF57A;
    } else if (kind == 1) {
        table = D_00594E10;
        mapNo = *(s16 *)0x01FFF57A;
    } else {
        table = D_00595040;
        mapNo = *(s16 *)0x01FFF57A;
    }
    FMAP_getMapAreaNo(mapNo, &fmapNo, NULL, NULL);
    return &table[fmapNo - 1];
}

/* from ovl/bmap/work/n082/func_00551118.c */
/* Returns the zero-based field map number of the current map. */
s32 func_00551118(void)
{
    s16 fmapNo;

    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, NULL, NULL);
    return fmapNo - 1;
}

/* from ovl/bmap/work/recovered/func_00551150.c */
/* Picks the BGM of the current field map: the map's default, overridden by the first matching conditional entry. */
s32 func_00551150(s32 kind, s32 checkFlag)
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
    bgm = func_00551098(kind)->unk6;
    hensu = EvtGetHensu(6);
    fmapNo = func_00551118();
    i = 0;
    while ((area = D_00595990[i]) >= 0) {
        track = D_00595990[++i];
        if (area == fmapNo && track == bgm) {
            i++;
            switch (D_00595990[i++]) {
            case 0:
                if (hensu >= D_00595990[i + 1]) {
                    result = D_00595990[i];
                }
                break;
            case 1:
                if (mapNo >= D_00595990[i + 1] && mapNo <= D_00595990[i + 2]) {
                    result = D_00595990[i];
                }
                break;
            case 2:
                value = D_00595990[i++];
                while (D_00595990[i] >= 0) {
                    if (mapNo == D_00595990[i]) {
                        result = value;
                        break;
                    }
                    i++;
                }
                break;
            case 3:
                if (checkFlag != 0 && (*(u8 *)0x01FDDB8F & 0x80)) {
                    result = D_00595990[i];
                }
                break;
            }
        }
        while (D_00595990[i] >= 0) {
            i++;
        }
        i++;
    }
    if (result >= 0) {
        bgm = result;
    }
    if (kind == 2) {
        flagId = -1;
        switch (func_00551118()) {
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

/* from ovl/bmap/work/n083/func_00551390.c */
/* Looks up the replacement for the current map's scene id in the condition table (by event variable 6 or map number). */
s32 func_00551390(s32 kind)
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
    sceneId = func_00551098(kind)->unkC;
    progress = EvtGetHensu(6);
    /* entries: scene id, condition type, parameters..., negative terminator; a 0 scene id ends the table */
    for (i = 0; (value = D_00595A48[i]) != 0; i++) {
        if (value == sceneId) {
            i++;
            type = D_00595A48[i];
            i++;
            switch (type) {
            case 0:
                if (D_00595A48[i + 1] <= progress) {
                    result = D_00595A48[i];
                }
                break;
            case 1:
                if (D_00595A48[i + 1] <= mapNo && mapNo <= D_00595A48[i + 2]) {
                    result = D_00595A48[i];
                }
                break;
            case 4:
                if (D_00595A48[i + 1] <= mapNo && mapNo <= D_00595A48[i + 2]) {
                    value = D_00595A48[i];
                    i += 3;
                    while (D_00595A48[i] >= 0) {
                        if (D_00595A48[i] <= progress) {
                            result = value;
                        }
                        i++;
                        value++;
                    }
                }
                break;
            }
        }
        while (D_00595A48[i] >= 0) {
            i++;
        }
    }
    if (result < 0) {
        return sceneId;
    }
    return result;
}

/* from ovl/bmap/work/n083/func_00551580.c */
/* Picks the variant of the current map's id from progress (or event variable 0x1C) and stores the variant index in array 0x5F when it changed. */
s32 func_00551580(s32 map, s32 prevId)
{
    s32 id;
    s32 baseId;
    s32 progress;
    s32 fmapNo;
    s32 value;
    s32 n;

    id = baseId = func_00551098(D_00594DB8)->unkE;
    if (id < 0) {
        return -1;
    }
    if (id == 0x643B && (u32)(*(u16 *)0x01FFF57A - 0x4D) < 14) {
        id = baseId = 0x6441;
    }
    progress = EvtGetHensu(6);
    fmapNo = func_00551118();
    if (baseId == 0x6477) {
        value = EvtGetHensu(0x1C);
        for (n = 0; n < 6; n++) {
            if (value == D_00595AE0[fmapNo][n]) {
                id = baseId + n;
                break;
            }
        }
    } else {
        for (n = 0; n < 6; n++) {
            if (D_00595AE0[fmapNo][n] >= 0 && D_00595AE0[fmapNo][n] < progress) {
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

/* from ovl/bmap/work/n083/func_00551710.c */
/* Sets the sound effect (reverb) depth of the current area; returns 1 when one was set from the table. */
s32 func_00551710(s32 kind)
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
        if (areaNo < D_00595D88[fmapNo].count) {
            SND_SetEffect(D_00595D88[fmapNo].depth[areaNo]);
            return 1;
        }
    } else {
        SND_SetEffect(0);
    }
    return 0;
}

/* from ovl/bmap/work/n083/func_005517C8.c */
/* Closing sequence of the common map main task: stops sounds and effects, runs the exit wipe, closes the field map and deletes the task. */
s32 func_005517C8(CmmvMainWork *work)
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
        func_00555500(work);
        if (wipe && SWEF_SwEffectState() == 5) {
            SWEF_BlurRemove();
        }
        ESEF_ScreenEffectStop(-1);
        func_69F8A0();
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
            func_00555770();
            work->unk60 = *(u8 *)0x01FEFF52;
            work->unk62 = 1;
            work->unk64 |= 0xFFC0;
            func_00555658(&work->unk60);
        } else {
            if (SWEF_FadeSync() != 0) {
                break;
            }
            SWEF_BlurRemove();
            func_005556E0();
        }
        ESEF_LFilterRemove();
        ESEF_ScreenEffectStop(0x1B);
        func_00551BE0(work);
        work->step = 3;
        break;
    case 3:
        if (FMAP_TaskClose() != 0) {
            break;
        }
        work->step = 4;
    case 4:
        if (wipe) {
            if (func_005556D0() == 1) {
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
        func_00551BA8(work);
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
            if (D_00594DB8 == 0 && EvtGetHensu(0x22) == 1) {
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
        SYS_DelDLL(D_00596288, 1);
        SYS_DelTask(CMMV_taskcmain);
        CMMV_taskcmain = NULL;
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n083/func_00551BA8.c */
/* Final cleanup of the map main task: frees the encounter radar data, map effects, screen fade and the effect sub-system. */
void func_00551BA8(CmmvMainWork *work)
{
    func_00551E48(work);
    MEFFECT_Term();
    SWEF_FadeCancel();
    func_00555618();
}

/* from ovl/bmap/work/n083/func_00551BE0.c */
/* Closes the event message, map menu message, pachi effect and face animation once. */
void func_00551BE0(CmmvMainWork *work)
{
    if (!(work->flags & 0x08000000)) {
        work->flags |= 0x08000000;
        EVMF_ExitMsg();
        MNMF_MapMenuMsgExit();
        EVPF_PachiStop();
        HFaceAnimDelTask();
    }
}

/* from ovl/bmap/work/n083/CMMF_GetSwEffectInfo.c */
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
    return D_00595E60[index];
}

/* from ovl/bmap/work/n083/func_00551D68.c */
/* Registers the encounter radar data once, except on kind-1 maps and kind-2 maps past the 27th. */
s32 func_00551D68(CmmvMainWork *work)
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

/* from ovl/bmap/work/n084/func_00551E10.c */
/* Returns 1 once the encounter radar registration has finished (or was never started). */
s32 func_00551E10(CmmvMainWork *work)
{
    if (!(work->flags & 0x20000)) {
        return 1;
    }
    return ENCRADAR_RegistCheck() == 1;
}

/* from ovl/bmap/work/n084/func_00551E48.c */
/* Frees the encounter radar data if it was registered. */
s32 func_00551E48(CmmvMainWork *work)
{
    if (!(work->flags & 0x20000)) {
        return 1;
    }
    ENCRADAR_DelData();
    return 1;
}

/* from ovl/bmap/work/n084/func_00551E80.c */
/* Main loop step of the map: shows the entry message, wakes the field map up and then polls events every frame. */
s32 func_00551E80(CmmvMainWork *work)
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
            msgNo = func_00551580(D_00594DB8, work->unk7C);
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
                func_00555440(work);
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
        if (D_00594DB8 != 1 && !(work->unk64 & 1)) {
            work->unk60 = FMAP_GetPlayerTikei();
            work->unk62 = 0;
            work->unk64 |= 0xDF80;
            func_00555658(&work->unk60);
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
        if (func_005521A8(work) == 1) {
            FMAP_TaskSuspend();
            SWEF_BlurStop(2);
            return 0;
        }
        if (func_00552360(work) == 1) {
            FMAP_TaskSuspend();
            return 1;
        }
        func_00552110(work);
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n084/func_00552110.c */
/* Accumulates walked distance and triggers the acid floor damage effect when it passes the step length. */
void func_00552110(CmmvMainWork *work)
{
    if (D_00594DB8 == 1) {
        return;
    }
    work->unk8C += FMAP_getSpeed();
    if (work->unk8C >= D_00596280[0]) {
        work->unk8C = 0;
        if (MapNaibu_AcidJikko()) {
            SWEF_BlurStart(0xE);
            SNDDRV_StartSound(0x12C);
            SNDDRV_SetVolume(0x12C, 0x23);
        }
    }
}

/* from ovl/bmap/work/recovered/func_005521A8.c */
/* Checks for a pending map event, an encounter or a menu request; returns 1 when the main loop must switch state. */
s32 func_005521A8(CmmvMainWork *work)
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
            func_00555348(&work->ivent);
            map = work->ivent.kind;
            if (map == D_00594DB8) {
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
        func_005553A8(&work->encount);
        if (encount == 1) {
            func_00555770();
            flags = work->unk64 | 0xDF80;
            __asm__ ("" : "+r"(flags));
            id = *(u8 *)0x01FEFF52;
            work->unk62 = 0;
            work->unk60 = id;
            work->unk64 = flags;
            func_00555658(&work->unk60);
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

/* from ovl/bmap/work/n084/func_00552360.c */
/* Marks the map visited once, then opens the menu or the map screen on a button press; returns 1 when switching state. */
s32 func_00552360(CmmvMainWork *work)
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
        if ((D_003C98C0 & 0x100) && (D_00594DB8 == 0 || D_00594DB8 == 2)) {
            SNDDRV_StartSound(0x132);
            work->step = 0;
            work->unk0 = 6;
            return 1;
        }
    }
    return 0;
}

/* from ovl/bmap/work/n084/func_00552438.c */
/* Opens the map menu screen: fades out, runs the sub screen, reloads the mobile suits if the team changed and fades back in. */
s32 func_00552438(CmmvMainWork *work)
{
    s32 i;
    u8 *party;
    u8 *saved;
    u8 *src;
    u8 *dst;

    switch (work->step) {
    case 0:
        SWEF_BlurStop(1);
        func_00555500(work);
        work->flags |= 0x80000000;
        ESEF_LFilterSetDispChunk(0);
        FMAP_TaskDispOff();
        work->flags |= 0x20000000;
        SWEF_FadeOut(0xFF, 1, 0);
        /* remember the party slots (fixed game data +0xB89); this pointer/integer form is needed to match */
        dst = D_00633238;
        i = 0;
        src = (u8 *)0x01FDDB89;
        for (; i < 6; i++) {
            *(u8 *)(i + (s32)dst) = *(u8 *)(i + (s32)src);
        }
        work->step++;
        break;
    case 1:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        func_0069B3A0();
        SWEF_FadeIn(0x30, 1, 0);
        work->step++;
    case 2:
        if (func_0069B410() == 1) {
            break;
        }
        SWEF_FadeOut(0xFF, 1, 0);
        saved = D_00633238;
        i = 0;
        party = (u8 *)0x01FDDB89;
        for (; i < 6; i++) {
            if (*(u8 *)(i + (s32)saved) != *(u8 *)(i + (s32)party)) {
                D_6C2B18.unk7 = 1;
            }
        }
        if (D_6C2B18.unk7 != 0) {
            FMAP_MsReload();
        }
        work->step++;
    case 3:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        if (D_6C2B18.unk7 != 0 && FMAP_chkMsReloadIsEnd() == 0) {
            break;
        }
        work->step++;
        break;
    case 4:
        MNMF_MapMenuMsgSpeed();
        if (D_6C2B18.unk0 != 0) {
            work->step = 0;
            work->unk0 = 8;
        } else {
            SWEF_FadeIn(0x30, 1, 0);
            work->unk0 = 2;
            work->step = 0;
            work->flags |= 0x400;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n084/func_00552660.c */
/* Opens the in-map menu: turns the partner NPC towards the player, boots the menu with the right BGM and restores the NPC when it closes. */
s32 func_00552660(CmmvMainWork *work)
{
    void *npc;
    s32 bgm;
    register s16 next __asm__("$3");

    switch (work->step) {
    case 0:
        SWEF_BlurStop(1);
        func_00555500(work);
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
        MNMF_MapMenuMainBoot(D_00594DB8, work->unk4, work->unk8, work->unk6);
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
            func_00552900(work);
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

/* from ovl/bmap/work/n085/func_00552900.c */
/* Moves to the map stored in event variable 0x12 (an inn stay or save point return) and picks the next main state. */
void func_00552900(CmmvMainWork *work)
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
    func_00555348(&work->ivent);
    EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
    FMAP_TaskDispOff();
    if (work->ivent.kind == D_00594DB8) {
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

/* from ovl/bmap/work/n085/func_00552A00.c */
/* Inn stay sequence: fades out, restores the party, then offers to save and returns to the map. */
s32 func_00552A00(CmmvMainWork *work)
{
    FmapPlayerWork *player;
    s32 bgm;
    s16 fmapNo;
    s16 kind;

    switch (work->step) {
    case 0:
        SWEF_FadeOut(0x1C, 1, 0);
        bgm = EvtGetHairetsu(0x5C, 0);
        if (bgm < 0) {
            bgm = *(s32 *)0x01FFF878;
            if (bgm < 0) {
                bgm = CMMV_hbgm_map;
            }
        }
        CMMV_hbgm_plane = bgm;
        if (bgm >= 0) {
            SNDDRV_StopSound(CMMV_hbgm_plane);
        }
        work->step++;
        break;
    case 1:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        SWEF_BlurStop(1);
        func_00555500(work);
        work->flags |= 0x80000000;
        ESEF_LFilterSetDispChunk(0);
        FMAP_TaskDispOff();
        work->flags |= 0x20000000;
        SNDDRV_StartSound(0x45);
        TownNaibu_ShukuhakuShuri(0);
        if (EvtGetHensu(0x20) == 1) {
            EvtSetHensu(0x20, 2);
        }
        work->step++;
        break;
    case 2:
        if (SNDDRV_GetStat(0x45) != 4) {
            break;
        }
        if (EvtGetHensu(0x12) != -1) {
            SWEF_FadeIn(0xFF, 1, 0);
            func_00552900(work);
            break;
        }
        SL_StartSaveKakunin();
        SL_SaveKakuninPadOn();
        SWEF_FadeIn(0xFF, 1, 0);
        work->step++;
        break;
    case 3:
        D_00633240 = SL_GetSaveKakuninStat();
        if (D_00633240 == 0) {
            break;
        }
        SL_EndSaveKakunin();
        SWEF_FadeOut(0xFF, 1, 0);
        work->step++;
        break;
    case 4:
        if (SWEF_FadeSync() != 0) {
            break;
        }
        if (D_00633240 != 2) {
            player = FMAP_PlayerWorkGet();
            CMMV_RETURN_SAVE->pos[0] = player->pos[0];
            CMMV_RETURN_SAVE->pos[1] = player->pos[1];
            CMMV_RETURN_SAVE->pos[2] = player->pos[2];
            CMMV_RETURN_SAVE->rot[0] = player->rot[0];
            CMMV_RETURN_SAVE->rot[1] = player->rot[1];
            CMMV_RETURN_SAVE->rot[2] = player->rot[2];
            FMAP_getMapAreaNo(CMMV_RETURN_SAVE->mapNo, &fmapNo, NULL, &kind);
            SL_StartGameDataSave(kind, fmapNo);
            SL_GameDataSavePadOn();
            SWEF_FadeIn(0xFF, 1, 0);
            work->step++;
            break;
        }
        goto back_to_map;
    case 5:
        if (SL_GetGameDataSaveStat() == 0) {
            break;
        }
        SL_EndGameDataSave();
    back_to_map:
        SWEF_FadeIn(0x30, 1, 0);
        work->unk0 = 2;
        work->step = 0;
        work->flags |= 0x400;
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n085/func_00552CC0.c */
/* Big map screen sequence: fades out the field, opens the field or dungeon big map, waits for it to close and returns. */
s32 func_00552CC0(CmmvMainWork *work)
{
    switch (work->step) {
    case 0:
        SWEF_BlurStop(1);
        func_00555500(work);
        work->flags |= 0x80000000;
        ESEF_LFilterSetDispChunk(0);
        FMAP_TaskDispOff();
        work->flags |= 0x20000000;
        SWEF_FadeOut(0xFF, 1, 0);
        work->step++;
        break;
    case 1:
        if (D_00594DB8 == 0) {
            GM_OpenBigFGMap();
        } else if (D_00594DB8 == 2) {
            GM_OpenBigDGMap(*(u16 *)0x01FFF57A);
        }
        work->step++;
        break;
    case 2:
        if (D_00594DB8 == 0) {
            if (GM_GetJotaiBigFGMap() != 1) {
                break;
            }
        } else if (D_00594DB8 == 2) {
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
        if (D_00594DB8 == 0) {
            GM_SetPadBigFGMap();
        } else if (D_00594DB8 == 2) {
            GM_SetPadBigDGMap();
        }
        work->step++;
    case 4:
        if (D_00594DB8 == 0) {
            if (GM_GetJotaiBigFGMap() != 4) {
                break;
            }
        } else if (D_00594DB8 == 2) {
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
        if (D_00594DB8 == 0) {
            GM_CloseBigFGMap();
        } else if (D_00594DB8 == 2) {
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00552F10);

/* from ovl/bmap/work/n087/func_00553BB0.c */
/* Event handler: marks the work when the target is a kind-2 id, then stores the id in event variables 0/1. */
s16 func_00553BB0(CmmvMainWork *work, s16 id)
{
    if (FMAP_ChkID(id) == 2) {
        work->flags |= 0x100000;
    }
    EvtSetHensu(0, id);
    EvtSetHensu(1, 1);
    return 2;
}

/* from ovl/bmap/work/n087/func_00553C20.c */
/* Event handler: stores the id in event variable 0 and clears variable 1; a kind-2 target also marks the work. */
s16 func_00553C20(CmmvMainWork *work, s16 id)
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

/* from ovl/bmap/work/n087/func_00553CD0.c */
/* Event handler: stores the id in event variable 0 and sets variable 1. */
s16 func_00553CD0(s16 id)
{
    EvtSetHensu(0, id);
    EvtSetHensu(1, 1);
    return 2;
}

/* from ovl/bmap/work/n087/func_00553D08.c */
/* Marks the event info as active. */
void func_00553D08(FmapIventInfo *info)
{
    info->active = 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00553D18);

/* from ovl/bmap/work/n087/func_00553E98.c */
/* Returns the event NPC entry with this id on the current map, or 0. */
s32 func_00553E98(s16 id)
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

/* from ovl/bmap/work/n087/CMMF_DoEvent_CheckItemBox.c */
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

/* from ovl/bmap/work/n087/func_00553F78.c */
/* Returns 1 if the item box with this id is still closed (its flag in event array 0x60-0x62 is clear). */
s32 func_00553F78(s16 id)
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

/* from ovl/bmap/work/n088/func_00553FF8.c */
/* Looks up id in the table D_00596210 (ended by a negative id) and returns its three values; 0 when not found. */
s32 func_00553FF8(s16 id, u16 *out6, u16 *out2, u16 *out4)
{
    s32 i;
    s16 cur;

    if (id == 0x4E8 || id == 0x4EC) {
        return 0;
    }
    for (i = 0; (cur = D_00596210[i].id) >= 0; i++) {
        if (cur == id) {
            *out2 = D_00596210[i].unk2;
            *out4 = D_00596210[i].unk4;
            *out6 = D_00596210[i].unk6;
            return 1;
        }
    }
    return 0;
}

/* from ovl/bmap/work/recovered/func_00554088.c */
/* Map entry sequence: fades in, shows the entry message with blur and sound, then leaves for the destination map. */
s32 func_00554088(CmmvMainWork *work)
{
    f32 blend;
    u32 flags;

    switch (work->step) {
    case 0:
        if (work->flags & 0x80000) {
            work->step = 3;
            goto leave;
        }
        work->unkC = func_005544E0();
        FMAP_TaskDispOn();
        ESEF_LFilterSetDispChunk(1);
        work->flags &= ~0x20000000;
        SWEF_FadeIn(0x30, 1, 0);
        if (D_6C2B18.unkA >= 0) {
            EVMF_SetInsVal(D_6C2B18.unkA, 0);
        }
        EVMF_SetInsVal(D_6C2B18.unk2, 1);
        if (D_6C2B18.unk8 >= 0 && SNDDRVN_GetPlayFml(D_6C2B18.unk8) == 1) {
            SNDDRV_ReadAdxData(D_6C2B18.unk8);
        }
        work->step++;
        break;
    case 1:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        if (D_6C2B18.unk8 >= 0 && SNDDRVN_GetPlayFml(D_6C2B18.unk8) == 1 && SNDDRV_ReadAdxDataEndChk() == 0) {
            break;
        }
        {
            register s32 alternate __asm__("$5") = 0x127A;

            if (EVMF_SetMsg(D_6C2B18.unk0 == 1 ? 0x1279 : alternate) == 1) {
                return 1;
            }
        }
        if (work->unkC < 0) {
            goto jump;
        }
        SWEF_BlurStart(work->unkC);
        if (D_6C2B18.unk8 >= 0) {
            if (SNDDRVN_GetPlayFml(D_6C2B18.unk8) == 1) {
                SNDDRV_RegistSndData_USR(D_6C2B18.unk8, 0, 0);
            }
            SNDDRV_StartSound(D_6C2B18.unk8);
        }
        work->unk90 = 8;
        work->step++;
        break;
    case 2:
        if (work->unk90 != 0) {
            work->unk90--;
            break;
        }
        blend = D_002859E8[work->unkC - 9].unk2C + 0.3f;
        if (blend < SWEF_BlurParam_GetBlend()) {
            return 1;
        }
        if (D_6C2B18.unk8 >= 0) {
            SNDDRV_StopSound(D_6C2B18.unk8);
            work->step = 6;
            break;
        }
    jump:
        if (func_00554598(&work->ivent) == 1) {
            work->flags |= 0x40000;
        }
        work->step = 0;
        work->unk0 = 7;
        work->flags |= 0x80000;
        return 0;
    case 3:
    leave:
        if (work->flags & 0x40000) {
            if (EvtGetHensu(0x4D) == 1) {
                EVMF_SetInsVal(D_6C2B18.unk2, 0);
                work->step = 5;
                break;
            }
            func_00555348(&work->ivent);
            EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
            ESEF_ScreenEffectStart(0xB);
            work->flags &= ~0xC0000;
            work->step++;
            break;
        }
        flags = work->flags;
    cancel:
        work->unk0 = 2;
        work->step = 0;
        work->flags = flags & ~0xC0000;
        return 0;
    case 4:
        if (ESEF_ScreenEffectQuery(0xB) != 0) {
            return 1;
        }
        if (work->ivent.kind == D_00594DB8) {
            if (D_00594DBC != *(u16 *)0x01FFF57A) {
                work->flags |= 0x10000;
            }
            work->step = 0;
            work->unk0 = 10;
        } else {
            ESEF_LFilterSetDispChunk(0);
            FMAP_TaskDispOff();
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
        break;
    case 5:
        if (EVMF_SetMsg(D_6C2B18.unk0 == 1 ? 0x1280 : 0x127F) == 1) {
            return 1;
        }
        flags = work->flags;
        goto cancel;
    case 6:
        if (D_6C2B18.unk8 >= 0) {
            if ((u32)(SNDDRV_GetStat(D_6C2B18.unk8) - 1) < 2) {
                return 1;
            }
            if (SNDDRVN_GetPlayFml(D_6C2B18.unk8) == 1) {
                SNDDRV_DelAdxData(D_6C2B18.unk8);
            }
        }
        goto jump;
    }
    return 1;
}

/* from ovl/bmap/work/n088/func_005544E0.c */
/* Picks the blur effect for the map entry kind (and sets up the encounter rate for kinds 3/4); -1 for kind 5. */
s32 func_005544E0(void)
{
    s32 blur;
    u8 kind;

    kind = D_6C2B18.unk6;
    if (kind == 1) {
        blur = 9;
    } else if (kind == 2) {
        blur = 10;
    } else if (kind == 3) {
        blur = 12;
        FMAP_EncountHendou(D_00596270[0][0], D_00596270[0][1], D_00596270[0][2], D_00596270[0][3]);
        func_69B420();
    } else if (kind == 4) {
        blur = 13;
        FMAP_EncountHendou(D_00596270[1][0], D_00596270[1][1], D_00596270[1][2], D_00596270[1][3]);
        func_69B420();
    } else if (kind == 5) {
        blur = -1;
    }
    return blur;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00554598);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00554728);

/* from ovl/bmap/work/n089/func_00554C08.c */
/* Gives the contents of an item box (item, MS or money); returns the message for a failure, or -1. */
s32 func_00554C08(s32 kind, s32 *itemNo, s32 *count)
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
                func_694E28(-1, 9, *itemNo);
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00554D90);

/* from ovl/bmap/work/n089/func_005550B8.c */
/* Main state 11: waits for screen effect 11 to end, hides the field map and goes back to main state 1. */
s32 func_005550B8(CmmvMainWork *work)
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

/* from ovl/bmap/work/n089/func_00555118.c */
/* Main state 12: switches to main state 7 (step 2) and reports that the frame continues. */
s32 func_00555118(CmmvMainWork *work)
{
    if (work->step == 0) {
        work->unk0 = 7;
        work->step = 2;
        return 0;
    }
    return 1;
}

/* from ovl/bmap/work/n089/func_00555140.c */
/* Main state 13: runs the system menu; when it asks for a map change, sets up the move to the chosen map. */
s32 func_00555140(CmmvMainWork *work)
{
    s32 result;
    s32 stock;

    switch (work->step) {
    case 0:
        if (work->flags & 0x1000) {
            work->step++;
            work->flags &= ~0x1800;
        } else {
            func_00555500(work);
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
            D_00594DBC = (u16)CMMV_RETURN_SAVE->mapNo;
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

/* from ovl/bmap/work/recovered/func_00555270.c */
/* Fills a map change request for the given kind from the saved return map and position. */
void func_00555270(FmapChengInfo *info, s32 kind)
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

/* from ovl/bmap/work/n090/func_005552D8.c */
/* Saves the player's current field map and position as the map to return to (previous map kept in D_00594DBC). */
void func_005552D8(void)
{
    FmapChengInfo info;

    FMAP_ChengGet(&info);
    D_00594DBC = (u16)CMMV_RETURN_SAVE->mapNo;
    CMMV_RETURN_SAVE->mapNo = info.unk2;
    CMMV_RETURN_SAVE->unk2870 = -1;
    CMMV_RETURN_SAVE->pos[0] = info.pos[0];
    CMMV_RETURN_SAVE->pos[1] = info.pos[1];
    CMMV_RETURN_SAVE->pos[2] = info.pos[2];
    CMMV_RETURN_SAVE->rot[0] = info.rot[0];
    CMMV_RETURN_SAVE->rot[1] = info.rot[1];
    CMMV_RETURN_SAVE->rot[2] = info.rot[2];
}

/* from ovl/bmap/work/n090/func_00555348.c */
/* Sets the map to return to (map number, entry point and position) from a map event (previous map kept in D_00594DBC). */
void func_00555348(FmapIventInfo *info)
{
    D_00594DBC = (u16)CMMV_RETURN_SAVE->mapNo;
    CMMV_RETURN_SAVE->mapNo = info->mapNo;
    CMMV_RETURN_SAVE->unk2874 = CMMV_RETURN_SAVE->unk2870 = info->unk8;
    CMMV_RETURN_SAVE->pos[0] = info->pos[0];
    CMMV_RETURN_SAVE->pos[1] = info->pos[1];
    CMMV_RETURN_SAVE->pos[2] = info->pos[2];
    CMMV_RETURN_SAVE->rot[0] = info->rot[0];
    CMMV_RETURN_SAVE->rot[1] = info->rot[1];
    CMMV_RETURN_SAVE->rot[2] = info->rot[2];
}

/* from ovl/bmap/work/n090/func_005553A8.c */
/* Stores an encounter team in the game data, saves the return map and sets event variable 0x13 to the map number. */
void func_005553A8(FmapEncountTeam *team)
{
    s32 i;

    GLB_DATA->unk12F52 = team->unk0;
    GLB_DATA->unk12F53 = 0xFF;
    GLB_DATA->unk12F5E = 0;
    for (i = 0; i < 5; i++) {
        GLB_DATA->unk12F54[i] = team->unk2[i];
    }
    func_005552D8();
    EvtSetHensu(0x13, GLB_DATA->unk2257A);
}

/* from ovl/bmap/work/port/func_00555420.c */
/* Removes the fade task and its resources. */
void func_00555420(void)
{
    func_005552D8();
}

/* from ovl/bmap/work/n090/func_00555440.c */
/* Opens the small field or dungeon map (and the encounter radar when enabled) if the minimap is switched on. */
void func_00555440(CmmvMainWork *work)
{
    if (GLB_DATA->unk225AC == 0) {
        return;
    }
    if (work->flags & 0x40000000) {
        return;
    }
    work->flags |= 0x40000000;
    if (D_00594DB8 == 0) {
        GM_OpenSmallFGMap();
        if (work->flags & 0x20000) {
            ENCRADAR_Open();
        }
    } else if (D_00594DB8 == 2) {
        GM_OpenSmallDGMap(GLB_DATA->unk2257A);
        if (work->flags & 0x20000) {
            ENCRADAR_Open();
        }
    }
}

/* from ovl/bmap/work/n090/func_00555500.c */
/* Closes the small field or dungeon map (and the encounter radar when enabled) if it is open. */
void func_00555500(CmmvMainWork *work)
{
    if (GLB_DATA->unk225AC == 0) {
        return;
    }
    if (!(work->flags & 0x40000000)) {
        return;
    }
    work->flags &= ~0x40000000;
    if (D_00594DB8 == 0) {
        GM_CloseSmallFGMap();
        if (work->flags & 0x20000) {
            ENCRADAR_Close();
        }
    } else if (D_00594DB8 == 2) {
        GM_CloseSmallDGMap();
        if (work->flags & 0x20000) {
            ENCRADAR_Close();
        }
    }
}

/* from ovl/bmap/work/n090/func_005555B8.c */
/* Starts the map's preloading and loader tasks (battle loaders only when not in a town). */
void func_005555B8(void)
{
    FMAP_sakiyomi_open();
    SLC_InitLoadBg();
    SLC_InitLoadCamera();
    SMENU_LoadInit();
    LDMS_TaskStart(0xFF);
    if (D_00594DB8 != 1) {
        LDBA_TaskStart(0xFF);
        LDBE_TaskStart(0xFF);
    }
}

/* from ovl/bmap/work/n090/func_00555618.c */
/* Closes the loader tasks started by func_005555B8. */
void func_00555618(void)
{
    LDMS_TaskClose();
    if (D_00594DB8 != 1) {
        LDBA_TaskClose();
        LDBE_TaskClose();
    }
}

/* from ovl/bmap/work/n090/func_00555658.c */
/* Starts the effect task for a request (if not already running) and hands it the request. */
void func_00555658(s16 *arg)
{
    CmmvEffectReq *req = (CmmvEffectReq *)arg;
    Task *task;

    req->unk8 = 0;
    if (D_00594DB4 == NULL) {
        task = SYS_RgstTask(func_00555790, 0x10, 0x64);
        memset(task->state, 0, 0x10);
        D_00594DB4 = task;
        *(CmmvEffectReq **)task->state = req;
    }
}

/* from ovl/bmap/work/port/func_005556D0.c */
/* Returns 1 while the sub-screen main task exists. */
s32 func_005556D0(void)
{
    return D_00594DB4 != NULL;
}

/* from ovl/bmap/work/n091/func_005556E0.c */
/* Aborts the load task: marks the request done, cancels every load step and deletes the task. */
void func_005556E0(void)
{
    CmmvLoadWork *work;
    CmmvLoadStep *step;

    if (D_00594DB4 != NULL) {
        work = (CmmvLoadWork *)D_00594DB4->state;
        work->unk8 = 0;
        work->req->unk4 |= 6;
        for (step = D_005962C8; step->start != NULL; step++) {
            step->cancel((CmmvLoadWork *)D_00594DB4->state);
        }
        SYS_DelTask(D_00594DB4);
        D_00594DB4 = NULL;
    }
}

/* from ovl/bmap/work/port/func_00555770.c */
/* Removes the fade task and its resources. */
void func_00555770(void)
{
    func_005556E0();
}

/* from ovl/bmap/work/n091/func_00555790.c */
/* Load task: runs the load step table (start, poll, finish per step) and deletes itself after the last step. */
void func_00555790(Task *task)
{
    CmmvLoadWork *work = (CmmvLoadWork *)D_00594DB4->state;
    s32 ret;
    s32 again;

    switch (work->phase) {
    case 0:
    start:
        if (work->req->unk8 != 0) {
            return;
        }
        ret = D_005962C8[work->step].start(work);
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
        if (D_005962C8[work->step].poll(work) == 0) {
            return;
        }
        work->phase = 2;
    case 2:
        again = D_005962C8[work->step].finish(work) == 0;
        break;
    default:
        return;
    }
    work->phase = 0;
    work->step++;
    if (D_005962C8[work->step].start == NULL) {
        SYS_DelTask(D_00594DB4);
        D_00594DB4 = NULL;
        return;
    }
    if (again) {
        goto start;
    }
}

/* from ovl/bmap/work/n091/func_005558E8.c */
/* Load step "background": starts loading the requested BG once the request allows it. */
s32 func_005558E8(CmmvLoadWork *work)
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

/* from ovl/bmap/work/n091/func_00555958.c */
/* Load step "background": returns 1 once the BG load has finished. */
s32 func_00555958(CmmvLoadWork *work)
{
    return SLC_LoadIsEndBg() == 1;
}

/* from ovl/bmap/work/n091/func_00555980.c */
/* Load step "background": flags the request as having its built BG ready. */
s32 func_00555980(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x80000000;
    }
    return 0;
}

/* from ovl/bmap/work/n091/func_005559B0.c */
/* Load step "background": cancels the BG load. */
s32 func_005559B0(CmmvLoadWork *work)
{
    SLC_CancelLoadBg();
    return 1;
}

/* from ovl/bmap/work/n091/func_005559D0.c */
/* Load step "camera": starts loading the camera data once the request allows it. */
s32 func_005559D0(CmmvLoadWork *work)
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

/* from ovl/bmap/work/recovered/func_00555A38.c */
s32 func_00555A38(CmmvLoadWork *work)
{
    return SLC_LoadIsEndCamera() == 1;
}

/* from ovl/bmap/work/n091/func_00555A60.c */
/* Load step "camera": flags the request as having its camera data ready. */
s32 func_00555A60(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x40000000;
    }
    return 0;
}

/* from ovl/bmap/work/recovered/func_00555A88.c */
s32 func_00555A88(CmmvLoadWork *work)
{
    SLC_CancelLoadCamera();
    return 1;
}

/* from ovl/bmap/work/n092/func_00555AA8.c */
/* Load step "MS models": starts loading the model of the current unit slot, skipping slots not requested. */
s32 func_00555AA8(CmmvLoadWork *work)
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

/* from ovl/bmap/work/n092/func_00555B60.c */
/* Load step "MS models": returns 1 once the current slot's model is loaded (state 2 or 3). */
s32 func_00555B60(CmmvLoadWork *work)
{
    return (u8)(LDMS_GetMSStat(work->unk8 + 1) - 2) < 2;
}

/* from ovl/bmap/work/n092/func_00555B90.c */
/* Load step "MS models": marks the slot's alternate model as loaded and moves on to the next slot. */
s32 func_00555B90(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x20000000 >> work->unk8;
    }
    work->unk8++;
    return 0;
}

/* from ovl/bmap/work/n092/func_00555BD8.c */
/* Load step "MS models": cancels the current slot's model load if it was requested, then moves on. */
s32 func_00555BD8(CmmvLoadWork *work)
{
    if (work->req->unk4 & (8 >> work->unk8)) {
        LDMS_LoadCancel(work->unk8 + 1);
    }
    work->unk8++;
    return 1;
}

/* from ovl/bmap/work/n092/func_00555C38.c */
/* Load step "battle animation": starts the battle animation load if requested and not already built. */
s32 func_00555C38(CmmvLoadWork *work)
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

/* from ovl/bmap/work/recovered/func_00555CA0.c */
s32 func_00555CA0(CmmvLoadWork *work)
{
    return LDBA_IsEnd() == 1;
}

/* from ovl/bmap/work/recovered/func_00555CC8.c */
s32 func_00555CC8(BmapEventFlagWork *work)
{
    if (work->state == 1) {
        work->words[1] |= 0x04000000;
    }
    return 0;
}

/* from ovl/bmap/work/recovered/func_00555CF0.c */
s32 func_00555CF0(CmmvLoadWork *work)
{
    LDBA_LoadCancel();
    return 1;
}

/* from ovl/bmap/work/n092/func_00555D10.c */
/* Load step "battle effects": starts the battle effect load if requested and not already built. */
s32 func_00555D10(CmmvLoadWork *work)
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

/* from ovl/bmap/work/recovered/func_00555D78.c */
s32 func_00555D78(CmmvLoadWork *work)
{
    return LDBE_IsEnd() == 1;
}

/* from ovl/bmap/work/recovered/func_00555DA0.c */
s32 func_00555DA0(BmapEventFlagWork *work)
{
    if (work->state == 1) {
        work->words[1] |= 0x02000000;
    }
    return 0;
}

/* from ovl/bmap/work/recovered/func_00555DC8.c */
s32 func_00555DC8(CmmvLoadWork *work)
{
    LDBE_LoadCancel();
    return 1;
}

/* from ovl/bmap/work/n092/func_00555DE8.c */
/* Load step "status menu": starts the status menu data load if requested and not already built. */
s32 func_00555DE8(CmmvLoadWork *work)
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

/* from ovl/bmap/work/recovered/func_00555E50.c */
s32 func_00555E50(CmmvLoadWork *work)
{
    return SMENU_IsEndLoad() == 1;
}

/* from ovl/bmap/work/recovered/func_00555E78.c */
s32 func_00555E78(BmapEventFlagWork *work)
{
    if (work->state == 1) {
        work->words[1] |= 0x01000000;
    }
    return 0;
}

/* from ovl/bmap/work/recovered/func_00555EA0.c */
s32 func_00555EA0(CmmvLoadWork *work)
{
    SMENU_LoadReset();
    return 1;
}

/* from ovl/bmap/work/n092/func_00555EC0.c */
/* Load step "file 4": registers the read of file 4 if requested and not yet in the FIFO; -1 on failure. */
s32 func_00555EC0(CmmvLoadWork *work)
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

/* from ovl/bmap/work/n093/func_00555F40.c */
/* Load step "file 4" wait: once the read is done, clears the reading flag and expands file 4; 1 when finished. */
s32 func_00555F40(CmmvLoadWork *work)
{
    if (DISC_ReadEndChk(work->unkA) != 1) {
        return 0;
    }
    work->unkC = 0;
    DISC_RegistTenkai(4, 1, 0);
    return 1;
}

/* from ovl/bmap/work/n093/func_00555F90.c */
/* Load step "file 4" update: nothing to do. */
s32 func_00555F90(CmmvLoadWork *work)
{
    return 0;
}

/* from ovl/bmap/work/n093/func_00555F98.c */
/* Load step "file 4" cleanup: cancels the read if it is still running. */
s32 func_00555F98(CmmvLoadWork *work)
{
    if (work->unkC != 0) {
        DISC_ReadCancel(work->unkA);
    }
    return 1;
}

/* from ovl/bmap/work/n093/CPT_RgstTask.c */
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

    D_0063E248 = SYS_RgstTask(func_00557670, sizeof(CptWork), 0);
    work = (CptWork *)D_0063E248->state;
    D_00596BF0 = 0;
    for (i = 0; i < 5; i++) {
        work->slot[i].state = 0xFF;
        D_0063E280[i].model = -1;
        B3D_MakeSceneSpace(&D_00596BF8, &D_00596C08, i + 8);
        for (j = 0; j < 2; j++) {
            lightNo = i * 2 + 6 + j;
            B3D_MakeLight(kinds[j], lightNo);
            light = B3D_GetLight(lightNo);
            light->unk8 = i + 8;
            light->unk18 = D_00596910[j][0];
            light->unk19 = D_00596910[j][1];
            light->unk1A = D_00596910[j][2];
            light->unk1B = D_00596910[j][3];
            *(s32 *)light->pad10 = 0;
            light->unkC = 0.0f;
            light->unkA = 3;
            if (kinds[j] != 0) {
                B3D_QuatConvertToMatrix((B3dMatrix *)light->unk14, D_00596900[0], D_00596900[1], D_00596900[2], D_00596900[3]);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        work->cameraOwner[i] = 0xFF;
        B3D_CreateCamera(D_005967C0[i]);
        cam = B3D_GetCamera(D_005967C0[i]);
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
        if (D_005967E0[i] != -1) {
            B3D_CreateCamera(D_005967E0[i]);
            cam = B3D_GetCamera(D_005967E0[i]);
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
        D_0063E250[i].unk0 = -1;
        D_0063E250[i].unk4 = 0;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_SetModel);

/* from ovl/bmap/work/n093/CPT_RemoveModel.c */
/* Frees cockpit slot `no`: releases its cameras and hides its two models. */
void CPT_RemoveModel(s32 no)
{
    CptWork *work;
    s32 i;

    work = (CptWork *)D_0063E248->state;
    work->slot[no].state = 0xFF;
    D_0063E280[no].model = -1;
    for (i = 0; i < 8; i++) {
        if (no == work->cameraOwner[i]) {
            work->cameraOwner[i] = 0xFF;
        }
    }
    FMAP_setSceneModel(work->slot[no].model, -1);
    FMAP_setSceneModel(work->slot[no].subModel, -1);
}

/* from ovl/bmap/work/recovered/CPT_SetCameraParam.c */
/* Stores the camera parameters of cockpit slot `no` and applies them to every camera the slot owns, widening the view window for camera kinds 1..12 and 13..21. */
void CPT_SetCameraParam(s32 no, s32 param0, s32 param1)
{
    CptWork *work;
    B3dCameraParam *cam;
    s32 i;

    f32 width = 76608.0f;
    f32 height = 74240.0f;
    f32 inverseWidth = (1.0f / 512.0f);

    work = (CptWork *)D_0063E248->state;
    work->slot[no].camParam0 = param0;
    work->slot[no].camParam1 = param1;
    for (i = 0; i < 8; i++) {
        if (no != work->cameraOwner[i]) {
            continue;
        }
        func_00558DB0(D_005967C0[i], work->slot[no].model, param0, param1);
        if (work->slot[no].cameraKind >= 1 && work->slot[no].cameraKind <= 12) {
            cam = B3D_GetCamera(D_005967C0[i]);
            cam->viewWindow.x = cam->viewWindow.x * D_00596820[work->slot[no].cameraKind] * inverseWidth;
        }
        if (work->slot[no].cameraKind >= 13 && work->slot[no].cameraKind <= 21) {
            cam = B3D_GetCamera(D_005967C0[i]);
            cam->viewWindow.x = cam->viewWindow.x * width / height;
        }
    }
}

/* from ovl/bmap/work/n093/CPT_OpenCockpitGamen.c */
/* Opens the cockpit screen: layouts 0..2 show one or two units, the others three. */
void CPT_OpenCockpitGamen(s32 id0, s32 id1, s32 id2, s32 layout)
{
    if (layout < 3) {
        CPT_OpenCockpitGamen1(id0, id1, layout);
    } else {
        CPT_OpenCockpitGamen2(id0, id1, id2, layout);
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_OpenCockpitGamen1);

/* from ovl/bmap/work/recovered/CPT_OpenCockpitGamen2.c */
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
    screen = (CptScreen *)D_0063E248->state;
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
        B3D_MakeSubRaster(D_00596800[screen->unit[ids[i]].layout], 0, D_00596820[screen->unit[ids[i]].layout], 0x1C0, ids[i] * 2 + 0x40);
        camera = B3D_GetCamera(D_005967C0[j]);
        func_00558DB0(D_005967C0[j], screen->unit[ids[i]].model, screen->unit[ids[i]].unk18, screen->unit[ids[i]].unk1C);
        camera->viewX = camera->viewX * D_00596820[screen->unit[ids[i]].layout] * (1.0f / 512.0f);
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
        prim->unkC = D_005967C0[j];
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
        prim->x[0] = D_00596840[index][0];
        prim->y[0] = D_00596840[index][1];
        prim->z[0] = 65535.0f;
        prim->x[1] = D_00596840[index][2];
        prim->y[1] = D_00596840[index][3];
        prim->z[1] = 65535.0f;
        prim->x[2] = D_00596840[index][4];
        prim->y[2] = D_00596840[index][5];
        prim->z[2] = 65535.0f;
        prim->x[3] = D_00596840[index][6];
        prim->y[3] = D_00596840[index][7];
        prim->z[3] = 65535.0f;
        prim->unkE = opacity;
        B3D_Link2DDrawPrim(ids[i] + 0x261);
        CPT_StartEffectModelAnime(ids[i], D_0063E280[ids[i]].model, &D_0063E280[ids[i]]);
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", CPT_CloseCockpitGamen);

/* from ovl/bmap/work/n095/CPT_OpenMonitor.c */
/* Opens monitor window `kind` for cockpit slot `id`: takes a free monitor camera and sets up its four frame parts. */
void CPT_OpenMonitor(s32 id, s32 kind, s32 instant)
{
    u8 partSide[4] = { 0, 1, 0, 1 };
    u8 partType[4] = { 3, 3, 2, 2 };
    CptWork *work;
    CptPart *part;
    s32 cam;
    s32 i;

    work = (CptWork *)D_0063E248->state;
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
        part->unk18 = D_005967E0[cam];
        part->unk0 = 1;
        part->unk5 = instant;
        part->unk4 = partSide[i];
        part->unk1 = partType[i];
        part->unk16 = 0xFF;
        part->unk12 = id * 16 + 0x27A + i * 4;
        func_0055A4E0(part, kind);
    }
}

/* from ovl/bmap/work/n095/CPT_CloseMonitor.c */
/* Closes the monitor window of cockpit slot `id`: frees its camera at once, or starts closing its four frame parts. */
void CPT_CloseMonitor(s32 id, s32 instant)
{
    CptWork *work;
    CptCamera *camera;
    s32 i;

    work = (CptWork *)D_0063E248->state;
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
                camera = B3D_GetCamera(D_005967C0[i]);
                camera->flags &= ~1;
                break;
            }
        }
        work->slot[id].state = 3;
        func_005596B0(&work->slot[id].part[0], instant);
        func_005596B0(&work->slot[id].part[1], instant);
        func_005596B0(&work->slot[id].part[2], instant);
        func_005596B0(&work->slot[id].part[3], instant);
        if (instant == 0) {
            work->slot[id].unk6 = 0;
        }
    }
}

/* from ovl/bmap/work/n095/CPT_GetMonitorStat.c */
/* Returns nonzero while cockpit slot `id` owns a monitor camera and its monitor is not in state 2. */
s32 CPT_GetMonitorStat(s32 id)
{
    CptWork *work;
    s32 i;

    work = (CptWork *)D_0063E248->state;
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

/* from ovl/bmap/work/n095/CPT_DelTask.c */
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
        B3D_DelCamera(D_005967C0[i]);
        if (D_005967E0[i] != -1) {
            B3D_DelCamera(D_005967E0[i]);
        }
    }
    SYS_DelTask(D_0063E248);
}

/* from ovl/bmap/work/n095/CPT_StartShindoCockpit.c */
/* Starts the shaking ("shindo") of the cockpit model in slot `id` with strength `power`. */
void CPT_StartShindoCockpit(s32 id, u8 power)
{
    CptWork *work;

    work = (CptWork *)D_0063E248->state;
    work->slot[id].unk5 = 1;
    work->slot[id].unk4 = 1;
    work->slot[id].unk8 = 0;
    work->slot[id].unk3 = power;
}

/* from ovl/bmap/work/n095/CPT_EndShindoCockpit.c */
/* Stops the shaking of the cockpit model in slot `id` and puts its two models back at the origin. */
void CPT_EndShindoCockpit(s32 id)
{
    CptWork *work;

    work = (CptWork *)D_0063E248->state;
    work->slot[id].unk5 = 0;
    FMAP_setLocateModelXYZ(work->slot[id].model, 0.0f, 0.0f, 0.0f);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, 0.0f, 0.0f, 0.0f);
}

/* from ovl/bmap/work/n096/func_00557670.c */
/* Cockpit task: runs each camera's model shake and opens/holds/closes its monitor window (sub raster, frame quad and border lines). */
void func_00557670(Task *task)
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
                func_00557DE0(id);
                break;
            case 1:
                func_00558000(id);
                break;
            case 2:
                func_00558110(id);
                break;
            case 3:
                func_005585B0(id);
                break;
            case 4:
                func_00558868(id);
                break;
            }
        }
        if (work->slot[id].cameraKind < 0xD || work->slot[id].cameraKind >= 0x16) {
            continue;
        }
        func_005596D8(&work->slot[id].part[0]);
        func_005596D8(&work->slot[id].part[1]);
        func_005596D8(&work->slot[id].part[2]);
        func_005596D8(&work->slot[id].part[3]);
        kind = work->slot[id].cameraKind - 0xD;
        switch (work->slot[id].state) {
        case 0:
            B3D_MakeSubRaster(D_00596790[kind] + 2, D_005967A8[kind] + 2, 0xAB, 0x91, id * 2 + 0x40);
            B3D_MakeSubRaster(D_00596790[kind], D_005967A8[kind], 0xAF, 0x95, id * 2 + 0x41);
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(id + 0x261);
            quad->unk8 = 0x4904;
            quad->unkC = D_005967C0[i];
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
                line->unkC = D_005967E0[i];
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
            CPT_StartEffectModelAnime(id, D_0063E280[id].model, &D_0063E280[id]);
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
            func_00558F48(id + 0x261, work->slot[id].unk6, kind);
            camera = B3D_GetCamera(D_005967C0[i]);
            func_00558DB0(D_005967C0[i], work->slot[id].model, work->slot[id].camParam0, work->slot[id].camParam1);
            camera->raster = id + 8;
            camera->rasterId = id * 2 + 0x40;
            camera->flags = (camera->flags & ~4) | 3;
            camera->viewX = camera->viewX * 76608.0f / 74240.0f;
            camera = B3D_GetCamera(D_005967E0[i]);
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
            func_00558F48(id + 0x261, work->slot[id].unk6, kind);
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
                camera = B3D_GetCamera(D_005967E0[i]);
                camera->flags &= ~1;
                work->slot[id].state = 0;
                work->cameraOwner[i] = 0xFF;
            }
            break;
        }
    }
}

/* from ovl/bmap/work/n096/func_00557DE0.c */
/* Random cockpit shake of model slot `id`: moves both models to a random offset, flipping the vertical sign each frame. */
void func_00557DE0(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    halfX = D_00596C14 / 200000.0f;
    halfZ = D_00596C1C / 200000.0f;
    work = (CptWork *)D_0063E248->state;
    x = (RND_Godo0() % D_00596C14) / 100000.0f - halfX;
    y = (RND_Godo0() % D_00596C18) / 100000.0f * work->slot[id].unk4;
    z = (RND_Godo0() % D_00596C1C) / 100000.0f - halfZ;
    FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
    work->slot[id].unk4 *= -1;
}

/* from ovl/bmap/work/n096/func_00558000.c */
/* Vertical cockpit shake of model slot `id`: a decaying up/down bounce that restarts every D_00596C24 frames. */
void func_00558000(s32 id)
{
    CptWork *work;
    f32 y;

    work = (CptWork *)D_0063E248->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk1C = D_00596C20;
        SNDDRV_StartSound(0x10C);
    }
    y = work->slot[id].unk1C * work->slot[id].unk4;
    work->slot[id].unk1C = work->slot[id].unk1C / D_00596C28;
    FMAP_setLocateModelXYZ(work->slot[id].model, 0.0f, y, 0.0f);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, 0.0f, y, 0.0f);
    if (++work->slot[id].unk8 == D_00596C24) {
        work->slot[id].unk8 = 0;
    }
    work->slot[id].unk4 *= -1;
}

/* from ovl/bmap/work/n097/func_00558110.c */
/* Shakes cockpit model slot `id`: a strong random shake while its counter is positive, a weaker one while it counts back up. */
void func_00558110(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_0063E248->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk8 = -12;
        D_00596C38 = 5000;
        D_00596C3C = 10000;
        D_00596C40 = 5000;
    }
    if (work->slot[id].unk8 > 0) {
        halfX = D_00596C2C / 200000.0f;
        halfZ = D_00596C34 / 200000.0f;
        x = (RND_Godo0() % D_00596C2C) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00596C30) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00596C34) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (--work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = 0xFFFE - (RND_Godo0() & 7);
            D_00596C38 = 2500;
            D_00596C3C = 5000;
            D_00596C40 = 2500;
        }
    } else {
        halfX = D_00596C38 / 200000.0f;
        halfZ = D_00596C40 / 200000.0f;
        x = (RND_Godo0() % D_00596C38) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00596C3C) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00596C40) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (++work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
        }
    }
}

/* from ovl/bmap/work/n097/func_005585B0.c */
/* Shakes cockpit model slot `id` with a random offset whose range grows by 20% per frame for the first 16 frames. */
void func_005585B0(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_0063E248->state;
    if (work->slot[id].unk8 == 0) {
        D_00596C44 = 100;
        D_00596C48 = 500;
        D_00596C4C = 100;
    }
    halfX = D_00596C44 / 200000.0f;
    halfZ = D_00596C4C / 200000.0f;
    x = (RND_Godo0() % D_00596C44) / 100000.0f - halfX;
    y = (RND_Godo0() % D_00596C48) / 100000.0f * work->slot[id].unk4;
    z = (RND_Godo0() % D_00596C4C) / 100000.0f - halfZ;
    FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
    work->slot[id].unk4 *= -1;
    if (work->slot[id].unk8 < 16) {
        D_00596C44 = D_00596C44 * 1.2f;
        D_00596C48 = D_00596C48 * 1.2f;
        D_00596C4C = D_00596C4C * 1.2f;
        work->slot[id].unk8++;
    }
}

/* from ovl/bmap/work/n098/func_00558868.c */
/* Shakes cockpit model slot `id`: a random shake with one amplitude while its counter is positive, another while it counts back up. */
void func_00558868(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_0063E248->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
    }
    if (work->slot[id].unk8 > 0) {
        halfX = D_00596C50 / 200000.0f;
        halfZ = D_00596C58 / 200000.0f;
        x = (RND_Godo0() % D_00596C50) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00596C54) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00596C58) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (--work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = 0xFFFE - (RND_Godo0() & 7);
        }
    } else {
        halfX = D_00596C5C / 200000.0f;
        halfZ = D_00596C64 / 200000.0f;
        x = (RND_Godo0() % D_00596C5C) / 100000.0f - halfX;
        y = (RND_Godo0() % D_00596C60) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_00596C64) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (++work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
        }
    }
}

/* from ovl/bmap/work/n098/CPT_StartEffectModelAnime.c */
/* Starts effect animation slot `anime` on model `model`: installs the effect pre-render callback and remembers the model and its effect work. */
void CPT_StartEffectModelAnime(s32 anime, s32 model, EvtSceneCockpit *work)
{
    if (model != -1) {
        ((B3dModelParam *)B3D_GetModel(model))->preRender = func_00559228;
        D_0063E250[anime].unk0 = model;
        D_0063E250[anime].unk4 = (s32)work;
    }
}

/* from ovl/bmap/work/n098/CPT_StopEffectModelAnime.c */
/* Stops effect animation slot `anime`: removes the model's pre-render callback and clears the slot. */
void CPT_StopEffectModelAnime(s32 anime)
{
    if (D_0063E250[anime].unk0 != -1) {
        ((B3dModelParam *)B3D_GetModel(D_0063E250[anime].unk0))->preRender = 0;
        D_0063E250[anime].unk0 = -1;
        D_0063E250[anime].unk4 = 0;
    }
}

/* from ovl/bmap/work/n098/func_00558DB0.c */
/* Places cockpit camera `camera` at preset `preset` (height adjusted by the body type of model `id`) and sets its view window for distance `dist`. */
void func_00558DB0(s32 camera, s32 id, s32 preset, s32 dist)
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
    def = &D_00596370[preset];
    B3D_QuatConvertToMatrix(cam->matrix, def->quat[0], def->quat[1], def->quat[2], def->quat[3]);
    pos = &cam->matrix->pos;
    pos->x = def->pos.x;
    pos->y = def->pos.y + ofsY;
    pos->z = def->pos.z + 0.08f;
    view = tan(39.598f * 3.1415927f / 180.0f * 0.5f) * 100.0 / dist;
    cam->unk3C = view;
    cam->unk40 = view * 3.0f * 0.25f;
}

/* from ovl/bmap/work/n098/func_00558F48.c */
/* Sets 2D prim `id` to a 171x145 greenish quad whose alpha fades with `level`. */
void func_00558F48(s32 id, s32 level, s32 kind)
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

/* from ovl/bmap/work/n098/CPT_EffectInit.c */
/* Sets up the effect points of cockpit type `cockpit` for model `model`: node, kind and parameters from the type's table, start position from the node's matrix. */
void CPT_EffectInit(s32 model, s32 cockpit, EvtSceneCockpit *work)
{
    B3dAlignedMatrix mtx;
    B3dV3d *axis;
    s32 i;

    for (i = 0; i < D_00596BE0[cockpit]; i++) {
        switch (cockpit) {
        case 0:
        case 2:
            work->point[i].node = D_00596A50[i].node;
            work->point[i].kind = D_00596A50[i].kind;
            work->point[i].unk10 = D_00596A50[i].unk4;
            work->point[i].unk14 = D_00596A50[i].unk8;
            break;
        case 1:
        case 3:
            work->point[i].node = D_00596B40[i].node;
            work->point[i].kind = D_00596B40[i].kind;
            work->point[i].unk10 = D_00596B40[i].unk4;
            work->point[i].unk14 = D_00596B40[i].unk8;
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00559228);

/* from ovl/bmap/work/n099/func_005596B0.c */
/* Starts closing a monitor frame part: state 4 (shrink first) when `animate` is nonzero, otherwise state 5 (remove its prims now). */
void func_005596B0(CptPart *part, s32 animate)
{
    part->unk5 = animate;
    if (part->unk5 != 0) {
        part->unk0 = 4;
    } else {
        part->unk0 = 5;
    }
}

/* from ovl/bmap/work/n099/func_005596D8.c */
/* Runs one monitor frame part: 1 = create its four 2D prims and pick the start corner, 2/3 = move in, 4 = shrink, 5 = remove the prims. */
void func_005596D8(CptPart *part)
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
            if (((CptWork *)D_0063E248->state)->cameraOwner[i] == 0xFF) {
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
        func_00559B08(part);
        func_00559C58(part);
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
        func_00559B08(part);
        func_00559C58(part);
        break;
    case 4:
        func_00559B08(part);
        func_00559C58(part);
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

/* from ovl/bmap/work/n099/func_00559B08.c */
/* Moves a monitor frame part along its rectangle (x unkA..unkE, y unkC..unk10) by unk2 per frame, turning the corner when it overshoots; counts up to two turns in unk3. */
void func_00559B08(CptPart *part)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00559C58);

/* from ovl/bmap/work/n100/func_0055A4E0.c */
/* Sets a monitor frame part's rectangle from the position table of monitor `kind` (size 0xAE x 0x94). */
void func_0055A4E0(CptPart *part, s32 kind)
{
    part->unkA = D_00596790[kind];
    part->unkC = D_005967A8[kind];
    part->unkE = part->unkA + 0xAE;
    part->unk10 = part->unkC + 0x94;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055A520);

/* from ovl/bmap/work/n100/CPT_PauseOnEffectModelAnime.c */
/* Freezes the animations of the cockpit effect models (ids 0x469-0x473, 0x491-0x49A). */
void CPT_PauseOnEffectModelAnime(void)
{
    func_0055A520(0x469, 0.0f);
    func_0055A520(0x46A, 0.0f);
    func_0055A520(0x46B, 0.0f);
    func_0055A520(0x46C, 0.0f);
    func_0055A520(0x46D, 0.0f);
    func_0055A520(0x46E, 0.0f);
    func_0055A520(0x46F, 0.0f);
    func_0055A520(0x470, 0.0f);
    func_0055A520(0x471, 0.0f);
    func_0055A520(0x472, 0.0f);
    func_0055A520(0x473, 0.0f);
    func_0055A520(0x491, 0.0f);
    func_0055A520(0x492, 0.0f);
    func_0055A520(0x493, 0.0f);
    func_0055A520(0x494, 0.0f);
    func_0055A520(0x495, 0.0f);
    func_0055A520(0x496, 0.0f);
    func_0055A520(0x497, 0.0f);
    func_0055A520(0x498, 0.0f);
    func_0055A520(0x499, 0.0f);
    func_0055A520(0x49A, 0.0f);
    D_00596BF0 = 1;
}

/* from ovl/bmap/work/n100/CPT_PauseOffEffectModelAnime.c */
/* Resumes the animations of the cockpit effect models (ids 0x469-0x473, 0x491-0x49A) at normal speed. */
void CPT_PauseOffEffectModelAnime(void)
{
    func_0055A520(0x469, 1.0f);
    func_0055A520(0x46A, 1.0f);
    func_0055A520(0x46B, 1.0f);
    func_0055A520(0x46C, 1.0f);
    func_0055A520(0x46D, 1.0f);
    func_0055A520(0x46E, 1.0f);
    func_0055A520(0x46F, 1.0f);
    func_0055A520(0x470, 1.0f);
    func_0055A520(0x471, 1.0f);
    func_0055A520(0x472, 1.0f);
    func_0055A520(0x473, 1.0f);
    func_0055A520(0x491, 1.0f);
    func_0055A520(0x492, 1.0f);
    func_0055A520(0x493, 1.0f);
    func_0055A520(0x494, 1.0f);
    func_0055A520(0x495, 1.0f);
    func_0055A520(0x496, 1.0f);
    func_0055A520(0x497, 1.0f);
    func_0055A520(0x498, 1.0f);
    func_0055A520(0x499, 1.0f);
    func_0055A520(0x49A, 1.0f);
    D_00596BF0 = 0;
}

/* from ovl/bmap/work/n101/ENCRADAR_RegistData.c */
/* Starts the task that loads the encounter radar textures. */
s32 ENCRADAR_RegistData(void)
{
    if (D_00596C7C != 0) {
        PS2_SysError2("ENCRADAR_RegistData::error\n");
    } else {
        D_00596C74 = SYS_RgstTask(func_0055AB70, 0x40, 10);
        *D_00596C74->state = 0;
    }
    return 0;
}

/* from ovl/bmap/work/port/ENCRADAR_RegistCheck.c */
/* Returns nonzero while the config window is open. */
s32 ENCRADAR_RegistCheck(void)
{
    return D_00596C7C;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ENCRADAR_Open);

/* from ovl/bmap/work/n101/ENCRADAR_Close.c */
/* Stops the encounter radar task and unlinks its four 2D prims. */
s32 ENCRADAR_Close(void)
{
    s32 i;

    if (D_00596C70 != NULL) {
        SYS_DelTask(D_00596C70);
        D_00596C70 = NULL;
        for (i = 0; i < 4; i++) {
            B3D_UnLink2DDrawPrim(i + 0x6BA);
        }
    } else {
        PS2_SysError2("ENCRADAR_Close::error\n");
    }
    return 0;
}

/* from ovl/bmap/work/n101/ENCRADAR_DelData.c */
/* Frees the four encounter radar textures. */
s32 ENCRADAR_DelData(void)
{
    s32 i;

    if (D_00596C7C != 0) {
        D_00596C7C = 0;
        for (i = 0; i < 4; i++) {
            B3D_DelTexture(i + 0xB0);
        }
    } else {
        PS2_SysError2("ENCRADAR_DelData::error\n");
    }
    return 0;
}

/* from ovl/bmap/work/n101/func_0055AB70.c */
/* Load task: reads the radar texture file and registers its four images. */
void func_0055AB70(Task *task)
{
    s32 handle;
    u8 *file;
    s32 *ofs;
    s32 i;

    if (*D_00596C74->state == 0) {
        D_0063EDF4 = _DISC_RegistReadFile(0x6497, 4, 0xFFFFFFFF);
        if (D_0063EDF4 >= 0) {
            *D_00596C74->state = 1;
        }
    } else if (DISC_ReadEndChk(D_0063EDF4) != 0) {
        handle = FIFO_GetHandle(DISC_GetFifoId(0x6497));
        file = FIFO_GetAddress(handle);
        ofs = (s32 *)(file + 0xC);
        D_00596C7C = 1;
        for (i = 0; i < 4; i++) {
            B3D_SetImageTexture((s32 *)(file + *ofs), 1, 1, -1, i + 0xB0);
            ofs++;
        }
        FIFO_OpenMemory(handle);
        SYS_DelTask(D_00596C74);
        D_00596C74 = NULL;
    }
}

/* from ovl/bmap/work/n101/func_0055AC80.c */
/* Radar task: animates the pulse and needle for the current encounter level. */
void func_0055AC80(Task *task)
{
    B3d2DDrawPrim *prim;
    f32 *rot;

    if (D_00596C7C != 0) {
        if (D_0063EDF0 >= D_005A0ED0[D_00596C78]) {
            D_0063EDF0 = D_005A0ED0[D_00596C78];
        }
        prim = B3D_Get2DDrawPrim(0x6BC);
        prim->color.r = D_005A0A80[D_00596C78].r;
        prim->color.g = D_005A0A80[D_00596C78].g;
        prim->color.b = D_005A0A80[D_00596C78].b;
        prim->unk38 = D_00596C80[D_00596C78][D_0063EDF0].scale;
        prim->color.a = D_00596C80[D_00596C78][D_0063EDF0].alpha;
        prim = B3D_Get2DDrawPrim(0x6BD);
        rot = (f32 *)&prim->unk3C;
        *rot = *rot + D_005A0EC0[D_00596C78];
        if (*rot >= 360.0f) {
            *rot = *rot - 360.0f;
        }
        D_0063EDF0++;
        if (D_0063EDF0 >= D_005A0ED0[D_00596C78]) {
            D_0063EDF0 = 0;
            D_00596C78 = 0;
            if (FMAP_EncountRitsu() > D_005A0EE0[0]) {
                D_00596C78++;
            }
            if (D_005A0EE0[1] <= FMAP_EncountRitsu()) {
                D_00596C78++;
            }
            if (D_005A0EE0[2] <= FMAP_EncountRitsu()) {
                D_00596C78++;
            }
        }
    } else {
        PS2_SysError2("ENCRADAR MainTask::error\n");
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EvList_Open);

/* from ovl/bmap/work/n101/EvList_Close.c */
/* Closes the event list: deletes its task and tells the window to close. */
s32 EvList_Close(void)
{
    if (D_00596C98 != 0) {
        SYS_DelTask(D_00596C90);
        ((BmapWinWork *)D_00596C94->state)->unk0 = 1;
        D_00596C98 = 0;
        D_00596C90 = NULL;
        D_00596C94 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/port/EvList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 EvList_GetStat(void)
{
    return D_00596C98;
}

/* from ovl/bmap/work/port/EvList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 EvList_GetPressButton(void)
{
    return D_0063EDFC;
}

/* from ovl/bmap/work/n102/EvList_GetFloorNo.c */
/* Returns the floor number of the event list entry under the cursor (0 when no list is open). */
s32 EvList_GetFloorNo(void)
{
    if (D_00596C90 != NULL) {
        return D_00596CB0[((EvListWork *)D_00596C90->state)->floorIdx[D_00596CA0 + D_0063EE00]];
    }
    return 0;
}

/* from ovl/bmap/work/n102/func_0055B258.c */
/* Event list task: moves the cursor/page with the pad, blinks the cursor, scrolls the bar and prints the floor names. */
void func_0055B258(Task *task)
{
    EvListWork *work = (EvListWork *)D_00596C90->state;
    BmapWinWork *win = (BmapWinWork *)D_00596C94->state;
    s32 step;
    s32 i;
    s32 floor;
    u16 trig;

    if (D_00596C98 == 3) {
        D_00596C98 = 1;
    } else if (D_00596C98 == 1) {
        trig = sys_padTrig[0];
        if (trig & 0x40) {
            if (work->enable[D_00596CA0 + D_0063EE00] == 1) {
                SNDDRV_StartSound(0xFD);
                D_00596C98 = 2;
                D_0063EDFC = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (trig & 0x20) {
            SNDDRV_StartSound(0xFE);
            D_00596C98 = 2;
            D_0063EDFC = 0;
        } else if (trig & 2) {
            step = D_0063EE08 - (D_00596CA0 + D_0063EE04);
            step = (step < D_0063EE04) ? step : D_0063EE04;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0 += step;
            } else if (D_0063EE00 != D_0063EE04 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00 = D_0063EE04 - 1;
            }
        } else if (trig & 1) {
            step = (D_00596CA0 < D_0063EE04) ? D_00596CA0 : D_0063EE04;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0 -= step;
            } else if (D_0063EE00 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00 = 0;
            }
        } else if (trig & 0x1000) {
            if (D_0063EE00 == 0 && D_00596CA0 == 0) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00 = D_0063EE04 - 1;
                if (D_0063EE08 >= D_0063EE04) {
                    D_00596CA0 = D_0063EE08 - D_0063EE04;
                }
            } else {
                goto cursor_up;
            }
        } else if (sys_padRepeat[0] & 0x1000) {
        cursor_up:
            if (D_0063EE00 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00--;
            } else if (D_00596CA0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0--;
            } else if (D_0063EE00 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00--;
            }
        } else if (trig & 0x4000) {
            if (D_0063EE00 + D_00596CA0 == D_0063EE08 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0 = 0;
                D_0063EE00 = 0;
            } else {
                goto cursor_down;
            }
        } else if (sys_padRepeat[0] & 0x4000) {
        cursor_down:
            if (D_0063EE00 < D_0063EE04 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00++;
            } else if (D_00596CA0 + D_0063EE00 < D_0063EE08 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00596CA0++;
            } else if (D_0063EE00 < D_0063EE04 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0063EE00++;
            }
        }
    }

    /* cursor blink */
    if (D_00596C98 == 2) {
        win->unk16 = 50;
    } else if (D_00596C9C != 0) {
        step = win->unk16;
        step += B3D_GetVSyncInterval();
        if (step <= 100) {
            win->unk16 = step;
        } else {
            win->unk16 = 100;
            D_00596C9C = 0;
        }
    } else {
        step = win->unk16;
        step -= B3D_GetVSyncInterval();
        if (step < 0) {
            win->unk16 = 0;
            D_00596C9C = 1;
        } else {
            win->unk16 = step;
        }
    }
    win->unk10 = D_0063EE00 * 28 + 8;

    /* scroll bar position */
    if (win->unk17 != 0) {
        win->unk1C = D_0063EDF8 * (f32)D_00596CA0;
        if ((f32)(win->unk22 - 8) < win->unk1C + win->unk18) {
            win->unk1C = (f32)(win->unk22 - 8) - win->unk18;
        }
    }

    if (win->unk3 != 0) {
        /* the original prototype takes the size as u16 (lhu, no sign extension) */
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetFont(0);
        FSF_FlagOn(0x8000);
        FSF_SetPriority((u16)D_00596CA8 + 4);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 255);
        for (i = 0; i < D_0063EE04; i++) {
            if (work->enable[i + D_00596CA0] == 1) {
                FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                FSF_SetFontColor(0xDC, 0xD6, 0x85, 0xFF);
            }
            floor = D_00596CB0[work->floorIdx[i + D_00596CA0]];
            if (floor < 0) {
                /* basement floors */
                if (floor >= -9) {
                    FSF_MoveFocus(1, 34.0f, i * 28 + 9);
                } else if (floor >= -99) {
                    FSF_MoveFocus(1, 25.0f, i * 28 + 9);
                } else {
                    FSF_MoveFocus(1, 17.0f, i * 28 + 9);
                }
                FSF_Print("B%dF", floor < 0 ? -floor : floor);
            } else if (floor == D_00596CB0[0]) {
                FSF_MoveFocus(1, 12.0f, i * 28 + 9);
                FSF_Print("Cancel");
            } else if (floor == D_00596CB0[17]) {
                FSF_MoveFocus(1, 54.0f, i * 28 + 9);
                FSF_Print("R");
            } else {
                FSF_MoveFocus(1, 44.0f, i * 28 + 9);
                FSF_Print("%dF", floor);
            }
        }
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVENT_funcM);

/* from ovl/bmap/work/n104/func_0055E880.c */
/* Event task: waits until map objects, ADX data and effect materials are loaded, then resets the pachi effect and ends. */
void func_0055E880(Task *task)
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

/* from ovl/bmap/work/n104/func_0055E918.c */
/* Event task: waits until the model stops moving, then ends. */
void func_0055E918(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_statMoveModel(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055E988.c */
void func_0055E988(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_statTurnModel(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055E9F8.c */
void func_0055E9F8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_statMotionModel(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055EA68.c */
void func_0055EA68(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_statNeckModel(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/n104/func_0055EAD8.c */
/* Event task: waits for the NPC to finish turning, shows its message, then lets it walk again and ends. */
void func_0055EAD8(Task *task)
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

/* from ovl/bmap/work/n104/func_0055EBC0.c */
/* Event task: shows a character message; when done, cancels the character's running motion tasks and ends. */
void func_0055EBC0(Task *task)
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

/* from ovl/bmap/work/n104/func_0055ECC8.c */
/* Event task: waits for the floor list to close, stores the chosen floor (0 if cancelled) in event variable 7, then ends. */
void func_0055ECC8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (EvList_GetStat() == 2) {
        EvtSetHensu(7, EvList_GetPressButton() == 1 ? EvList_GetFloorNo() : 0);
        EvList_Close();
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055ED70.c */
void func_0055ED70(Task *task)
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

/* from ovl/bmap/work/recovered/func_0055EDF0.c */
void func_0055EDF0(Task *task)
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

/* from ovl/bmap/work/n104/func_0055EE78.c */
/* Event task: waits until the sound has stopped, fires trigger 0 once, then ends. */
void func_0055EE78(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s32 stat;

    stat = SNDDRV_GetStat(work->unk8);
    if (stat == 4 || stat == 0) {
        if (D_0059714C == 0) {
            EVMF_SetTrigger(0, 1);
            D_0059714C = -1;
        }
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/n104/func_0055EF28.c */
/* Event task: waits until the ADX data has been read, then ends. */
void func_0055EF28(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (SNDDRV_ReadAdxDataEndChk() == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055EF98.c */
void func_0055EF98(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (CPT_GetMonitorStat(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/n104/func_0055F008.c */
/* Event task: opens a treasure box and gives its content (item, unit with its parts, or money), then shows the message. */
void func_0055F008(Task *task)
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
            func_694CE0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 1) {
            func_694CE0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 2) {
            func_694CE0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 3) {
            func_694CE0((u16)work->unk10, work->unk14);
        } else if (work->unkC == 4) {
            func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[0], 1);
            stock = func_694E28(-1, 9, GLB_DATA->unk1BAE8[work->unk10].unk3A[0]);
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[1] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[1], 1);
                func_694E28(stock, 4, GLB_DATA->unk1BAE8[work->unk10].unk3A[1]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[2] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[2], 1);
                func_694E28(stock, 5, GLB_DATA->unk1BAE8[work->unk10].unk3A[2]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[3] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[3], 1);
                func_694E28(stock, 6, GLB_DATA->unk1BAE8[work->unk10].unk3A[3]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[4] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[4], 1);
                func_694E28(stock, 7, GLB_DATA->unk1BAE8[work->unk10].unk3A[4]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[5] != 0xFFFF) {
                func_694CE0(GLB_DATA->unk1BAE8[work->unk10].unk3A[5], 1);
                func_694E28(stock, 8, GLB_DATA->unk1BAE8[work->unk10].unk3A[5]);
            }
            /* weapons of the unit (unk3A[6..9]) go to slots 0-3 */
            for (i = 0; i < 4; i++) {
                if (*(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100) != 0xFFFF) {
                    func_694CE0(*(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100), 1);
                    func_694E28(stock, i, *(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100));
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

/* from ovl/bmap/work/n105/func_0055F408.c */
/* Event task: waits until all effect materials are loaded, then ends. */
void func_0055F408(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_SozaiGetStat(-1) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/n105/func_0055F480.c */
/* Event task: waits until the effect in slot work->unk8 has finished, then deletes it, frees the slot and ends. */
void func_0055F480(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_EffectGetWork(D_00597138[work->unk8])->unk0 == 0xFF) {
        MEFFECT_EffectDel(D_00597138[work->unk8]);
        D_00597138[work->unk8] = -1;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/n105/func_0055F510.c */
/* Event task: waits until effect slot work->unk8 is free, then ends. */
void func_0055F510(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (D_00597138[work->unk8] == -1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/n105/func_0055F588.c */
/* Event task: waits until the event scene has ended, then starts the pachi effect and ends. */
void func_0055F588(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (EvtScene_EndChk() == 1) {
        EVPF_PachiStart();
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055F600.c */
void func_0055F600(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (ESEF_ScreenEffectQuery(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055F670.c */
void func_0055F670(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (CHARFACE_IsEndLoad() == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/n105/func_0055F6E0.c */
/* Event task: waits until the MS work->unk8 has finished its entrance, then ends. */
void func_0055F6E0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_IventStatToujyo((s16)work->unk8) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055F758.c */
void func_0055F758(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_IventStatRiriku((s16)work->unk8) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055F7D0.c */
void func_0055F7D0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_IventStatTyakuriku((s16)work->unk8) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055F848.c */
void func_0055F848(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_IventStatOriru((s16)work->unk8) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055F8C0.c */
void func_0055F8C0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_IventStatUtyuido((s16)work->unk8) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0055F938);

/* from ovl/bmap/work/n105/func_0055FF10.c */
/* Event task: waits until effect material 3 is loaded, then clears D_00597150 and ends. */
void func_0055FF10(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_SozaiGetStat(3) != 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
        D_00597150 = 0;
    }
}

/* from ovl/bmap/work/n105/func_0055FF88.c */
/* Event task: waits until the MS reload has finished, then ends. */
void func_0055FF88(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_chkMsReloadIsEnd() != 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/bmap/work/recovered/func_0055FFF0.c */
s32 func_0055FFF0(void)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (gEvtFuncInfo[i].state == 0) {
            return i;
        }
    }
    return 0;
}

/* from ovl/bmap/work/n106/func_00560028.c */
/* Debug print stub: takes printf-style arguments and does nothing (output compiled out). */
void func_00560028(const char *fmt, ...)
{
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_InitMsg);

/* from ovl/bmap/work/recovered/EVMF_InitNpcMsg.c */
s32 EVMF_InitNpcMsg(s32 msgNo)
{
    D_0059715A = msgNo;
    D_00597160[1] = -1;
    if (msgNo >= 0) {
        D_00597160[1] = _DISC_RegistReadFile(msgNo, 4, (u32)D_00642E48);
        if (D_00597160[1] < 0) {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_IsUseMsg);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_ResetMsg);

/* from ovl/bmap/work/recovered/EVMF_ExitMsg.c */
s32 EVMF_ExitMsg(void)
{
    MSF_RemoveForm(D_00649578);
    MSF_Exit();
    return 1;
}

/* from ovl/bmap/work/recovered/EVMF_GetMsgAddr.c */
void *EVMF_GetMsgAddr(void **sysMsg)
{
    if (sysMsg != NULL) {
        *sysMsg = func_00561C70((MrgArchive *)D_00597840, 0);
    }
    return func_00561C70((MrgArchive *)D_0063EE48, 0);
}

/* from ovl/bmap/work/recovered/EVMF_GetNpcInfo.c */
void *EVMF_GetNpcInfo(u32 *count)
{
    MrgArchive *archive = (MrgArchive *)D_0063EE48;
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
    return D_0063EE48 + start;
}

/* from ovl/bmap/work/recovered/EVMF_GetItemBoxInfo.c */
void *EVMF_GetItemBoxInfo(u32 *count)
{
    MrgArchive *archive = (MrgArchive *)D_0063EE48;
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
    return D_0063EE48 + start;
}

/* from ovl/bmap/work/recovered/EVMF_SetCharMsg.c */
s32 EVMF_SetCharMsg(s32 pakNo, s32 msgNo, s32 fadeIn, s32 autoWait)
{
    s16 state = D_0063EE38[D_0063EE2C];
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
            D_00597164 = -1;
            speed = 0.0f;
            fade = 0.05f;
            flagOn = 1;
        } else if (autoWait) {
            D_00597164 = autoWait;
            fade = 0.0f;
            speed = EVMA_msg_speed[*(u8 *)0x01FFF573];
            flagOn = 0;
            pos = -1;
        } else {
            fade = 0.0f;
            D_00597164 = 0;
            flagOn = 1;
            speed = fade;
            pos = 9;
        }
        waitKey = 0;
        if (autoWait) {
            waitKey = 1;
        }
        func_00560D98(flagOn, waitKey, 20, speed, fade);
        func_00560EE8(msgNo, pos, 0);
        MSF_MsgOn(D_0063EE2C, msgNo);
        D_0063EE3C = pakNo;
        if (pakNo >= 0 && autoWait) {
            table = NULL;
            pakData = NULL;
            func_00560FD0(msgNo, &table);
            if (table != NULL) {
                index = FSF_BSearchSJ_asm(msgNo, (u8 *)table + (table->count * table->keySize + 8), table->count);
                pakData = (u8 *)table + ((u16 *)table->data)[index];
            }
            D_0063EE40 = pakData;
            EVPF_PakStart(pakNo, pakData, -1);
            D_00597168 = 0;
            D_0059716A = 1;
            EVPF_PakPause(1);
        }
        D_0063EE38[D_0063EE2C]++;
        break;
    case 1:
        status = MSF_MsgGetStatus(D_0063EE2C);
        if (D_0063EE3C >= 0) {
            if (D_00597164 != 0 && D_0059716A != 0 && D_00597168 != 0) {
                EVPF_PakPause(0);
            }
            if (D_0063EE3C >= 0 && (u32)(status - 1) < 2) {
                if (status == 2 || (u32)(MSF_MsgGeBusy(D_0063EE2C) - 1) < 2) {
                    if (EVPF_PakQuery() == 1) {
                        EVPF_PakStop(0);
                        D_0063EE38[D_0063EE2C]++;
                    }
                }
                break;
            }
        }
        if (status == 0) {
            EVPF_PakStop(0);
            D_00597164 = -1;
            D_0063EE38[D_0063EE2C] = 0;
            return 0;
        }
        break;
    case 2:
        status = MSF_MsgGetStatus(D_0063EE2C);
        if ((u32)(status - 1) < 2) {
            if (status == state) {
                D_0063EE3C = -1;
                goto done;
            }
            if ((u32)(MSF_MsgGeBusy(D_0063EE2C) - 1) < 2) {
                break;
            }
        }
        EVPF_PakStart(D_0063EE3C, D_0063EE40, -1);
        D_0059716A = 1;
        D_00597168 = 0;
        EVPF_PakPause(0);
    done:
        D_0063EE38[D_0063EE2C]--;
        break;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/EVMF_SetMsg.c */
s32 EVMF_SetMsg(s32 msgNo)
{
    switch (D_0063EE38[D_0063EE2C]) {
    case 0:
        D_00597164 = -1;
        func_00560D98(0, 1, 20, EVMA_msg_speed[*(u8 *)0x01FFF573], 0.0f);
        func_00560EE8(msgNo, -1, 1);
        MSF_MsgOn(D_0063EE2C, msgNo);
        D_0063EE38[D_0063EE2C]++;
        break;
    case 1:
        if (MSF_MsgGetStatus(D_0063EE2C) == 0) {
            D_00597164 = -1;
            D_0063EE38[D_0063EE2C] = 0;
            return 0;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/EVMF_DelMsg.c */
void EVMF_DelMsg(s32 animate)
{
    MSF_MsgSetFlag(D_0063EE2C, 0x10000, animate == 0);
    if (animate) {
        MSF_MsgReqOff(D_0063EE2C);
    }
    D_0063EE38[D_0063EE2C] = 0;
}

/* from ovl/bmap/work/recovered/EVMF_SetInsVal.c */
s32 EVMF_SetInsVal(s32 value, u32 index)
{
    if (index >= 8) return 0;
    D_00649248[index] = value;
    return 1;
}

/* from ovl/bmap/work/recovered/EVMF_GetInsVal.c */
s32 EVMF_GetInsVal(u32 idx)
{
    if (idx >= 8) {
        return -1;
    }
    return D_00649248[idx];
}

/* from ovl/bmap/work/recovered/EVMF_SetPriority.c */
void EVMF_SetPriority(s32 priority)
{
    MSF_MsgSetPriority(D_0063EE2C, priority);
}

/* from ovl/bmap/work/recovered/EVMF_SetPageCursor.c */
void EVMF_SetPageCursor(s32 on)
{
    MSF_MsgSetFlag(D_0063EE2C, 0x600000, on);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetCamera);

/* from ovl/bmap/work/recovered/EVMF_GetCamera.c */
s32 EVMF_GetCamera(void)
{
    return MSF_MsgGetCamera(D_0063EE2C);
}

/* from ovl/bmap/work/recovered/EVMF_SetTrigger.c */
void EVMF_SetTrigger(s32 useTrigger, s32 waitKey)
{
    if (waitKey) {
        MSF_MsgSetFlag(D_0063EE2C, 0x800, 0);
        D_00598460[1] = 0xFFFFFFFF;
    } else {
        D_00598460[1] = 0;
    }
    MSF_MsgSetFlag(D_0063EE2C, 0x20000000, useTrigger ? waitKey : 1);
    MSF_MsgTriggerAssign(D_0063EE2C, D_00598460);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_SetWndPos);

/* from ovl/bmap/work/port/EVMF_SetInsWord.c */
s32 EVMF_SetInsWord(s32 value, u32 index)
{
    return EVMF_SetInsVal(value, index);
}

/* from ovl/bmap/work/recovered/func_00560D98.c */
void func_00560D98(s32 flagOn, s32 waitKey, s32 offset, f32 speed, f32 fade)
{
    s32 autoOn = 0;

    MSF_MsgSetSpeed(D_0063EE2C, speed);
    MSF_MsgSetFade(D_0063EE2C, 1, fade);
    MSF_MsgSetFade(D_0063EE2C, 0, fade);
    MSF_MsgSetFlag(D_0063EE2C, 0xC0100C00, flagOn);
    if (MSF_MsgGetTrigger(D_0063EE2C, 1) == 0) {
        MSF_MsgSetFlag(D_0063EE2C, 0x800, 1);
    }
    MSF_MsgSetFlag(D_0063EE2C, 0x20000000, waitKey);
    MSF_MsgSetFlag(D_0063EE2C, 0x2000, waitKey == 0);
    if (fade != 0.0f) {
        MSF_MsgSetFlag(D_0063EE2C, 0x20000000, 0);
        autoOn = 1;
    }
    MSF_MsgTriggerAutoOn(D_0063EE2C, 3, autoOn);
    MSF_MsgSetOffset(D_0063EE2C, -1, -1, -1, offset);
    MSF_MsgSetSpaceSize(D_0063EE2C, 6, 12);
    MSF_MsgSetFlag(D_0063EE2C, 0x10000, 0);
}

/* from ovl/bmap/work/recovered/func_00560EE8.c */
void func_00560EE8(s32 code, s32 pos, s32 alt)
{
    MrgArchive *file = func_00560FD0(code, NULL);
    EvmfMsgTable *table;
    u8 *posTable;
    s32 index;

    if (file != NULL) {
        table = func_00561C70(file, 0);
        posTable = func_00561C70(file, 1);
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
        MSF_MsgSetRegionFlag(D_0063EE2C, D_00597818[pos]);
    }
}

/* from ovl/bmap/work/recovered/func_00560FD0.c */
MrgArchive *func_00560FD0(s32 code, EvmfMsgTable **outTable)
{
    u32 i;

    for (i = 0; i < 3; i++) {
        MrgArchive *file = D_00598488[i];
        EvmfMsgTable *table = func_00561C70(file, 0);

        if (table != NULL && FSF_BSearchSJ_asm(code, (u8 *)table + (table->count * table->keySize + 8), table->count) >= 0) {
            if (outTable != NULL) {
                *outTable = table;
            }
            return file;
        }
    }
    return 0;
}

/* from ovl/bmap/work/recovered/func_00561090.c */
s32 func_00561090(s32 arg0, s32 arg1, u32 kind, s32 idx, void **out)
{
    switch (kind) {
    case 0:
        *out = &GLB_DATA->unk1880[0];
        return 0;
    case 1:
    case 8:
    case 32:
        *out = &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[D_00649248[idx]]].unk0];
        return 0;
    case 2:
    case 5:
    case 6:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
        *out = &GLB_DATA->unk1880[D_00649248[idx]];
        return 0;
    case 12:
    case 13:
    case 14:
    case 15:
    case 25:
    case 38:
        *out = &GLB_DATA->unk22FC[D_00649248[idx]];
        return 0;
    case 26:
    case 33:
        *out = &GLB_DATA->unk116D8[D_00649248[idx]];
        return 0;
    case 34:
        *out = &GLB_DATA->unk12024[D_00649248[idx]];
        return 0;
    case 16:
        *out = &GLB_DATA->unk1BAE8[D_00649248[idx]];
        return 0;
    case 17:
    case 18:
        *out = &D_00649248[idx];
        return 1;
    default:
        return -1;
    }
}

/* from ovl/bmap/work/recovered/func_00561228.c */
void func_00561228(s32 arg0, s32 arg1, s32 value)
{
    EvtSetHensu(7, value);
}

/* from ovl/bmap/work/recovered/func_00561248.c */
void func_00561248(s32 arg0, s32 arg1, s32 pause)
{
    if (pause) {
        EVPF_PakPause(0);
        D_0059716A = 1;
    } else {
        EVPF_PakPause(1);
        D_0059716A = 0;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVMF_MsgAnimCallBack);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005616F0);

/* from ovl/bmap/work/recovered/func_00561A08.c */
void func_00561A08(MsfMsgContext *ctx, s32 centerX, s32 setY)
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

/* from ovl/bmap/work/recovered/EVMF_MsgAnimCallBack_Pgcur.c */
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

/* from ovl/bmap/work/recovered/EVMF_MsgAnimCallBack_Edcur.c */
s32 EVMF_MsgAnimCallBack_Edcur(s32 msg, s32 mode)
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
    pg = (MsfPgcurAnim *)((u8 *)ctx + 0x258);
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

/* from ovl/bmap/work/recovered/func_00561C70.c */
void *func_00561C70(MrgArchive *archive, s32 index)
{
    if (archive->magic != 0x47524D) {
        return 0;
    }
    if (index < 0 || (u32)index >= archive->count) {
        return 0;
    }
    return (u8 *)archive + archive->offsets[index];
}

/* from ovl/bmap/work/n106/LFaceAnimInit.c */
/* Clears all 32 lip/face animation buffers: no model, idle, every joint's flags off. */
s32 LFaceAnimInit(void)
{
    u32 i;
    u32 j;

    for (i = 0; i < 32; i++) {
        D_00649658[i].handle = -1;
        D_00649658[i].state = 0;
        for (j = 0; j < 21; j++) {
            D_00649658[i].joint[j].flags = 0;
        }
    }
    return 1;
}

/* from ovl/bmap/work/n106/LFaceAnimGetBuf.c */
/* Returns face animation buffer number no. */
LFaceAnimBuf *LFaceAnimGetBuf(s32 no)
{
    return &D_00649658[no];
}

/* from ovl/bmap/work/n106/LFaceAnimSetDefaultBuf.c */
/* Resets face animation buffer no to the rest pose: identity rotations, zero offsets, default joint flags. */
void LFaceAnimSetDefaultBuf(s32 no)
{
    LFaceAnimBuf *buf = &D_00649658[no];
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

/* from ovl/bmap/work/n106/LFaceAnimCallbackFunc.c */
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
        if (D_00649658[i].handle == handle) {
            buf = &D_00649658[i];
            break;
        }
    }
    if (buf->state < 0) {
        for (i = 0; i < 21; i++) {
            joint = &buf->joint[i];
            frame = B3D_ModelGetFrame(handle, D_005A2358[i]);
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
            *func_00562BD0(model->hierarchy[0], node->nodeID) = ((LFaceRwFrame *)frame)->ltm;
        }
    }
    model->unk54 = 0;
}

/* from ovl/bmap/work/n106/HFaceAnimInit.c */
/* Clears all 32 face (expression) animation buffers. */
s32 HFaceAnimInit(void)
{
    u32 i;

    for (i = 0; i < 32; i++) {
        D_006549D8[i].anim = NULL;
        D_006549D8[i].handle = -1;
        D_006549D8[i].flags = 0;
    }
    return 1;
}

/* from ovl/bmap/work/n106/HFaceAnimGetBuf.c */
/* Returns face (expression) animation buffer number no. */
HFaceAnimBuf *HFaceAnimGetBuf(s32 no)
{
    return &D_006549D8[no];
}

/* from ovl/bmap/work/n106/HFaceAnimGetAnimDuration.c */
/* Returns the length of a face animation in seconds: its frame count (s16 at +0xE) / 512. */
f32 HFaceAnimGetAnimDuration(u8 *anim)
{
    return *(s16 *)(anim + 0xE) * (1.0f / 512.0f);
}

/* from ovl/bmap/work/n107/HFaceAnimGetPakDuration.c */
/* Returns the length in seconds of a packed (mouth shape) face animation: last frame number over the frame rate. */
f32 HFaceAnimGetPakDuration(HFacePakAnim *anim)
{
    return (f32)(anim->numFrames - 1) / anim->fps;
}

/* from ovl/bmap/work/n107/HFaceAnimRegistTask.c */
/* Starts the task that plays the high-detail face animations. */
s32 HFaceAnimRegistTask(void)
{
    D_005984A8 = SYS_RgstTask(func_00562350, 0, 5);
    return 1;
}

/* from ovl/bmap/work/n107/HFaceAnimDelTask.c */
/* Stops the high-detail face animation task. */
s32 HFaceAnimDelTask(void)
{
    SYS_DelTask(D_005984A8);
    D_005984A8 = NULL;
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00562350);

/* from ovl/bmap/work/n107/func_00562BD0.c */
/* Returns the matrix of the hierarchy node with the given node ID (pMatrixArray sits at +8). */
B3dAlignedMatrix *func_00562BD0(B3dHAnimHierarchy *hierarchy, s32 nodeID)
{
    s32 index = RpHAnimIDGetIndex(hierarchy, nodeID);

    return *(B3dAlignedMatrix **)hierarchy->pad8 + index;
}

/* from ovl/bmap/work/recovered/Kakunin2_Open.c */
/* Opens the two-choice confirmation window of the given type at (x, y). */
s32 Kakunin2_Open(s32 type, s16 x, s16 y, s32 msg)
{
    Kakunin2Work *work;
    Kakunin2WinParam *param;

    D_005984B0 = SYS_RgstTask(func_00562E68, sizeof(Kakunin2Work), (u16)D_005984BC);
    work = (Kakunin2Work *)D_005984B0->state;
    work->type = type;
    work->cursor = 0;
    work->stat = 3;
    work->win = func_6A3E28(D_005984BC - 1);
    param = (Kakunin2WinParam *)work->win->state;
    param->unk0 = 0;
    param->unk1 = 100;
    param->unk2 = 100;
    param->unk3 = 1;
    param->x = x;
    param->y = y;
    param->unk8 = D_005984D0[type].unk0;
    param->unkA = D_005984D0[type].unk2;
    param->unk32 = 0;
    param->unk33 = 1;
    param->unk17 = 0;
    param->unkC = 1;
    param->unkE = D_005984F0[type].unk0;
    param->unk10 = D_005984F0[work->type].unk2;
    param->unk12 = D_005984D8[type].unk0;
    param->unk14 = D_005984D8[type].unk2;
    param->unk16 = 100;
    param->unk24 = D_005984B8;
    param->unk28 = 1;
    param->unk2C = msg;
    param->unk30 = D_005984B4;
    return 0;
}

/* from ovl/bmap/work/n107/Kakunin2_GetStat.c */
/* Returns the state of the confirmation window (0 when it is not open). */
s32 Kakunin2_GetStat(void)
{
    if (D_005984B0 != NULL) {
        return ((Kakunin2Work *)D_005984B0->state)->stat;
    }
    return 0;
}

/* from ovl/bmap/work/n107/Kakunin2_GetPressButton.c */
/* Returns the button that closed the confirmation window (-1 when it is not open). */
s32 Kakunin2_GetPressButton(void)
{
    if (D_005984B0 != NULL) {
        return ((Kakunin2Work *)D_005984B0->state)->button;
    }
    return -1;
}

/* from ovl/bmap/work/recovered/Kakunin2_GetCursorPos.c */
s32 Kakunin2_GetCursorPos(void)
{
    if (D_005984B0 != NULL) {
        return ((s32 *)D_005984B0->state)[2];
    }
    return -1;
}

/* from ovl/bmap/work/n108/Kakunin2_Close.c */
/* Closes the two-choice confirmation window: flags its window for closing and deletes the task. */
s32 Kakunin2_Close(void)
{
    Kakunin2Work *work;

    if (D_005984B0 != NULL) {
        work = (Kakunin2Work *)D_005984B0->state;
        *work->win->state = 1;
        work->stat = 0;
        SYS_DelTask(D_005984B0);
        D_005984B0 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n108/Kakunin2_Suspend.c */
/* Suspends (on != 0) or resumes the open confirmation window. */
s32 Kakunin2_Suspend(s32 on)
{
    Kakunin2Work *work;

    if (D_005984B0 != NULL) {
        work = (Kakunin2Work *)D_005984B0->state;
        if (work->stat != 0) {
            if (on) {
                work->stat = 2;
            } else {
                work->stat = 1;
            }
            return 0;
        }
    }
    return -1;
}

/* from ovl/bmap/work/n108/func_00562E68.c */
/* Task of the two-choice confirmation window: pad input, cursor blink and the two choice labels. */
void func_00562E68(Task *task)
{
    Kakunin2Work *work;
    Kakunin2WinParam *param;
    s32 blink;
    s32 i;
    s32 choice;

    work = (Kakunin2Work *)task->state;
    param = (Kakunin2WinParam *)work->win->state;
    if (work->stat == 3) {
        work->stat = 1;
    } else if (work->stat == 1) {
        if (sys_padTrig[0] & 0x5000) {
            SNDDRV_StartSound(0xFC);
            work->cursor = (work->cursor + 1) % 2;
        } else if (sys_padTrig[0] & 0x40) {
            if (work->type == 0) {
                SNDDRV_StartSound(0xFD);
            } else if (work->cursor == 0) {
                SNDDRV_StartSound(0x100);
            } else {
                SNDDRV_StartSound(0xFD);
            }
            work->stat = 2;
            work->button = 1;
        } else if (sys_padTrig[0] & 0x20) {
            SNDDRV_StartSound(0xFE);
            work->button = 0;
            work->stat = 2;
        }
    }
    if (work->stat == 2) {
        param->unk16 = 50;
    } else if (work->unk14 != 0) {
        blink = param->unk16;
        blink += B3D_GetVSyncInterval();
        if (blink < 101) {
            param->unk16 = blink;
        } else {
            param->unk16 = 100;
            work->unk14 = 0;
        }
    } else {
        blink = param->unk16;
        blink -= B3D_GetVSyncInterval();
        if (blink < 0) {
            param->unk16 = 0;
            work->unk14 = 1;
        } else {
            param->unk16 = blink;
        }
    }
    /* entries 1 and 2 of the type's triple belong to the two cursor positions */
    choice = work->cursor + 1;
    param->unk10 = *(u16 *)((u8 *)D_005984F0 + choice * 2 + work->type * 6);
    if (param->unk3 != 0) {
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(param->x, param->y, param->unk8, param->unkA, 0);
        FSF_SetCanning(-1);
        FSF_SetFont(0);
        FSF_SetPriority((u16)D_005984B8 + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(param->unk1 * 0xFF / 100, param->unk1 * 0xFF / 100, param->unk1 * 0xFF / 100, 0xFF);
        for (i = 0; i < 2; i++) {
            FSF_MoveFocus(1, D_005984E0[work->type][0], D_005984E0[work->type][i + 1]);
            FSF_Print(D_005984C0[work->type * 2 + i]);
        }
    }
}

void MMSF_MapNameStart(void) {
}

/* from ovl/bmap/work/n108/MMSF_ApplyItemCount.c */
/* Adds num (may be negative) of an item, clamped to 0..99; returns how many were really moved or -1. */
s32 MMSF_ApplyItemCount(u16 itemNo, s32 num)
{
    s32 have;
    s32 total;

    if (itemNo == 0xFFFF) {
        return -1;
    }
    have = func_694CC8(itemNo);
    total = have + num;
    if (have >= 99 && num > 0) {
        return -1;
    }
    if (total >= 100) {
        num = 99 - have;
    } else if (total < 0) {
        num = -have;
    }
    func_694CE0(itemNo, num);
    return num < 0 ? -num : num;
}

/* from ovl/bmap/work/n108/MEFFECT_Init.c */
/* Clears the map effect tables (material slots, running effects) and starts the effect task. */
s32 MEFFECT_Init(void)
{
    s32 i;

    for (i = 9; i >= 0; i--) {
        D_00656228[i] = 0;
    }
    for (i = 14; i >= 0; i--) {
        D_00656238[i] = 0;
    }
    for (i = 19; i >= 0; i--) {
        D_00656248[i] = 0;
    }
    for (i = 59; i >= 0; i--) {
        D_00656260[i] = 0;
    }
    for (i = 11; i >= 0; i--) {
        D_006562A0[i] = 0;
    }
    for (i = 9; i >= 0; i--) {
        D_006562B0[i] = 0;
    }
    for (i = 433; i >= 0; i--) {
        D_006562C0[i].stat = 0;
        D_006562C0[i].refCount = 0;
        D_006562C0[i].handle = -1;
    }
    for (i = 19; i >= 0; i--) {
        D_00654DD8[i].id = -1;
    }
    D_006562BC = SYS_RgstTask(func_00563BD8, 0x1E, 0xA);
    return 1;
}

/* from ovl/bmap/work/n108/MEFFECT_SozaiRegist.c */
/* Requests the effect materials of a material set: each one is marked for loading or gets one more reference. */
s32 MEFFECT_SozaiRegist(s32 set)
{
    u32 i;
    u32 j;
    s32 part;
    s32 no;
    MeffectSozai *sozai;

    for (i = 0; i < 5; i++) {
        part = D_005A3670[set][i];
        if (part == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            no = D_005A2A58[part][j];
            if (no == -1) {
                continue;
            }
            sozai = &D_006562C0[no];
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MEFFECT_SozaiGetStat);

/* from ovl/bmap/work/recovered/MEFFECT_SozaiRegistCancel.c */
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
        group = D_005A3670[effectNo][i];
        if (group == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            sozaiNo = D_005A2A58[group][j];
            if (sozaiNo == -1) {
                continue;
            }
            sozai = &D_006562C0[sozaiNo];
            if (sozai->stat == 2) {
                if (--sozai->refCount == 0) {
                    sozai->stat = 3;
                }
            } else if (sozai->stat == 5) {
                if (--sozai->refCount == 0) {
                    type = D_005A28A0[sozaiNo];
                    sozai->stat = 0;
                    if (type == 0) {
                        B3D_DelTexture(D_006562C0[sozaiNo].handle);
                        D_00656228[D_006562C0[sozaiNo].handle - 0xA5] = 0;
                    } else if (type == 1) {
                        B3D_DelTextureDictionary(D_006562C0[sozaiNo].handle);
                        D_00656238[D_006562C0[sozaiNo].handle - 0x6A] = 0;
                    } else if (type == 2) {
                        B3D_DelAnimation(D_006562C0[sozaiNo].handle);
                        D_00656248[D_006562C0[sozaiNo].handle - 2] = 0;
                    } else if (type == 3) {
                        u8 *slots;
                        register s32 handle __asm__("$3");
                        register u8 *entry __asm__("$3");

                        B3D_DelDMorphAnim(D_006562C0[sozaiNo].handle);
                        handle = D_006562C0[sozaiNo].handle;
                        __asm__ ("la %0, %1" : "=r"(slots) : "i"(D_00656260), "r"(handle));
                        __asm__ ("" : "+r"(handle), "+r"(slots));
                        __asm__ ("addu %0, %1, %2" : "=r"(entry) : "r"(handle), "r"(slots));
                        *entry = 0;
                    } else {
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[sozaiNo])));
                    }
                    D_006562C0[sozaiNo].handle = -1;
                }
            } else {
                func_005674B8("MEFFECT_SozaiRegistCancel::error");
            }
        }
    }
    return 1;
}

/* from ovl/bmap/work/n109/MEFFECT_SozaiDel.c */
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
        group = D_005A3670[effectNo][i];
        if (group == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            sozaiNo = D_005A2A58[group][j];
            if (sozaiNo == -1) {
                continue;
            }
            sozai = &D_006562C0[sozaiNo];
            if (sozai->stat == 5) {
                if (--sozai->refCount == 0) {
                    type = D_005A28A0[sozaiNo];
                    sozai->stat = 0;
                    if (type == 0) {
                        B3D_DelTexture(D_006562C0[sozaiNo].handle);
                        D_00656228[D_006562C0[sozaiNo].handle - 0xA5] = 0;
                    } else if (type == 1) {
                        B3D_DelTextureDictionary(D_006562C0[sozaiNo].handle);
                        D_00656238[D_006562C0[sozaiNo].handle - 0x6A] = 0;
                    } else if (type == 2) {
                        B3D_DelAnimation(D_006562C0[sozaiNo].handle);
                        D_00656248[D_006562C0[sozaiNo].handle - 2] = 0;
                    } else if (type == 3) {
                        B3D_DelDMorphAnim(D_006562C0[sozaiNo].handle);
                        D_00656260[D_006562C0[sozaiNo].handle] = 0;
                    } else {
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[sozaiNo])));
                    }
                    D_006562C0[sozaiNo].handle = -1;
                }
            } else {
                func_005674B8("MEFFECT_SozaiDel::error \n");
            }
        }
    }
    return 1;
}

/* from ovl/bmap/work/n109/MEFFECT_EffectStart.c */
/* Starts a map effect in a free effect slot and returns the slot (-1 when all slots are busy). */
s32 MEFFECT_EffectStart(s32 effectNo)
{
    s32 i;

    for (i = 19; i >= 0; i--) {
        if (D_00654DD8[i].id == -1) {
            break;
        }
    }
    if (i < 0) {
        func_005674B8("EFFECT RUN NO SPACE \n");
        return -1;
    }
    D_00654DD8[i].id = effectNo;
    D_00654DD8[i].work[0] = 0;
    return i;
}

/* from ovl/bmap/work/recovered/MEFFECT_EffectGetWork.c */
EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle)
{
    return (EvtSceneEffect *)D_00654DDC[handle];
}

/* from ovl/bmap/work/n109/MEFFECT_EffectDel.c */
/* Frees an effect slot once its effect has finished (state 0xFF); returns -1 while it still runs. */
s32 MEFFECT_EffectDel(s32 slot)
{
    MeffectSlot *effect;

    effect = &D_00654DD8[slot];
    if (effect->work[0] == 0xFF) {
        effect->id = -1;
        return 1;
    }
    return -1;
}

/* from ovl/bmap/work/n109/MEFFECT_GetStat.c */
/* Returns bit 0 when an effect still runs and bit 1 when a material is still loaded or loading. */
s32 MEFFECT_GetStat(void)
{
    s32 stat;
    s32 i;

    stat = 0;
    for (i = 19; i >= 0; i--) {
        if (D_00654DD8[i].id != -1) {
            stat |= 1;
        }
    }
    for (i = 0x1B1; i >= 0; i--) {
        if (D_006562C0[i].stat != 0) {
            stat |= 2;
        }
    }
    return stat;
}

/* from ovl/bmap/work/n109/MEFFECT_Term.c */
/* Shuts the map effect system down (complains when effects or materials are still alive). */
s32 MEFFECT_Term(void)
{
    if (MEFFECT_GetStat() != 0) {
        func_005674B8("MEFFECT_Term::NG\n");
    }
    SYS_DelTask(D_006562BC);
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00563BD8);

/* from ovl/bmap/work/n109/func_00563F68.c */
/* Runs a particle map effect: sets the particle up from the effect's materials, follows its position, deletes it on request (0xFE). */
void func_00563F68(s32 group, MeffectParticleWork *work)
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
            if (D_006562A0[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_006562A0[i] = 1;
            work->particle = i;
            particle = B3D_GetParticle(work->particle);
            fifo = FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[group][0]]));
            texDic = D_006562C0[D_005A2A58[group][1]].handle;
            B3D_SetParticle(FIFO_GetAddress(fifo), texDic, work->particle);
            anim = D_005A2A58[group][2];
            particle->unkC = work->unk1;
            particle->unkA |= 0x11;
            if (anim != -1) {
                particle->unk1C = D_006562C0[anim].handle;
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
            func_005674B8("particle over \n");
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
        D_006562A0[i] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/bmap/work/n110/func_005641D8.c */
/* Effect part: two full-screen quads whose texture coordinates scroll every frame. */
void func_005641D8(s32 part, MeffectPartWork *work)
{
    CptQuadPrim *prim;
    s32 i;
    s32 j;

    switch (work->stat) {
    case 0:
        j = 0; /* free prim slots found */
        for (i = 9; i >= 0; i--) {
            if (D_006562B0[i] == 0) {
                work->prim[j++] = i + 0x6AA;
                if (j == 2) {
                    break;
                }
            }
        }
        if (j == 2) {
            for (i = 0; i < 2; i++) {
                D_006562B0[work->prim[i] - 0x6AA] = 1;
            }
            for (i = 0; i < 2; i++) {
                prim = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[i]);
                prim->unk8 = 0x4F01;
                prim->unkC = work->prio;
                prim->unkD = 3;
                prim->unkE = (i == 0);
                prim->unkF = 3;
                for (j = 0; j < 4; j++) {
                    prim->colors[j].r = 0xFF;
                    prim->colors[j].g = 0xFF;
                    prim->colors[j].b = 0xFF;
                    prim->colors[j].a = 0xFF;
                }
                prim->unk98 = D_006562C0[D_005A2A58[part][0]].handle;
                for (j = 0; j < 4; j++) {
                    prim->u[j] = D_005A4B10[i][j];
                    prim->v[j] = D_005A4B20[i][j];
                    prim->x[j] = D_005A4AF0[i][j];
                    prim->y[j] = D_005A4B00[i][j];
                    prim->z[j] = 0;
                }
                B3D_Link2DDrawPrim(work->prim[i]);
            }
            work->stat = 1;
        } else {
            func_005674B8("prim over \n");
        }
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            prim = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[i]);
            prim->unkC = work->prio;
            for (j = 0; j < 4; j++) {
                prim->u[j] += 0x4D;
                prim->v[j] += 0xB3;
            }
            if ((u16)prim->u[0] > 0x100) {
                for (j = 0; j < 4; j++) {
                    prim->u[j] -= 0x100;
                }
            }
            if ((u16)prim->v[0] > 0x100) {
                for (j = 0; j < 4; j++) {
                    prim->v[j] -= 0x100;
                }
            }
        }
        break;
    case 0xFE:
        for (i = 0; i < 2; i++) {
            B3D_UnLink2DDrawPrim(work->prim[i]);
            D_006562B0[work->prim[i] - 0x6AA] = 0;
        }
        work->stat = 0xFF;
        break;
    }
}

/* from ovl/bmap/work/n110/func_005645B0.c */
/* Effect part: one screen sprite whose colour and texture window follow interpolated key frames. */
void func_005645B0(s32 part, MeffectPartWork *work)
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
            if (D_006562B0[i] == 0) {
                work->prim[0] = i + 0x6AA;
                D_006562B0[i] = 1;
                break;
            }
        }
        if (work->prim[0] >= 0) {
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[0]);
            fifo = FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][1]]));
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
            quad->unk98 = D_006562C0[D_005A2A58[part][0]].handle;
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
        handle = FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][1]]));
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
        D_006562B0[work->prim[0] - 0x6AA] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/bmap/work/n111/func_00564B30.c */
/* Effect part: a looping animated model (60-frame cycle) with a scrolling texture and node 8 shown in frames 16..57. */
void func_00564B30(s32 part, MeffectLoopModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_00656260[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_00656260[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][0]]))),
                         D_006562C0[D_005A2A58[part][work->tex + 2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_006562C0[D_005A2A58[part][1]].handle;
            model->unk58 = 0;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->callback = func_00566F48;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->time = 0;
            model->matrix->pos = work->pos;
            work->stat = 2;
            work->frame = 0;
        } else {
            func_005674B8("model over \n");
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
        D_00656260[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/bmap/work/n111/func_00564E30.c */
/* Effect part: an animated model that fades in over 18 frames once started (stat 2), then hides itself again. */
void func_00564E30(s32 part, MeffectFadeModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_00656260[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_00656260[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][0]]))),
                         D_006562C0[D_005A2A58[part][2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_006562C0[D_005A2A58[part][1]].handle;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->callback = func_00567020;
            model->time = 0;
            model->unk58 = 0;
            model->matrix->pos = work->pos;
            work->stat = 1;
            work->frame = 0;
        } else {
            func_005674B8("model over \n");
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
            B3D_ModelSetMaterialAlpha(D_005A4050[work->frame], work->model, 1);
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
        D_00656260[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/bmap/work/n111/func_005650F8.c */
/* Effect part: an animated model that follows the part's position and plays its animation once. */
void func_005650F8(s32 part, MeffectAnimModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_00656260[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_00656260[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][0]]))),
                         D_006562C0[D_005A2A58[part][work->tex + 1]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->prio = work->prio;
            anim = D_006562C0[D_005A2A58[part][4]].handle;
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
            func_005674B8("model over \n");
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
        D_00656260[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/bmap/work/n111/func_00565368.c */
/* Effect part: the save point model, tinted with the colour of its type, looping a 60-frame animation. */
void func_00565368(s32 part, MeffectSavePointWork *work)
{
    u8 colors[2][4] = { { 0x1F, 0x24, 0xFD, 0xFF }, { 0x1C, 0x5D, 0x13, 0xFF } };
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_00656260[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_00656260[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][0]]))),
                         D_006562C0[D_005A2A58[part][2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_006562C0[D_005A2A58[part][1]].handle;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->callback = func_00567088;
            model->time = 0;
            model->unk58 = 0;
            model->matrix->pos = work->pos;
            if (work->type < 2) {
                B3D_ModelSetMaterialColorInFrame((s32)colors[work->type], 7, work->model, 2);
                B3D_ModelSetMaterialColorInFrame((s32)colors[work->type], 7, work->model, 3);
            } else {
                func_005674B8("SAVEPOINT TYPE ERROR \n");
            }
            work->frame = 0;
            work->stat = 2;
        } else {
            func_005674B8("model over \n");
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
        D_00656260[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/bmap/work/recovered/func_00565648.c */
/* Effect part: a particle system placed with a quaternion rotation, whose emitters are shown/hidden per frame by a key table. */
void func_00565648(s32 part, MeffectQuatParticleWork *work)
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
            if (D_006562A0[i] == 0) {
                break;
            }
        }
        D_006562A0[i] = 1;
        work->handle = i;
        particle = (MeffectParticle *)B3D_GetParticle(i);
        fifo = FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][0]]));
        i = D_006562C0[D_005A2A58[part][1]].handle;
        B3D_SetParticle(FIFO_GetAddress(fifo), i, work->handle);
        particleFlags = particle->flags | 0x11;
        __asm__ ("" : "+r"(particleFlags));
        anim = D_005A2A58[part][3];
        particle->prio = work->prio;
        particle->flags = particleFlags;
        if (anim != -1) {
            animNo = D_006562C0[anim].handle;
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
        disp = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][2]])));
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
        D_006562A0[i] = 0;
        work->stat = 0xFF;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00565B48);

/* from ovl/bmap/work/n113/func_005662A8.c */
/* Runs one frame of a single-part map effect: calls the handler of the effect's first part. */
void func_005662A8(s32 slot)
{
    s32 part = D_005A3670[D_00654DD8[slot].id][0];

    D_00598500[part](part, D_00654DD8[slot].work);
}

/* from ovl/bmap/work/n113/func_00566310.c */
/* Runs one frame of a two-part map effect: starts/stops both parts at the effect's position and calls their handlers. */
void func_00566310(s32 slot)
{
    MeffectPairWork *work = (MeffectPairWork *)D_00654DD8[slot].work;
    s32 id = D_00654DD8[slot].id;
    MeffectPairPartWork *sub;
    s32 i;
    s32 part;

    if (work->stat == 0) {
        for (i = 0; i < sizeof(work->part) / sizeof(work->part[0]); i++) {
            sub = &work->part[i];
            sub->stat = 0;
            sub->prio = work->prio;
            sub->pos.x = work->x;
            sub->pos.y = work->y;
            sub->pos.z = work->z;
            sub->scale = 1.0f;
        }
        work->stat = 1;
        work->frame = 0;
    } else if (work->stat == 0xFE) {
        for (i = 0; i < sizeof(work->part) / sizeof(work->part[0]); i++) {
            sub = &work->part[i];
            sub->stat = 0xFE;
        }
        work->stat = 0xFF;
    }
    if (work->stat == 1) {
        work->frame++;
    }
    for (i = 0; i < 2; i++) {
        part = D_005A3670[id][i];
        D_00598500[part](part, &work->part[i]);
    }
}

/* from ovl/bmap/work/n114/func_00566470.c */
/* Effect with seven parts at one position: parts 1-4 restart at frames 13/28/42/1 of a 60-frame cycle. */
void func_00566470(s32 slot)
{
    u8 kind[7] = { 0, 1, 1, 1, 1, 2, 3 };
    MeffectSevenWork *work;
    MeffectModelExWork *ring;
    MeffectObjExWork *flash;
    s32 effectNo;
    s32 handler;
    s32 i;

    effectNo = D_00654DD8[slot].id;
    work = (MeffectSevenWork *)D_00654DD8[slot].work;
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
            handler = D_005A3670[effectNo][kind[i]];
            D_00598500[handler](handler, &work->part[i]);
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
            if (work->frame == D_005A49B0[i]) {
                MeffectObjExWork *obj = &work->part[1 + i].obj;
                obj->stat = 2;
                obj->frame = 0;
            }
        }
        for (i = 0; i < sizeof(kind); i++) {
            handler = D_005A3670[effectNo][kind[i]];
            D_00598500[handler](handler, &work->part[i]);
        }
        work->frame++;
        work->frame = work->frame % 60;
    }
    if (work->stat == 0xFE) {
        for (i = 0; i < sizeof(kind); i++) {
            work->part[i].obj.stat = 0xFE;
            handler = D_005A3670[effectNo][kind[i]];
            D_00598500[handler](handler, &work->part[i]);
        }
        work->stat = 0xFF;
    }
}

/* from ovl/bmap/work/recovered/func_00566848.c */
/* Effect with two parts: starts both at the effect's position (second one unscaled), stops both, then runs their handlers. */
void func_00566848(s32 slot)
{
    MeffectDuoWork *work;
    MeffectParamExWork *first;
    MeffectObjExWork *second;
    s32 effectNo;
    s32 i;

    work = (MeffectDuoWork *)D_00654DD8[slot].work;
    first = &work->part[0].param;
    second = &work->part[1].obj;
    effectNo = D_00654DD8[slot].id;
    if (work->stat == 0) {
        first->stat = 0;
        first->prio = work->prio;
        first->pos = work->pos;
        first->param = work->param;
        second->stat = 0;
        second->prio = work->prio;
        work->part[1].obj.pos = work->pos;
        second->scale = 1.0f;
        work->stat = 1;
    }
    if (work->stat == 0xFE) {
        __asm__ volatile ("" : "+r"(second) : : "memory");
        first->pos = work->pos;
        work->part[1].obj.pos = work->pos;
        second->scale = 1.0f;
        for (i = 1; i >= 0; i--) {
            work->part[i].obj.stat = 0xFE;
        }
        work->stat = 0xFF;
    }
    for (i = 0; i < 2; i++) {
        D_00598500[D_005A3670[effectNo][i]](D_005A3670[effectNo][i], &work->part[i]);
    }
}

/* from ovl/bmap/work/n114/func_005669D8.c */
/* Runs every part handler of the effect in a slot (up to 5 parts, list ends at -1), all on the same work buffer. */
void func_005669D8(s32 slot)
{
    u32 i;
    s32 *parts;
    s32 part;

    parts = D_005A3670[D_00654DD8[slot].id];
    for (i = 0; i < 5 && (part = parts[i]) != -1; i++) {
        D_00598500[part](part, D_00654DD8[slot].work);
    }
}

/* from ovl/bmap/work/n114/func_00566AA8.c */
/* Effect with three parts on nodes 3/11/21 of a unit's model: each part starts and stops at its own frame and follows its node. */
void func_00566AA8(s32 slot)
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

    effectNo = D_00654DD8[slot].id;
    work = (MeffectUnit3Work *)D_00654DD8[slot].work;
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
                func_005674B8("objectID error\n");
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
        D_00598500[D_005A3670[effectNo][i]](D_005A3670[effectNo][i], &part[i]);
    }
}

/* from ovl/bmap/work/n114/func_00566D98.c */
/* Effect on a unit's map model: scales it by the unit's size (units below 0x3FC), follows the model's node 3, then runs its part. */
void func_00566D98(s32 slot)
{
    MeffectUnitWork *work;
    MeffectObjWork *part;
    s32 effectNo;
    s16 unitNo;
    s32 handle;
    B3dMatrix16 *ltm;

    effectNo = D_00654DD8[slot].id;
    work = (MeffectUnitWork *)D_00654DD8[slot].work;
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
            func_005674B8("objectID error\n");
        }
    }
    if (work->stat == 0xFE) {
        if (part->stat != 0xFF) {
            part->stat = 0xFE;
        }
        work->stat = 0xFF;
    }
    D_00598500[D_005A3670[effectNo][0]](D_005A3670[effectNo][0], part);
}

/* from ovl/bmap/work/n114/func_00566F48.c */
/* Scales three nodes of a model by the per-frame scale tables (frame number at model+0x5C, first 60 frames only). */
void func_00566F48(s32 handle)
{
    s32 nodes[3] = { 2, 3, 8 };
    u32 i;
    u32 frame;
    B3dV3d *scales;
    B3dRwFrame *rwFrame;

    frame = *(u32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    for (i = 0; i < 3; i++) {
        scales = D_005988F0[i];
        rwFrame = B3D_ModelGetFrame(handle, nodes[i]);
        if (rwFrame != NULL && frame < 60) {
            RwFrameScale(rwFrame, &scales[frame], 1);
        }
    }
}

/* from ovl/bmap/work/n115/func_00567020.c */
/* Scales node 2 of a model by the per-frame scale table (frame number at model+0x5C, first 18 frames only). */
void func_00567020(s32 handle)
{
    u32 frame;
    B3dRwFrame *rwFrame;

    frame = *(u32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    if (frame < 18) {
        rwFrame = B3D_ModelGetFrame(handle, 2);
        if (rwFrame != NULL) {
            RwFrameScale(rwFrame, &D_005A48D8[frame], 1);
        }
    }
}

/* from ovl/bmap/work/n115/func_00567088.c */
/* Pulses two nodes of a model over a 60-frame cycle (scale 1.0 -> 1.05/1.2 -> 1.0, frame number at model+0x5C). */
void func_00567088(s32 handle)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005671D8);

/* from ovl/bmap/work/recovered/func_005674B8.c */
void func_005674B8(const char *format, ...)
{
}

/* from ovl/bmap/work/recovered/MemberList_Open.c */
/* Opens the member list (mode 0: guests that can join, else: party members that can leave) with its window. */
s32 MemberList_Open(s32 mode, s32 camera)
{
    MemberListWork *work;
    BmapWinWork *win;

    D_00657074 = mode;
    D_00657070 = 1;
    D_00657060 = 0;
    D_00657068 = 0;
    D_0065706C = 0;
    D_0065705C = 0;
    D_00598904 = 3;
    D_00598900 = SYS_RgstTask(func_00567A60, 0x28, (u16)D_00598910);
    if (D_00598900 == NULL) {
        return -1;
    }
    work = (MemberListWork *)D_00598900->state;
    D_00657054 = 0;
    if (D_00657074 == 0) {
        D_00657054 = TownNaibu_MakeGuestAddList(work->chara, work->noSelect);
    } else {
        D_00657054 = TownNaibu_MakeGuestSubList(work->chara, work->noSelect, work->selFlag);
    }
    D_00657058 = (D_00657054 >= 7) ? 6 : D_00657054;
    /* called with the priority only */
    D_00657050 = ((Task *(*)(s32))func_6A3E28)(D_00598910 - 1);
    if (D_00657050 == NULL) {
        SYS_DelTask(D_00598900);
        return -1;
    }
    win = (BmapWinWork *)D_00657050->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 8;
    win->unk6 = 0x40;
    win->unk8 = 0x1F0;
    win->unkA = D_00657058 * 30 + 0x3C;
    if (D_00657058 > 0) {
        s32 cursorWidth;
        s32 cursorHeight;
        s32 cursorIndex;
        register u16 cursorY __asm__("$3");
        const u16 *cursorPositions;

        win->unkC = 1;
        cursorPositions = D_005A4BE8;
        __asm__ ("" : "+r"(cursorPositions));
        cursorWidth = 0x1E4;
        cursorIndex = D_0065705C;
        __asm__ ("" : "+r"(cursorIndex));
        cursorHeight = 0x1A;
        win->unkE = 6;
        win->unk12 = cursorWidth;
        win->unk14 = cursorHeight;
        cursorY = cursorPositions[cursorIndex];
        win->unk16 = 100;
        win->unk10 = cursorY;
    } else {
        win->unkC = 0;
    }
    win->unk24 = D_0059890C;
    win->unk28 = 0;
    win->unk2C = camera;
    win->unk30 = D_00598908;
    if (D_00657054 >= 7) {
        win->unk17 = 1;
        win->unk20 = D_005A4BE8[0];
        win->unk1C = 0.0f;
        win->unk22 = (u16)win->unk14 + (D_00657058 - 1) * 30;
        D_00657064 = (f32)win->unk22 / (f32)D_00657054;
        win->unk18 = D_00657064 * (f32)D_00657058 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    return 0;
}

/* from ovl/bmap/work/port/MemberList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 MemberList_GetStat(void)
{
    return D_00598904;
}

/* from ovl/bmap/work/port/MemberList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 MemberList_GetPressButton(void)
{
    return D_0065706C;
}

/* from ovl/bmap/work/n115/MemberList_GetCharaNo.c */
/* Returns the character number under the member list's cursor. */
s32 MemberList_GetCharaNo(void)
{
    return ((MemberListWork *)D_00598900->state)->chara[D_00657060 + D_0065705C];
}

/* from ovl/bmap/work/n115/MemberList_IsSelect.c */
/* Returns whether the member under the member list's cursor may be selected. */
s32 MemberList_IsSelect(void)
{
    return ((MemberListWork *)D_00598900->state)->noSelect[D_00657060 + D_0065705C] == 0;
}

/* from ovl/bmap/work/n115/MemberList_ButtonMode.c */
/* Sets the member list's button mode. */
s32 MemberList_ButtonMode(s32 mode)
{
    D_00657070 = mode;
    return 0;
}

/* from ovl/bmap/work/n115/MemberList_Refresh.c */
/* Rebuilds the member list and fixes up its window height, scroll bar, scroll position and cursor. */
s32 MemberList_Refresh(void)
{
    MemberListWork *work;
    BmapWinWork *win;

    work = (MemberListWork *)D_00598900->state;
    D_00657054 = 0;
    if (D_00657074 == 0) {
        D_00657054 = TownNaibu_MakeGuestAddList(work->chara, work->noSelect);
    } else {
        D_00657054 = TownNaibu_MakeGuestSubList(work->chara, work->noSelect, work->selFlag);
    }
    D_00657058 = (D_00657054 >= 7) ? 6 : D_00657054;
    win = (BmapWinWork *)D_00657050->state;
    win->unkA = D_00657058 * 30 + 0x3C;
    if (D_00657054 >= 7) {
        win->unk17 = 1;
        win->unk20 = 0x2A;
        win->unk22 = D_00657058 * 30;
        D_00657064 = (f32)win->unk22 / (f32)D_00657054;
        win->unk18 = D_00657064 * (f32)D_00657058 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
        if (D_00657054 < D_00657060 + D_00657058) {
            D_00657060 = D_00657054 - D_00657058;
        }
    } else {
        D_00657060 = 0;
        win->unk17 = 0;
    }
    if (D_00657054 == 0) {
        win->unkC = 0;
    } else if (D_0065705C >= D_00657058) {
        D_0065705C = D_00657058 - 1;
    }
    return 0;
}

/* from ovl/bmap/work/n116/MemberList_Suspend.c */
/* Suspends (state 2) or resumes (state 1) the member list; -1 when it is not open. */
s32 MemberList_Suspend(s32 suspend)
{
    if (D_00598904 != 0) {
        if (suspend) {
            D_00598904 = 2;
        } else {
            D_00598904 = 1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n116/MemberList_Disp.c */
/* Shows or hides the member list window. */
s32 MemberList_Disp(u8 disp)
{
    D_00657050->state[3] = disp;
    return 0;
}

/* from ovl/bmap/work/n116/MemberList_Close.c */
/* Closes the member list: marks its window for closing and deletes the list task; -1 when it is not open. */
s32 MemberList_Close(void)
{
    if (D_00657050 != NULL && D_00598900 != NULL) {
        D_00657050->state[0] = 1;
        D_00657050 = NULL;
        SYS_DelTask(D_00598900);
        D_00598900 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n116/func_00567A60.c */
/* Member list task: cursor/page input (with wrap-around), blink and scroll of the window, and the list of pilots with level, name and MS. */
void func_00567A60(Task *task)
{
    MemberListWin *win = (MemberListWin *)D_00657050->state;
    MemberListWork *list = (MemberListWork *)task->state;
    char *colors[2] = { "<CL=$ffffffff>", "<CL=$8e8e8eff>" };
    s32 step;
    s32 blink;
    s32 i;
    s32 entry;
    u8 chara;
    s32 gray;
    f32 y;
    s32 alpha;

    if (D_00598904 == 3) {
        D_00598904 = 1;
    } else if (D_00598904 == 1) {
        if (D_00657070 == 2) {
            if (D_003C98C0 & 4) {
                if (D_0065705C == 0 && D_00657060 == 0) {
                    if (D_00657058 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_0065705C = D_00657058 - 1;
                    if (D_00657054 >= D_00657058) {
                        D_00657060 = D_00657054 - D_00657058;
                    }
                } else if (D_0065705C < 2) {
                    if (D_00657060 != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_00657060--;
                    } else if (D_0065705C != 0) {
                        goto cursorUp;
                    }
                } else {
                cursorUp:
                    SNDDRV_StartSound(0xFC);
                    D_0065705C--;
                }
            } else if (D_003C98C0 & 8) {
                if (D_0065705C + D_00657060 == D_00657054 - 1) {
                    if (D_00657058 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00657060 = 0;
                    D_0065705C = 0;
                } else if (D_0065705C < D_00657058 - 2) {
                    SNDDRV_StartSound(0xFC);
                    D_0065705C++;
                } else if (D_0065705C + D_00657060 < D_00657054 - 2) {
                    SNDDRV_StartSound(0xFC);
                    D_00657060++;
                } else if (D_0065705C < D_00657058 - 1) {
                    SNDDRV_StartSound(0xFC);
                    D_0065705C++;
                }
            } else {
                goto anim;
            }
            D_0065706C = 2;
        } else if ((D_003C98C0 & 0x40) && D_00657070 != 0) {
            if (list->noSelect[D_00657060 + D_0065705C] == 0) {
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
            D_00598904 = 2;
            D_0065706C = 1;
        } else if ((D_003C98C0 & 0x20) && D_00657070 != 0) {
            SNDDRV_StartSound(0xFE);
            D_00598904 = 2;
            D_0065706C = 0;
        } else if (D_003C98C0 & 2) {
            step = D_00657054 - (D_00657060 + D_00657058);
            if (step >= D_00657058) {
                step = D_00657058;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00657060 += step;
            } else if (D_0065705C != D_00657058 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0065705C = D_00657058 - 1;
            }
        } else if (D_003C98C0 & 1) {
            step = D_00657058;
            if (D_00657060 < step) {
                step = D_00657060;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00657060 -= step;
            } else if (D_0065705C != 0) {
                SNDDRV_StartSound(0xFC);
                D_0065705C = 0;
            }
        } else if ((D_003C98C0 & 0x1000) || (D_003C98A0 & 0x1000)) {
            if ((D_003C98C0 & 0x1000) && D_0065705C == 0 && D_00657060 == 0) {
                if (D_00657058 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_0065705C = D_00657058 - 1;
                if (D_00657054 >= D_00657058) {
                    D_00657060 = D_00657054 - D_00657058;
                }
            } else if (D_0065705C >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0065705C--;
            } else if (D_00657060 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00657060--;
            } else if (D_0065705C != 0) {
                SNDDRV_StartSound(0xFC);
                D_0065705C--;
            }
        } else if ((D_003C98C0 & 0x4000) || (D_003C98A0 & 0x4000)) {
            if ((D_003C98C0 & 0x4000) && D_0065705C + D_00657060 == D_00657054 - 1) {
                if (D_00657058 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_00657060 = 0;
                D_0065705C = 0;
            } else if (D_0065705C < D_00657058 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0065705C++;
            } else if (D_00657060 + D_0065705C < D_00657054 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00657060++;
            } else if (D_0065705C < D_00657058 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0065705C++;
            }
        }
    }
anim:
    if (D_00598904 == 2) {
        win->blink = 50;
    } else if (D_00657068 != 0) {
        blink = win->blink;
        blink += B3D_GetVSyncInterval();
        if (blink < 101) {
            win->blink = blink;
        } else {
            win->blink = 100;
            D_00657068 = 0;
        }
    } else {
        blink = win->blink;
        blink -= B3D_GetVSyncInterval();
        if (blink < 0) {
            win->blink = 0;
            D_00657068 = 1;
        } else {
            win->blink = blink;
        }
    }
    win->cursorY = D_005A4BE8[D_0065705C];
    if (win->scroll != 0) {
        f32 limit;

        win->scrollY = D_00657064 * (f32)D_00657060;
        limit = (f32)(win->scrollMax - 8);
        if (limit < win->scrollY + win->scrollH) {
            win->scrollY = limit - win->scrollH;
        }
    }
    if (win->disp != 0) {
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->x, win->y, win->w, win->h, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->camera);
        FSF_SetFont(1);
        FSF_SetPriority((u16)D_0059890C + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        alpha = win->alpha;
        FSF_SetColor(alpha * 255 / 100, alpha * 255 / 100, alpha * 255 / 100, 0xFF);
        FSF_MoveFocus(1, 22.0f, 9.0f);
        FSF_Print("Member List");
        FSF_MoveFocus(1, 271.0f, 9.0f);
        /* "<CL=$5ed991>(triangle)</CL> button:Status" */
        FSF_Print("<CL=$5ed991>\201\242</CL> button\201FStatus");
        for (i = 0; i < D_00657058; i++) {
            y = (f32)D_005A4BF8[i];
            entry = D_00657060 + i;
            gray = list->noSelect[entry] != 0;
            chara = list->chara[entry];
            FSF_MoveFocus(1, 15.0f, y);
            FSF_SetFont(0);
            FSF_Print("%sLv%2d</CL>", colors[gray], GLB_DATA->unk1880[chara].unkE);
            FSF_MoveFocus(1, 71.0f, y);
            FSF_Print("%s%s</CL>", colors[gray], &GLB_DATA->unk1880[chara]);
            FSF_SetFont(1);
            FSF_MoveFocus(1, 255.0f, (f32)D_005A4C08[i]);
            /* "%s(MS):%s</CL>" */
            FSF_Print("%s\202l\202r\201F%s</CL>", colors[gray], &GLB_DATA->unk1DA8[chara]);
        }
    }
}

/* from ovl/bmap/work/n116/MNMF_MapMenuMainBoot.c */
/* Starts the map menu task (once) with the map number, the menu to open and its two parameters. */
void MNMF_MapMenuMainBoot(s32 map, s32 menu, s32 arg8, s32 arg6)
{
    Task *task;
    MnmfMapMenuWork *work;

    if (D_00598918 == NULL) {
        task = SYS_RgstTask(func_00568698, sizeof(MnmfMapMenuWork), 100);
        memset(task->state, 0, sizeof(MnmfMapMenuWork));
        work = (MnmfMapMenuWork *)task->state;
        D_00598918 = task;
        work->map = map;
        work->menu = menu;
        work->unk8 = arg8;
        work->unk48 = arg6;
    }
}

/* from ovl/bmap/work/port/MNMF_MapMenuMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 MNMF_MapMenuMainQuery(void)
{
    return D_00598918 != NULL;
}

/* from ovl/bmap/work/n116/MNMF_MapMenuMainBreak.c */
/* Aborts the map menu task: resets its sub windows when the menu is active, then deletes the task. */
void MNMF_MapMenuMainBreak(void)
{
    if (D_00598918 != NULL) {
        if (((MnmfMapMenuWork *)D_00598918->state)->active != 0) {
            func_6AB3D8();
            func_6AD150();
            func_6AEBC0();
            func_6BDC48();
            func_6BE168();
            TMENU_StatusWinReset();
            func_6AA030();
        }
        SYS_DelTask(D_00598918);
        D_00598918 = NULL;
    }
}

/* from ovl/bmap/work/n116/MNMF_MapMenuMsgInit.c */
/* Creates message window 1 for the map menu: callbacks, flags, the two message files, speed, colours and region. */
void MNMF_MapMenuMsgInit(void)
{
    s32 sysMsg;
    s32 msg;

    MSF_MsgCreate(1, 0, D_00598BC8, 0);
    MSF_MsgSetInsertCallBack(1, func_0056F430);
    MSF_MsgSetAnimCallBack_Wnd(1, EVMF_MsgAnimCallBack);
    MSF_MsgSetAnimCallBack_Pgcur(1, EVMF_MsgAnimCallBack_Pgcur);
    MSF_MsgSetFlag(1, 0x20800000, 0);
    msg = EVMF_GetMsgAddr(&sysMsg);
    MSF_MsgAdd(1, sysMsg, 1);
    MSF_MsgAdd(1, msg, 1);
    MSF_MsgSetSpaceSize(1, 6, 12);
    MNMF_MapMenuMsgSpeed();
    MSF_MsgSetSpkColor(1, D_005A4CB8);
    MSF_MsgSetRegion(1, 0x1C, 0x12, 0x1C8, 0x19C);
    MSF_MsgSetRegionFlag(1, 0x2400);
}

/* from ovl/bmap/work/recovered/MNMF_MapMenuMsgExit.c */
void MNMF_MapMenuMsgExit(void)
{
    MSF_MsgDestroy(1);
}

/* from ovl/bmap/work/n116/MNMF_MapMenuMsgSpeed.c */
/* Sets the map menu's message speed from the message-speed option of the save data. */
void MNMF_MapMenuMsgSpeed(void)
{
    MSF_MsgSetSpeed(1, EVMA_msg_speed[*(u8 *)0x01FFF573]);
}

/* from ovl/bmap/work/n117/MNMF_GSysMenuMainBoot.c */
/* Starts the system menu task (once) with the menu to open and its parameter. */
void MNMF_GSysMenuMainBoot(s32 menu, s32 param)
{
    Task *task;
    MnmfGSysMenuWork *work;

    if (D_0059891C == NULL) {
        task = SYS_RgstTask(func_0056F4F8, sizeof(MnmfGSysMenuWork), 100);
        memset(task->state, 0, sizeof(MnmfGSysMenuWork));
        work = (MnmfGSysMenuWork *)task->state;
        D_0059891C = task;
        work->menu = menu;
        work->param = param;
    }
}

/* from ovl/bmap/work/n117/MNMF_GSysMenuMainQuery.c */
/* System menu state: 0 = not running, 2 = waiting (flag 0x8000 set), 1 = running. */
s32 MNMF_GSysMenuMainQuery(void)
{
    if (D_0059891C != NULL) {
        if (((MnmfGSysMenuWork *)D_0059891C->state)->flags & 0x8000) {
            return 2;
        }
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/recovered/MNMF_GSysMenuMainStockIndex.c */
s32 MNMF_GSysMenuMainStockIndex(void)
{
    if (D_0059891C == NULL) {
        return -1;
    }
    return *(s32 *)((u8 *)D_0059891C->state + 0x34);
}

/* from ovl/bmap/work/n117/MNMF_GSysMenuMainSend.c */
/* Resumes the system menu (clears the wait flag), or closes its window and deletes the task. */
void MNMF_GSysMenuMainSend(s32 resume)
{
    MnmfGSysMenuWork *work;

    if (D_0059891C != NULL) {
        work = (MnmfGSysMenuWork *)D_0059891C->state;
        if (resume) {
            work->flags &= 0x7FFF;
        } else {
            GMENU_WinClose();
            SYS_DelTask(D_0059891C);
            D_0059891C = NULL;
        }
    }
}

/* from ovl/bmap/work/n117/func_00568698.c */
/* Map menu task: runs the handler of the current mode until one ends the frame, then plays a delayed sound. */
void func_00568698(Task *task)
{
    MnmfMapMenuWork *work;

    do {
        work = (MnmfMapMenuWork *)task->state;
    } while (D_00598FD8[work->mode](work) != 1);

    if (work->unk56 != 0) {
        if (--work->unk56 == 0) {
            SNDDRV_StartSound(work->unk58);
        }
    }
}

/* from ovl/bmap/work/n117/func_00568728.c */
/* Map menu mode 0: sets up the menu windows once, then switches to the mode of the requested menu. */
s32 func_00568728(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        func_6AB2A0();
        func_6ACFD0();
        func_6AE7F8();
        func_6BDB30();
        func_6BE000();
        TMENU_StatusWinInit();
        func_6A9790();
        work->step++;
    case 1:
        if (D_00599030[work->menu] != 0x11) {
            func_6A97A0(-1, NULL);
        }
        work->unk44 = 1;
        work->unk1E = 8;
        work->unkA = 0;
        work->mode = D_00599030[work->menu];
        work->step = 0;
        return 0;
    }
    return 1;
}

/* from ovl/bmap/work/n117/func_00568810.c */
/* Map menu exit mode: restores what the menu changed (per the flags), then deletes the menu task. */
s32 func_00568810(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        if (!(work->unk40 & 0x20)) {
            func_6AA008();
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
        SYS_DelTask(D_00598918);
        D_00598918 = NULL;
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n117/func_005688C0.c */
/* Map menu shop mode: opens the shop menu, waits for a choice and opens the chosen list or leaves. */
s32 func_005688C0(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case -1:
        func_0056CA78(work);
        if (--work->unk1E == 0) {
            work->step = 1;
        }
        break;
    case 0:
        if (work->unkA == 0) {
            ShopMenu_Open(3, work->unk8, 3);
            if (work->unk1E != 0) {
                ShopMenu_Suspend(1);
                work->step = -2;
            }
        } else {
            ShopMenu_Suspend(0);
            ShopMenu_Bright(100);
        }
        if (!(work->unk40 & 0x4000)) {
            func_0056D5A8(work, 1);
        }
        work->unkA = 1;
        MSF_MsgOn(work->unk44, work->unk48 + (work->unk42 != 0));
        work->unk4E = 0;
        work->step++;
        break;
    case 1:
        ShopMenu_Suspend(0);
        work->step++;
    case 2:
        if (func_0056C9F0(work)) {
            if (work->unk20 == 1 && work->unk24 != 5) {
                func_00568AB8(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 5) {
                func_0056D838(work);
                if (work->unk42 == 0) {
                    MSF_MsgOff(work->unk44);
                    goto leave;
                } else {
                    MSF_MsgOn(work->unk44, work->unk48 + 15);
                    MSF_MsgSetFlag(work->unk44, 0x20000000, 1);
                    work->step++;
                }
            }
        }
        break;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20000000, 0);
        leave:
            work->step = 0;
            work->mode = 1;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n117/func_00568AB8.c */
/* Opens the list chosen in the shop menu (MS lists 0-3, pilot list 4), shows its message and switches mode. */
void func_00568AB8(MnmfMapMenuWork *work, s32 list)
{
    s32 msg;
    s32 mode;

    switch (list) {
    case 0:
        msg = 2;
        mode = 3;
        goto open_ms;
    case 1:
        msg = 4;
        mode = 4;
        goto open_ms;
    case 2:
        msg = 6;
        mode = 5;
        goto open_ms;
    case 3:
        msg = 8;
        mode = 6;
    open_ms:
        MSList_Open(list, -1, 3);
        func_0056D5A8(work, 0);
        break;
    case 4:
        PilotList_Open(0, 3);
        msg = 10;
        mode = 7;
        func_0056D5A8(work, 0);
        break;
    }
    work->unkC = list;
    msg += (work->unk42 >> list) & 1;
    MSF_MsgOn(work->unk44, work->unk48 + msg);
    work->mode = mode;
    work->step = 0;
}

/* from ovl/bmap/work/n118/func_00568BB8.c */
/* Parts shop main step: unit list, status window, parts list and the buy/equip confirmation. */
s32 func_00568BB8(BmapPartsShopWork *work)
{
    s32 sel;
    s32 msgOfs;
    s32 result;

    switch (work->state) {
    case 0:
        if (func_0056CBE8(work)) {
            if (work->result == 1) {
                work->chara = work->cursor;
                SWEF_FadeOut(0x30, 1, 0);
                work->state = 2;
            } else if (work->result == 2) {
                MSList_Close();
                work->unk0 = 2;
                work->state = 0;
                return 1;
            } else if (work->result == 3) {
                work->chara = work->cursor;
                TMENU_StatusWinOpen(work->chara);
                work->state = 1;
            list_off:
                func_0056D4A8(work);
                ShopMenu_Disp(0);
                MSF_MsgOff(work->msgId);
            }
        }
        break;
    case 1:
        func_0056CE88(work);
        if (work->result == 2) {
            TMENU_StatusWinClose();
            work->state = 0;
            func_0056D478(work);
        list_on:
            ShopMenu_Disp(1);
            ShopMenu_Refresh();
            msgOfs = (work->flags2 & 1) ? 3 : 2;
            MSF_MsgOn(work->msgId, work->msgBase + msgOfs);
        }
        break;
    case 2:
        if (SWEF_FadeSync() == 0) {
            FMAP_TaskDispOff();
            func_0(work->chara, work->unk8, 3);
            func_6AB2B0(work->chara, 8, 0x38);
            func_6ACFE0(work->chara, 8, 0x10A, 1);
            func_00569140(work, 0, -1);
            func_0(1);
            func_0056D370(work, 1);
            if (!(work->flags & 0x4000)) {
                func_0056D5A8(work, 1);
            }
            SWEF_FadeIn(0x30, 1, 0);
            ESEF_LFilterSetDispChunk(0);
            func_6A9B10(0x52, NULL);
            work->state = 3;
            goto list_off;
        }
        break;
    case 3:
        if (SWEF_FadeSync() == 0) {
            func_0(0);
            work->state = 4;
        }
        break;
    case 4:
        sel = func_0();
        func_6A9B10(sel + 0x52, NULL);
        func_00569140(work, sel, -1);
        if (func_0056CF08(work)) {
            result = work->result;
            if (result == 1) {
                work->unk1A = work->cursor;
                Kakunin2_Open(1, 0x158, 0x82, 3);
                func_0(1, 3);
                func_0(1, func_0056DC30(work->unk8, work->chara, work->unk1A));
                if (!(work->flags & 0x4000)) {
                    func_0056D5A8(work, 1);
                }
                SosaGuide_Close();
                MSList_Suspend(1);
                work->state = 5;
            } else if (result == 2) {
                SWEF_FadeOut(0x30, 1, 0);
                work->state = 6;
            } else if (result == 3) {
                func_0056D5A8(work, !(work->flags & 0x4000));
                func_0056D638(work);
            } else if (result == 5 || result == 6) {
                func_0056D408(work);
                func_0(work->chara);
                func_6AB368(work->chara);
                func_6AD0E0(work->chara);
                func_00569140(work, sel, -1);
            }
        }
        break;
    case 5:
        if (func_0056CAF8(work)) {
            result = work->result;
            if (result == 1) {
                work->flags2 |= 1;
                func_0056DD80(work->unk8, work->chara, work->unk1A);
                func_0(work->chara);
                MSList_Refresh();
                func_00569140(work, work->unk1A, -1);
                func_0(0, func_0056D898());
                func_0(1, func_0056DC30(work->unk8, work->chara, work->unk1A));
            } else if (result != 2) {
                break;
            }
            Kakunin2_Close();
            func_0(1);
            if (work->flags & 0x2000) {
                SosaGuide_Open(3);
            } else if (work->flags & 0x4000) {
                func_0056D5A8(work, 0);
            }
            func_0(0);
            func_6AD110();
            MSList_Suspend(0);
            MSList_ButtonMode(2);
            work->state = 4;
        }
        break;
    case 6:
        if (SWEF_FadeSync() == 0) {
            func_0();
            func_6AB3B0();
            func_6AD128();
            func_0056D3C8(work);
            if (work->flags & 0x4000) {
                func_0056D5A8(work, 0);
            }
            work->state = 7;
        }
        break;
    case 7:
        if (MSDispWindow_GetStat() == 0) {
            func_6A9B10(D_00598FA8[work->unk6].msg[work->unkC], NULL);
            FMAP_TaskDispOn();
            SWEF_FadeIn(0x30, 1, 0);
            ESEF_LFilterSetDispChunk(1);
            func_0056D478(work);
            MSList_Suspend(1);
            work->state = 8;
            goto list_on;
        }
        break;
    case 8:
        if (SWEF_FadeSync() == 0) {
            MSList_Suspend(0);
            work->state = 0;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/func_00569140.c */
/* Shows the status values of the selected unit, or the values it would have with part itemNo in the current slot. */
void func_00569140(BmapPartsShopWork *work, s32 arg1, s32 itemNo)
{
    s32 status[7];
    TownPartsHenkoParam param;
    s32 out[8];
    u16 buf[16];
    s32 chara;
    register s16 msNo;

    func_0056DC78(work->chara, arg1, itemNo, status);
    if (itemNo >= 0 && func_0056DEE8(work->chara, work->slot, itemNo, NULL) == -1) {
        func_0056E1C8(work, work->chara, work->slot, itemNo, buf, 0, 0, 1);
        chara = (u16)work->chara;
        __asm__ ("" : "+r"(chara));
        msNo = ((s16)chara < 0) ? ~chara : chara;

        param.msNo = msNo;
        param.kind = (u32)(chara & 0xFFFF) >> 15;
        param.slot = work->slot;
        param.unk8 = (s32)&buf[1];
        param.newItemNo = itemNo;
        TownNaibu_GetPartsHenkaryo(&param, out);
        status[0] = out[1];
        status[1] = out[3];
        status[2] = out[4];
        status[3] = out[5];
        status[4] = out[6];
        status[5] = out[2];
        status[6] = out[0];
    }
    func_6AD0B0((s16)status[6], (s16)status[0], (s16)status[5], (s16)status[1], (s16)status[3], (s16)status[2], (s16)status[4]);
}

/* from ovl/bmap/work/recovered/func_00569278.c */
/* Parts shop state machine: pick a unit, open its parts list, try on and buy parts. */
s32 func_00569278(BmapPartsShopWork *work)
{
    BmapMsgParam param;
    u16 buf[16];
    register u16 *items __asm__("$18");
    register s16 error __asm__("$16");
    s32 itemNo;
    s32 msg;
    s32 ofs;

    switch (work->state) {
    case 0:
        if (func_0056CBE8(work)) {
            s32 result = work->result;
            if (result == 1) {
                work->chara = work->cursor;
                if (work->cancel < 0) {
                    MSList_Bright(50);
                    param.no = work->chara;
                    param.arg = 0xFFFF;
                    func_6BDB50(0x25, &param);
                    work->state = 12;
                } else {
                    SWEF_FadeOut(0x30, 1, 0);
                    work->state = 2;
                }
            } else if (result == 2) {
                MSList_Close();
                work->unk0 = result;
                work->state = 0;
                return 1;
            } else if (result == 3) {
                work->chara = work->cursor;
                TMENU_StatusWinOpen(work->chara);
                work->state = 1;
            msgoff:
                func_0056D4A8(work);
                ShopMenu_Disp(0);
                MSF_MsgOff(work->msgId);
                return 1;
            } else {
                return 1;
            }
        }
        break;
    case 12:
        func_6BDBF8(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        func_6BDBD8();
        MSList_Bright(100);
        goto resume;
    case 1:
        func_0056CE88(work);
        if (work->result == 2) {
            TMENU_StatusWinClose();
            work->state = 0;
            func_0056D478(work);
        msgon:
            ShopMenu_Disp(1);
            ShopMenu_Refresh();
            ofs = (work->flags2 & 2) ? 5 : 4;
            MSF_MsgOn(work->msgId, work->msgBase + ofs);
        }
        return 1;
    case 2:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        FMAP_TaskDispOff();
        if (work->unk4 == 2) {
            FMAP_TaskSleepOn();
            FMAP_MsFree();
            work->msFreed = 1;
        }
        func_6AE808(work->chara, 8, 0x38, 1);
        func_6ACFE0(work->chara, 8, 0x12B, 1);
        func_00569140(work, -1, -1);
        func_0056D370(work, 1);
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(0);
        func_6A9B10(0x3C, NULL);
        work->state = 3;
        goto msgoff;
    case 3:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        work->state = 4;
        break;
    case 4: {
        s32 result;

        func_6AE930(&work->result);
        msg = work->cursor - 3;
        if (msg < 0) {
            msg = 0;
        }
        func_6A9B10(msg + 0x3C, NULL);
        func_00569140(work, -1, -1);
        func_0056CFD0(work);
        result = work->result;
        if (result == 1) {
            work->slot = work->cursor;
            PartsList_Open(work->slot, work->chara, 3);
            SosaGuide_Close();
            MSList_Suspend(1);
            work->state = 5;
        } else if (result == 2) {
            SWEF_FadeOut(0x30, 1, 0);
            work->state = 7;
        } else if (result == 3) {
            func_0056D638(work);
            return 1;
        } else if (result == 5 || result == 6) {
            func_0056D408(work);
            func_6AE8D8(work->chara);
            func_6AD0E0(work->chara);
            func_00569140(work, -1, -1);
            return 1;
        } else if (result == 10) {
            func_6BE020(0x24, NULL);
            SosaGuide_Close();
            MSList_Suspend(1);
            func_6AEB50();
            func_6AD0F8();
            work->state = 11;
        } else {
            return 1;
        }
        break;
    }
    case 5:
        itemNo = PartsList_GetSelectItem();
        func_6A9B10(func_0056C968(itemNo), NULL);
        func_00569140(work, -1, itemNo);
        if (func_0056D030(work)) {
            s32 result = work->result;
            if (result == 1) {
                if (work->cursor < 0) {
                    goto close;
                }
                {
                    register u16 *arg __asm__("$7");
                    s32 character;
                    register s32 item __asm__("$2");
                    arg = buf;
                    __asm__ ("" : "+r"(arg));
                    character = work->chara;
                    item = (u16)work->cursor;
                    __asm__ ("" : "+r"(item));
                    items = arg;
                    __asm__ ("" : : "r"(items) : "memory");
                    work->itemNo = item;
                    __asm__ volatile ("" :  : "r"(arg));
                    error = func_0056DEE8(character, work->slot, (u16)item, arg);
                }
                work->errMsg = error;
                work->flags &= ~1;
                if (work->errMsg == -1) {
                    work->flags2 |= 2;
                    work->errMsg = func_0056E1C8(work, work->chara, work->slot, work->itemNo, items, 1, 0, 0);
                    if (work->errMsg == -1) {
                        goto refresh;
                    }
                    work->flags |= 1;
                }
                PartsList_SetBright(50);
                func_6BDB50(work->errMsg, (BmapMsgParam *)items);
                work->state = 6;
            } else if (result == 2) {
            close:
                PartsList_Close();
            back:
                func_6AEB68();
                if (work->flags & 0x2000) {
                    SosaGuide_Open(3);
                }
                MSList_Suspend(0);
                MSList_ButtonMode(2);
                work->state = 4;
            } else {
                return 1;
            }
        }
        break;
    case 6:
        func_6BDBF8(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        PartsList_SetBright(100);
        func_6BDBD8();
        if (work->flags & 1) {
            func_0056E1C8(work, work->chara, work->slot, work->itemNo, NULL, 1, 1, 0);
        refresh:
            MSDispWindow_Refresh();
            func_00569140(work, -1, -1);
            goto close;
        }
        PartsInfoPanel_Suspend(0);
        work->state = 5;
        break;
    case 7:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        func_6AEB98();
        func_6AD128();
        func_0056D3C8(work);
        work->state = 8;
        break;
    case 8:
        if (MSDispWindow_GetStat() != 0) {
            return 1;
        }
        if (work->msFreed) {
            FMAP_TaskSleepOff();
            FMAP_MsReload();
        }
        work->state = 9;
        break;
    case 9:
        if (work->msFreed != 0 && FMAP_chkMsReloadIsEnd() == 0) {
            return 1;
        }
        work->msFreed = 0;
        func_6A9B10(D_00598FA8[work->unk6].msg[work->unkC], NULL);
        FMAP_TaskDispOn();
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(1);
        func_0056D478(work);
        MSList_Suspend(1);
        work->state = 10;
        goto msgon;
    case 10:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
    resume:
        MSList_Suspend(0);
        work->state = 0;
        break;
    case 11:
        func_6BE0F0(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        func_6BE0D0();
        func_6AD110();
        if (work->result == 1) {
            work->unk56 = 6;
            work->unk58 = 0x100;
            func_0056E680(work);
            func_00569140(work, -1, -1);
        }
        goto back;
    }
    return 1;
}

/* from ovl/bmap/work/n119/func_005699B0.c */
/* Weapon shop state machine: pick a unit, open its weapon list and change its weapons. */
s32 func_005699B0(BmapPartsShopWork *work)
{
    BmapMsgParam param;
    s32 ofs;

    switch (work->state) {
    case 0:
        if (func_0056CBE8(work)) {
            s32 result = work->result;
            if (result == 1) {
                work->chara = work->cursor;
                if (work->cancel < 0) {
                    MSList_Bright(50);
                    param.no = work->chara;
                    param.arg = 0xFFFF;
                    func_6BDB50(0x26, &param);
                    work->state = 9;
                } else {
                    SWEF_FadeOut(0x30, 1, 0);
                    work->state = 2;
                }
            } else if (result == 2) {
                MSList_Close();
                work->unk0 = result;
                work->state = 0;
                return 1;
            } else if (result == 3) {
                work->chara = work->cursor;
                TMENU_StatusWinOpen(work->chara);
                work->state = 1;
            msgoff:
                func_0056D4A8(work);
                ShopMenu_Disp(0);
                MSF_MsgOff(work->msgId);
                return 1;
            } else {
                return 1;
            }
        }
        break;
    case 9:
        func_6BDBF8(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        func_6BDBD8();
        MSList_Bright(100);
        goto resume;
    case 1:
        func_0056CE88(work);
        if (work->result == 2) {
            TMENU_StatusWinClose();
            work->state = 0;
            func_0056D478(work);
        msgon:
            ShopMenu_Disp(1);
            ShopMenu_Refresh();
            ofs = (work->flags2 & 4) ? 7 : 6;
            MSF_MsgOn(work->msgId, work->msgBase + ofs);
        }
        return 1;
    case 2:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        FMAP_TaskDispOff();
        func_0(work->chara, 3);
        func_0(1);
        func_0056D370(work, 1);
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(0);
        func_6A9B10(0x43, NULL);
        work->state = 3;
        goto msgoff;
    case 3:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        func_0(0);
        work->state = 4;
        break;
    case 4: {
        s32 result;

        func_6A9B10(func_0() + 0x43, NULL);
        if (func_0056D0B0(work) == 0) {
            break;
        }
        result = work->result;
        if (result == 1) {
            work->slot = work->cursor;
            func_0(3);
            SosaGuide_Close();
            MSList_Suspend(1);
            work->state = 5;
        } else if (result == 2) {
            SWEF_FadeOut(0x30, 1, 0);
            work->state = 6;
        } else if (result == 3) {
            func_0056D638(work);
            return 1;
        } else if (result == 5 || result == 6) {
            func_0056D408(work);
            func_0(work->chara);
            return 1;
        } else {
            return 1;
        }
        break;
    }
    case 5:
        if (func_0056D178(work)) {
            s32 result = work->result;
            if (result == 1) {
                work->flags2 |= 4;
                func_0056ED10(work->chara, work->slot, work->cursor);
                func_0(work->chara);
                MSDispWindow_Refresh();
                goto close;
            } else if (result == 2) {
            close:
                func_0();
                func_0(0);
                if (work->flags & 0x2000) {
                    SosaGuide_Open(3);
                }
                MSList_Suspend(0);
                MSList_ButtonMode(2);
                work->state = 4;
            } else {
                return 1;
            }
        }
        break;
    case 6:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        func_0();
        func_0056D3C8(work);
        work->state = 7;
        break;
    case 7:
        if (MSDispWindow_GetStat() != 0) {
            return 1;
        }
        func_6A9B10(D_00598FA8[work->unk6].msg[work->unkC], NULL);
        FMAP_TaskDispOn();
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(1);
        func_0056D478(work);
        MSList_Suspend(1);
        work->state = 8;
        goto msgon;
    case 8:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
    resume:
        MSList_Suspend(0);
        work->state = 0;
        break;
    }
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00569E28);

/* from ovl/bmap/work/recovered/func_0056A098.c */
/* Map menu pilot list step: pick a pilot, then an MS to put it in (swap pilots between MS, reloading models if needed). */
s32 func_0056A098(MnmfMapMenuWork *work)
{
    BmapMsgParam pilotParam;
    BmapMsgParam msParam;
    BmapMsgParam32 swapParam;
    register s32 swapResult __asm__("$17");
    register s32 *selection __asm__("$5");
    register s32 msgBase __asm__("$4");
    s32 selectedPilot;
    s32 pilot;
    s32 result;
    s32 msg;
    s16 pilotMs;

    switch (work->step) {
    case 0:
        if (func_0056CCE8(work) == 0) {
            break;
        }
        result = work->unk20;
        if (result == 1) {
            work->unk10 = work->unk24;
            if (work->unk28 < 0) {
                PilotList_Bright(50);
                pilotParam.no = work->unk10;
                pilotParam.arg = 0xFFFF;
                func_6BDB50(0x28, &pilotParam);
                work->step = 6;
            } else {
                MSList_Open(4, work->unk10, 3);
                PilotList_Disp(0);
                MSF_MsgOn(work->unk44, work->unk48 + 12);
                work->step = 2;
            }
        } else if (result == 2) {
            PilotList_Close();
            work->mode = result;
            work->step = 0;
            return 1;
        } else if (result == 3) {
            work->unk10 = work->unk24;
            TMENU_StatusWinOpen(func_0056D8A8(work->unk10));
            func_0056D508(work);
            work->unk40 |= 0x400;
        status_open:
            work->step = 1;
            ShopMenu_Disp(0);
            MSF_MsgOff(work->unk44);
            return 1;
        } else {
            return 1;
        }
        break;
    case 6:
        func_6BDBF8(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BDBD8();
            PilotList_Bright(100);
            PilotList_Suspend(0);
            work->step = 0;
            break;
        }
        return 1;
    case 1:
        func_0056CE88(work);
        if (work->unk20 != 2) {
            return 1;
        }
        TMENU_StatusWinClose();
        work->unk40 &= ~0x400;
    list_resume:
        ShopMenu_Disp(1);
        ShopMenu_Refresh();
        if (work->unk40 & 0x800) {
            work->unk40 &= ~0x800;
            func_0056D478(work);
            work->step = 2;
            msg = 12;
            goto msg_on;
        } else {
        pilot_resume:
            func_0056D4D8(work);
            work->step = 0;
            msg = (work->unk42 & 0x10) ? 11 : 10;
            goto msg_on;
        }
    case 2:
        if (func_0056CBE8(work) == 0) {
            break;
        }
        if (work->unk20 == 1) {
            work->unkE = work->unk24;
            if (work->unk28 < 0) {
                MSList_Bright(50);
                msParam.no = work->unkE;
                msParam.arg = 0xFFFF;
                func_6BDB50(0x29, &msParam);
                work->step = 7;
                break;
            }
            work->unk50 = func_0056F158(work->unkE);
            if (work->unk50 == -1) {
                if (work->unkE < 0 && func_0056F1F0(work->unk10) != 0) {
                    MSList_Bright(50);
                    swapParam.no = work->unkE;
                    swapParam.arg = 0xFFFF;
                    func_6BE020(0x23, &swapParam);
                    work->step = 4;
                    break;
                }
            swap:
                work->unk42 |= 0x10;
                if (func_0056DB90(work->unk10) == 0) {
                    work->unk4E = 1;
                }
                if (func_0056DB90(work->unkE) == 0) {
                    work->unk4E = 1;
                }
                swapResult = func_0056F1A8(work->unk10, work->unkE);
                if (work->unk4E != 0 && work->map == 2) {
                    FMAP_MsReload();
                    pilot = work->unk10;
                } else {
                    PilotList_Refresh();
                    MSList_Close();
                    PilotList_Disp(1);
                    pilot = work->unk10;
                }
                __asm__ ("" : : "r"(swapResult));
                selection = D_00598920;
                __asm__ ("" : "+r"(selection));
                D_00598920[0] = pilot;
                __asm__ ("" : : "r"(selection));
                /* Fetch the selected pilot between forming and writing the message address. */
                msg = 13;
                __asm__ ("lui %0, %%hi(D_00657078)" : "=r"(msgBase) : "r"(msg));
                __asm__ ("lh %0, %1" : "=r"(selectedPilot) : "m"(work->unk10), "r"(msgBase));
                __asm__ volatile ("sw %0, %%lo(D_00657078)(%1)" : : "r"(msg), "r"(msgBase) : "memory");
                selection[1] = selectedPilot;
            } else {
                msg = 14;
            }
            if (work->unk4E != 0) {
                work->step = 5;
            } else {
                MSF_MsgOn(work->unk44, work->unk48 + msg);
                work->step = 3;
            }
            MSF_MsgSetFlag(work->unk44, 0x20600000, 1);
            return 1;
        } else if (work->unk20 == 2) {
            MSList_Close();
            goto list_resume;
        } else if (work->unk20 == 3) {
            work->unkE = work->unk24;
            TMENU_StatusWinOpen(work->unkE);
            work->step = 1;
            func_0056D4A8(work);
            work->unk40 |= 0x800;
            goto status_open;
        }
        return 1;
    case 7:
        func_6BDBF8(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BDBD8();
            MSList_Bright(100);
            MSList_Suspend(0);
            work->step = 2;
            break;
        }
        return 1;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) != 0) {
            return 1;
        }
        MSF_MsgSetFlag(work->unk44, 0x20600000, 0);
        if (work->unk50 == -1) {
            goto pilot_resume;
        }
        MSList_Suspend(0);
        work->step = 2;
        msg = 12;
    msg_on:
        MSF_MsgOn(work->unk44, work->unk48 + msg);
        return 1;
    case 4:
        func_6BE0F0(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BE0D0();
            MSList_Bright(100);
            if (work->unk20 == 1) {
                goto swap;
            }
            MSList_Suspend(0);
            work->step = 2;
            break;
        }
        return 1;
    case 5:
        if (FMAP_chkMsReloadIsEnd() == 0) {
            return 1;
        }
        work->unk4E = 0;
        PilotList_Refresh();
        MSList_Close();
        PilotList_Disp(1);
        MSF_MsgOn(work->unk44, work->unk48 + D_00657078);
        work->step = 3;
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n120/func_0056A5F0.c */
/* Map menu MS/pilot shop mode: opens the shop menu, waits for a choice and opens the MS or pilot list, or leaves. */
s32 func_0056A5F0(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case -1:
        func_0056CA78(work);
        if (--work->unk1E == 0) {
            work->step = 1;
        }
        break;
    case 0:
        if (work->unkA == 0) {
            ShopMenu_Open((work->menu != 2) ? 2 : 1, work->unk8, 3);
            if (work->unk1E != 0) {
                ShopMenu_Suspend(1);
                work->step = -2;
            }
        } else {
            ShopMenu_Suspend(0);
            ShopMenu_Bright(100);
        }
        if (!(work->unk40 & 0x4000)) {
            func_0056D5A8(work, 1);
        }
        work->unkA = 1;
        MSF_MsgOn(work->unk44, work->unk48 + (work->unk42 != 0));
        work->step++;
        break;
    case 1:
        ShopMenu_Suspend(0);
        work->step++;
    case 2:
        if (func_0056C9F0(work)) {
            if (work->unk20 == 1 && work->unk24 != 2) {
                func_0056A7F8(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 2) {
                func_0056D838(work);
                if (work->unk42 == 0) {
                    MSF_MsgOff(work->unk44);
                    goto leave;
                } else {
                    MSF_MsgOn(work->unk44, work->unk48 + 11);
                    MSF_MsgSetFlag(work->unk44, 0x20000000, 1);
                    work->step++;
                }
            }
        }
        break;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20000000, 0);
        leave:
            work->step = 0;
            work->mode = 1;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n120/func_0056A7F8.c */
/* Opens the list chosen in the MS/pilot shop menu (0: MS list, 1: pilot list), shows its message and switches mode. */
void func_0056A7F8(MnmfMapMenuWork *work, s32 list)
{
    s32 msg;
    s32 mode;

    switch (list) {
    case 0:
        msg = 2;
        mode = 9;
        goto open;
    case 1:
        msg = 4;
        mode = 10;
    open:
        func_0(mode != 9, work->menu != 2, work->unk8, 3);
        ShopMenu_Disp(0);
        break;
    }
    work->unkC = list;
    msg += (work->unk42 >> list) & 1;
    MSF_MsgOn(work->unk44, work->unk48 + msg);
    work->mode = mode;
    work->step = 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056A8B0);

/* from ovl/bmap/work/n121/func_0056ABE0.c */
/* Shop sell mode: pick an item (or a stocked unit), pick the amount, confirm and sell it. */
s32 func_0056ABE0(MnmfMapMenuWork *work)
{
    s32 stock;
    s32 price;
    s32 msg;
    u8 exist;
    u8 enable;

    switch (work->step) {
    case 0:
        func_6A9B10(func_0056C968(func_0()), NULL);
        if (func_0056D1F8(work)) {
            if (work->unk20 == 1) {
                work->unk12 = work->unk24;
                MSF_MsgOn(work->unk44, work->unk48 + 7);
                work->step = 1;
            } else if (work->unk20 == 2) {
                func_0();
                ShopMenu_Disp(1);
                ShopMenu_Refresh();
                work->step = 0;
                work->mode = 8;
                return 0;
            }
        }
        break;
    case 1:
        if (func_0056D2F8(work)) {
            if (work->unk20 == 1) {
                work->unk1C = work->unk24;
                Kakunin2_Open(0, 0x186, 0x110, 3);
                stock = func_0();
                if (stock >= 0) {
                    D_00598920[0] = TownNaibu_GetStockUnitSellPrice(stock);
                } else {
                    price = TownNaibu_GetSellPrice(work->unk12, work->unk8) * work->unk1C;
                    D_00598920[0] = price;
                }
                MSF_MsgOn(work->unk44, work->unk48 + 9);
                work->step = 2;
            } else if (work->unk20 == 2) {
                goto back;
            }
        }
        break;
    case 2:
        if (func_0056CAF8((BmapPartsShopWork *)work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                work->unk42 |= 2;
                stock = func_0();
                if (stock >= 0) {
                    TownNaibu_SellStokcUnit(stock);
                } else {
                    TownNaibu_SellItem(work->unk12, work->unk1C, D_00598920[0]);
                }
                work->unk56 = 2;
                work->unk58 = 0x102;
                func_0();
                func_0(0, func_0056D898());
                MSF_MsgOn(work->unk44, work->unk48 + 10);
                MSF_MsgSetFlag(work->unk44, 0x20600000, 1);
                work->step = 3;
            } else if (work->unk20 == 2) {
                func_0(0);
                MSF_MsgOn(work->unk44, work->unk48 + 7);
                work->step = 1;
            }
        }
        break;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20600000, 0);
            TownNaibu_TopMenuSelectChk(work->menu == 2 ? 1 : 2, work->unk8, &exist, &enable);
            if (enable & 2) {
                func_0();
            back:
                func_0(0);
                msg = (work->unk42 & 2) ? 5 : 4;
                MSF_MsgOn(work->unk44, work->unk48 + msg);
                work->step = 0;
            } else {
                func_0();
                ShopMenu_Disp(1);
                ShopMenu_Refresh();
                work->step = 0;
                work->mode = 8;
                return 0;
            }
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n121/func_0056AEE0.c */
/* Inn (yadoya) mode: opens the inn menu, waits for a choice and runs it or leaves. */
s32 func_0056AEE0(MnmfMapMenuWork *work)
{
    s32 credit[2];

    switch (work->step) {
    case -1:
        func_0056CA78(work);
        if (--work->unk1E == 0) {
            work->step = 1;
        }
        break;
    case 0:
        if (work->unk40 & 8) {
            ShopMenu_Close();
            work->step = 2;
            goto quit_msg;
        }
        if (work->unkA == 0) {
            ShopMenu_Open(0, work->unk8, 3);
            TownNaibu_GetYadoyaCredit(work->unk8, credit);
            work->unk40 &= ~0x10;
            if (credit[0] <= 0 && credit[1] <= 0) {
                work->unk40 |= 0x10;
            }
            if (work->unk1E != 0) {
                ShopMenu_Suspend(1);
                work->step = -2;
            }
        } else {
            ShopMenu_Suspend(0);
            ShopMenu_Bright(100);
        }
        if (!(work->unk40 & 0x4000)) {
            func_0056D5A8(work, 1);
        }
        work->unkA = 1;
        MSF_MsgOn(work->unk44, work->unk48);
        work->step++;
        break;
    case 1:
        ShopMenu_Suspend(0);
        work->step++;
    case 2:
        if (func_0056C9F0(work)) {
            if (work->unk20 == 1 && work->unk24 != 5) {
                func_0056B120(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 5) {
                func_0056D838(work);
                if (work->unk42 == 0) {
                    MSF_MsgOff(work->unk44);
                    goto leave;
                } else {
                quit_msg:
                    MSF_MsgOn(work->unk44, work->unk48 + 9);
                    MSF_MsgSetFlag(work->unk44, 0x20000000, 1);
                    work->step++;
                }
            }
        }
        break;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20000000, 0);
        leave:
            work->step = 0;
            work->mode = 1;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n121/func_0056B120.c */
/* Starts the inn menu entry chosen (stay, rest, leave, add/remove guests), shows its message and switches mode. */
void func_0056B120(MnmfMapMenuWork *work, s32 menu)
{
    s32 msg;
    s32 mode;

    switch (menu) {
    case 0:
        msg = 0;
        if (func_0056F280(work->unk8)) {
            msg = 1;
            mode = 12;
            goto confirm;
        }
        break;
    case 1:
        msg = 1;
        if (func_0056F2C8(work->unk8)) {
            msg = 2;
            mode = 13;
        confirm:
            Kakunin2_Open(0, 0x186, 0x110, 3);
        }
        break;
    case 2:
        msg = -1;
        mode = 14;
        SWEF_FadeOut(0x30, 1, 0);
        break;
    case 3:
        msg = 3;
        mode = 15;
        goto open_list;
    case 4:
        msg = 6;
        mode = 16;
    open_list:
        MemberList_Open(mode != 15, 3);
        ShopMenu_Disp(0);
        func_0056D5A8(work, 0);
        break;
    }
    work->unkC = menu;
    if (msg >= 0) {
        MSF_MsgOn(work->unk44, work->unk48 + msg);
    }
    work->mode = mode;
    work->step = 0;
}

/* from ovl/bmap/work/n122/func_0056B258.c */
/* Map menu save mode: confirms, fades out, waits for the jingle, then runs the save confirmation and returns to the map. */
s32 func_0056B258(MnmfMapMenuWork *work)
{
    s32 stat;

    switch (work->step) {
    case 0:
        if (func_0056CAF8(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (!(work->unk40 & 0x10)) {
                    work->unk56 = 2;
                    work->unk58 = 0x102;
                }
                SWEF_FadeOut(0x1C, 1, 0);
                if (CMMV_hbgm_plane >= 0) {
                    SNDDRV_StopSound(CMMV_hbgm_plane);
                }
                work->step = 1;
            } else if (work->unk20 == 2) {
                work->step = 0;
                work->mode = 11;
                return 0;
            }
        }
        break;
    case 1:
        if (SWEF_FadeSync() == 0) {
            SNDDRV_StartSound(0x45);
            work->unk42 |= 1;
            func_0056F310(work->unk8);
            work->unk54 = 60;
            work->step = 2;
        }
        break;
    case 2:
        if (SNDDRV_GetStat(0x45) == 4) {
            if (EvtGetHensu(0x12) != -1) {
                work->unk40 |= 0x80;
                func_0056D838(work);
                MSF_MsgOff(work->unk44);
                work->step = 0;
                work->mode = 1;
                return 0;
            }
            if (CMMV_hbgm_plane >= 0) {
                SNDDRV_StartSound(CMMV_hbgm_plane);
            }
            SWEF_FadeIn(0xFF, 1, 0);
            func_0056D7C8(work, 1);
            ESEF_LFilterSetDispChunk(0);
            FMAP_TaskDispOff();
            SL_StartSaveKakunin();
            SL_SaveKakuninPadOn();
            work->step = 3;
        }
        break;
    case 3:
        stat = SL_GetSaveKakuninStat();
        if (stat != 0) {
            if (stat == 1) {
                work->unk40 |= 0x40;
            }
            SL_EndSaveKakunin();
            SWEF_FadeOut(0xFF, 1, 0);
            work->step = 4;
        }
        break;
    case 4:
        if (SWEF_FadeSync() == 0) {
            if (!(work->unk40 & 0x40)) {
                work->unk40 |= 8;
                FMAP_TaskDispOn();
                ESEF_LFilterSetDispChunk(1);
                SWEF_FadeIn(0x30, 1, 0);
                work->step = 5;
            } else {
                work->step = 0;
                work->mode = 14;
            }
        }
        break;
    case 5:
        if (SWEF_FadeSync() == 0) {
            work->step = 0;
            work->mode = 11;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/func_0056B4E8.c */
s32 func_0056B4E8(MnmfMapMenuWork *work)
{
    s32 stat;

    switch (work->step) {
    case 0:
        if (func_0056CAF8((BmapPartsShopWork *)work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (!(work->unk40 & 0x10)) {
                    work->unk56 = 2;
                    work->unk58 = 0x102;
                }
                SWEF_FadeOut(0x1C, 1, 0);
                if (CMMV_hbgm_plane >= 0) {
                    SNDDRV_StopSound(CMMV_hbgm_plane);
                }
                work->step = 1;
            } else if (work->unk20 == 2) {
                work->step = 0;
                work->mode = 11;
                return 0;
            }
        }
        break;
    case 1:
        if (SWEF_FadeSync() == 0) {
            SNDDRV_StartSound(0x45);
            work->unk42 |= 2;
            func_0056F368(work->unk8);
            work->unk54 = 60;
            work->step = 2;
        }
        break;
    case 2:
        if (SNDDRV_GetStat(0x45) == 4) {
            if (EvtGetHensu(0x12) != -1) {
                work->unk40 |= 0x80;
                func_0056D838(work);
                MSF_MsgOff(work->unk44);
                work->step = 0;
                work->mode = 1;
                return 0;
            }
            if (CMMV_hbgm_plane >= 0) {
                SNDDRV_StartSound(CMMV_hbgm_plane);
            }
            SWEF_FadeIn(0xFF, 1, 0);
            func_0056D7C8(work, 1);
            ESEF_LFilterSetDispChunk(0);
            FMAP_TaskDispOff();
            SL_StartSaveKakunin();
            SL_SaveKakuninPadOn();
            work->step = 3;
        }
        break;
    case 3:
        stat = SL_GetSaveKakuninStat();
        if (stat != 0) {
            if (stat == 1) {
                work->unk40 |= 0x40;
            }
            SL_EndSaveKakunin();
            SWEF_FadeOut(0xFF, 1, 0);
            work->step = 4;
        }
        break;
    case 4:
        if (SWEF_FadeSync() == 0) {
            if (!(work->unk40 & 0x40)) {
                work->unk40 |= 8;
                FMAP_TaskDispOn();
                ESEF_LFilterSetDispChunk(1);
                SWEF_FadeIn(0x30, 1, 0);
                work->step = 5;
            } else {
                work->step = 0;
                work->mode = 14;
            }
        }
        break;
    case 5:
        if (SWEF_FadeSync() == 0) {
            work->step = 0;
            work->mode = 11;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n122/func_0056B778.c */
/* Map menu game-save mode: stores the player position in the save data, runs the save screen and returns to the menu. */
s32 func_0056B778(MnmfMapMenuWork *work)
{
    FmapPlayerWork *player;
    s16 fmapNo;
    u16 kind;
    GlbData *glb;

    switch (work->step) {
    case 0:
        if (SWEF_FadeSync() == 0) {
            if (!(work->unk40 & 0x40)) {
                func_0056D7C8(work, 1);
                ESEF_LFilterSetDispChunk(0);
                FMAP_TaskDispOff();
            } else {
                work->unk40 |= 8;
            }
            work->unk40 &= ~0x40;
            player = FMAP_PlayerWorkGet();
            glb = GLB_DATA;
            *(f32 *)&glb->unk2257C[0] = player->pos[0];
            *(f32 *)&glb->unk2257C[1] = player->pos[1];
            *(f32 *)&glb->unk2257C[2] = player->pos[2];
            *(f32 *)&glb->unk22588[0] = player->rot[0];
            *(f32 *)&glb->unk22588[1] = player->rot[1];
            *(f32 *)&glb->unk22588[2] = player->rot[2];
            FMAP_getMapAreaNo(glb->unk2257A, &fmapNo, NULL, (s16 *)&kind);
            SL_StartGameDataSave(kind, fmapNo);
            SL_GameDataSavePadOn();
            SWEF_FadeIn(0xFF, 1, 0);
            work->step = 1;
        }
        break;
    case 1:
        if (SL_GetGameDataSaveStat() != 0) {
            SL_EndGameDataSave();
            FMAP_TaskDispOn();
            SWEF_FadeIn(0x30, 1, 0);
            ESEF_LFilterSetDispChunk(1);
            if (!(work->unk40 & 8)) {
                func_0056D748(work, 1);
                ShopMenu_Bright(100);
                func_6A9B10(D_00598FA8[work->menu].msg[work->unkC], NULL);
            }
            work->step = 2;
        }
        break;
    case 2:
        if (SWEF_FadeSync() == 0) {
            work->step = 0;
            work->mode = 11;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n122/func_0056B970.c */
/* Map menu "remove member" mode: picks a party member, confirms and removes it, or shows its status. */
s32 func_0056B970(MnmfMapMenuWork *work)
{
    s32 i;
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_0056CDB8(work)) {
            if (work->unk20 == 1) {
                work->unk10 = work->unk24;
                for (i = 0; i < 6 && GLB_DATA->unkB89[i] != 0xFF; i++) {
                }
                if (i == 6) {
                    work->unk28 = -1;
                }
                if (work->unk28 < 0) {
                    msg = 5;
                    MSF_MsgSetFlag(work->unk44, 0x20600000, 1);
                    work->step = 4;
                } else {
                    Kakunin2_Open(0, 0x186, 0x110, 3);
                    msg = 4;
                    D_00598920[0] = work->unk10;
                    work->step = 2;
                }
                MSF_MsgOn(work->unk44, work->unk48 + msg);
            } else if (work->unk20 == 2) {
                MemberList_Close();
            leave:
                ShopMenu_Disp(1);
                ShopMenu_Refresh();
                work->step = 0;
                work->mode = 11;
                return 0;
            } else if (work->unk20 == 3) {
                work->unk10 = work->unk24;
                TMENU_StatusWinOpen(func_0056D8A8(work->unk10));
                func_0056D568(work, 1);
                work->unk40 |= 0x100;
                MSF_MsgOff(work->unk44);
                work->step = 1;
            }
        }
        break;
    case 1:
        func_0056CE88(work);
        if (work->unk20 == 2) {
            TMENU_StatusWinClose();
            work->unk40 &= ~0x100;
        back:
            func_0056D538(work);
            MSF_MsgOn(work->unk44, work->unk48 + 3);
            func_6A9B10(0x34, NULL);
            work->step = 0;
        }
        break;
    case 2:
        if (func_0056CAF8(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (func_0056F3C0(work->unk10) == 0) {
                    work->unk40 |= 0x200;
                    MemberList_Close();
                } else {
                    MemberList_Refresh();
                }
                CHARFACE_LoadStart();
                work->step = 3;
            } else if (work->unk20 == 2) {
                goto back;
            }
        }
        break;
    case 3:
        if (CHARFACE_IsEndLoad()) {
            if (work->unk40 & 0x200) {
                work->unk40 &= ~0x200;
                goto leave;
            }
            goto back;
        }
        break;
    case 4:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20600000, 0);
            goto back;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n122/func_0056BC50.c */
/* Map menu "add member" mode: picks a character, confirms and adds it to the party, or shows its status. */
s32 func_0056BC50(MnmfMapMenuWork *work)
{
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_0056CDB8(work)) {
            if (work->unk20 == 1) {
                work->unk10 = work->unk24;
                if (work->unk28 < 0) {
                    msg = 8;
                    MSF_MsgSetFlag(work->unk44, 0x20600000, 1);
                    work->step = 3;
                } else {
                    Kakunin2_Open(0, 0x186, 0x110, 3);
                    msg = 7;
                    work->step = 2;
                }
                D_00598920[0] = work->unk10;
                MSF_MsgOn(work->unk44, work->unk48 + msg);
            } else if (work->unk20 == 2) {
                MemberList_Close();
                ShopMenu_Disp(1);
                ShopMenu_Refresh();
                work->step = 0;
                work->mode = 11;
                return 0;
            } else if (work->unk20 == 3) {
                work->unk10 = work->unk24;
                TMENU_StatusWinOpen(func_0056D8A8(work->unk10));
                func_0056D568(work, 1);
                work->unk40 |= 0x100;
                MSF_MsgOff(work->unk44);
                work->step = 1;
            }
        }
        break;
    case 1:
        func_0056CE88(work);
        if (work->unk20 == 2) {
            TMENU_StatusWinClose();
            work->unk40 &= ~0x100;
        back:
            func_0056D538(work);
            MSF_MsgOn(work->unk44, work->unk48 + 6);
            func_6A9B10(0x35, NULL);
            work->step = 0;
        }
        break;
    case 2:
        if (func_0056CAF8(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                func_0056F400(work->unk10);
                MemberList_Refresh();
                CHARFACE_DelTexture();
                goto back;
            } else if (work->unk20 == 2) {
                goto back;
            }
        }
        break;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20600000, 0);
            goto back;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n123/func_0056BEA8.c */
/* Map menu shop-counter mode: blur-in effect, opens the shop menu, waits for a choice and opens the chosen sub menu or leaves. */
s32 func_0056BEA8(MnmfMapMenuWork *work)
{
    s32 i;

    switch (work->step) {
    case -1:
        func_0056CA78(work);
        if (--work->unk1E == 0) {
            work->step = 3;
        }
        break;
    case 0:
        if (work->unkA == 0) {
            for (i = 0; i < 6; i++) {
                if (func_694780(i) == 1) {
                    func_694950(i, func_694880(i) - func_6947F8(i));
                } else {
                    break;
                }
            }
            SWEF_BlurStart(0x10);
            SNDDRV_StartSound(0x129);
            work->unk52 = 0x28;
            work->step++;
        } else {
            work->step = 2;
        }
        break;
    case 1:
        if (work->unk52 != 0) {
            work->unk52--;
        } else {
            work->step++;
        }
        break;
    case 2:
        if (work->unkA == 0) {
            ShopMenu_Open(5, work->unk8, 3);
            if (work->unk1E != 0) {
                ShopMenu_Suspend(1);
                func_6A97A0(-1, NULL);
                SNDDRV_StartSound(0x132);
                work->step = -2;
            }
        } else {
            ShopMenu_Suspend(0);
            ShopMenu_Bright(100);
        }
        work->unkA = 1;
        MSF_MsgOn(work->unk44, work->unk48);
        work->step++;
        break;
    case 3:
        ShopMenu_Suspend(0);
        work->step++;
    case 4:
        if (func_0056C9F0(work)) {
            if (work->unk20 == 1 && work->unk24 != 5) {
                func_0056C150(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 5) {
                func_0056D838(work);
                if (work->unk42 == 0) {
                    MSF_MsgOff(work->unk44);
                    goto leave;
                } else {
                    MSF_MsgOn(work->unk44, work->unk48 + 9);
                    MSF_MsgSetFlag(work->unk44, 0x20000000, 1);
                    work->step++;
                }
            }
        }
        break;
    case 5:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20000000, 0);
        leave:
            work->step = 0;
            work->mode = 1;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n123/func_0056C150.c */
/* Map menu: switches to sub menu `menu` (opens the member list or fades out first), shows its help message. */
void func_0056C150(MnmfMapMenuWork *work, s32 menu)
{
    s32 msg;
    s32 mode;

    switch (menu) {
    case 2:
        msg = -1;
        mode = 0x12;
        SWEF_FadeOut(0x30, 1, 0);
        break;
    case 3:
        msg = 3;
        mode = 0x13;
        goto open_list;
    case 4:
        msg = 6;
        mode = 0x14;
    open_list:
        MemberList_Open(mode != 0x13, 3);
        ShopMenu_Disp(0);
        break;
    }
    work->unkC = menu;
    if (msg >= 0) {
        MSF_MsgOn(work->unk44, work->unk48 + msg);
    }
    work->mode = mode;
    work->step = 0;
    work->unk42 |= 1 << menu;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056C240);

/* from ovl/bmap/work/n123/func_0056C420.c */
/* Map menu "remove member" mode (shop variant): picks a party member, confirms and removes it, or shows its status. */
s32 func_0056C420(MnmfMapMenuWork *work)
{
    s32 i;
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_0056CDB8(work)) {
            if (work->unk20 == 1) {
                work->unk10 = work->unk24;
                for (i = 0; i < 6 && GLB_DATA->unkB89[i] != 0xFF; i++) {
                }
                if (i == 6) {
                    work->unk28 = -1;
                }
                if (work->unk28 < 0) {
                    msg = 5;
                    MSF_MsgSetFlag(work->unk44, 0x20600000, 1);
                    work->step = 4;
                } else {
                    Kakunin2_Open(0, 0x186, 0x110, 3);
                    msg = 4;
                    D_00598920[0] = work->unk10;
                    work->step = 2;
                }
                MSF_MsgOn(work->unk44, work->unk48 + msg);
            } else if (work->unk20 == 2) {
            leave:
                MemberList_Close();
                ShopMenu_Disp(1);
                ShopMenu_Refresh();
                work->step = 0;
                work->mode = 0x11;
                return 0;
            } else if (work->unk20 == 3) {
                work->unk10 = work->unk24;
                TMENU_StatusWinOpen(func_0056D8A8(work->unk10));
                func_0056D568(work, 1);
                work->unk40 |= 0x100;
                MSF_MsgOff(work->unk44);
                work->step = 1;
            }
        }
        break;
    case 1:
        func_0056CE88(work);
        if (work->unk20 == 2) {
            TMENU_StatusWinClose();
            work->unk40 &= ~0x100;
        back:
            func_0056D538(work);
            MSF_MsgOn(work->unk44, work->unk48 + 3);
            work->step = 0;
        }
        break;
    case 2:
        if (func_0056CAF8(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (func_0056F3C0(work->unk10) == 0) {
                    work->unk40 |= 0x200;
                    MemberList_Close();
                } else {
                    MemberList_Refresh();
                }
                CHARFACE_LoadStart();
                work->step = 3;
            } else if (work->unk20 == 2) {
                goto back;
            }
        }
        break;
    case 3:
        if (CHARFACE_IsEndLoad()) {
            if (work->unk40 & 0x200) {
                work->unk40 &= ~0x200;
                goto leave;
            }
            goto back;
        }
        break;
    case 4:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20600000, 0);
            goto back;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n123/func_0056C6F0.c */
/* Map menu "add member" mode (shop variant): picks a member, confirms and adds it (reloading the MS models if needed), or shows its status. */
s32 func_0056C6F0(MnmfMapMenuWork *work)
{
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_0056CDB8(work)) {
            if (work->unk20 == 1) {
                work->unk10 = work->unk24;
                if (work->unk28 < 0) {
                    msg = 8;
                    MSF_MsgSetFlag(work->unk44, 0x20600000, 1);
                    work->step = 3;
                } else {
                    Kakunin2_Open(0, 0x186, 0x110, 3);
                    msg = 7;
                    work->step = 2;
                }
                D_00598920[0] = work->unk10;
                MSF_MsgOn(work->unk44, work->unk48 + msg);
            } else if (work->unk20 == 2) {
                MemberList_Close();
                ShopMenu_Disp(1);
                ShopMenu_Refresh();
                work->step = 0;
                work->mode = 0x11;
                return 0;
            } else if (work->unk20 == 3) {
                work->unk10 = work->unk24;
                TMENU_StatusWinOpen(func_0056D8A8(work->unk10));
                func_0056D568(work, 1);
                work->unk40 |= 0x100;
                MSF_MsgOff(work->unk44);
                work->step = 1;
            }
        }
        break;
    case 1:
        func_0056CE88(work);
        if (work->unk20 == 2) {
            TMENU_StatusWinClose();
            work->unk40 &= ~0x100;
        back:
            func_0056D538(work);
            MSF_MsgOn(work->unk44, work->unk48 + 6);
            work->step = 0;
        }
        break;
    case 2:
        if (func_0056CAF8(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (func_0056DB90(work->unk10) == 0) {
                    work->unk4E = 1;
                }
                func_0056F400(work->unk10);
                if (work->unk4E) {
                    FMAP_MsReload();
                    work->step = 4;
                } else {
                    goto refresh;
                }
            } else if (work->unk20 == 2) {
                goto back;
            }
        }
        break;
    case 3:
        if (MSF_MsgGetStatus(work->unk44) == 0) {
            MSF_MsgSetFlag(work->unk44, 0x20600000, 0);
            goto back;
        }
        break;
    case 4:
        if (FMAP_chkMsReloadIsEnd()) {
            work->unk4E = 0;
        refresh:
            MemberList_Refresh();
            CHARFACE_DelTexture();
            goto back;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n123/func_0056C968.c */
/* Returns the message number of the name of item `itemNo` (by item kind), or -1 for no item. */
s32 func_0056C968(s32 itemNo)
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

/* from ovl/bmap/work/n124/func_0056C9F0.c */
/* Shop menu step: updates the help message; once the menu is decided stores the button (1 = ok with cursor row, 0 = cancel, else -1); returns 1 then. */
s32 func_0056C9F0(MnmfMapMenuWork *work)
{
    s32 pos;
    s32 stat;
    s32 button;

    pos = func_0056CA78(work);
    stat = ShopMenu_GetSata();
    if (stat != 2) {
        return 0;
    }
    button = ShopMenu_GetPressButton();
    if (button == 1) {
        work->unk20 = button;
        work->unk24 = pos;
    } else if (button == 0) {
        work->unk20 = stat;
    } else {
        work->unk20 = -1;
    }
    return 1;
}

/* from ovl/bmap/work/n124/func_0056CA78.c */
/* Shop menu: shows the help message of the item under the cursor (row 5 maps to the menu's own entry), returns the cursor row. */
s32 func_0056CA78(MnmfMapMenuWork *work)
{
    s32 pos;

    pos = ShopMenu_GetCurosrPos();
    if (pos == 5) {
        pos = D_00598FA8[work->menu].unk4;
    }
    func_6A9B10(D_00598FA8[work->menu].msg[pos], NULL);
    return pos;
}

/* from ovl/bmap/work/n124/func_0056CAF8.c */
/* Parts shop: waits for the yes/no confirmation; result 1 = yes, 2 = no or cancelled; returns 1 once decided. */
s32 func_0056CAF8(BmapPartsShopWork *work)
{
    s32 stat;
    s32 button;

    stat = Kakunin2_GetStat();
    if (stat != 2) {
        return 0;
    }
    button = Kakunin2_GetPressButton();
    if (button == 1) {
        if (Kakunin2_GetCursorPos() == 0) {
            work->result = button;
        } else {
            work->result = stat;
        }
    } else {
        work->result = stat;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/func_0056CB70.c */
s32 func_0056CB70(BmapPartsShopWork *work)
{
    s32 stat;
    s32 button;

    stat = Kakunin2_GetStat();
    if (stat != 2) {
        return 0;
    }
    button = Kakunin2_GetPressButton();
    if (button == 1) {
        if (Kakunin2_GetCursorPos() == 0) {
            *(s32 *)((u8 *)work + 0xc) = button;
        } else {
            *(s32 *)((u8 *)work + 0xc) = stat;
        }
    } else {
        *(s32 *)((u8 *)work + 0xc) = stat;
    }
    return 1;
}

/* from ovl/bmap/work/n124/func_0056CBE8.c */
/* Parts shop MS list step: help message; triangle (3) or ok (1, with MS number and whether it can be chosen) or cancel; returns 1 once decided. */
s32 func_0056CBE8(BmapPartsShopWork *work)
{
    s32 stat;
    s32 button;

    func_6A9B10(D_00598FA8[work->unk6].msg[work->unkC], NULL);
    if (sys_padTrig[0] & 0x10) {
        work->result = 3;
        work->cursor = MSList_GetMSNo();
        MSList_Suspend(1);
        SNDDRV_StartSound(0xFD);
        return 1;
    }
    stat = MSList_GetSata();
    if (stat != 2) {
        return 0;
    }
    button = MSList_GetPressButton();
    if (button == 1) {
        work->result = button;
        work->cursor = MSList_GetMSNo();
        if (MSList_IsSelect()) {
            work->cancel = 0;
        } else {
            work->cancel = -1;
        }
    } else if (button == 0) {
        work->result = stat;
    } else {
        work->result = -1;
    }
    return 1;
}

/* from ovl/bmap/work/n124/func_0056CCE8.c */
/* Pilot list step: triangle (3) or ok (1, with character number and whether it can be chosen) or cancel; returns 1 once decided. */
s32 func_0056CCE8(MnmfMapMenuWork *work)
{
    s32 stat;
    s32 button;

    if (sys_padTrig[0] & 0x10) {
        work->unk20 = 3;
        work->unk24 = PilotList_GetCharNo();
        PilotList_Suspend(1);
        SNDDRV_StartSound(0xFD);
        return 1;
    }
    stat = PilotList_GetSata();
    if (stat != 2) {
        return 0;
    }
    button = PilotList_GetPressButton();
    if (button == 1) {
        work->unk20 = button;
        work->unk24 = PilotList_GetCharNo();
        if (PilotList_IsSelect()) {
            work->unk28 = 0;
        } else {
            work->unk28 = -1;
        }
    } else if (button == 0) {
        work->unk20 = stat;
    } else {
        work->unk20 = -1;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/func_0056CDB8.c */
s32 func_0056CDB8(MnmfMapMenuWork *work)
{
    s32 stat;
    s32 button;

    if (sys_padTrig[0] & 0x10) {
        work->unk20 = 3;
        work->unk24 = MemberList_GetCharaNo();
        MemberList_Suspend(1);
        SNDDRV_StartSound(0xFD);
        return 1;
    }
    stat = MemberList_GetStat();
    if (stat != 2) {
        return 0;
    }
    button = MemberList_GetPressButton();
    if (button == 1) {
        work->unk20 = button;
        work->unk24 = MemberList_GetCharaNo();
        if (MemberList_IsSelect()) {
            work->unk28 = 0;
        } else {
            work->unk28 = -1;
        }
    } else if (button == 0) {
        work->unk20 = stat;
    } else {
        work->unk20 = -1;
    }
    return 1;
}

/* from ovl/bmap/work/n124/func_0056CE88.c */
/* Status window step: shows the help message of the selected entry; L1/R1 (5/6) switch to the previous/next character. */
void func_0056CE88(BmapPartsShopWork *work)
{
    TMENU_StatusWinGetInfo((KakuninWinInfo *)&work->result);
    func_6A9B10(work->cursor + 8, NULL);
    if (sys_padTrig[0] & 0xC) {
        if (sys_padTrig[0] & 4) {
            work->result = 5;
        } else {
            work->result = 6;
        }
        func_0056D408(work);
        TMENU_StatusWinChangeChara(work->chara);
        func_00569140(work, -1, -1);
    }
}

/* from ovl/bmap/work/n124/func_0056CF08.c */
/* Unused list step (its list calls are unresolved imports): triangle (3), L1/R1 (5/6), or ok (1, with cursor) / cancel; returns 1 once decided. */
s32 func_0056CF08(BmapPartsShopWork *work)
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

/* from ovl/bmap/work/n124/func_0056CFD0.c */
/* Parts list step: triangle (3), L1/R1 (5/6, then calls func_6AEB68) or the list's own result. */
void func_0056CFD0(BmapPartsShopWork *work)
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
        func_6AEB68();
    } else {
        func_6AE930(&work->result);
    }
}

/* from ovl/bmap/work/n125/func_0056D030.c */
/* Polls the parts list: once it has finished, stores the result (1 = item chosen, 2 = cancelled, -1 = other). */
s32 func_0056D030(BmapPartsShopWork *work)
{
    s32 stat;
    s32 button;

    stat = PartsList_GetStat();
    if (stat != 2) {
        return 0;
    }
    button = PartsList_GetPressButton();
    if (button == 1) {
        work->result = button;
        work->cursor = PartsList_GetSelectItem();
    } else if (button == 0) {
        work->result = stat;
    } else {
        work->result = -1;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/func_0056D0B0.c */
s32 func_0056D0B0(BmapPartsShopWork *work)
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

/* from ovl/bmap/work/recovered/func_0056D178.c */
s32 func_0056D178(BmapPartsShopWork *work)
{
    s32 stat;
    s32 button;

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

/* from ovl/bmap/work/n125/func_0056D1F8.c */
/* Polls an (unresolved) list: when it is done stores the result; in menu 1 / mode 9 also reacts to pad buttons. */
s32 func_0056D1F8(MnmfMapMenuWork *work)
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

/* from ovl/bmap/work/n125/func_0056D2F8.c */
/* Polls an (unresolved) list: status 1 = cancelled, status 3 = finished (1 = item chosen, 2 = cancelled, -1 = other). */
s32 func_0056D2F8(MnmfMapMenuWork *work)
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

/* from ovl/bmap/work/n125/func_0056D370.c */
/* Opens the MS display window for the current unit and the button guide. */
void func_0056D370(BmapPartsShopWork *work, s32 on)
{
    MSDispWindow_Open(3);
    MSDispWindow_SetUnitNo(work->chara);
    MSDispWindow_Rotation(on);
    work->flags |= 0x2000;
    SosaGuide_Open(3);
}

/* from ovl/bmap/work/n125/func_0056D3C8.c */
/* Closes the MS display window and, if it was opened with it, the button guide. */
void func_0056D3C8(BmapPartsShopWork *work)
{
    MSDispWindow_Close();
    if (work->flags & 0x2000) {
        work->flags &= ~0x2000;
        SosaGuide_Close();
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056D408);

/* from ovl/bmap/work/n125/func_0056D478.c */
/* Shows the MS list, resumes it and sets button mode 1. */
void func_0056D478(BmapPartsShopWork *work)
{
    MSList_Disp(1);
    MSList_Suspend(0);
    MSList_ButtonMode(1);
}

/* from ovl/bmap/work/n125/func_0056D4A8.c */
/* Hides the MS list, keeps it active and sets button mode 2. */
void func_0056D4A8(BmapPartsShopWork *work)
{
    MSList_Disp(0);
    MSList_Suspend(0);
    MSList_ButtonMode(2);
}

/* from ovl/bmap/work/recovered/func_0056D4D8.c */
void func_0056D4D8(BmapPartsShopWork *work)
{
    PilotList_Disp(1);
    PilotList_Suspend(0);
    PilotList_ButtonMode(1);
}

/* from ovl/bmap/work/recovered/func_0056D508.c */
void func_0056D508(BmapPartsShopWork *work)
{
    PilotList_Disp(0);
    PilotList_Suspend(0);
    PilotList_ButtonMode(2);
}

/* from ovl/bmap/work/recovered/func_0056D538.c */
void func_0056D538(BmapPartsShopWork *work)
{
    MemberList_Disp(1);
    MemberList_Suspend(0);
    MemberList_ButtonMode(1);
}

/* from ovl/bmap/work/n126/func_0056D568.c */
/* Hides the member list, optionally resumes it, and sets its button mode to 2. */
void func_0056D568(MnmfMapMenuWork *work, s32 resume)
{
    MemberList_Disp(0);
    if (resume) {
        MemberList_Suspend(0);
    }
    MemberList_ButtonMode(2);
}

/* from ovl/bmap/work/n126/func_0056D5A8.c */
/* Turns the shop's status display on or off (flag 0x4000) and updates the imported info window. */
void func_0056D5A8(MnmfMapMenuWork *work, s32 on)
{
    if (on == 1) {
        work->unk40 |= 0x4000;
        if (work->map == 1 && !(work->unk40 & 0x10)) {
            func_0(0, 3);
            func_0(0, func_0056D898());
        }
    } else {
        work->unk40 &= ~0x4000;
        if (work->map == 1 && !(work->unk40 & 0x10)) {
            func_0(0);
        }
    }
}

/* from ovl/bmap/work/n126/func_0056D638.c */
/* Toggles the control guide (flag 0x2000) with a sound. */
void func_0056D638(MnmfMapMenuWork *work)
{
    if (!(work->unk40 & 0x2000)) {
        SNDDRV_StartSound(0xFD);
        work->unk40 |= 0x2000;
        SosaGuide_Open(3);
    } else {
        SNDDRV_StartSound(0xFD);
        work->unk40 &= ~0x2000;
        SosaGuide_Close();
    }
}

/* from ovl/bmap/work/n126/func_0056D6A8.c */
/* Opens or closes the item preview (flag 0x1000) and dims or restores the menus. */
void func_0056D6A8(MnmfMapMenuWork *work, s32 on, s32 itemNo)
{
    if (on == 1) {
        if (!(work->unk40 & 0x1000)) {
            func_6B9230(itemNo, 0x100, 0xE0, 0xFA);
        }
        func_0(0x32);
        func_0(0, 0x32);
        work->unk40 |= 0x1000;
    } else {
        if (work->unk40 & 0x1000) {
            func_6B9568();
        }
        func_0(0, 100);
        func_0(100);
        work->unk40 &= ~0x1000;
    }
}

/* from ovl/bmap/work/n126/func_0056D748.c */
/* Shows the shop menu again, restores the status display and optionally the help message. */
void func_0056D748(MnmfMapMenuWork *work, s32 help)
{
    ShopMenu_Disp(1);
    ShopMenu_Refresh();
    if (work->menu == 5) {
        if (work->map == 1) {
            func_0056D5A8(work, 1);
        }
    }
    if (help) {
        func_6A97A0(-1, 0);
        work->unk40 &= ~0x20;
    }
}

/* from ovl/bmap/work/n126/func_0056D7C8.c */
/* Hides the shop menu and its message, the status display and optionally the help message. */
void func_0056D7C8(MnmfMapMenuWork *work, s32 help)
{
    MSF_MsgOff(work->unk44);
    ShopMenu_Disp(0);
    if (work->map == 1) {
        func_0056D5A8(work, 0);
    }
    if (help) {
        func_6AA008();
        work->unk40 |= 0x20;
    }
}

/* from ovl/bmap/work/n126/func_0056D838.c */
/* Closes the shop menu, the info window and the help message. */
void func_0056D838(MnmfMapMenuWork *work)
{
    ShopMenu_Close();
    if (work->map == 1 && !(work->unk40 & 0x10)) {
        func_0(0);
    }
    func_6AA008();
    work->unk40 |= 0x20;
}

/* from ovl/bmap/work/n126/func_0056D898.c */
/* Returns the first word of the global game data. */
s32 func_0056D898(void)
{
    return GLB_DATA->unk0;
}

/* from ovl/bmap/work/n127/func_0056D8A8.c */
/* Identity helper: returns its argument unchanged. */
s32 func_0056D8A8(s32 value)
{
    return value;
}

/* from ovl/bmap/work/recovered/func_0056D8B0.c */
/* Returns byte `slot` (unk12..unk15) of a unit record: negative numbers are stock units (~no), others party units. */
u8 func_0056D8B0(s32 unitNo, s32 slot)
{
    s32 index = unitNo;
    if (unitNo < 0) index = -1 - unitNo;
    if (unitNo < 0) {
        return (&GLB_DATA->unkBD8[index].unk12)[slot];
    }
    return (&GLB_DATA->unk1DA8[index].unk12)[slot];
}

/* from ovl/bmap/work/n127/func_0056D8F8.c */
/* Returns the type of equipment slot `slot` of party unit `unitNo`, or -1 for a negative unit number. */
s32 func_0056D8F8(s32 unitNo, s32 slot)
{
    if (unitNo < 0) {
        return -1;
    }
    return GLB_DATA->unk1DA8[unitNo].unk22[slot].type;
}

/* from ovl/bmap/work/n127/func_0056D930.c */
/* Returns the part number of equipment slot `slot` of party unit `unitNo`, or 0xFFFF for a negative unit number. */
u16 func_0056D930(s32 unitNo, s32 slot)
{
    if (unitNo < 0) {
        return 0xFFFF;
    }
    return GLB_DATA->unk1DA8[unitNo].unk22[slot].part;
}

/* from ovl/bmap/work/n127/func_0056D968.c */
/* Copies the 9 part numbers of a unit (negative: stock unit ~no) into `parts` and counts them per kind in `counts`. */
void func_0056D968(s32 unitNo, s32 *parts, u8 *counts)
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

/* from ovl/bmap/work/n127/func_0056DAF0.c */
/* Checks whether part `itemNo` still fits in the 4 slots of `parts` when slot `skip` is replaced (sizes in unk1). */
s32 func_0056DAF0(s32 *parts, s32 skip, s32 itemNo)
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

/* from ovl/bmap/work/n127/func_0056DB90.c */
/* Returns the party slot (0..5) whose member record holds unit `unitNo`, or -1 if none. */
s32 func_0056DB90(s32 unitNo)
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

/* from ovl/bmap/work/n127/func_0056DC30.c */
/* Returns entry `index` of the MS upgrade cost table computed for unit `no` (shop number passed as s8). */
s32 func_0056DC30(s32 shopNo, s32 no, s32 index)
{
    s32 cost[4];

    TownNaibu_MsKyokaCostLevel((s16)no, (s8)shopNo, cost);
    return cost[index];
}

/* from ovl/bmap/work/n128/func_0056DC78.c */
/* Fills a unit's (no >= 0) or stocked MS's (~no) status values; with preview < 0 also the values one upgrade of `kind` (0 HP, 1 attack, 2 mobility) would give. */
void func_0056DC78(s32 no, s32 kind, s32 preview, s32 *status)
{
    TownKaizoParam param;
    s32 result[4];
    s32 msNo;
    s32 stock;

    msNo = no;
    if (msNo < 0) {
        msNo = -msNo - 1;
    }
    stock = (u32)no >> 31;
    func_69EFB0(msNo, 0, status, stock);
    if (preview < 0 && kind >= 0 && func_0056D8B0(no, kind) + 1 < 9) {
        param.stock = stock;
        param.msNo = msNo;
        if (kind != 1) {
            param.kind = kind;
        } else {
            param.kind = 3;
        }
        TownNaibu_GetMsKaizoParam(&param, result);
        if (kind == 0) {
            status[0] = result[0];
        } else if (kind == 1) {
            status[1] = result[0];
            status[2] = result[1];
        } else if (kind == 2) {
            status[4] = result[0];
        }
    }
}

/* from ovl/bmap/work/n128/func_0056DD80.c */
/* Buys one upgrade of `kind` (0 HP, 1 attack, 2 mobility) for a unit (no >= 0) or stocked MS (~no); returns whether a further upgrade is still possible. */
s32 func_0056DD80(s32 shop, s32 no, s32 kind)
{
    s32 cost[4];
    s32 attack[2];
    s32 msNo;
    s32 total;
    s32 limit;
    s32 level;
    s32 i;

    msNo = no;
    if (msNo < 0) {
        msNo = -msNo - 1;
    }
    total = 0;
    limit = TownNaibu_MsKyokaCostLevel(no, (s8)shop, cost);
    for (i = 0; i < 3; i++) {
        level = func_0056D8B0(no, i);
        if (i == kind && level >= 8) {
            return 0;
        }
        total += level;
        if (total >= limit) {
            return 0;
        }
    }
    if (GLB_DATA->unk0 < cost[kind]) {
        return 0;
    }
    GLB_DATA->unk0 -= cost[kind];
    if (kind == 0) {
        TownNaibu_HpKaizo(msNo, (u32)no >> 31);
    } else if (kind == 1) {
        TownNaibu_KogekiKaizo(msNo, (u32)no >> 31, attack);
    } else if (kind == 2) {
        TownNaibu_UndoKaizo(msNo, (u32)no >> 31);
    }
    level = func_0056D8B0(no, kind);
    if (level >= 8) {
        return 0;
    }
    total++;
    return total < limit;
}

/* from ovl/bmap/work/n128/func_0056DEE8.c */
/* Checks whether item `itemNo` can be put into equipment slot `slot` of a unit: returns -1 if fine, else a message number (0x18 no room, 0x19-0x1C pair conflict, 0x1D/0x1E pair complete); out gets the item and its paired item. */
s32 func_0056DEE8(s32 unitNo, s32 slot, s32 itemNo, u16 *out)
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
        func_0056D968(unitNo, items, (u8 *)kindCount);
        if (func_0056DAF0(items, slot, itemNo) == 0) {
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

/* from ovl/bmap/work/n128/func_0056E1C8.c */
/* Puts item `itemNo` into equipment slot `slot` of a unit (0xFFFF takes the part off). Returns -1, or a message number for a conflict (out[] lists the items involved); with force the change is made anyway (conflicting parts are taken off), checkOnly only checks. */
s32 func_0056E1C8(BmapPartsShopWork *work, s32 chara, s32 slot, s32 itemNo, u16 *out, s32 redraw, s32 force, s32 checkOnly)
{
    s32 parts[9];
    u8 counts[13];
    s16 henkoResult[1];
    s32 msNo;
    s32 result;
    s32 i;

    msNo = chara;
    if (msNo < 0) {
        msNo = -msNo - 1;
    }
    result = -1;
    if (out != NULL) {
        for (i = 0; i < 9; i++) {
            out[i] = 0xFFFF;
        }
    }
    func_0056D968(chara, parts, counts);
    if (itemNo == 0xFFFF) {
        if (parts[slot] == itemNo) {
            return -1;
        }
        for (i = 0; i < 6; i++) {
            switch (func_0056D8F8(chara, i)) {
            case 0:
            case 1:
            case 3:
                if (slot == 6) {
                    result = 0x20;
                }
                break;
            case 4:
                if (slot == 7) {
                    result = 0x21;
                }
                break;
            }
            if (result != -1) {
                break;
            }
        }
        if (result != -1) {
            if (out != NULL) {
                out[0] = parts[slot];
            }
        }
    } else if (slot != 8) {
        BmapRemovedPart removed[6];
        GlbRecBFA8 *equip;
        s32 count;
        u16 part;
        s32 hand;
        u8 equipKind;
        s32 equipBits;
        s32 j;

        count = 1;
        if (out != NULL) {
            out[0] = itemNo;
        }
        for (i = 0; i < 6; i++) {
            removed[i].type = 0xFFFF;
            hand = -1;
            removed[i].part = 0xFFFF;
            part = func_0056D930(chara, i);
            if (part != 0xFFFF) {
                equip = &GLB_EQUIP_TBL[GLB_DATA->unk22FC[part].unk20];
                equipBits = equip->unk10;
                equipKind = equip->unkE;
                switch (func_0056D8F8(chara, i)) {
                case 3:
                    hand = 0;
                    break;
                case 4:
                    hand = 1;
                    break;
                }
                if (hand < 0) {
                    if (equipKind < 2) {
                        hand = 0;
                    } else if (equipKind == 4) {
                        hand = 1;
                    }
                }
                if (func_69EAB8(equipBits, itemNo, 0xFFFF, itemNo, hand) >= 0) {
                    if (out != NULL && count < 8) {
                        out[count] = part;
                        count++;
                    }
                    if ((work->flags & 1) && force != 0 && out == NULL) {
                        removed[i].type = func_0056D8F8(chara, i);
                        removed[i].part = part;
                    }
                    result = 0x1F;
                }
            }
        }
        for (i = 0; i < 6; i++) {
            if (removed[i].part != 0xFFFF) {
                for (j = 0; j < 6; j++) {
                    part = func_0056D930(chara, j);
                    if (part != 0xFFFF && part == removed[i].part && func_0056D8F8(chara, j) == removed[i].type) {
                        func_69B298(func_0056DB90(msNo), j);
                    }
                }
            }
        }
    }
    if (force != 0 || result == -1) {
        henkoResult[0] = -1;
        if (checkOnly == 0) {
            TownPartsHenkoParam param;

            param.msNo = msNo;
            param.kind = (u32)chara >> 31;
            param.slot = slot;
            param.unk8 = (s32)henkoResult;
            param.newItemNo = itemNo;
            TownNaibu_MsPartsHenko(&param);
            if (work->unk4 == 2) {
                work->msFreed = 1;
            }
            if (redraw != 0 && itemNo != 0xFFFF) {
                work->unk56 = 6;
                work->unk58 = 0x100;
            }
        }
        return -1;
    }
    return result;
}

/* from ovl/bmap/work/recovered/func_0056E680.c */
/* Auto-equip: take off everything, then equip the best owned part for every slot of the unit. */
void func_0056E680(BmapPartsShopWork *work)
{
    BmapAutoEquipBest best[6];
    GlbRec1DA8 *unit;
    GlbRecF6A8 *info;
    GlbRecBFA8 *equip;
    s32 i;
    s32 slot;
    s32 kind;
    s32 score;
    s32 newSlot;
    s32 result;
    u16 itemNo;
    register s16 unitNo;
    u8 flag;
    register s32 chara;

    chara = work->chara;
    __asm__ volatile ("" : : : "memory");
    unitNo = chara;
    if (chara < 0) {
        unitNo = ~chara;
        __asm__ volatile ("" : : : "memory");
        chara = work->chara;
    }
    __asm__ ("" : "+r"(chara));
    if (chara < 0) {
        unit = NULL;
    } else {
        unit = &GLB_DATA->unk1DA8[unitNo];
    }
    if (chara >= 0) {
        for (i = 5; i >= 0; i--) {
            itemNo = unit->unk22[i].part;
            if (itemNo != 0xFFFF) {
                equip = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];
                flag = equip->unkF;
                if (equip->unkE != 5 && flag != 0 && itemNo != 0x264) {
                    func_69B298(func_0056DB90(unitNo), i);
                }
            }
        }
    }
    for (i = 8; i >= 0; i--) {
        func_0056E1C8(work, work->chara, i, 0xFFFF, NULL, 0, 1, 0);
    }
    for (i = 0; i < 6; i++) {
        best[i].score = 0x80000000;
        best[i].itemNo = 0xFFFF;
        best[i].serial = 0;
    }
    for (i = 0; i < 983; i++) {
        itemNo = GLB_DATA->unk4[i];
        if (itemNo == 0xFFFF) {
            continue;
        }
        if (GLB_DATA->unk22FC[itemNo].unk1F != 2) {
            continue;
        }
        info = &GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20];
        kind = info->unk0;
        if (kind < 1 || kind > 5) {
            continue;
        }
        score = (s16)info->unk2 + (s16)info->unk6 + (s16)info->unk8 + (s16)info->unkA + (s16)info->unkC;
        if (score < best[kind].score) {
            continue;
        }
        if (best[kind].score == score && best[kind].serial >= GLB_DATA->unk22FC[itemNo].unk24) {
            continue;
        }
        if ((s8)GLB_DATA->unk7B2[itemNo] <= func_0056EB58(itemNo)) {
            continue;
        }
        switch (kind) {
        case 1:
            newSlot = 8;
            break;
        case 2:
            newSlot = 6;
            break;
        case 3:
            newSlot = 7;
            break;
        case 4:
            newSlot = 4;
            break;
        case 5:
            newSlot = 5;
            break;
        }
        best[kind].score = score;
        best[kind].itemNo = itemNo;
        best[kind].slot = newSlot;
        best[kind].serial = GLB_DATA->unk22FC[itemNo].unk24;
    }
    for (i = 1; i < 6; i++) {
        if (best[i].itemNo != 0xFFFF) {
            func_0056E1C8(work, work->chara, best[i].slot, best[i].itemNo, NULL, 0, 0, 0);
        }
    }
    for (slot = 0; slot < 4; slot++) {
        best[0].itemNo = 0xFFFF;
        best[0].score = 0x80000000;
        for (i = 0; i < 983; i++) {
            itemNo = GLB_DATA->unk4[i];
            if (itemNo == 0xFFFF) {
                continue;
            }
            if (GLB_DATA->unk22FC[itemNo].unk1F != 2) {
                continue;
            }
            info = &GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20];
            if (info->unk0 < 6) {
                continue;
            }
            if ((s8)GLB_DATA->unk7B2[itemNo] <= func_0056EB58(itemNo)) {
                continue;
            }
            score = (s16)info->unk2 + (s16)info->unk6 + (s16)info->unk8 + (s16)info->unkA + (s16)info->unkC + (s8)info->unk4 * 50;
            if (best[0].score >= score) {
                continue;
            }
            result = func_0056DEE8(work->chara, slot, itemNo, NULL);
            if (result == -1 && func_0056E1C8(work, work->chara, slot, itemNo, NULL, 0, 0, 0) == -1) {
                best[0].score = score;
                best[0].itemNo = itemNo;
            }
        }
    }
    MSDispWindow_Refresh();
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056EB58);

/* from ovl/bmap/work/n129/func_0056ED10.c */
/* Sets the per-slot flag of a unit (no >= 0) or MS (no < 0) for one slot, or for all slots when slot is 11. */
void func_0056ED10(s32 no, s32 slot, s32 value)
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
                if (func_0056F0D0(no, 0)) {
                    ms->unk34[6] = value;
                }
            } else if (slot == 7) {
                if (func_0056F0D0(no, 1)) {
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
                if (func_0056F0D0(no, 0)) {
                    unit->unk66[6] = value;
                }
            } else if (slot == 7) {
                if (func_0056F0D0(no, 1)) {
                    unit->unk66[7] = value;
                }
            } else if (slot == 8) {
                if (func_0056F030(idx, 2)) {
                    unit->unk66[8] = value;
                }
            } else if (slot == 9) {
                if (func_0056F030(idx, 3)) {
                    unit->unk66[9] = value;
                }
            } else if (slot == 10) {
                if (func_0056F030(idx, 4)) {
                    unit->unk66[10] = value;
                }
            }
        }
    }
}

/* from ovl/bmap/work/n129/func_0056F030.c */
/* Returns 1 when the unit has an active, removable part equipped in a slot of the given type. */
s32 func_0056F030(s32 unitNo, s32 type)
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

/* from ovl/bmap/work/n129/func_0056F0D0.c */
/* Checks whether the unit has a part of a kind that occupies weapon side 0 or 1. */
s32 func_0056F0D0(s32 unitNo, s32 side)
{
    s32 items[9];
    s8 kindCount[13];

    func_0056D968(unitNo, items, (u8 *)kindCount);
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

/* from ovl/bmap/work/n129/func_0056F158.c */
/* Returns -1 when the unit has parts of kinds 1, 2 and 3 equipped, otherwise 0. */
s32 func_0056F158(s32 unitNo)
{
    s32 items[9];
    s8 kindCount[13];
    s32 result;

    result = -1;
    func_0056D968(unitNo, items, (u8 *)kindCount);
    if (kindCount[1] == 0 || kindCount[2] == 0 || kindCount[3] == 0) {
        result = 0;
    }
    return result;
}

/* from ovl/bmap/work/n129/func_0056F1A8.c */
/* Swaps unit msNo with other (a negative value encodes MS -other - 1); returns whether other was an MS. */
s32 func_0056F1A8(s32 msNo, s32 other)
{
    s32 otherNo = other;

    if (otherNo < 0) {
        otherNo = -otherNo - 1;
    }
    TownNaibu_MsNorikae(msNo, (u32)other >> 31, otherNo);
    if (other < 0) {
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/n130/func_0056F1F0.c */
/* Returns 1 if the unit has a fitted part (other than part 0x264) whose equip info allows something, else 0. */
s32 func_0056F1F0(s32 unitNo)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F280);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F2C8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F310);

/* from ovl/bmap/work/recovered/func_0056F368.c */
void func_0056F368(s16 no)
{
    s32 credit[2];

    TownNaibu_GetYadoyaCredit(no, credit);
    TownNaibu_Kyukei(credit[1]);
    if (EvtGetHensu(0x20) == 1) {
        EvtSetHensu(0x20, 2);
    }
    func_0(0, func_0056D898());
}

/* from ovl/bmap/work/recovered/func_0056F3C0.c */
s32 func_0056F3C0(s16 character)
{
    u8 list[16], flags[16];
    register s32 shifted __asm__("$4");
    register s32 flag1 __asm__("$5");
    register s32 flag2 __asm__("$6");
    register s32 flag4 __asm__("$7");
    register s32 flag8 __asm__("$8");

    /* Sign-extend the character number after setting the four guest flags. */
    shifted = (u32)character << 16;
    __asm__ volatile ("" : : : "memory");
    flag2 = 0;
    flag4 = 0;
    flag8 = 0;
    flag1 = 1;
    __asm__ volatile ("" : "+r"(shifted) : "r"(flag1));
    func_6984E0(shifted >> 16, flag1, flag2, flag4, flag8);
    return TownNaibu_MakeGuestAddList(list, flags);
}

/* from ovl/bmap/work/n130/func_0056F400.c */
/* Removes guest `no` from the party. */
void func_0056F400(s16 no)
{
    func_6988C0(no, 1, 0, 0);
}

/* from ovl/bmap/work/n130/func_0056F430.c */
/* Message argument callback: gives the address of the name/value that argument `type` refers to (1 = a number). */
s32 func_0056F430(s32 arg0, s32 arg1, u32 type, s32 arg3, s32 *out)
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
        *out = 0x01FDE880 + D_00598920[0] * 0x78;
        return 0;
    case 9:
    case 16:
        *out = 0x01FDEDA8 + D_00598924 * 0x7C;
        return 0;
    case 35:
        *out = 0x01FDF2FC + D_00598920[0] * 0x28;
        return 0;
    case 36:
        *out = 0x01FDDBD8 + D_00598920[0] * 0x48;
        return 0;
    case 3:
    case 4:
    case 10:
    case 11:
    case 37:
        *out = (s32)D_00598920;
        return 1;
    }
    return -1;
}

/* from ovl/bmap/work/port/func_0056F4F8.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_0056F4F8(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_00599040[work->unk0](work) != 1);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0056F558);

/* from ovl/bmap/work/n130/func_0056F5E0.c */
/* Closes the menu windows and deletes the menu task. */
s32 func_0056F5E0(void)
{
    func_6AA008();
    SYS_DelTask(D_0059891C);
    D_0059891C = NULL;
    return 1;
}

/* from ovl/bmap/work/n131/func_0056F618.c */
/* E-CAP exchange shop (MS upgrade with item 0x37C): pick an item, confirm, pay and play the effect. */
s32 func_0056F618(BmapEcapShopWork *work)
{
    s32 cost;

    switch (work->state) {
    case 0:
        func_6AA008();
        MSF_MsgOn(work->msgId, work->msgBase);
        MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
        work->state = 1;
        break;
    case 1:
        if (MSF_MsgGetStatus(work->msgId) != 0) {
            return 1;
        }
        MSF_MsgSetFlag(work->msgId, 0x20600000, 0);
        func_6A97A0(-1, NULL);
        func_0056FD38(work, 1);
        MSF_MsgOn(work->msgId, work->msgBase + 1);
        work->state = 2;
        break;
    case 2:
        GMENU_WinGetInfo(&work->info);
        func_6A9B10(0x65, NULL);
        if (work->info.result == 1) {
            if (work->info.locked < 0) {
                GMENU_WinSuspendON();
                MSF_MsgOn(work->msgId, work->msgBase + 5);
                MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
                work->state = 6;
                break;
            }
            work->itemNo = work->info.itemNo;
            if (work->itemNo == 0xFFFF) {
                goto close;
            }
            GMENU_WinSuspendON();
            Kakunin2_Open(0, 0x186, 0x110, 3);
            MSF_MsgOn(work->msgId, work->msgBase + 2);
            work->state = 3;
        } else if (work->info.result == 2) {
        close:
            func_0056FD38(work, 0);
            MSF_MsgOff(work->msgId);
            work->state = 0;
            work->done = 1;
            return 0;
        } else {
            return 1;
        }
        break;
    case 3:
        if (func_0056CB70(work) == 0) {
            break;
        }
        if (work->info.result == 1) {
            if ((s8)GLB_DATA->unk7B2[0x37C] != 0) {
                cost = func_0056FE50(work);
                MMSF_ApplyItemCount(work->itemNo, -cost);
                MMSF_ApplyItemCount(0x37C, -1);
                ESEF_ScreenEffectStart(0xB);
                work->state = 4;
            } else {
                MSF_MsgOn(work->msgId, work->msgBase + 4);
                MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
                work->state = 6;
            }
        } else if (work->info.result == 2) {
        reselect:
            MSF_MsgOn(work->msgId, work->msgBase + 1);
            func_0056FD38(work, 3);
            work->state = 2;
        }
        Kakunin2_Close();
        return 1;
    case 4:
        if (ESEF_ScreenEffectQuery(0xB) != 0) {
            return 1;
        }
        func_6AA008();
        GMENU_WinDispON_OFF(0);
        ECAPW_WinClose();
        MSF_MsgOff(work->msgId);
        work->state = 5;
        work->flags |= 0x8000;
        break;
    case 5:
        if (work->flags & 0x8000) {
            return 1;
        }
        func_6A97A0(-1, NULL);
        GMENU_WinDispON_OFF(1);
        ECAPW_WinOpen(0x37C);
        GMENU_WinUpdate();
        func_6A9B10(0x65, NULL);
        D_00598920[0] = work->unk34;
        MSF_MsgOn(work->msgId, work->msgBase + 3);
        MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
        work->state = 6;
        break;
    case 6:
        if (MSF_MsgGetStatus(work->msgId) != 0) {
            return 1;
        }
        MSF_MsgSetFlag(work->msgId, 0x20600000, 0);
        goto reselect;
    }
    return 1;
}

/* from ovl/bmap/work/n131/func_0056F958.c */
/* E-CAP item shop: pick an item, confirm, pay with E-CAPs (item 0x37B) and play the blur/sound effect. */
s32 func_0056F958(BmapEcapShopWork *work)
{
    s32 need;
    s32 stat;

    switch (work->state) {
    case 0:
        func_6AA008();
        MSF_MsgOn(work->msgId, work->msgBase);
        if (SNDDRVN_GetPlayFml(0xED) == 1) {
            SNDDRV_ReadAdxData(0xED);
            work->state = 7;
            break;
        }
    show:
        MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
        work->state = 1;
        break;
    case 1:
        if (MSF_MsgGetStatus(work->msgId) != 0) {
            return 1;
        }
        MSF_MsgSetFlag(work->msgId, 0x20600000, 0);
        func_6A97A0(-1, NULL);
        func_0056FD38(work, 1);
        MSF_MsgOn(work->msgId, work->msgBase + 1);
        work->state = 2;
        break;
    case 2:
        GMENU_WinGetInfo(&work->info);
        func_6A9B10(func_0056C968(work->info.itemNo), NULL);
        func_0((u16)work->info.itemNo);
        if (work->info.result == 1) {
            work->itemNo = work->info.itemNo;
            if (work->itemNo == 0xFFFF) {
                goto close;
            }
            GMENU_WinSuspendON();
            Kakunin2_Open(0, 0x186, 0x110, 3);
            D_00598920[0] = GMENU_GetNeedECAP(work->kind, work->itemNo);
            MSF_MsgOn(work->msgId, work->msgBase + 2);
            work->state = 3;
        } else if (work->info.result == 2) {
        close:
            func_0056FD38(work, 0);
            MSF_MsgOff(work->msgId);
            if (SNDDRVN_GetPlayFml(0xED) == 1) {
                SNDDRV_DelAdxData(0xED);
            }
            work->done = 1;
            work->state = 0;
            return 0;
        } else {
            return 1;
        }
        break;
    case 3:
        if (func_0056CB70(work) == 0) {
            break;
        }
        if (work->info.result == 1) {
            need = GMENU_GetNeedECAP(work->kind, work->itemNo);
            if ((s8)GLB_DATA->unk7B2[0x37B] >= need) {
                MMSF_ApplyItemCount(work->itemNo, 1);
                MMSF_ApplyItemCount(0x37B, -need);
                if (SNDDRVN_GetPlayFml(0xED) == 1) {
                    SNDDRV_RegistSndData_USR(0xED, 0, 0);
                }
                SNDDRV_StartSound(0xED);
                SWEF_BlurStart(0xF);
                work->state = 4;
            } else {
                MSF_MsgOn(work->msgId, work->msgBase + 4);
                MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
                work->state = 6;
            }
        } else if (work->info.result == 2) {
        reselect:
            MSF_MsgOn(work->msgId, work->msgBase + 1);
            func_0056FD38(work, 3);
            work->state = 2;
        }
        Kakunin2_Close();
        return 1;
    case 4:
        if (SWEF_BlurParam_GetBlend() < 1.2f) {
            return 1;
        }
        GMENU_WinUpdate();
        ECAPW_WinUpdate();
        func_00000000(work->itemNo);
        work->state = 5;
    case 5:
        if (SWEF_BlurParam_GetBlend() > 0.05f) {
            return 1;
        }
        SNDDRV_StopSound(0xED);
        work->state = 8;
        break;
    case 8:
        stat = SNDDRV_GetStat(0xED);
        if (stat == 1 || stat == 2) {
            return 1;
        }
        D_00598920[0] = work->itemNo;
        MSF_MsgOn(work->msgId, work->msgBase + 3);
        MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
        work->state = 6;
        break;
    case 6:
        if (MSF_MsgGetStatus(work->msgId) != 0) {
            return 1;
        }
        MSF_MsgSetFlag(work->msgId, 0x20600000, 0);
        goto reselect;
    case 7:
        if (SNDDRV_ReadAdxDataEndChk() != 0) {
            goto show;
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/n131/func_0056FD38.c */
/* Opens, closes, suspends or resumes the item menu and the E-CAP window of the exchange shop. */
void func_0056FD38(BmapEcapShopWork *work, s32 mode)
{
    switch (mode) {
    case 1:
        GMENU_WinOpen(work->kind);
        ECAPW_WinOpen(work->kind < 0 ? 0x37C : 0x37B);
        if (work->kind >= 0) {
            func_0(0xFFFF);
        }
        break;
    case 0:
        GMENU_WinClose();
        ECAPW_WinClose();
        if (work->kind >= 0) {
            func_00000000();
        }
        break;
    case 2:
        GMENU_WinSuspendON();
        ECAPW_WinSuspendON();
        if (work->kind >= 0) {
            func_0();
        }
        break;
    case 3:
        GMENU_WinSuspendOFF();
        ECAPW_WinSuspendOFF();
        if (work->kind >= 0) {
            func_0();
        }
        break;
    }
}

/* from ovl/bmap/work/n131/func_0056FE50.c */
/* Builds the G-system MS for the chosen item as a stock MS, upgrades it by the amount of that item held
 * and returns how many of the item that used (50 when fewer than the first step are held). */
s32 func_0056FE50(BmapEcapShopWork *work)
{
    s32 out[2];
    MnmaGsysInfo *info;
    BmapKaizoStep *step;
    s16 *parts;
    s32 i;
    s32 n;
    s32 held;
    s32 item;
    s32 stockNo;
    s32 count;

    info = MNMA_gsys_info;
    for (i = 0; i < sizeof(MNMA_gsys_info) / sizeof(MNMA_gsys_info[0]); i++, info++) {
        if (info->unk0 == work->itemNo) {
            item = info->items[0];
            if (item >= 0) {
                MMSF_ApplyItemCount(item, 1);
                stockNo = func_694E28(-1, 9, item);
            }
            item = info->items[1];
            if (item >= 0) {
                MMSF_ApplyItemCount(item, 1);
                func_694E28(stockNo, 4, item);
            }
            item = info->items[2];
            if (item >= 0) {
                MMSF_ApplyItemCount(item, 1);
                func_694E28(stockNo, 5, item);
            }
            item = info->items[3];
            if (item >= 0) {
                MMSF_ApplyItemCount(item, 1);
                func_694E28(stockNo, 6, item);
            }
            item = info->items[4];
            if (item >= 0) {
                MMSF_ApplyItemCount(item, 1);
                func_694E28(stockNo, 7, item);
            }
            item = info->items[5];
            if (item >= 0) {
                MMSF_ApplyItemCount(item, 1);
                func_694E28(stockNo, 8, item);
            }
            parts = &info->items[6];
            for (n = 0; n < 4; n++, parts++) {
                item = *parts;
                if (item >= 0) {
                    MMSF_ApplyItemCount(item, 1);
                    func_694E28(stockNo, n, item);
                }
            }
            held = (s8)GLB_DATA->unk7B2[work->itemNo];
            step = &D_00598F48[4];
            for (n = 0; n < sizeof(D_00598F48) / sizeof(D_00598F48[0]); n++, step--) {
                if (held >= step->count) {
                    for (count = 0; count < step->hp; count++) {
                        TownNaibu_HpKaizo(stockNo, 1);
                    }
                    for (count = 0; count < step->attack; count++) {
                        TownNaibu_KogekiKaizo(stockNo, 1, out);
                    }
                    for (count = 0; count < step->move; count++) {
                        TownNaibu_UndoKaizo(stockNo, 1);
                    }
                    break;
                }
            }
            work->unk34 = stockNo;
            if (n == 5) {
                return 50;
            }
            return step->count;
        }
    }
    return 0;
}

/* from ovl/bmap/work/n132/MNMF_GSysCreateStockMS.c */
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
        if (info->items[i] >= 0 && func_694CC8((u16)info->items[i]) >= 99) {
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
        stockNo = func_694E28(-1, 9, item);
    }
    item = info->items[1];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 4, item);
    }
    item = info->items[2];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 5, item);
    }
    item = info->items[3];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 6, item);
    }
    item = info->items[4];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 7, item);
    }
    item = info->items[5];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_694E28(stockNo, 8, item);
    }
    parts = &info->items[6];
    for (i = 0; i < 4; i++, parts++) {
        item = *parts;
        if (item >= 0) {
            MMSF_ApplyItemCount(item, 1);
            func_694E28(stockNo, i, item);
        }
    }
    return 1;
}

/* from ovl/bmap/work/n132/MakeMS_TaskStart.c */
/* Starts the MS model build task: clears all part slots and starts loading the base model file. */
s32 MakeMS_TaskStart(u16 priority)
{
    MakeMsWork *work;
    s32 i;
    s32 j;

    D_0059AB9C = SYS_RgstTask(func_00571090, sizeof(MakeMsWork), priority);
    work = (MakeMsWork *)D_0059AB9C->state;
    work->unitNo = 0xFFFF;
    for (i = 0; i < 16; i++) {
        work->unk68[i] = 0;
        work->unk78[i] = -1;
        for (j = 0; j < 3; j++) {
            work->unk8[j][i] = 0xFFFF;
        }
        work->unkE8[i] = 0;
        work->unk118[i] = -1;
        work->unkF8[i] = -1;
        for (j = 0; j < 3; j++) {
            work->unk88[j][i] = 0xFFFF;
        }
    }
    work->readId = _DISC_RegistReadFile(0x3E58, 4, 0xFFFFFFFF);
    work->unk7 = 1;
    work->stat = 0;
    work->cloned = 0;
    work->unk6 = 0;
    D_00657390 = 4;
    D_00657394 = 7;
    D_00657398 = 0;
    return 1;
}

/* from ovl/bmap/work/n132/MakeMS_Close.c */
/* Asks the MS model build task to close. */
s32 MakeMS_Close(void)
{
    ((MakeMsWork *)D_0059AB9C->state)->stat = 2;
    return 1;
}

/* from ovl/bmap/work/n132/MakeMS_SetCharaUnitNo.c */
/* Sets the MS model request from a character unit: body frame, weapons and option parts. */
s32 MakeMS_SetCharaUnitNo(s32 unitNo)
{
    MakeMsWork *work;
    GlbRec1DA8 *unit;
    s32 i;
    u16 no;
    u8 color;
    u8 kind;
    u16 ofs;

    if (unitNo >= 11) {
        PS2_SysError3("MKMS: MSNO ERROR", unitNo, 0, 0, 0);
    }
    work = (MakeMsWork *)D_0059AB9C->state;
    unit = &GLB_DATA->unk1DA8[unitNo];
    for (i = 0; i < 16; i++) {
        work->unk8[2][i] = 0xFFFF;
        work->unk88[2][i] = 0xFFFF;
        if (work->unk8[0][i] != 0xFFFF) {
            func_00572748(work, i);
            work->unk8[0][i] = 0xFFFF;
            work->unk88[0][i] = 0xFFFF;
        }
    }
    if (work->cloned == 0) {
        B3D_CloneModel(boneModelHandle, 3);
        work->cloned = 1;
    }
    work->unk8[2][0] = unit->unk52[0];
    work->unk88[2][0] = D_00599050[unit->unk52[0]].txdFileId + unit->unk66[0];
    work->unk8[2][1] = unit->unk52[5];
    work->unk88[2][1] = D_00599050[unit->unk52[5]].txdFileId + unit->unk66[5];
    work->unk8[2][2] = unit->unk52[4];
    work->unk88[2][2] = D_00599050[unit->unk52[4]].txdFileId + unit->unk66[4];
    work->unk8[2][3] = unit->unk52[3];
    work->unk88[2][3] = D_00599050[unit->unk52[3]].txdFileId + unit->unk66[3];
    if (unit->unk52[2] != 0xFFFF) {
        work->unk8[2][4] = unit->unk52[2];
        work->unk88[2][4] = D_00599050[unit->unk52[2]].txdFileId + unit->unk66[2];
    } else if (work->unk8[0][4] != 0xFFFF || work->unk8[1][4] != 0xFFFF) {
        work->unk88[2][4] = work->unk8[2][4] = 0xFFFE;
    }
    if (unit->unk52[1] != 0xFFFF) {
        work->unk8[2][5] = unit->unk52[1];
        work->unk88[2][5] = D_00599050[unit->unk52[1]].txdFileId + unit->unk66[1];
    } else if (work->unk8[0][5] != 0xFFFF || work->unk8[1][5] != 0xFFFF) {
        work->unk88[2][5] = work->unk8[2][5] = 0xFFFE;
    }
    for (i = 0; i < 4; i++) {
        if (unit->unk52[6 + i] != 0xFFFF && D_00599750[unit->unk52[6 + i] - 0x15F].fileId != -1) {
            /* the weapon info table (GLB_DATA->unkF6A8) as a plain address: indexing GLB_DATA directly splits the offset */
            kind = ((GlbRecF6A8 *)0x01FEC6A8)[GLB_DATA->unk22FC[unit->unk52[6 + i]].unk20].unk0;
            if (kind != 8 && kind != 10) {
                color = unit->unk66[6];
            } else {
                color = unit->unk66[7];
            }
            work->unk8[2][12 + i] = unit->unk52[6 + i];
            work->unk88[2][12 + i] = D_00599750[unit->unk52[6 + i] - 0x15F].txdFileId + color;
        } else if (work->unk8[0][12 + i] != 0xFFFF || work->unk8[1][12 + i] != 0xFFFF) {
            work->unk8[2][12 + i] = 0xFFFE;
            work->unk88[2][12 + i] = 0xFFFE;
        }
    }
    for (i = 0; i < 6; i++) {
        if (unit->unk22[i].part != 0xFFFF && unit->unk22[i].type >= 2 && unit->unk22[i].type != 5) {
            ofs = 0;
            color = 0;
            switch (unit->unk22[i].type) {
            case 2:
                color = unit->unk66[8];
                break;
            case 3:
                if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[unit->unk22[i].part].unk20].unkF >= 0x1F
                    && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[unit->unk22[i].part].unk20].unkF <= 0x22) {
                    if (work->unk8[0][6 + i] != 0xFFFF || work->unk8[1][6 + i] != 0xFFFF) {
                        work->unk8[2][6 + i] = 0xFFFE;
                        work->unk88[2][6 + i] = 0xFFFE;
                    }
                    continue;
                }
                color = unit->unk66[9];
                break;
            case 4:
                no = unit->unk22[i].part;
                if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[no].unk20].unkF >= 0x1F
                    && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[no].unk20].unkF <= 0x22) {
                    if (work->unk8[0][6 + i] != 0xFFFF || work->unk8[1][6 + i] != 0xFFFF) {
                        work->unk8[2][6 + i] = 0xFFFE;
                        work->unk88[2][6 + i] = 0xFFFE;
                    }
                    continue;
                }
                color = unit->unk66[10];
                ofs = (unit->unk22[i].part < 0x1B3) ? 0 : 0x1A1;
                break;
            }
            work->unk8[2][6 + i] = ofs + unit->unk22[i].part;
            work->unk88[2][6 + i] = D_00599848[unit->unk22[i].part + ofs - 0x19C].txdFileId + color;
        } else if (work->unk8[0][6 + i] != 0xFFFF || work->unk8[1][6 + i] != 0xFFFF) {
            work->unk8[2][6 + i] = 0xFFFE;
            work->unk88[2][6 + i] = 0xFFFE;
        }
    }
    work->unitNo = unitNo;
    work->stat = 1;
    if (work->unk8[0][0] == work->unk8[2][0]) {
        work->unk6 = 1;
    } else {
        work->unk6 = 0;
    }
    return 1;
}

/* from ovl/bmap/work/n133/MakeMS_SetStockUnitNo.c */
/* Sets the MS model request from stock unit stockNo of the save data: body frame, parts and weapons. */
s32 MakeMS_SetStockUnitNo(s32 stockNo)
{
    MakeMsWork *work;
    GlbRecBD8 *stock;
    s32 i;
    u8 color;
    u8 kind;

    if (stockNo >= 45) {
        PS2_SysError3("MKMS: MSNO ERROR", stockNo, 0, 0, 0);
    }
    work = (MakeMsWork *)D_0059AB9C->state;
    stock = &GLB_DATA->unkBD8[stockNo];
    for (i = 0; i < 16; i++) {
        work->unk8[2][i] = 0xFFFF;
        work->unk88[2][i] = 0xFFFF;
        if (work->unk8[0][i] != 0xFFFF) {
            func_00572748(work, i);
            work->unk8[0][i] = 0xFFFF;
            work->unk88[0][i] = 0xFFFF;
        }
    }
    if (work->cloned == 0) {
        B3D_CloneModel(boneModelHandle, 3);
        work->cloned = 1;
    }
    work->unk8[2][0] = stock->unk20[0];
    work->unk88[2][0] = D_00599050[stock->unk20[0]].txdFileId + stock->unk34[0];
    if (stock->unk20[5] != 0xFFFF) {
        work->unk8[2][1] = stock->unk20[5];
        work->unk88[2][1] = D_00599050[stock->unk20[5]].txdFileId + stock->unk34[5];
    } else if (work->unk8[0][1] != 0xFFFF || work->unk8[1][1] != 0xFFFF) {
        work->unk88[2][1] = work->unk8[2][1] = 0xFFFE;
    }
    if (stock->unk20[4] != 0xFFFF) {
        work->unk8[2][2] = stock->unk20[4];
        work->unk88[2][2] = D_00599050[stock->unk20[4]].txdFileId + stock->unk34[4];
    } else if (work->unk8[0][2] != 0xFFFF || work->unk8[1][2] != 0xFFFF) {
        work->unk88[2][2] = work->unk8[2][2] = 0xFFFE;
    }
    if (stock->unk20[3] != 0xFFFF) {
        work->unk8[2][3] = stock->unk20[3];
        work->unk88[2][3] = D_00599050[stock->unk20[3]].txdFileId + stock->unk34[3];
    } else if (work->unk8[0][3] != 0xFFFF || work->unk8[1][3] != 0xFFFF) {
        work->unk88[2][3] = work->unk8[2][3] = 0xFFFE;
    }
    if (stock->unk20[2] != 0xFFFF) {
        work->unk8[2][4] = stock->unk20[2];
        work->unk88[2][4] = D_00599050[stock->unk20[2]].txdFileId + stock->unk34[2];
    } else if (work->unk8[0][4] != 0xFFFF || work->unk8[1][4] != 0xFFFF) {
        work->unk88[2][4] = work->unk8[2][4] = 0xFFFE;
    }
    if (stock->unk20[1] != 0xFFFF) {
        work->unk8[2][5] = stock->unk20[1];
        work->unk88[2][5] = D_00599050[stock->unk20[1]].txdFileId + stock->unk34[1];
    } else if (work->unk8[0][5] != 0xFFFF || work->unk8[1][5] != 0xFFFF) {
        work->unk88[2][5] = work->unk8[2][5] = 0xFFFE;
    }

    for (i = 0; i < 4; i++) {
        if (stock->unk20[6 + i] != 0xFFFF && D_00599750[stock->unk20[6 + i] - 0x15F].fileId != -1) {
            kind = ((GlbRecF6A8 *)0x01FEC6A8)[GLB_DATA->unk22FC[stock->unk20[6 + i]].unk20].unk0;
            if (kind != 8 && kind != 10) {
                color = stock->unk34[6];
            } else {
                color = stock->unk34[7];
            }
            work->unk8[2][12 + i] = stock->unk20[6 + i];
            work->unk88[2][12 + i] = D_00599750[stock->unk20[6 + i] - 0x15F].txdFileId + color;
        } else if (work->unk8[0][12 + i] != 0xFFFF || work->unk8[1][12 + i] != 0xFFFF) {
            work->unk8[2][12 + i] = 0xFFFE;
            work->unk88[2][12 + i] = 0xFFFE;
        }
    }
    for (i = 0; i < 6; i++) {
        if (work->unk8[0][6 + i] != 0xFFFF || work->unk8[1][6 + i] != 0xFFFF) {
            work->unk8[2][6 + i] = 0xFFFE;
            work->unk88[2][6 + i] = 0xFFFE;
        }
    }
    work->unitNo = stockNo | 0x8000;
    work->stat = 1;
    if (work->unk8[0][0] == work->unk8[2][0]) {
        work->unk6 = 1;
    } else {
        work->unk6 = 0;
    }
    return 1;
}

/* from ovl/bmap/work/n133/MakeMS_Reflesh.c */
/* Rebuilds the MS model from the unit (chara or stock, bit 15) that is currently set. */
s32 MakeMS_Reflesh(void)
{
    MakeMsWork *work = (MakeMsWork *)D_0059AB9C->state;

    if (work->unitNo == 0xFFFF) {
        PS2_SysError3("MKMS: NOT SET MSNO", 0, 0, 0, 0);
    }
    if (work->unitNo & 0x8000) {
        MakeMS_SetStockUnitNo(work->unitNo & ~0x8000);
    } else {
        MakeMS_SetCharaUnitNo(work->unitNo);
    }
    return 1;
}

/* from ovl/bmap/work/port/MakeMS_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 MakeMS_GetStat(void)
{
    return D_00657390;
}

/* from ovl/bmap/work/n133/MakeMS_SceneSetModel.c */
/* Puts the MS model (handle 3) and its light models into the given scene and shows the lights. */
void MakeMS_SceneSetModel(s8 scene)
{
    MakeMsWork *work = (MakeMsWork *)D_0059AB9C->state;
    s32 i;
    s32 handle = 10;
    B3dModel *model;

    B3D_GetModel(3)->unk8 = scene;
    for (i = 0; i < 3; i++) {
        if (D_005995D8[work->unk8[0][0]][i] != 0) {
            model = B3D_GetModel(handle);
            handle++;
            model->unk8 = scene;
            model->unkE |= 1;
        }
    }
}

/* from ovl/bmap/work/n133/MakeMS_LightDispOFF.c */
/* Hides the light models (handles 10..) of the current MS body. */
void MakeMS_LightDispOFF(void)
{
    MakeMsWork *work = (MakeMsWork *)D_0059AB9C->state;
    s32 i;
    s32 handle = 10;
    B3dModel *model;

    for (i = 0; i < 3; i++) {
        if (D_005995D8[work->unk8[0][0]][i] != 0) {
            model = B3D_GetModel(handle);
            handle++;
            model->unkE = (u16)model->unkE & ~1;
        }
    }

}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00571090);

/* from ovl/bmap/work/n135/func_00571FC8.c */
/* Loads the model and texture dictionary of MS part slot `part` into the build model (and the body's weapon sub models). */
void func_00571FC8(MakeMsWork *work, u8 part)
{
    s32 modelHandle;
    s32 txdHandle;
    B3dChunkHeader *txd;
    B3dChunkHeader *model;
    s32 i;
    s32 txdNo;
    s32 modelNo;
    u8 sub;

    modelHandle = work->unk8[1][part];
    if (work->unk8[0][part] == 0xFFFF) {
        MKMS_PART_HANDLE(modelHandle, part, modelHandle)
    } else {
        func_00572748(work, part);
        MKMS_PART_HANDLE(modelHandle, part, modelHandle)
    }
    txdHandle = FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][part]));
    txd = FIFO_GetAddress(txdHandle);
    if (part == 0) {
        model = func_00572B38(FIFO_GetAddress(modelHandle), 0);
    } else {
        model = FIFO_GetAddress(modelHandle);
    }
    B3D_SetTextureDictionary(txd, part + 0x26);
    B3D_SetModel(model, part + 0x26, 0xD);
    func_00572248(work, part);
    if (part == 0 && work->unk6 == 0) {
        txdNo = 0x36;
        modelNo = 10;
        for (i = 0; i < 3; i++) {
            sub = D_005995D8[work->unk8[1][0]][i];
            if (sub != 0) {
                model = func_00572B38(FIFO_GetAddress(modelHandle), sub);
                B3D_SetTextureDictionary(func_00572B38(FIFO_GetAddress(modelHandle), sub + 1), txdNo);
                B3D_SetModel(model, txdNo, modelNo);
                txdNo++;
                B3D_JointModel(3, modelNo, D_005995D0[i], D_005995D0[i]);
                modelNo++;
            }
        }
    }
    FIFO_UnLockMemory(txdHandle);
    FIFO_OpenMemory(txdHandle);
    FIFO_UnLockMemory(modelHandle);
    FIFO_OpenMemory(modelHandle);
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00572248);

/* from ovl/bmap/work/n135/func_00572748.c */
/* Removes the geometry, sub models and texture dictionary that MS part slot `part` added to the build model. */
void func_00572748(MakeMsWork *work, u8 part)
{
    u16 partId;
    u16 bodyId;
    u8 i;
    s32 j;
    s32 modelNo;
    s32 txdNo;

    partId = work->unk8[0][part];
    bodyId = work->unk8[0][0];
    if (partId == 0xFFFF) {
        return;
    }
    switch (part) {
    case 0:
        for (i = 0; i < 9; i++) {
            if (D_00599FA8[partId][i] == 1) {
                B3D_RemoveGeometry(3, D_00599F80[i]);
            }
        }
        txdNo = 0x36;
        modelNo = 10;
        for (j = 0; j < 3; j++) {
            if (D_005995D8[partId][j] != 0) {
                B3D_RemoveChildModel(modelNo);
                B3D_DelModel(modelNo);
                modelNo++;
                B3D_DelTextureDictionary(txdNo);
                txdNo++;
            }
        }
        work->unk6 = 0;
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (D_0059A108[partId - 0x27][i] == 1) {
                B3D_RemoveGeometry(3, D_00599F90[i]);
            }
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            if (D_0059A398[partId - 0x7F][i] == 1) {
                B3D_RemoveGeometry(3, D_00599FA0[i]);
            }
        }
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (D_0059A2A0[partId - 0x4E][i] == 1) {
                B3D_RemoveGeometry(3, D_00599F98[i]);
            }
        }
        break;
    case 4:
        if (D_0059A270[partId - 0xDD] == 1) {
            B3D_RemoveGeometry(3, 0x14);
        }
        break;
    case 5:
        if (D_0059A240[partId - 0xAE] == 1) {
            B3D_RemoveGeometry(3, 0x13);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (partId != 0xFFFF) {
            if (work->unitNo & 0x8000) {
                partId = partId - 0x19C;
            } else {
                partId = partId - 0x19C;
            }
            B3D_RemoveGeometry(3, D_0059A940[partId]);
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        B3D_RemoveGeometry(3, D_0059AB10[partId - 0x15F]);
        if (partId >= 0x16B && partId < 0x174) {
            if (bodyId != 0xFFFF && D_00599FA8[bodyId][2] == 1) {
                B3D_ModelSetNodeDisp(3, 4, 0);
            }
            work->unk7 = 1;
            if (partId == 0x16E) {
                B3D_RemoveGeometry(3, 0x28);
                B3D_RemoveGeometry(3, 0x29);
                B3D_RemoveGeometry(3, 0x2A);
                B3D_RemoveGeometry(3, 0x2B);
            }
        }
        break;
    }
    B3D_DelTextureDictionary(part + 0x26);
}

/* from ovl/bmap/work/recovered/func_00572B38.c */
u8 *func_00572B38(u8 *base, s32 index)
{
    return base + ((s32 *)base)[index + 3];
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSDispWindow_Open);

/* from ovl/bmap/work/n136/MSDispWindow_SetUnitNo.c */
/* Sets the unit shown by the viewer: a chara unit number, or a stock unit as its bitwise complement (~no). */
s32 MSDispWindow_SetUnitNo(s32 unitNo)
{
    if (unitNo >= 0) {
        D_006573A4 = unitNo;
        D_006573A0 = 0;
    } else {
        D_006573A0 = 1;
        D_006573A4 = ~unitNo;
    }
    return 0;
}

/* from ovl/bmap/work/n136/MSDispWindow_Refresh.c */
/* Asks the viewer task to rebuild the MS model. */
s32 MSDispWindow_Refresh(void)
{
    D_006573AC = 1;
    return 0;
}

/* from ovl/bmap/work/recovered/MSDispWindow_Rotation.c */
s32 MSDispWindow_Rotation(s32 mode)
{
    D_006573B0 = mode;
    return 0;
}

/* from ovl/bmap/work/recovered/MSDispWindow_ResetDir.c */
s32 MSDispWindow_ResetDir(void)
{
    D_006573B4 = 1;
    return 0;
}

/* from ovl/bmap/work/port/MSDispWindow_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 MSDispWindow_GetStat(void)
{
    return D_006573BC;
}

/* from ovl/bmap/work/n136/MSDispWindow_Close.c */
/* Closes the MS viewer: restores the camera, deletes its scene and lights, unlinks the panels, ends the model task. */
s32 MSDispWindow_Close(void)
{
    MsDispCamera *cam;
    u32 i;

    D_006573B8 = 1;
    cam = B3D_GetCamera(D_006573EC);
    cam->world = D_006573C0.world;
    cam->nearPlane = D_006573C0.nearPlane;
    cam->farPlane = D_006573C0.farPlane;
    cam->viewX = D_006573C0.viewX;
    cam->viewY = D_006573C0.viewY;
    cam->offsetX = D_006573C0.offsetX;
    cam->offsetY = D_006573C0.offsetY;
    cam->flags = D_006573C0.flags;
    cam->unk50 = D_006573C0.unk50;
    cam->fogPlane = D_006573C0.fogPlane;
    cam->unk58 = D_006573C0.unk58;
    B3D_DelScene(7);
    B3D_DelLight(6);
    B3D_DelLight(7);
    B3D_DelLight(8);
    for (i = 0; i < 75; i++) {
        B3D_UnLink2DDrawPrim(D_0059ABA4 + i);
    }
    return 0;
}

/* from ovl/bmap/work/n136/func_00573258.c */
/* MS viewer task: shows the model once built, turns it with the right stick, applies unit changes and refreshes, closes, and prints the title. */
void func_00573258(Task *task)
{
    B3dModel *model = B3D_GetModel(3);

    if (D_006573BC == 1) {
        if (MakeMS_GetStat() == 1 && D_006573A0 == -1) {
            if (D_006573A8 != 0) {
                func_00573508();
                model->unk8 = 7;
                D_006573B4 = 1;
                D_006573A8 = 0;
            }
            model->unkE |= 1;
            MakeMS_SceneSetModel(7);
        }
        if (D_006573A8 == 0 && D_006573B0 != 0) {
            model = B3D_GetModel(3);
            B3D_RotateObject(model->matrix, &D_005A5208, &D_005A51F8, (f32)sys_padR3X[0] * 0.0078125f * 4.0f / 360.0f, 0);
        }
        if (D_006573A0 != -1) {
            model->unkE &= ~1;
            MakeMS_LightDispOFF();
            D_0059ABB0[D_006573A0](D_006573A4);
            D_006573A0 = -1;
        } else if (D_006573AC == 1) {
            MakeMS_Reflesh();
            D_006573AC = 0;
        }
        if (D_006573B4 != 0) {
            func_00573508();
            D_006573B4 = 0;
        }
        if (D_006573B8 != 0) {
            MakeMS_Close();
            D_006573B8 = 0;
            D_006573BC = 2;
        }
    } else if (D_006573BC == 2) {
        if (MakeMS_GetStat() == 0) {
            SYS_DelTask(D_0059ABA0);
            D_006573BC = 0;
        }
    }
    FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
    FSF_SetFontColor(0x18, 0x2B, 0x1A, 0xFF);
    FSF_ChangeCamera(D_006573EC);
    FSF_SetFont(1);
    FSF_SetPriority(D_0059ABA8 + 6);
    FSF_MoveFocus(1, 427.0f, 391.0f);
    FSF_SetFontScale(0.5f);
    FSF_FlagOn(0x4000);
    FSF_SetTiming(0);
    FSF_Print("CUSTOMIZE VIEWER");
}

/* from ovl/bmap/work/n136/func_00573508.c */
/* Puts the MS model (handle 3) in front of the viewer camera: fixed orientation and position in camera space, then a slight turn. */
void func_00573508(void)
{
    B3dModel *model = B3D_GetModel(3);
    MsDispCamera *cam = B3D_GetCamera(D_006573EC);
    B3dAlignedMatrix *ltm;

    if (model->matrix != NULL) {
        ltm = RwFrameGetLTM((B3dRwFrame *)cam->camera->parent);
        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_005A5188.imag.x, D_005A5188.imag.y, D_005A5188.imag.z, D_005A5188.real);
        model->matrix->pos = D_005A5198;
        RwV3dTransformVector(&model->matrix->up, &model->matrix->up, (B3dMatrix *)ltm);
        RwV3dTransformVector(&model->matrix->at, &model->matrix->at, (B3dMatrix *)ltm);
        RwV3dCrossProduct(&model->matrix->right, &model->matrix->up, &model->matrix->at);
        RwV3dTransformPoint(&model->matrix->pos, &model->matrix->pos, (B3dMatrix *)ltm);
        RwMatrixUpdate((B3dMatrix *)model->matrix);
        RwMatrixOrthoNormalize((B3dMatrix *)model->matrix, (B3dMatrix *)model->matrix);
        B3D_RotateObject(model->matrix, &D_005A5208, &D_005A51F8, -0.022222223f, 0);
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_SetupForm);

/* from ovl/bmap/work/recovered/MSF_UpdateForm.c */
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

/* from ovl/bmap/work/recovered/MSF_RemoveForm.c */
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

/* from ovl/bmap/work/recovered/MSM_AttrForm.c */
s32 MSM_AttrForm(Task *task, s32 mask)
{
    return (((s32 *)task->state)[12] & mask) != 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Setup2DColWnd);

/* from ovl/bmap/work/recovered/MSF_Setup2DGrdWnd.c */
s32 MSF_Setup2DGrdWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor *colors, s16 x, s16 y, u8 alpha, u32 attr)
{
    return func_00573E98(elem, type, prio, -1, width, height, colors, NULL, x, y, alpha, attr);
}

/* from ovl/bmap/work/recovered/MSF_Setup2DSprite.c */
s32 MSF_Setup2DSprite(MsfFormElem *elem, s32 type, s32 prio, s32 texture, void *image, MsfUV *uv, s16 x, s16 y, u8 alpha, u32 attr)
{
    B3dTexture *tex;

    if (image != NULL && B3D_SetImageTexture(image, 0, 1, -1, texture) < 0) {
        return 0;
    }
    tex = B3D_GetTexture(texture);
    return func_00573E98(elem, type, prio, texture, tex->width, tex->height, D_0059ABB8, uv, x, y, alpha, attr);
}

/* from ovl/bmap/work/recovered/MSF_Update2D.c */
/* Updates a 2D element's quad: position (0xC0000000), UVs (0x20000000), visibility toggle (0x10000000), flips (0x04000000). */
s32 MSF_Update2D(MsfFormElem *elem, u32 flags)
{
    u32 attr;
    f32 left;
    f32 top;

    if (flags & 0xC0000000) {
        attr = elem->attr;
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
        elem->sprite->u[0] = elem->sprite->u[3] = elem->uv.u;
        elem->sprite->u[1] = elem->sprite->u[2] = elem->uv.u + elem->uv.w;
        elem->sprite->v[0] = elem->sprite->v[1] = elem->uv.v;
        elem->sprite->v[3] = elem->sprite->v[2] = elem->uv.v + elem->uv.h;
    }
    if (flags & 0x10000000) {
        elem->sprite->unk8 ^= 1;
        elem->attr ^= 1;
    }
    if (flags & 0x04000000) {
        if (elem->attr & 0x80000000) {
            u16 right = elem->sprite->u[1];
            u16 left = elem->sprite->u[0];
            elem->sprite->u[0] = elem->sprite->u[3] = right;
            elem->sprite->u[1] = elem->sprite->u[2] = left;
        }
        if (elem->attr & 0x40000000) {
            u16 bottom = elem->sprite->v[3];
            u16 top = elem->sprite->v[0];
            elem->sprite->v[0] = elem->sprite->v[1] = bottom;
            elem->sprite->v[3] = elem->sprite->v[2] = top;
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Remove2D);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00573E98);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Init);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_Exit);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgCreate);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgDestroy);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgAdd);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetInsertCallBack);

/* from ovl/bmap/work/recovered/MSF_MsgSetSelectCallBack.c */
s32 MSF_MsgSetSelectCallBack(s32 id, void *callback)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    *(void **)((u8 *)ctx + 0x20) = callback;
    return 1;
}

/* from ovl/bmap/work/recovered/MSF_MsgSetSoundCallBack.c */
s32 MSF_MsgSetSoundCallBack(s32 id, void *callback)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    *(void **)((u8 *)ctx + 0x24) = callback;
    return 1;
}

/* from ovl/bmap/work/recovered/MSF_MsgSetPakCallBack.c */
s32 MSF_MsgSetPakCallBack(s32 id, void *callback)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    *(void **)((u8 *)ctx + 0x28) = callback;
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetAnimCallBack_Wnd);

/* from ovl/bmap/work/recovered/MSF_MsgSetAnimCallBack_Pgcur.c */
s32 MSF_MsgSetAnimCallBack_Pgcur(s32 id, void *callback)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);
    if (ctx != NULL && ((s8 *)ctx)[0x230] != -1) {
        *(void **)((u8 *)ctx + 0x238) = callback;
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/recovered/MSF_MsgSetAnimCallBack_Edcur.c */
s32 MSF_MsgSetAnimCallBack_Edcur(s32 id, void *callback)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);
    if (ctx != NULL && ((s8 *)ctx)[0x25C] != -1) {
        *(void **)((u8 *)ctx + 0x264) = callback;
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/recovered/MSF_MsgSetAnimCallBack_Slcur.c */
s32 MSF_MsgSetAnimCallBack_Slcur(s32 id, void *callback)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);
    if (ctx != NULL && ((s8 *)ctx)[0x288] != -1) {
        *(void **)((u8 *)ctx + 0x290) = callback;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgOn);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgOff);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgReqOff);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetStatus);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGeBusy);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetWndStatus);

/* from ovl/bmap/work/recovered/MSF_MsgGetContext.c */
MsfMsgContext *MSF_MsgGetContext(s32 msg)
{
    MsfMsgContext *ctx;

    if ((u32)msg >= 2) {
        return 0;
    }
    ctx = &D_0059ABC8[msg];
    if (ctx->msg < 0) {
        return 0;
    }
    return ctx;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetPosition);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetOffset);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetColor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetSpeed);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetPriority);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetSpkColor);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetSpaceSize);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetCamera);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetCamera);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetFlag);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgTriggerAssign);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetTrigger);

/* from ovl/bmap/work/recovered/MSF_MsgTriggerOn.c */
s32 MSF_MsgTriggerOn(s32 id, s32 enabled)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    *(s32 *)((u8 *)ctx + 0x114) = enabled;
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgTriggerAutoOn);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetFade);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetSizeMax);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetRegion);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgSetRegionFlag);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", MSF_MsgGetLetterNum);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575980);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575A50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575CB8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575DE8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575EB0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00575F90);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00576D50);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00576DE0);

/* from ovl/bmap/work/recovered/func_00576F90.c */
/* After a line-break candidate at text, measures the following characters up to the next break point; returns 1 if they would overflow the line width. */
s32 func_00576F90(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 column, s32 width)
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
    len = func_00577210(text[0], text[1]);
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
                        printable = func_00577590(ctx, str, buf, column, &len, NULL);
                        func_00576DE0(ctx, str, printable, len, &column, &width);
                        buf += len;
                        str += len;
                        if (ctx->attr & 0x10000000) {
                            register s32 used __asm__("$3") = width;
                            __asm__ ("" : "+r"(used));
                            if (ctx->unk1A8 < used) {
                                return 1;
                            }
                        }
                        if (func_00577210(str[-len], str[1 - len]) != 0) {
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
            printable = func_00577590(ctx, text, tmp, column, &len, NULL);
            func_00576DE0(ctx, text, printable, len, &column, &width);
            text += len;
            buf = tmp + len;
            if (ctx->attr & 0x10000000) {
                register s32 used __asm__("$3") = width;
                __asm__ ("" : "+r"(used));
                if (ctx->unk1A8 < used) {
                    return 1;
                }
            }
            if (func_00577210(text[-len], text[1 - len]) != 0) {
                return 0;
            }
        }
    }
    return 0;
}

/* from ovl/bmap/work/recovered/func_00577210.c */
extern char *D_0059ACEC;
extern char *D_0059ACF0;
/* Kinsoku check: 1 if the one-byte character c0 is in the one-byte table, 2 if the Shift-JIS pair c0,c1 is in the two-byte table, else 0. */
s32 func_00577210(u8 c0, u8 c1)
{
    s32 found;
    s32 isAnk;
    s32 isKanji;
    s32 i;

    found = 0;
    if (c0 >= 0xE9) {
        return 0;
    }
    isAnk = 0;
    if ((c0 >= 0x20 && c0 < 0x80) || (c0 >= 0xA0 && c0 < 0xE0)) {
        isAnk = 1;
    }
    if (isAnk == 1) {
        for (i = 0; D_0059ACEC[i] != 0; i++) {
            if (c0 == (u8)D_0059ACEC[i]) {
                found = 1;
                break;
            }
        }
    } else {
        isKanji = 0;
        if ((c0 >= 0x81 && c0 < 0xA0) || (c0 >= 0xE0 && c0 < 0xF0)) {
            isKanji = 1;
        }
        if (isKanji == 1) {
            for (i = 0; D_0059ACF0[i] != 0; i += 2) {
                if (c0 == (u8)D_0059ACF0[i] && c1 == (u8)D_0059ACF0[i + 1]) {
                    found = 2;
                    break;
                }
            }
        }
    }
    return found;
}

/* from ovl/bmap/work/recovered/func_00577310.c */
/* Expands an insert code (text[0..1]) through the insert callback into buf, wrapping lines; returns the end of the written text. */
u8 *func_00577310(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 limit, s32 index, s32 *count, s32 *blanks, s32 *column, s32 *width, s32 *line, s32 *full)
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
        printable = func_00577590(ctx, cursor, buf, *column, &len, blanks);
        *count += printable;
        charWidth = func_00576DE0(ctx, str, printable, len, column, width);
        buf += len;
        str += len;
        if ((ctx->attr & 0x10020000) == 0x10020000 && func_00576F90(ctx, str - len, buf, *column, *width) != 0) {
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
                if (func_00576D50(ctx, str, line) == 0) {
                    if (*count >= ctx->unk88) {
                        ctx->flags |= 0x10000000;
                        if (func_005776A0(ctx, (s32)text, 0xFF, NULL, NULL, NULL, NULL) == 0) {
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

/* from ovl/bmap/work/recovered/func_00577590.c */
s32 func_00577590(MsfMsgContext *ctx, u8 *src, u8 *dst, s32 x, s32 *len, s32 *blanks)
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005776A0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00577D20);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00577E58);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00578BB0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005791A0);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00579238);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00579608);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005796B8);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_00579770);

/* from ovl/bmap/work/recovered/MSList_Open.c */
/* Opens the MS list (party MS, then stored MS) for the given mode with its window. */
s32 MSList_Open(s32 mode, s32 curMs, s32 camera)
{
    MSListWork *work;
    BmapWinWork *win;
    s32 i;
    u8 ms;

    D_0059ACF8 = SYS_RgstTask(func_0057A298, sizeof(MSListWork), (u16)D_0059AD18);
    work = (MSListWork *)D_0059ACF8->state;
    D_0059AD04 = 1;
    D_0059AD00 = 3;
    D_00657E28 = 0;
    D_0059AD0C = 0;
    D_00657E38 = curMs;
    D_00657E34 = mode;
    D_00657E30 = 0;
    for (i = 0; i < sizeof(GLB_DATA->unkB89) && GLB_DATA->unkB89[i] != 0xFF; i++) {
        ms = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;
        if (D_00657E34 == 4) {
            if (curMs == ms) {
                continue;
            }
            work->enable[D_00657E30] = TownNaibu_MsNorikaeKanoChk(i);
        } else if ((u32)(D_00657E34 - 1) < 3) {
            work->enable[D_00657E30] = TownNaibu_PartsColorNameChangeChk(i);
        } else {
            work->enable[D_00657E30] = 1;
        }
        work->kind[D_00657E30] = i + 1;
        work->msNo[D_00657E30] = ms;
        work->total[D_00657E30] = GLB_DATA->unk1DA8[ms].unk12 + GLB_DATA->unk1DA8[ms].unk13 + GLB_DATA->unk1DA8[ms].unk14;
        sprintf(work->name[D_00657E30], D_005A5BF0, &GLB_DATA->unk1DA8[ms]);
        D_00657E30++;
    }
    for (i = 0; i < 45; i++) {
        if (GLB_DATA->unkBD8[i].unk20[0] != 0xFFFF) {
            if (mode == 4 && (GLB_DATA->unkBD8[i].unk20[3] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[4] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[5] == 0xFFFF)) {
                work->kind[D_00657E30] = -1;
            } else {
                work->kind[D_00657E30] = 0;
            }
            work->enable[D_00657E30] = 1;
            work->msNo[D_00657E30] = -(i + 1);
            work->total[D_00657E30] = GLB_DATA->unkBD8[i].unk12 + GLB_DATA->unkBD8[i].unk13 + GLB_DATA->unkBD8[i].unk14;
            sprintf(work->name[D_00657E30], D_005A5BF0, &GLB_DATA->unkBD8[i]);
            D_00657E30++;
        }
    }
    D_00657E2C = (D_00657E30 >= 7) ? 6 : D_00657E30;
    D_0059ACFC = func_6A3E28(D_0059AD18 - 1);
    win = (BmapWinWork *)D_0059ACFC->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk33 = 1;
    if (D_00657E30 > 0) {
        win->unkC = 1;
        win->unkE = D_005A5BC8[0];
        win->unk10 = D_005A5BC8[1];
        win->unk12 = 0x10B;
        win->unk14 = 0x14;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk4 = 0xD8;
    win->unk6 = 0x38;
    win->unk8 = 0x120;
    win->unkA = D_00657E2C * 0x18 + 0x35;
    win->unk32 = 1;
    if (D_00657E30 >= 7) {
        win->unk17 = 1;
        win->unk20 = D_005A5BC8[1];
        win->unk1C = 0.0f;
        win->unk22 = win->unk14 + (D_00657E2C - 1) * 0x18;
        D_00657E20 = (f32)win->unk22 / (f32)D_00657E30;
        win->unk18 = D_00657E20 * (f32)D_00657E2C - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    win->unk24 = D_0059AD14;
    win->unk28 = 0;
    win->unk2C = camera;
    win->unk30 = D_0059AD10;
    return 0;
}

/* from ovl/bmap/work/recovered/MSList_ButtonMode.c */
s32 MSList_ButtonMode(s32 mode)
{
    D_0059AD04 = mode;
    return 0;
}

/* from ovl/bmap/work/recovered/MSList_Suspend.c */
s32 MSList_Suspend(s32 suspend)
{
    if (D_0059AD00 != 0) {
        if (suspend) {
            D_0059AD00 = 2;
        } else {
            D_0059AD00 = 1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/port/MSList_GetSata.c */
/* Returns nonzero while the config window is open. */
s32 MSList_GetSata(void)
{
    return D_0059AD00;
}

/* from ovl/bmap/work/port/MSList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 MSList_GetPressButton(void)
{
    return D_00657E24;
}

/* from ovl/bmap/work/n137/MSList_GetMSNo.c */
/* Returns the MS number under the cursor (party MS: MS index, stored MS: -(slot + 1)). */
s32 MSList_GetMSNo(void)
{
    return ((MSListWork *)D_0059ACF8->state)->msNo[D_0059AD0C + D_00657E28];
}

/* from ovl/bmap/work/recovered/MSList_IsSelect.c */
u8 MSList_IsSelect(void)
{
    return ((u8 *)D_0059ACF8->state + (D_0059AD0C + D_00657E28))[0x410];
}

/* from ovl/bmap/work/n137/MSList_Disp.c */
/* Shows or hides the MS list window; -1 when it is not open. */
s32 MSList_Disp(s32 disp)
{
    if (D_0059ACFC != NULL) {
        ((BmapWinWork *)D_0059ACFC->state)->unk3 = disp;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/recovered/MSList_Bright.c */
s32 MSList_Bright(s32 brightness)
{
    if (D_0059ACFC != NULL) {
        ((u8 *)D_0059ACFC->state)[1] = brightness;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/recovered/MSList_Close.c */
s32 MSList_Close(void)
{
    if (D_0059AD00 != 0) {
        SYS_DelTask(D_0059ACF8);
        ((BmapWinWork *)D_0059ACFC->state)->unk0 = 1;
        D_0059AD00 = 0;
        D_0059ACF8 = NULL;
        D_0059ACFC = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n137/MSList_Refresh.c */
/* Rebuilds the MS list and fixes up its window height, scroll bar, scroll position and cursor. */
s32 MSList_Refresh(void)
{
    MSListWork *work;
    BmapWinWork *win;
    s32 i;
    u8 ms;

    work = (MSListWork *)D_0059ACF8->state;
    win = (BmapWinWork *)D_0059ACFC->state;
    D_00657E30 = 0;
    for (i = 0; i < 6 && GLB_DATA->unkB89[i] != 0xFF; i++) {
        ms = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;
        if (D_00657E34 == 4) {
            if (D_00657E38 == ms) {
                continue;
            }
            work->enable[D_00657E30] = TownNaibu_MsNorikaeKanoChk(i);
        } else if ((u32)(D_00657E34 - 1) < 3) {
            work->enable[D_00657E30] = TownNaibu_PartsColorNameChangeChk(i);
        } else {
            work->enable[D_00657E30] = 1;
        }
        work->kind[D_00657E30] = i + 1;
        work->msNo[D_00657E30] = ms;
        work->total[D_00657E30] = GLB_DATA->unk1DA8[ms].unk12 + GLB_DATA->unk1DA8[ms].unk13 + GLB_DATA->unk1DA8[ms].unk14;
        sprintf(work->name[D_00657E30], D_005A5BF0, &GLB_DATA->unk1DA8[ms]);
        D_00657E30++;
    }
    for (i = 0; i < 45; i++) {
        if (GLB_DATA->unkBD8[i].unk20[0] != 0xFFFF) {
            if (D_00657E34 == 4 && (GLB_DATA->unkBD8[i].unk20[3] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[4] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[5] == 0xFFFF)) {
                work->kind[D_00657E30] = -1;
            } else {
                work->kind[D_00657E30] = 0;
            }
            work->enable[D_00657E30] = 1;
            work->msNo[D_00657E30] = -(i + 1);
            work->total[D_00657E30] = GLB_DATA->unkBD8[i].unk12 + GLB_DATA->unkBD8[i].unk13 + GLB_DATA->unkBD8[i].unk14;
            sprintf(work->name[D_00657E30], D_005A5BF0, &GLB_DATA->unkBD8[i]);
            D_00657E30++;
        }
    }
    D_00657E2C = (D_00657E30 >= 7) ? 6 : D_00657E30;
    win->unkA = D_00657E2C * 0x18 + 0x35;
    if (D_00657E30 >= 7) {
        win->unk17 = 1;
        win->unk20 = D_005A5BE0;
        win->unk22 = win->unk14 + (D_00657E2C - 1) * 0x18;
        D_00657E20 = (f32)win->unk22 / (f32)D_00657E30;
        win->unk18 = D_00657E20 * (f32)D_00657E2C - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
        if (D_00657E30 < D_0059AD0C + D_00657E2C) {
            D_0059AD0C = D_00657E30 - D_00657E2C;
        }
    } else {
        D_0059AD0C = 0;
        win->unk17 = 0;
    }
    if (D_00657E30 == 0) {
        win->unkC = 0;
    } else if (D_00657E28 >= D_00657E2C) {
        D_00657E28 = D_00657E2C - 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057A298);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PakStart);

/* from ovl/bmap/work/recovered/EVPF_PakStartSnd.c */
s32 EVPF_PakStartSnd(s32 charaNo, EvpfPakSndTable *table, s32 code)
{
    s32 index;

    if (charaNo >= 0) {
        index = FSF_BSearchSJ_asm(code, &table->offset[table->count], table->count);
        if (index >= 0) {
            return func_0057B320(charaNo, (u8 *)table + table->offset[index], 0, -1);
        }
    }
    return 0;
}

/* from ovl/bmap/work/recovered/EVPF_PakStop.c */
void EVPF_PakStop(s32 now)
{
    EvpfPakWork *work;

    if (D_0059AD20 != NULL) {
        work = (EvpfPakWork *)D_0059AD20->state;
        if (now == 0) {
            if (!(work->flags & 0x10000000)) {
                work->flags |= 0x20000000;
            }
        } else {
            func_0057B4C0(work->unkC);
            SYS_DelTask(D_0059AD20);
            D_0059AD20 = NULL;
        }
    }
}

/* from ovl/bmap/work/recovered/EVPF_PakPause.c */
void EVPF_PakPause(s32 pause)
{
    EvpfPakWork *work;

    if (D_0059AD20 != NULL) {
        work = (EvpfPakWork *)D_0059AD20->state;
        if (pause != 0) {
            work->flags |= 0x08000000;
            return;
        }
        work->flags &= ~0x08000000;
    }
}

/* from ovl/bmap/work/port/EVPF_PakQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PakQuery(void)
{
    return D_0059AD20 != NULL;
}

/* from ovl/bmap/work/recovered/EVPF_PachiStart.c */
void EVPF_PachiStart(void)
{
    Task *task;

    if (D_0059AD24 == NULL) {
        task = SYS_RgstTask(func_0057C4E0, 0x6B4, 1);
        memset(task->state, 0, 0x6B4);
        D_0059AD24 = task;
        func_0057C0F8();
    }
}

/* from ovl/bmap/work/port/EVPF_PachiStop.c */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void EVPF_PachiStop(void)
{
    if (D_0059AD24 != NULL) {
        func_0057C2E8();
        SYS_DelTask(D_0059AD24);
        D_0059AD24 = NULL;
    }
}

/* from ovl/bmap/work/port/EVPF_PachiQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PachiQuery(void)
{
    return D_0059AD24 != NULL;
}

/* from ovl/bmap/work/recovered/EVPF_PachiReset.c */
/* Adds the characters that appeared since the face task started: gives each new one with a face model a free face slot. */
void EVPF_PachiReset(void)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiSlot *slot;
    EvpfPachiFace *face;
    s16 list[32];
    s32 n;
    s32 charaNo;
    s32 handle;
    s32 found;
    s32 i;
    s32 j;
    s32 k;

    if (D_0059AD24 == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059AD24->state;
    FMAP_getCharaALL(list);
    found = 0;
    for (n = 0; (charaNo = list[n]) >= 0; n++, found = 0) {
        for (i = 0; i < 12 && work->chara[i].charaNo >= 0; i++) {
            if (work->chara[i].charaNo == charaNo) {
                found = 1;
                break;
            }
        }
        if (i == 12) {
            work->chara[12].charaNo = -1;
        }
        if (found || i >= 12) {
            continue;
        }
        handle = FMAP_MlHandleSerch(charaNo);
        if (handle < 0 || B3D_ModelGetFrame(handle, 12) == NULL) {
            continue;
        }
        chara = &work->chara[i];
        chara->charaNo = charaNo;
        chara->model = handle;
        chara[1].charaNo = -1;
        slot = &work->slot[i];
        slot->handle = -1;
        /* find a face handle no other slot uses */
        for (j = 0; j < 12; j++) {
            found = 0;
            for (k = 0; k < 12 && work->chara[k].charaNo >= 0; k++) {
                if (work->slot[k].handle == j) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                slot->handle = j;
                break;
            }
        }
        if (slot->handle < 0) {
            slot->handle = 0;
            return;
        }
        slot->state = 0;
        slot->timer = 0;
        face = (EvpfPachiFace *)LFaceAnimGetBuf(slot->handle);
        LFaceAnimSetDefaultBuf(slot->handle);
        face->model = work->chara[i].model;
        B3D_GetModel(face->model)->unk54 = (s32)LFaceAnimCallbackFunc;
        for (k = 7; k >= 0; k--) {
            face->node[k].flags = 0xC0000000;
        }
        face->node[8].rot = D_005A5EA8[0];
        face->node[9].rot = D_005A5EA8[1];
        face->node[10].rot = D_005A5EA8[2];
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", EVPF_PachiCharaFaceStart);

/* from ovl/bmap/work/recovered/EVPF_PachiCharaSleep.c */
void EVPF_PachiCharaSleep(s32 charaNo, s32 time, s32 sleep)
{
    EvpfPachiWork *work;
    s32 i;

    if (D_0059AD24 != NULL) {
        work = (EvpfPachiWork *)D_0059AD24->state;
        for (i = 0; i < 12; i++) {
            if (charaNo == work->chara[i].charaNo) {
                if (sleep != 0) {
                    if (work->slot[i].flags & 0x4000) {
                        return;
                    }
                    work->slot[i].sleepTime = time;
                    work->slot[i].flags |= 0x8000;
                } else {
                    work->slot[i].state = 5;
                    work->slot[i].flags &= 0x3FFF;
                }
                return;
            }
        }
    }
}

/* from ovl/bmap/work/recovered/EVPF_PachiCharaGetStat.c */
s32 EVPF_PachiCharaGetStat(s32 charaNo)
{
    EvpfPachiWork *work;
    s32 i;
    s32 busy;

    if (D_0059AD24 == NULL) {
        return 1;
    }
    work = (EvpfPachiWork *)D_0059AD24->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            busy = work->slot[i].flags & 0x4000;
            return busy != 0;
        }
    }
    return 1;
}

/* from ovl/bmap/work/recovered/EVPF_PachiGetHandle.c */
s32 EVPF_PachiGetHandle(s32 charaNo)
{
    EvpfPachiWork *work;
    s32 i;

    if (D_0059AD24 == NULL) {
        return -1;
    }
    work = (EvpfPachiWork *)D_0059AD24->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            return work->slot[i].handle;
        }
    }
    return -1;
}

/* from ovl/bmap/work/recovered/func_0057B320.c */
s32 func_0057B320(s32 charaNo, void *data, s32 mode, s32 arg3)
{
    EvpfPakData *pak = (EvpfPakData *)data;
    EvpfPachiWork *pachi;
    EvpfPakWork *work;
    EvpfPakModel *model;
    EvpfPakMorph *morph;
    Task *task;
    s32 handle;
    s32 i;
    s32 ch;

    handle = -1;
    if (D_0059AD24 == NULL) {
        return 0;
    }
    pachi = (EvpfPachiWork *)D_0059AD24->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == pachi->chara[i].charaNo) {
            if (pachi->slot[i].unk12 == -1) {
                return 0;
            }
            handle = pachi->slot[i].handle;
            break;
        }
    }
    if (handle < 0) {
        return 0;
    }
    if (D_0059AD20 == NULL) {
        task = SYS_RgstTask(func_0057B500, 0x50, 1);
        memset(task->state, 0, 0x50);
        D_0059AD20 = task;
    }
    work = (EvpfPakWork *)D_0059AD20->state;
    work->data = pak;
    work->speed = (f32)pak->frames / pak->rate;
    work->unkC = handle;
    work->charaNo = charaNo;
    work->unk4A = arg3;
    work->flags = 0x80000000;
    work->unk8 = 0;
    work->unk4C = 0;
    if (mode != 0) {
        work->flags = 0xC0000000;
    }
    model = (EvpfPakModel *)LFaceAnimGetBuf(work->unkC);
    morph = model->morph;
    for (ch = 0; ch < 4; ch++, morph++) {
        if (ch == 0) {
            morph->flags = 0xA0000000;
        } else {
            morph->flags = 0xC0000000;
        }
    }
    return pak->frames;
}

/* from ovl/bmap/work/recovered/func_0057B4C0.c */
void func_0057B4C0(s32 handle)
{
    EvpfPakModel *model;
    s32 i;

    model = (EvpfPakModel *)LFaceAnimGetBuf(handle);
    for (i = 3; i >= 0; i--) {
        model->morph[i].flags = 0;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057B500);

/* from ovl/bmap/work/recovered/func_0057C0F8.c */
/* Collects the characters that have a face model and sets up their face animation slots. */
void func_0057C0F8(void)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiSlot *slot;
    EvpfPachiFace *face;
    s16 list[32];
    s32 charaNo;
    s32 handle;
    s32 i;
    s32 j;

    if (D_0059AD24 == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059AD24->state;
    FMAP_getCharaALL(list);
    chara = work->chara;
    for (i = 0; i < 12; i++) {
        charaNo = list[i];
        if (charaNo < 0) {
            chara->charaNo = -1;
            break;
        }
        handle = FMAP_MlHandleSerch(charaNo);
        if (handle >= 0 && B3D_ModelGetFrame(handle, 12) != NULL) {
            chara->charaNo = charaNo;
            chara->model = handle;
            chara++;
        }
    }
    if (i == 12) {
        work->chara[12].charaNo = -1;
    }
    slot = work->slot;
    chara = work->chara;
    for (i = 0; i < 12 && chara->charaNo >= 0; i++, chara++, slot++) {
        slot->handle = i;
        slot->state = 0;
        slot->timer = 0;
        face = (EvpfPachiFace *)LFaceAnimGetBuf(i);
        LFaceAnimSetDefaultBuf(slot->handle);
        face->model = chara->model;
        B3D_GetModel(face->model)->unk54 = (s32)LFaceAnimCallbackFunc;
        for (j = 7; j >= 0; j--) {
            face->node[j].flags = 0xC0000000;
        }
        face->node[8].rot = D_005A5EA8[0];
        face->node[9].rot = D_005A5EA8[1];
        face->node[10].rot = D_005A5EA8[2];
    }
}

/* from ovl/bmap/work/recovered/func_0057C2E8.c */
void func_0057C2E8(void)
{
    EvpfPachiWork *work = (EvpfPachiWork *)D_0059AD24->state;
    s32 i;
    for (i = 0; i < 12 && work->chara[i].charaNo >= 0; i++) {
        LFaceAnimBuf *face = LFaceAnimGetBuf(work->slot[i].handle);
        s32 model = face->handle;
        LFaceAnimSetDefaultBuf(work->slot[i].handle);
        face->handle = model;
        B3D_GetModel(model)->unk54 = 0;
    }
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057C390);

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_0057C4E0);

/* from ovl/bmap/work/recovered/func_0057CAF0.c */
void func_0057CAF0(EvpfPachiChara *chara, EvpfPachiSlot *slot)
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
                if (i >= 6 && i < 14) func_0057CDF0(face, joint, i + 6, 0, 1);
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

/* from ovl/bmap/work/recovered/func_0057CDF0.c */
s32 func_0057CDF0(LFaceAnimBuf *face, LFaceAnimJoint *joint, s32 node, s32 scaleFrom, s32 scaleTo)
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

/* from ovl/bmap/work/recovered/PartsList_Open.c */
/* Opens the parts list for one MS parts slot: builds the list of fitting parts in stock and its window. */
s32 PartsList_Open(s32 slot, s32 ms, s32 camera)
{
    u8 kindTbl[9] = { 6, 6, 6, 6, 4, 5, 2, 3, 1 };
    Task *task;
    BmapWinWork *win;
    B3d2DDrawPrim *prim;
    u16 equipped;
    s32 item;
    s32 count;
    s32 i;
    s32 kind;

    D_0059AD7C = 1;
    D_0059AD78 = 3;
    D_006589F0 = 0;
    D_0059AD84 = 0;
    D_006589FC = kindTbl[slot];
    D_00658A00 = ms < 0;
    D_0059AD70 = SYS_RgstTask(func_0057DA70, 1, (u16)D_0059AD90);
    D_006589F8 = 0;
    if (D_00658A00 == 0) {
        if (slot >= 0 && slot < 4) {
            /* weapon slots unk52[6..9], addressed from unit 0 (gives the original's operand order) */
            equipped = *(u16 *)((u8 *)&GLB_DATA->unk1DA8[0].unk52[6] + (ms * sizeof(GlbRec1DA8) + slot * 2));
        } else if (slot == 4) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[1];
        } else if (slot == 5) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[2];
        } else if (slot == 6) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[3];
        } else if (slot == 7) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[4];
        } else if (slot == 8) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[5];
        }
    } else {
        if (slot >= 0 && slot < 4) {
            equipped = *(u16 *)((u8 *)&GLB_DATA->unkBD8[0].unk20[6] + (~ms * sizeof(GlbRecBD8) + slot * 2));
        } else if (slot == 4) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[1];
        } else if (slot == 5) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[2];
        } else if (slot == 6) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[3];
        } else if (slot == 7) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[4];
        } else if (slot == 8) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[5];
        }
    }
    if ((D_00658A00 == 1 || (u32)(D_006589FC - 1) >= 3) && equipped != 0xFFFF) {
        D_00657E60[D_006589F8] = 0xFFFF;
    } else {
        D_00657E60[D_006589F8] = 0xFFFE;
    }
    D_00658610[D_006589F8] = 1;
    D_006589F8++;
    for (i = 0; i < 983; i++) {
        item = GLB_DATA->unk4[i];
        if (item != 0xFFFF && (s8)GLB_DATA->unk7B2[item] > 0) {
            if (GLB_DATA->unk22FC[item].unk1F == 2) {
                kind = GLB_DATA->unk22FC[item].unk20;
                if ((D_006589FC == 6 && GLB_DATA->unkF6A8[kind].unk0 >= D_006589FC) || D_006589FC == GLB_DATA->unkF6A8[kind].unk0) {
                    count = (s8)GLB_DATA->unk7B2[item] - sobiChuItemCnt(item);
                    if (count < 0) {
                        count = 0;
                    }
                    if (count != 0) {
                        D_00657E60[D_006589F8] = item;
                        D_00658610[D_006589F8] = count;
                        D_006589F8++;
                    }
                }
            }
        }
    }
    D_006589F4 = (D_006589F8 >= 15) ? 14 : D_006589F8;
    task = func_6A3E28(D_0059AD90 - 1);
    win = (BmapWinWork *)task->state;
    D_0059AD74 = task;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 0x101;
    win->unk6 = 0x38;
    win->unk8 = 0xF7;
    win->unkA = D_006589F4 * 0x18 + 0x1E;
    win->unk33 = 1;
    if (D_006589F8 > 0) {
        win->unkC = 1;
        win->unkE = 6;
        win->unk10 = 0x10;
        win->unk12 = 0xE6;
        win->unk14 = 0x16;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk32 = 1;
    if (D_006589F8 >= 15) {
        win->unk17 = 1;
        win->unk20 = D_005A5F18[0];
        win->unk1C = 0.0f;
        win->unk22 = win->unk14 + (D_006589F4 - 1) * 0x18;
        D_006589E8 = (f32)win->unk22 / (f32)D_006589F8;
        win->unk18 = D_006589E8 * (f32)D_006589F4 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    win->unk24 = D_0059AD8C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = D_0059AD88 + 0xE;
    for (i = 0; i < 14; i++) {
        prim = B3D_Get2DDrawPrim(D_0059AD88 + i);
        prim->unk8 = 0x100;
        prim->unkC = camera;
        prim->unkF = 3;
        prim->unkD = 1;
        prim->unkE = D_0059AD8C + 4;
        prim->color.r = 0xFF;
        prim->color.g = 0xFF;
        prim->color.b = 0xFF;
        prim->color.a = 0xFF;
        prim->unk28 = win_texHList[win_texHIdxList[83]];
        prim->unk2A = 0;
        prim->unk2C = 0;
        prim->unk2E = 0x14;
        prim->unk30 = 0x14;
        prim->unk32 = 0;
        prim->unk34 = 0;
        prim->unk38 = 1.0f;
        prim->unk3C = 0;
        prim->x = (f32)(win->unk4 + 6);
        prim->y = (f32)(win->unk6 + 0x10 + i * 0x18);
        prim->unk48 = ourGlobals.zBufferNear;
        B3D_Link2DDrawPrim(D_0059AD88 + i);
    }
    return 0;
}

/* from ovl/bmap/work/n139/PartsList_Refresh.c */
/* Rebuilds the parts list after a change (stock counts) and refits its window and scroll position. */
s32 PartsList_Refresh(void)
{
    BmapWinWork *win;
    s32 item;
    s32 count;
    s32 i;
    s32 kind;

    win = (BmapWinWork *)D_0059AD74->state;
    D_006589F8 = 0;
    if (D_00658A00 == 1 || (u32)(D_006589FC - 1) >= 3) {
        D_00657E60[D_006589F8] = 0xFFFF;
        D_00658610[D_006589F8] = 1;
        D_006589F8++;
    }
    for (i = 0; i < 983; i++) {
        item = GLB_DATA->unk4[i];
        if (item != 0xFFFF && (s8)GLB_DATA->unk7B2[item] > 0) {
            if (GLB_DATA->unk22FC[item].unk1F == 2) {
                kind = GLB_DATA->unk22FC[item].unk20;
                if ((D_006589FC == 6 && GLB_DATA->unkF6A8[kind].unk0 >= D_006589FC) || D_006589FC == GLB_DATA->unkF6A8[kind].unk0) {
                    count = (s8)GLB_DATA->unk7B2[item] - sobiChuItemCnt(item);
                    if (count < 0) {
                        count = 0;
                    }
                    D_00657E60[D_006589F8] = item;
                    D_00658610[D_006589F8] = count;
                    D_006589F8++;
                }
            }
        }
    }
    D_006589F4 = (D_006589F8 >= 15) ? 14 : D_006589F8;
    win->unkA = D_006589F4 * 0x18 + 0x1E;
    if (D_006589F8 >= 15) {
        win->unk17 = 1;
        win->unk20 = D_005A5F18[0];
        win->unk22 = win->unk14 + (D_006589F4 - 1) * 0x18;
        D_006589E8 = (f32)win->unk22 / (f32)D_006589F8;
        win->unk18 = D_006589E8 * (f32)D_006589F4 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
        if (D_006589F8 < D_0059AD84 + D_006589F4) {
            D_0059AD84 = D_006589F8 - D_006589F4;
        }
    } else {
        D_0059AD84 = 0;
        win->unk17 = 0;
    }
    if (D_006589F8 == 0) {
        win->unkC = 0;
    } else if (D_006589F0 >= D_006589F8) {
        D_006589F0 = D_006589F8 - 1;
    }
    return 0;
}

/* from ovl/bmap/work/port/PartsList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 PartsList_GetStat(void)
{
    return D_0059AD78;
}

/* from ovl/bmap/work/port/PartsList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 PartsList_GetPressButton(void)
{
    return D_006589EC;
}

/* from ovl/bmap/work/n139/PartsList_GetSelectItem.c */
/* Returns the item under the parts list cursor (-1: list not open, -2: disabled entry). */
s32 PartsList_GetSelectItem(void)
{
    if (D_0059AD70 != NULL) {
        if (D_00657E60[D_0059AD84 + D_006589F0] == 0xFFFE) {
            return -2;
        }
        return D_00657E60[D_0059AD84 + D_006589F0];
    }
    return -1;
}

/* from ovl/bmap/work/recovered/PartsInfoPanel_Suspend.c */
s32 PartsInfoPanel_Suspend(s32 suspend)
{
    if (D_0059AD78 != 0) {
        if (suspend) {
            D_0059AD78 = 2;
        } else {
            D_0059AD78 = 1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/recovered/PartsList_SetBright.c */
s32 PartsList_SetBright(s32 brightness)
{
    if (D_0059AD74 != NULL) {
        ((u8 *)D_0059AD74->state)[1] = brightness;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/recovered/PartsList_Close.c */
s32 PartsList_Close(void) {
    D_0059AD78 = 4;
    return 0;
}

/* from ovl/bmap/work/n140/func_0057DA70.c */
/* Task of the parts list: cursor/scroll input, cursor blink and scroll bar, then prints the visible parts with their stock counts and sets their kind icons. */
void func_0057DA70(Task *task)
{
    const char *colors[2] = { "<CL=$8e8e8eff>", "<CL=$ffffffff>" };
    BmapWinWork *win = (BmapWinWork *)D_0059AD74->state;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 step;
    s32 kind;
    f32 y;

    if (D_0059AD78 == 3) {
        D_0059AD78 = 1;
    } else if (D_0059AD78 == 1) {
        if ((sys_padTrig[0] & 0x40) && D_0059AD7C != 0) {
            if (D_00658610[D_0059AD84 + D_006589F0] > 0) {
                SNDDRV_StartSound(0xFD);
                D_0059AD78 = 2;
                D_006589EC = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if ((sys_padTrig[0] & 0x20) && D_0059AD7C != 0) {
            SNDDRV_StartSound(0xFE);
            D_0059AD78 = 2;
            D_006589EC = 0;
        } else if (sys_padTrig[0] & 2) {
            step = D_006589F8 - (D_0059AD84 + D_006589F4);
            step = (step >= D_006589F4) ? D_006589F4 : step;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0059AD84 += step;
            } else if (D_006589F0 != D_006589F4 - 1) {
                SNDDRV_StartSound(0xFC);
                D_006589F0 = D_006589F4 - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            step = (D_0059AD84 < D_006589F4) ? D_0059AD84 : D_006589F4;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0059AD84 -= step;
            } else if (D_006589F0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_006589F0 = 0;
            }
        } else if ((sys_padTrig[0] & 0x1000) || (sys_padRepeat[0] & 0x1000)) {
            if ((sys_padTrig[0] & 0x1000) && D_006589F0 == 0 && D_0059AD84 == 0) {
                if (D_006589F4 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_006589F0 = D_006589F4 - 1;
                if (D_006589F8 >= D_006589F4) {
                    D_0059AD84 = D_006589F8 - D_006589F4;
                }
            } else if (D_006589F0 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_006589F0--;
            } else if (D_0059AD84 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0059AD84--;
            } else if (D_006589F0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_006589F0--;
            }
        } else if ((sys_padTrig[0] & 0x4000) || (sys_padRepeat[0] & 0x4000)) {
            if ((sys_padTrig[0] & 0x4000) && D_006589F0 + D_0059AD84 == D_006589F8 - 1) {
                if (D_006589F4 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_006589F0 = 0;
                D_0059AD84 = 0;
            } else if (D_006589F0 < D_006589F4 - 2) {
                SNDDRV_StartSound(0xFC);
                D_006589F0++;
            } else if (D_0059AD84 + D_006589F0 < D_006589F8 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0059AD84++;
            } else if (D_006589F0 < D_006589F4 - 1) {
                SNDDRV_StartSound(0xFC);
                D_006589F0++;
            }
        }
    } else if (D_0059AD78 == 4) {
        SYS_DelTask(D_0059AD70);
        win = (BmapWinWork *)D_0059AD74->state;
        win->unk0 = 1;
        D_0059AD78 = 0;
        D_0059AD70 = NULL;
        D_0059AD74 = NULL;
        for (i = 0; i < 14; i++) {
            B3D_UnLink2DDrawPrim(D_0059AD88 + i);
        }
        return;
    }

    /* cursor blink */
    if (D_0059AD78 == 2) {
        win->unk16 = 50;
    } else if (D_0059AD80 != 0) {
        step = win->unk16;
        step += B3D_GetVSyncInterval();
        if (step <= 100) {
            win->unk16 = step;
        } else {
            win->unk16 = 100;
            D_0059AD80 = 0;
        }
    } else {
        step = win->unk16;
        step -= B3D_GetVSyncInterval();
        if (step < 0) {
            win->unk16 = 0;
            D_0059AD80 = 1;
        } else {
            win->unk16 = step;
        }
    }
    win->unk10 = D_005A5F18[D_006589F0];

    /* scroll bar position */
    if (win->unk17 != 0) {
        win->unk1C = D_006589E8 * (f32)D_0059AD84;
        if ((f32)(win->unk22 - 8) < win->unk1C + win->unk18) {
            win->unk1C = (f32)(win->unk22 - 8) - win->unk18;
        }
    }

    if (win->unk3 != 0) {
        /* the original prototype takes the size as u16 (lhu, no sign extension) */
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetFont(1);
        FSF_SetPriority((u16)D_0059AD8C + 4);
        FSF_SetFontColor(255, 255, 255, 255);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 255);
        for (i = 0; i < D_006589F4; i++) {
            y = D_005A5F38[i];
            FSF_MoveFocus(1, 29.0f, y);
            if (D_00657E60[D_0059AD84 + i] == 0xFFFE) {
                FSF_Print("Cancel");
            } else if (D_00657E60[D_0059AD84 + i] == 0xFFFF) {
                FSF_Print("Remove Part");
            } else {
                kind = D_00658610[D_0059AD84 + i] > 0;
                FSF_Print("%s%s</CL>", colors[kind], (char *)&GLB_DATA->unk22FC[D_00657E60[D_0059AD84 + i]]);
                FSF_MoveFocus(1, 200.0f, y);
                FSF_FlagOn(0x8000);
                if (D_00658610[D_0059AD84 + i] > 0) {
                    FSF_Print("%2d", D_00658610[D_0059AD84 + i]);
                } else {
                    FSF_Print("<CL=$8e8e8eff>\201\100\201\174</CL>"); /* grey full-width space + dash */
                }
                FSF_FlagOff(0x8000);
            }
        }
    }
    if (win->unk3 != 0 && D_006589FC == 6) {
        for (i = 0; i < D_006589F4; i++) {
            prim = B3D_Get2DDrawPrim(D_0059AD88 + i);
            prim->unk8 |= 1;
            if (D_00657E60[D_0059AD84 + i] != 0xFFFE && D_00657E60[D_0059AD84 + i] != 0xFFFF) {
                kind = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[D_00657E60[D_0059AD84 + i]].unk20].unk1;
            } else {
                kind = 0;
            }
            prim = B3D_Get2DDrawPrim(D_0059AD88 + i);
            if (kind == 0) {
                prim->unk8 &= ~1;
            } else {
                u16 u = D_005A5F58[kind * 2];
                u16 v = (D_005A5F58 + 1)[kind * 2]; /* the v half of the pair */
                prim->unk2C = v;
                prim->unk2A = u;
            }
        }
    } else {
        for (i = 0; i < D_006589F4; i++) {
            prim = B3D_Get2DDrawPrim(D_0059AD88 + i);
            prim->unk8 &= ~1;
        }
    }
}

/* from ovl/bmap/work/n140/sobiChuItemCnt.c */
/* Counts how many copies of an item are currently equipped by the sortie units (and stocked units). */
s32 sobiChuItemCnt(s32 itemNo)
{
    GlbItemRow *row = GLB_ITEM_ROW(itemNo);
    s32 infoNo = GLB_ITEM_INFONO(row);
    u8 kind = GLB_ITEM_KIND(row);
    s32 count;
    u32 i;
    u32 j;
    GlbRec1DA8 *rec;

    count = 0;
    if (kind == 1) {
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
                rec = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[i].unk0];
                for (j = 0; j < 6; j++) {
                    if (rec->unk22[j].part == itemNo) {
                        count++;
                    }
                }
            }
        }
    } else if (kind == 2) {
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
                rec = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[i].unk0];
                if (rec->unk52[0] == infoNo) count++;
                if (rec->unk52[1] == infoNo) count++;
                if (rec->unk52[2] == infoNo) count++;
                if (rec->unk52[3] == infoNo) count++;
                if (rec->unk52[4] == infoNo) count++;
                if (rec->unk52[5] == infoNo) count++;
                for (j = 0; j < 4; j++) {
                    if (rec->unk52[6 + j] == infoNo) {
                        count++;
                    }
                }
            }
        }
        for (i = 0; i < 45; i++) {
            GlbRecBD8 *stock = &GLB_DATA->unkBD8[i];
            if (stock->unk20[0] != 0xFFFF) {
                if (stock->unk20[0] == infoNo) count++;
                if (stock->unk20[1] == infoNo) count++;
                if (stock->unk20[2] == infoNo) count++;
                if (stock->unk20[3] == infoNo) count++;
                if (stock->unk20[4] == infoNo) count++;
                if (stock->unk20[5] == infoNo) count++;
                for (j = 0; j < 4; j++) {
                    if (stock->unk20[6 + j] == infoNo) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}

/* from ovl/bmap/work/n141/PilotList_Open.c */
/* Opens the pilot list (party pilots and their MS names) with its window. */
s32 PilotList_Open(s32 mode, s32 camera)
{
    Task *listTask;
    Task *winTask;
    PilotListWork *work;
    BmapWinWork *win;
    u32 i;
    u8 slot;

    if (D_0059AD9C != 0) {
        return 0;
    }
    listTask = SYS_RgstTask(func_0057EB60, sizeof(PilotListWork), (u16)D_0059ADB0);
    work = (PilotListWork *)listTask->state;
    D_0059AD94 = listTask;
    D_00658A18 = 0;
    for (i = 0; i < 6; i++) {
        slot = GLB_DATA->unkB89[i];
        if (slot != 0xFF) {
            work->charNo[D_00658A18] = GLB_DATA->unkB90[slot].unk0;
            work->kind[D_00658A18] = i + 1;
            work->enable[D_00658A18] = TownNaibu_MsNorikaeKanoChk(i);
            sprintf(work->name[D_00658A18], D_005A5FF0, &GLB_DATA->unk1880[work->charNo[D_00658A18]]);
            sprintf(work->msName[D_00658A18], D_005A5FF0, &GLB_DATA->unk1DA8[work->charNo[D_00658A18]]);
            D_00658A18++;
        }
    }
    D_00658A14 = (D_00658A18 >= 7) ? 6 : D_00658A18;
    /* the window task creator takes only the priority (see MemberList_Open / Kakunin2_Open) */
    winTask = func_6A3E28(D_0059ADB0 - 1);
    win = (BmapWinWork *)winTask->state;
    D_0059AD98 = winTask;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk4 = 0xD8;
    win->unk6 = 0x38;
    win->unk8 = 0x120;
    win->unk3 = 1;
    win->unkA = D_00658A14 * 0x18 + 0x35;
    if (D_00658A14 > 0) {
        win->unk33 = 1;
        win->unkC = 1;
        win->unkE = 5;
        win->unk10 = 0x29;
        win->unk12 = 0x116;
        win->unk14 = 0x14;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk18 = 0.0f;
    win->unk32 = 0;
    win->unk1C = 0.0f;
    win->unk17 = 0;
    win->unk24 = D_0059ADAC;
    win->unk28 = 0;
    win->unk22 = 0;
    win->unk30 = D_0059ADA8;
    win->unk2C = camera;
    D_00658A0C = 0;
    D_0059ADA0 = 1;
    D_00658A10 = 0;
    D_0059AD9C = 3;
    return 0;
}

/* from ovl/bmap/work/port/PilotList_GetSata.c */
/* Returns nonzero while the config window is open. */
s32 PilotList_GetSata(void)
{
    return D_0059AD9C;
}

/* from ovl/bmap/work/recovered/PilotList_ButtonMode.c */
s32 PilotList_ButtonMode(s32 mode)
{
    D_0059ADA0 = mode;
    return 0;
}

/* from ovl/bmap/work/port/PilotList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 PilotList_GetPressButton(void)
{
    return D_00658A08;
}

/* from ovl/bmap/work/n141/PilotList_GetCharNo.c */
/* Returns the character number under the pilot list cursor (0xFF when the list is closed). */
s32 PilotList_GetCharNo(void)
{
    if (D_0059AD94 != NULL) {
        return ((PilotListWork *)D_0059AD94->state)->charNo[D_00658A0C];
    }
    return 0xFF;
}

/* from ovl/bmap/work/n141/PilotList_IsSelect.c */
/* Returns whether the pilot under the cursor may be selected (0 when the list is closed). */
s32 PilotList_IsSelect(void)
{
    if (D_0059AD94 != NULL) {
        return ((PilotListWork *)D_0059AD94->state)->enable[D_00658A0C];
    }
    return 0;
}

/* from ovl/bmap/work/recovered/PilotList_Suspend.c */
s32 PilotList_Suspend(s32 suspend)
{
    if (D_0059AD9C != 0) {
        if (suspend) {
            D_0059AD9C = 2;
        } else {
            D_0059AD9C = 1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/recovered/PilotList_Disp.c */
s32 PilotList_Disp(s32 disp)
{
    if (D_0059AD98 != NULL) {
        ((BmapWinWork *)D_0059AD98->state)->unk3 = disp;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/recovered/PilotList_Bright.c */
s32 PilotList_Bright(s32 brightness)
{
    if (D_0059AD98 != NULL) {
        ((u8 *)D_0059AD98->state)[1] = brightness;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n141/PilotList_Refresh.c */
/* Rebuilds the pilot list (party pilots and their MS names) and resizes its window. */
s32 PilotList_Refresh(void)
{
    PilotListWork *work;
    BmapWinWork *win;
    u32 i;
    u8 slot;

    work = (PilotListWork *)D_0059AD94->state;
    D_00658A18 = 0;
    for (i = 0; i < 6; i++) {
        slot = GLB_DATA->unkB89[i];
        if (slot != 0xFF) {
            work->charNo[D_00658A18] = GLB_DATA->unkB90[slot].unk0;
            work->kind[D_00658A18] = i + 1;
            work->enable[D_00658A18] = TownNaibu_MsNorikaeKanoChk(i);
            sprintf(work->name[D_00658A18], D_005A5FF0, &GLB_DATA->unk1880[work->charNo[D_00658A18]]);
            sprintf(work->msName[D_00658A18], D_005A5FF0, &GLB_DATA->unk1DA8[work->charNo[D_00658A18]]);
            D_00658A18++;
        }
    }
    D_00658A14 = (D_00658A18 >= 7) ? 6 : D_00658A18;
    win = (BmapWinWork *)D_0059AD98->state;
    win->unkA = D_00658A14 * 0x18 + 0x35;
    if (D_00658A18 == 0) {
        win->unkC = 0;
    } else {
        win->unkC = 1;
        if (D_00658A0C >= D_00658A14) {
            D_00658A0C = D_00658A14 - 1;
        }
    }
    return 0;
}

/* from ovl/bmap/work/recovered/PilotList_Close.c */
s32 PilotList_Close(void)
{
    if (D_0059AD9C != 0) {
        SYS_DelTask(D_0059AD94);
        ((BmapWinWork *)D_0059AD98->state)->unk0 = 1;
        D_0059AD9C = 0;
        D_0059AD94 = NULL;
        D_0059AD98 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n142/func_0057EB60.c */
/* Pilot list task: moves the cursor/scroll with the pad, blinks the cursor bar and prints the pilots. */
void func_0057EB60(Task *task)
{
    PilotListWork *work;
    BmapWinWork *win;
    s32 step;
    s32 value;
    s32 i;
    s32 shade;

    work = (PilotListWork *)D_0059AD94->state;
    win = (BmapWinWork *)D_0059AD98->state;
    if (D_0059AD9C == 3) {
        D_0059AD9C = 1;
    } else if (D_0059AD9C == 1) {
        if (D_0059ADA0 == 2) {
            if (D_003C98C0 & 4) {
                if (D_00658A0C == 0 && D_00658A10 == 0) {
                    if (D_00658A14 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00658A0C = D_00658A14 - 1;
                    if ((s32)D_00658A18 >= D_00658A14) {
                        D_00658A10 = D_00658A18 - D_00658A14;
                    }
                } else if (D_00658A0C < 2) {
                    if (D_00658A10 != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_00658A10--;
                    } else if (D_00658A0C != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_00658A0C--;
                    }
                } else {
                    SNDDRV_StartSound(0xFC);
                    D_00658A0C--;
                }
                D_00658A08 = 2;
            } else if (D_003C98C0 & 8) {
                if (D_00658A0C + D_00658A10 == D_00658A18 - 1) {
                    if (D_00658A14 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00658A10 = 0;
                    D_00658A0C = 0;
                } else if (D_00658A0C >= D_00658A14 - 2) {
                    if (D_00658A0C + D_00658A10 < (s32)D_00658A18 - 2) {
                        SNDDRV_StartSound(0xFC);
                        D_00658A10++;
                    } else if (D_00658A0C < D_00658A14 - 1) {
                        SNDDRV_StartSound(0xFC);
                        D_00658A0C++;
                    }
                } else {
                    SNDDRV_StartSound(0xFC);
                    D_00658A0C++;
                }
                D_00658A08 = 2;
            }
        } else if ((D_003C98C0 & 0x40) && D_0059ADA0 != 0) {
            if (work->enable[D_00658A10 + D_00658A0C] == 1) {
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
            D_00658A08 = 1;
            D_0059AD9C = 2;
        } else if ((D_003C98C0 & 0x20) && D_0059ADA0 != 0) {
            SNDDRV_StartSound(0xFE);
            D_0059AD9C = 2;
            D_00658A08 = 0;
        } else if (D_003C98C0 & 2) {
            step = D_00658A18 - (D_00658A10 + D_00658A14);
            if (step >= D_00658A14) {
                step = D_00658A14;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A10 += step;
            } else if (D_00658A0C != D_00658A14 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C = D_00658A14 - 1;
            }
        } else if (D_003C98C0 & 1) {
            step = D_00658A14;
            if (D_00658A10 < D_00658A14) {
                step = D_00658A10;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A10 -= step;
            } else if (D_00658A0C != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C = 0;
            }
        } else if (D_003C98C0 & 0x1000) {
            if (D_00658A0C != 0 || D_00658A10 != 0) {
                goto cursor_up;
            }
            SNDDRV_StartSound(0xFC);
            D_00658A0C = D_00658A14 - 1;
            if ((s32)D_00658A18 >= D_00658A14) {
                D_00658A10 = D_00658A18 - D_00658A14;
            }
        } else if (D_003C98A0 & 0x1000) {
        cursor_up:
            if (D_00658A0C >= 2) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C--;
            } else if (D_00658A10 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A10--;
            } else if (D_00658A0C != 0) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C--;
            }
        } else if (D_003C98C0 & 0x4000) {
            if (D_00658A0C + D_00658A10 != D_00658A18 - 1) {
                goto cursor_down;
            }
            SNDDRV_StartSound(0xFC);
            D_00658A10 = 0;
            D_00658A0C = 0;
        } else if (D_003C98A0 & 0x4000) {
        cursor_down:
            if (D_00658A0C < D_00658A14 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C++;
            } else if (D_00658A10 + D_00658A0C < (s32)D_00658A18 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00658A10++;
            } else if (D_00658A0C < D_00658A14 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00658A0C++;
            }
        }
    }

    if (D_0059AD9C == 2) {
        win->unk16 = 50;
    } else if (D_0059ADA4 != 0) {
        value = win->unk16;
        value += B3D_GetVSyncInterval();
        if (value < 101) {
            win->unk16 = value;
        } else {
            win->unk16 = 100;
            D_0059ADA4 = 0;
        }
    } else {
        value = win->unk16;
        value -= B3D_GetVSyncInterval();
        if (value < 0) {
            win->unk16 = 0;
            D_0059ADA4 = 1;
        } else {
            win->unk16 = value;
        }
    }
    win->unk10 = D_00658A0C * 24 + 41;

    if (win->unk3 != 0) {
        /* called with the window's unsigned width/height unconverted */
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetFont(1);
        FSF_SetPriority(D_0059ADAC + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 0xFF);
        FSF_MoveFocus(1, 22.0f, 9.0f);
        FSF_Print(D_005A5FF8);
        FSF_MoveFocus(1, 108.0f, 9.0f);
        FSF_Print(D_005A6000);
        for (i = 0; i < (s32)D_00658A18; i++) {
            shade = work->enable[i] ? 0xFF : 0x80;
            FSF_SetFontColor(shade, shade, shade, 0xFF);
            FSF_MoveFocus(1, 9.0f, i * 24 + 43);
            FSF_Print(D_005A6028, (s8)work->kind[i], work->name[i]);
            FSF_MoveFocus(1, 150.0f, i * 24 + 43);
            FSF_Print(D_005A5FF0, work->msName[i]);
        }
    }
}

/* from ovl/bmap/work/n142/ESEF_ScreenEffectStart.c */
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
            if (D_0059ADB8[i] == NULL) {
                freeSlot = i;
            } else if (((EsefWork *)D_0059ADB8[i]->state)->id == id) {
                return 0;
            }
        }
        if (freeSlot >= 0) {
            task = SYS_RgstTask(func_00580050, sizeof(EsefWork), 1);
            memset(task->state, 0, sizeof(EsefWork));
            D_0059ADB8[freeSlot] = task;
            work = (EsefWork *)task->state;
            work->id = id;
            work->type = -1;
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_ScreenEffectStop);

/* from ovl/bmap/work/n142/func_0057F530.c */
/* Ends the effect type of a stopping screen effect unless another running effect still uses it. */
void func_0057F530(EsefWork *work)
{
    EsefWork *other;
    s32 inUse;
    s32 i;

    inUse = 0;
    for (i = 0; i < 5; i++) {
        if (D_0059ADB8[i] != NULL) {
            other = (EsefWork *)D_0059ADB8[i]->state;
            if (other->id != work->id && other->type == work->type) {
                inUse = 1;
                break;
            }
        }
    }
    if (!inUse) {
        if (work->type != 0x17 || SWEF_SwEffectState() == 5) {
            func_00580018(work->type);
        }
    }
}

/* from ovl/bmap/work/n142/ESEF_ScreenEffectQuery.c */
/* Returns whether screen effect `id` is still running (effects 11-19 end when their sprite fades out). */
s32 ESEF_ScreenEffectQuery(s32 id)
{
    Task **slot;
    EsefWork *work;

    slot = func_0057FF88(id);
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

/* from ovl/bmap/work/n142/ESEF_ScreenEffectPause.c */
/* Pauses or resumes screen effect `id` (only effects below 20 can be paused). */
s32 ESEF_ScreenEffectPause(s32 id, s32 pause)
{
    Task **slot;
    EsefWork *work;

    slot = func_0057FF88(id);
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

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ESEF_LFilterMakeChunk);

/* from ovl/bmap/work/n143/ESEF_LFilterMake.c */
/* Starts a light filter task in the first free slot with a copy of data; returns the slot or -1. */
s32 ESEF_LFilterMake(EsefLFilterData *data)
{
    Task *task;
    EsefLFilterWork *work;
    s32 id;

    if (data == NULL) {
        return -1;
    }
    for (id = 0; id < 7 && D_0059ADD0[id] != NULL; id++) {
    }
    if (id == 7) {
        return -1;
    }
    task = SYS_RgstTask(func_00580FB0, sizeof(EsefLFilterWork), 1);
    memset(task->state, 0, sizeof(EsefLFilterWork));
    D_0059ADD0[id] = task;
    work = (EsefLFilterWork *)task->state;
    work->data = *data;
    work->prims = D_00658A40[id];
    work->index = id;
    work->mode = data->mode;
    work->unk2E = 0;
    return id;
}

/* from ovl/bmap/work/n143/ESEF_LFilterRemove.c */
/* Deletes every light filter task and unlinks its draw primitives. */
void ESEF_LFilterRemove(void)
{
    EsefLFilterWork *work;
    s32 id;
    s32 count;
    s32 i;

    for (id = 0; id < 7; id++) {
        if (D_0059ADD0[id] != NULL) {
            work = (EsefLFilterWork *)D_0059ADD0[id]->state;
            count = (work->data.mode == 2) ? 1 : 32;
            for (i = 0; i < count; i++) {
                func_00582780(&work->prims[i]);
            }
            SYS_DelTask(D_0059ADD0[id]);
            D_0059ADD0[id] = NULL;
        }
    }
}

/* from ovl/bmap/work/n143/ESEF_LFilterQuery.c */
/* Returns 1 when any light filter task is active. */
s32 ESEF_LFilterQuery(void)
{
    s32 id;

    for (id = 0; id < 7; id++) {
        if (D_0059ADD0[id] != NULL) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/bmap/work/n143/ESEF_LFilterGetData.c */
/* Returns the work of light filter slot id, or NULL when the slot is free. */
EsefLFilterWork *ESEF_LFilterGetData(s32 id)
{
    if (D_0059ADD0[id] == NULL) {
        return NULL;
    }
    return (EsefLFilterWork *)D_0059ADD0[id]->state;
}

/* from ovl/bmap/work/n143/ESEF_LFilterSetData.c */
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

    task = D_0059ADD0[id];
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

/* from ovl/bmap/work/n143/ESEF_LFilterSetDispChunk.c */
/* Shows or hides every active light filter. */
s32 ESEF_LFilterSetDispChunk(s32 show)
{
    s32 id;

    for (id = 0; id < 7; id++) {
        if (D_0059ADD0[id] != NULL) {
            ESEF_LFilterSetDisp(id, show);
        }
    }
    return 1;
}

/* from ovl/bmap/work/n143/ESEF_LFilterSetDisp.c */
/* Shows or hides light filter slot id (bit 15 of the flags hides it); returns 0 when the slot is free. */
s32 ESEF_LFilterSetDisp(s32 id, s32 show)
{
    EsefLFilterWork *work;

    if (D_0059ADD0[id] == NULL) {
        return 0;
    }
    work = (EsefLFilterWork *)D_0059ADD0[id]->state;
    if (show) {
        work->flags &= 0x7FFF;
    } else {
        work->flags |= 0x8000;
    }
    return 1;
}

/* from ovl/bmap/work/n144/ESEF_LFilterMakeForBattle.c */
/* Sets battle light filter number id (0..0x35) from the table; returns 0 for an invalid number. */
s32 ESEF_LFilterMakeForBattle(u32 id)
{
    if (id >= 0x36) {
        return 0;
    }
    func_0057FF00(&D_0059B038[id]);
    return 1;
}

/* from ovl/bmap/work/n144/ESEF_LFilterMakeForEventBtl.c */
/* Sets event-battle light filter number id (0..3) from the table; returns 0 for an invalid number. */
s32 ESEF_LFilterMakeForEventBtl(u32 id)
{
    if (id >= 4) {
        return 0;
    }
    func_0057FF00(&D_0059B470[id]);
    return 1;
}

/* from ovl/bmap/work/n144/func_0057FF00.c */
/* Installs a light filter definition (four corner colours and blend flag) as the battle light filter. */
void func_0057FF00(EsefLFilterDef *def)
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

/* from ovl/bmap/work/n144/func_0057FF88.c */
/* Returns the slot of the running screen effect with number id, or NULL when it is not running. */
Task **func_0057FF88(s32 id)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_0059ADB8[i] != NULL && ((EsefScreenWork *)D_0059ADB8[i]->state)->id == id) {
            return &D_0059ADB8[i];
        }
    }
    return NULL;
}

/* from ovl/bmap/work/n144/func_0057FFD0.c */
/* Creates the screen-effect camera (number 0x17) the first time it is needed. */
void func_0057FFD0(s32 camera)
{
    if (camera == 0x17) {
        if (((B3dCamera *)B3D_GetCamera(0x17))->camera == NULL) {
            B3D_CreateCamera(0x17);
            ((B3dCamera *)B3D_GetCamera(0x17))->unk20 = 3;
        }
    }
}

/* from ovl/bmap/work/n144/func_00580018.c */
/* Deletes the screen-effect camera (number 0x17) if it exists. */
void func_00580018(s32 camera)
{
    if (camera == 0x17) {
        if (((B3dCamera *)B3D_GetCamera(0x17))->camera != NULL) {
            B3D_DelCamera(0x17);
        }
    }
}

/* from ovl/bmap/work/n144/func_00580050.c */
/* Screen-effect task: runs the handler of the effect number stored in its work. */
void func_00580050(Task *task)
{
    D_0059B4C0[((EsefScreenWork *)task->state)->id](task);
}

/* from ovl/bmap/work/recovered/func_00580088.c */
void func_00580088(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B590[work->state](work) != 1);
}

/* from ovl/bmap/work/n144/func_005800E8.c */
/* Colour-fade screen effect: sets up a full-screen coloured window, then fades its alpha in or out. */
s32 func_005800E8(EsefScreenWork *work)
{
    s32 i;
    s32 j;
    s32 mode;
    s32 alpha;
    s32 current;
    u16 height;
    s16 y;
    B3dRGBA color;

    switch (work->step) {
    case 0:
        for (i = 0; i < 20; i++) {
            if (work->id != i && func_0057FF88(i) != NULL) {
                ESEF_ScreenEffectStop(i);
            }
        }
        if (work->id < 11 && func_0057FF88(20) != NULL) {
            ESEF_ScreenEffectStop(20);
        }
        work->camera = 0x17;
        mode = 2;
        if (work->id == 0x13 || work->id == 8) {
            mode = 1;
            work->camera = EVMF_GetCamera();
        }
        work->priority = (work->id >= 11) ? 0x6B5 : 0x6B4;
        work->fade = D_0059ADF0[work->id];
        func_0057FFD0(work->camera);
        alpha = (work->id < 11) ? 0xFF : 0;
        if (work->id == 9 || work->id == 10) {
            alpha = 0xB4;
        }
        if (func_0057FF88(0x1B) != NULL) {
            height = 0x158;
            y = 0x34;
        } else {
            height = 0x1C0;
            y = 0;
        }
        color.r = work->fade[1];
        color.g = work->fade[2];
        color.b = work->fade[3];
        color.a = alpha;
        MSF_Setup2DColWnd(work->wnd, work->priority, work->camera, 0x200, height, color, 0, y, mode, 0);
        work->step++;
        break;
    case 1:
        if (work->flags & 0x8000) {
            break;
        }
        alpha = (work->id < 11) ? 0 : 0xFF;
        current = work->colors[0].a;
        if (ABS(current - alpha) <= work->fade[0]) {
            if (alpha != 0) {
                for (j = 0; j < 4; j++) {
                    work->colors[j].a = 0xFF;
                }
            } else {
                ESEF_ScreenEffectStop(work->id);
            }
        } else {
            alpha = work->colors[0].a;
            if (work->id < 11) {
                alpha -= work->fade[0];
            } else {
                alpha += work->fade[0];
            }
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha > 0xFF) {
                alpha = 0xFF;
            }
            for (j = 0; j < 4; j++) {
                work->colors[j].a = alpha;
            }
        }
        break;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/func_005803C8.c */
void func_005803C8(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B598[work->state](work) != 1);
}

/* from ovl/bmap/work/n145/func_00580428.c */
/* Screen effect 20: captures the frame buffer into a full-screen sprite, then fades the sprite out. */
s32 func_00580428(EsefScreenWork *work)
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
            if (func_0057FF88(i) != NULL) {
                ESEF_ScreenEffectStop(i);
            }
        }
        work->fade = D_0059ADF0[work->id];
        work->camera = 0x17;
        work->priority = 0x6B4;
        B3D_MakeNullTexture(0x18, 0x200, 0x1C0, 1, 1, 0x4B);
        func_0057FFD0(work->camera);
        dma = (B3dDmaPacket *)B3D_GetDmaData(5);
        dma->flags |= 7;
        dma->unk4 = 3;
        dma->unk18 = D_00658DC0;
        dma->unk14 = 0x102;
        dma->callback = B3D_MakeFrameBufToTextureRasterPacketCB;
        dma->unk1C = 0x4B;
        dma->unk10 = 0;
        B3D_LinkDmaData(5);
        work->step++;
    case 1:
        if (func_0057FF88(0x1B) != NULL) {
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

/* from ovl/bmap/work/recovered/func_005806F8.c */
void func_005806F8(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B5A0[work->state](work) != 1);
}

/* from ovl/bmap/work/n145/func_00580758.c */
/* Blur screen effects 21-23: creates the blur on the first step and sets it up from the effect's parameter set. */
s32 func_00580758(EsefScreenWork *work)
{
    EsefBlurParam *param;

    if (work->step == 0) {
        /* the original passes a second argument (1) that SWEF_BlurMake does not take */
        ((s32 (*)(s32, s32))SWEF_BlurMake)(3, 1);
        param = &D_0059AE48[work->id - 21];
        SWEF_BlurParam_Blend(param->blend[0], param->blend[1], param->blend[2]);
        SWEF_BlurParam_Shake(0.0f, 0.0f);
        SWEF_BlurParam_Emit(param->emitScale[0], param->emitScale[1], 0x100, 0xE0);
        SWEF_BlurParam_BlendMode(5, 6);
        SWEF_BlurParam_Wind(param->wind[0], param->wind[1], param->wind[2]);
        /* the call only matches with the float arguments first in the prototype (EABI passes them in
         * $f12/$f13 either way, only the order gcc evaluates them in changes) */
        ((s32 (*)(f32, f32, s32, s32))SWEF_BlurParam_Rotate)(0.0f, 0.0f, 0, 0);
        SWEF_BlurParam_Color(0xFF, 0xFF, 0xFF, 0xFF);
        work->step++;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/func_00580840.c */
void func_00580840(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B5A8[work->state](work) != 1);
}

/* from ovl/bmap/work/n145/func_005808A0.c */
/* Camera-shake screen effects 24, 26 and 30: jolts camera 3 by a random offset every frame (30 also blurs and ends by itself). */
s32 func_005808A0(EsefScreenWork *work)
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
            B3D_SetMatrixLookAt(camera->matrix, &target, &D_0059B5B0);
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

/* from ovl/bmap/work/recovered/func_00580B48.c */
void func_00580B48(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B5C0[work->state](work) != 1);
}

/* from ovl/bmap/work/n145/func_00580BA8.c */
/* Screen effect 27 (letterbox): puts a black bar at the top and the bottom of the screen and switches the message camera. */
s32 func_00580BA8(EsefScreenWork *work)
{
    s32 i;
    s32 mode;

    if (work->step == 0) {
        work->priority = 0x6B6;
        work->camera = 0x17;
        func_0057FFD0(work->camera);
        mode = 0;
        for (i = 0; i < 2; i++) {
            MSF_Setup2DColWnd(work->wnd + i * 0x34, work->priority + i, work->camera, 0x200, 0x34, D_005A6038, 0, i * 0x18C, mode, 0);
        }
        work->prevCamera = EVMF_SetCamera(work->camera);
        work->step++;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/func_00580CB0.c */
void func_00580CB0(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B5C8[work->state](work) != 1);
}

/* from ovl/bmap/work/n145/func_00580D10.c */
/* Switch screen effects 25, 28 and 29: stops the field sounds, boots the switch effect, then ends one frame later. */
s32 func_00580D10(EsefScreenWork *work)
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

/* from ovl/bmap/work/recovered/func_00580E40.c */
void func_00580E40(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B5D0[work->state](work) != 1);
}

/* from ovl/bmap/work/n145/func_00580EA0.c */
/* Gradient screen effects 31-50: stops the other gradients and puts up a full-screen gradient window from the effect's colour set. */
s32 func_00580EA0(EsefScreenWork *work)
{
    EsefGradDef *def;
    s32 i;
    u16 height;
    s16 y;

    if (work->step == 0) {
        for (i = 31; i < 51; i++) {
            if (work->id != i && func_0057FF88(i) != NULL) {
                ESEF_ScreenEffectStop(i);
            }
        }
        work->camera = 3;
        work->priority = 0x5E5;
        func_0057FFD0(work->camera);
        if (func_0057FF88(0x1B) != NULL) {
            height = 0x158;
            y = 0x34;
        } else {
            height = 0x1C0;
            y = 0;
        }
        def = &D_0059AEA8[work->id - 31];
        MSF_Setup2DGrdWnd(work->wnd, work->priority, work->camera, 0x200, height, def->colors, 0, y, 0, 0);
        if (def->additive) {
            (*(SwefSwEffectSprite **)work->wnd)->unkD = 3;
        }
        work->step++;
    }
    return 1;
}

/* from ovl/bmap/work/recovered/func_00580FB0.c */
void func_00580FB0(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_0059B5D8[*(s16 *)((u8 *)work + 0x2c)](work) != 1);
}

/* from ovl/bmap/work/n146/func_00581010.c */
/* Draws a camera-facing ring of 32 2D quad segments around a 3D position (creates the quads on the first call). */
s32 func_00581010(BmapRingMarker *ring)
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
            func_005825E0(&ring->quads[i], (ring->index << 5) + i + 0x5E5, 3, 1, 1, colors, 0, 0, 0);
            if (ring->alphaMode == 1) {
                ring->quads[i]->unkD = 3;
            }
        }
        ring->step++;
    case 1:
        if (ring->radius != 0.0f) {
            hidden = 0;
            if (func_00582450(&ring->pos, center) == 0) {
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
                if (func_00582450(&top, edge) == 0) {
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
                    func_005814B8(ring, i, center, offset);
                }
            }
        }
        break;
    }
    return 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", func_005814B8);

/* from ovl/bmap/work/n147/func_00581A70.c */
/* The do { } while (0) blocks are RenderWare MACRO_START/MACRO_STOP macro bodies (RwV3dNegate, RwV3dCrossProduct). */
/* Draws a camera-facing, rotated panel of 8x4 2D quads with a vertical top-to-bottom color gradient (creates the quads on the first call). */
s32 func_00581A70(BmapGradientPanel *panel)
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
                func_005825E0(&panel->quads[row * 4 + col], (panel->index << 5) + (row * 4 + col) + 0x5E5, 3, 16, 16, colors, 0, 0, 0);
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
        if (func_00582450(&panel->pos, center) == 0) {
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
        if (func_00582450(&point, side) == 0) {
            hidden = 1;
        }
        offset.z = 0.0f;
        offset.x = 0.0f;
        offset.y = -panel->height;
        RwV3dTransformVector(&point, &offset, matrix);
        point.x += panel->pos.x;
        point.y += panel->pos.y;
        point.z += panel->pos.z;
        if (func_00582450(&point, bottom) == 0) {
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

/* from ovl/bmap/work/n147/func_00582240.c */
/* Sets the color of a light filter quad's edge vertex from top to bottom color by its distance ratio to a point. */
void func_00582240(EsefLFilterWork *work, s32 index, s32 *point, s32 corner)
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

/* from ovl/bmap/work/n147/func_00582450.c */
/* Projects a world position to 512x448 screen coordinates with camera 3; returns 0 if it is behind the camera. */
s32 func_00582450(B3dV3d *pos, s32 *screen)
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

/* from ovl/bmap/work/n147/func_00582508.c */
/* Light filter step: creates the full-screen quad on the first call, then shows or hides it by the work's flags. */
s32 func_00582508(EsefLFilterWork *work)
{
    switch (work->unk2E) {
    case 0:
        func_005825E0(work->prims, (work->index << 5) + 0x5E5, 3, 0x200, 0x1C0, work->data.colors, 0, 0, 1);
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

/* from ovl/bmap/work/n148/func_005825E0.c */
/* Sets up and links a textured w x h 2D quad (prim id) at (x, y) with four vertex colors; stores it in *out. */
s32 func_005825E0(B3d2DQuadPrim **out, s32 id, s32 mode, u16 w, u16 h, B3dRGBA *colors, s16 x, s16 y, u8 blend)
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

/* from ovl/bmap/work/n148/func_00582780.c */
/* Unlinks the 2D quad *prim (if any); returns 1 when it was unlinked. */
s32 func_00582780(B3d2DQuadPrim **prim)
{
    if (*prim == NULL) {
        return 0;
    }
    return B3D_UnLink2DDrawPrim(((BmapTexQuadPrim *)*prim)->id) == 1;
}

INCLUDE_ASM("ovl/bmap/asm/nonmatchings/bmap", ShopMenu_Open);

/* from ovl/bmap/work/n148/ShopMenu_Suspend.c */
/* Suspends (2) or resumes (1) the shop menu; returns -1 when it is not open. */
s32 ShopMenu_Suspend(s32 suspend)
{
    ShopMenuWork *work;

    if (D_0059B5F8 != NULL) {
        work = (ShopMenuWork *)D_0059B5F8->state;
        work->state = suspend ? 2 : 1;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n148/ShopMenu_GetSata.c */
/* Returns the shop menu's state (0 when it is not open). */
s32 ShopMenu_GetSata(void)
{
    if (D_0059B5F8 != NULL) {
        return ((ShopMenuWork *)D_0059B5F8->state)->state;
    }
    return 0;
}

/* from ovl/bmap/work/n148/ShopMenu_GetPressButton.c */
/* Returns the button that closed the shop menu (-1 when it is not open). */
s32 ShopMenu_GetPressButton(void)
{
    if (D_0059B5F8 != NULL) {
        return ((ShopMenuWork *)D_0059B5F8->state)->pressButton;
    }
    return -1;
}

/* from ovl/bmap/work/n148/ShopMenu_GetCurosrPos.c */
/* Returns the menu entry id under the cursor (-1 when the menu is not open). */
s32 ShopMenu_GetCurosrPos(void)
{
    ShopMenuWork *work;

    if (D_0059B5F8 != NULL) {
        work = (ShopMenuWork *)D_0059B5F8->state;
        return D_005A6148[work->kind][work->item[work->cursor]];
    }
    return -1;
}

/* from ovl/bmap/work/n148/ShopMenu_SetCursorPos.c */
/* Puts the cursor on the menu entry with the given id; returns -1 when the menu is not open or has no such entry. */
s32 ShopMenu_SetCursorPos(s32 pos)
{
    ShopMenuWork *work;
    s32 i;
    s32 j;

    if (D_0059B5F8 != NULL) {
        work = (ShopMenuWork *)D_0059B5F8->state;
        for (i = 0; i < 6; i++) {
            if (D_005A6148[work->kind][i] == pos) {
                break;
            }
        }
        for (j = 0; j < 6; j++) {
            if (work->item[j] == i) {
                work->cursor = j;
                return 0;
            }
        }
    }
    return -1;
}

/* from ovl/bmap/work/recovered/ShopMenu_Disp.c */
s32 ShopMenu_Disp(s32 disp)
{
    if (D_0059B5F4 != NULL) {
        ((BmapWinWork *)D_0059B5F4->state)->unk3 = disp;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/recovered/ShopMenu_Bright.c */
s32 ShopMenu_Bright(s32 brightness)
{
    if (D_0059B5F4 != NULL) {
        ((u8 *)D_0059B5F4->state)[1] = brightness;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n149/ShopMenu_Close.c */
/* Closes the shop menu: tells its window to close and deletes the menu task. */
s32 ShopMenu_Close(void)
{
    BmapWinWork *win;

    if (D_0059B5F8 != NULL && D_0059B5F4 != NULL) {
        win = (BmapWinWork *)D_0059B5F4->state;
        win->unk0 = 1;
        SYS_DelTask(D_0059B5F8);
        D_0059B5F8 = NULL;
        D_0059B5F4 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n149/ShopMenu_Refresh.c */
/* Rebuilds the shop menu's item list from the town's available facilities and clamps the cursor. */
s32 ShopMenu_Refresh(void)
{
    ShopMenuWork *work;
    u8 sel[2];
    s32 i;

    if (D_0059B5F8 != NULL) {
        work = (ShopMenuWork *)D_0059B5F8->state;
        work->count = 0;
        for (i = 0; i < 6; i++) {
            work->item[i] = 0xFF;
        }
        TownNaibu_TopMenuSelectChk(work->kind, work->shopNo, &sel[0], &sel[1]);
        for (i = 0; i < 6; i++) {
            if ((sel[0] >> i) & 1) {
                work->item[work->count] = i;
                if ((sel[1] >> i) & 1) {
                    work->enable[work->count] = 1;
                } else {
                    work->enable[work->count] = 0;
                }
                work->count++;
            }
        }
        if (work->kind == 0) {
            TownNaibu_GetYadoyaCredit(work->shopNo, D_00658E40);
        }
        ((BmapWinWork *)D_0059B5F4->state)->unkC = work->count != 0;
        if (work->cursor >= work->count) {
            work->cursor = work->count - 1;
        }
        return 1;
    }
    return 0;
}

/* from ovl/bmap/work/n149/func_00582D68.c */
/* Shop menu task: moves the cursor with the pad, picks or cancels, blinks the cursor bar and prints the items. */
void func_00582D68(Task *task)
{
    ShopMenuWork *work = (ShopMenuWork *)task->state;
    u8 state = work->state;
    BmapWinWork *win = (BmapWinWork *)D_0059B5F4->state;
    s32 value;
    s32 i;

    if (state == 3) {
        work->state = 1;
    } else if (state == 1) {
        if (D_003C98C0 & 0x4000) {
            SNDDRV_StartSound(0xFC);
            if (work->cursor == work->count - 1) {
                work->cursor = 0;
            } else {
                work->cursor++;
            }
        } else if (D_003C98A0 & 0x4000) {
            if (work->cursor != work->count - 1) {
                SNDDRV_StartSound(0xFC);
                work->cursor++;
            }
        } else if (D_003C98C0 & 0x1000) {
            SNDDRV_StartSound(0xFC);
            if (work->cursor == 0) {
                work->cursor = work->count - 1;
            } else {
                work->cursor--;
            }
        } else if (D_003C98A0 & 0x1000) {
            if (work->cursor != 0) {
                SNDDRV_StartSound(0xFC);
                work->cursor--;
            }
        } else if (D_003C98C0 & 0x40) {
            if (work->enable[work->cursor] != 0) {
                SNDDRV_StartSound(0xFD);
                work->pressButton = state;
                work->state = 2;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (D_003C98C0 & 0x20) {
            SNDDRV_StartSound(0xFE);
            work->pressButton = 0;
            work->state = 2;
        }
    }

    if (work->state == 2) {
        win->unk16 = 50;
    } else if (D_0059B5FC != 0) {
        value = win->unk16;
        value += B3D_GetVSyncInterval();
        if (value < 101) {
            win->unk16 = value;
        } else {
            win->unk16 = 100;
            D_0059B5FC = 0;
        }
    } else {
        value = win->unk16;
        value -= B3D_GetVSyncInterval();
        if (value < 0) {
            win->unk16 = 0;
            D_0059B5FC = 1;
        } else {
            win->unk16 = value;
        }
    }
    win->unk10 = work->cursor * 28 + 8;

    if (win->unk3 != 0) {
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 10);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        if (work->kind == 0) {
            FSF_SetRegion(0x7A, 0x7E, 1);
        } else {
            FSF_SetRegion(100, 0x7E, 1);
        }
        FSF_SetFont(0);
        FSF_SetPriority(D_0059B5F0 + 4);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        FSF_MoveFocus(1, 10.0f, 9.0f);
        for (i = 0; i < work->count; i++) {
            FSF_MoveFocus(1, 10.0f, i * 28 + 9);
            if (work->enable[i] == 1) {
                FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                FSF_SetFontColor(0x8E, 0x8E, 0x8E, 0xFF);
            }
            if (work->kind == 0 && work->item[i] == 0) {
                FSF_Print(D_005A6170, D_0059B600[work->kind][work->item[i]]);
                if (D_00658E40[0] != 0) {
                    FSF_FlagOn(0x8000);
                    FSF_PrintRegion(D_005A6178, D_00658E40[0]);
                    FSF_FlagOff(0x8000);
                }
            } else if (work->kind == 0 && work->item[i] == 1) {
                FSF_Print(D_005A6170, D_0059B600[work->kind][work->item[i]]);
                if (D_00658E40[1] != 0) {
                    FSF_FlagOn(0x8000);
                    FSF_PrintRegion(D_005A6178, D_00658E40[1]);
                    FSF_FlagOff(0x8000);
                }
            } else {
                FSF_Print(D_005A6170, D_0059B600[work->kind][work->item[i]]);
            }
        }
        FSF_SetRegion(0, 0, 1);
    }
}

/* from ovl/bmap/work/n149/SosaGuide_Open.c */
/* Opens the controls guide ("Right analog stick: Rotate", ...) with its window. */
s32 SosaGuide_Open(s32 camera)
{
    Task *task;
    BmapWinWork *win;

    D_0059B690 = SYS_RgstTask(func_00583340, 0, (u16)D_0059B6A0);
    task = func_6A3E28(D_0059B6A0 - 1);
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

/* from ovl/bmap/work/n149/SosaGuide_Close.c */
/* Closes the controls guide: tells its window to close and deletes the guide task. */
s32 SosaGuide_Close(void)
{
    if (D_0059B690 != NULL) {
        ((BmapWinWork *)D_0059B694->state)->unk0 = 1;
        SYS_DelTask(D_0059B690);
        D_0059B690 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/bmap/work/n149/func_00583340.c */
/* Task of the controls guide: once its window is open, prints the two guide lines inside it. */
void func_00583340(Task *task)
{
    BmapWinWork *win = (BmapWinWork *)D_0059B694->state;

    if (win->unk3 != 0) {
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetPriority(D_0059B69C + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        FSF_SetFont(1);
        FSF_MoveFocus(1, 6.0f, 4.0f);
        FSF_Print(D_005A6188);
        FSF_MoveFocus(1, 6.0f, 23.0f);
        FSF_Print(D_005A61A8);
    }
}
