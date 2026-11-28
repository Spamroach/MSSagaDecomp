#include "common.h"
#include "tmap_decls.h"

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00516B80);

/* from ovl/tmap/work/port/func_00517168.c */
/* Releases one MS model slot: cancels a pending animation read, frees the animation and removes the model. */
void func_00517168(MsModelSlot *slot)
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

/* from ovl/tmap/work/port/func_005172B8.c */
/* Updates all four MS model slots and deletes the model task once every slot is free. */
void func_005172B8(void)
{
    MsModelSlot *slots;
    s16 i;

    if (D_00583880 == NULL) {
        return;
    }
    slots = (MsModelSlot *)D_00583880->state;
    for (i = 0; i < 4; i++) {
        func_00516B80(&slots[i]);
    }
    for (i = 0; i < 4; i++) {
        if (slots[i].state != -1) {
            return;
        }
    }
    SYS_DelTask(D_00583880);
    D_00583880 = NULL;
}

/* from ovl/tmap/work/port/CALL_Test.c */
/* Test entry: sets up the MS model cameras and lights. */
void CALL_Test(s16 count, s16 texture, f32 aspect)
{
    initMsModel(count, texture, aspect);
}

/* from ovl/tmap/work/port/initMsModel.c */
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

    D_00583884 = count;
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
        camera->world = B3D_MakeSceneSpace(&D_00583990, &D_005839A0, i + 2);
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
        def = D_00583890;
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

/* from ovl/tmap/work/port/cameraMsModel.c */
/* Returns the camera handle of an MS model view (the index itself). */
s16 cameraMsModel(s16 index)
{
    return index;
}

/* from ovl/tmap/work/port/endMsModel.c */
/* Deletes the scenes, cameras and lights of the MS model views and releases every model slot. */
void endMsModel(void)
{
    s16 i;
    s16 j;
    MsModelSlot *slots;

    for (i = 0; i < D_00583884; i++) {
        B3D_DelScene(((B3dCamera *)B3D_GetCamera(i + 0x11))->unk11);
        B3D_DelCamera(i + 0x11);
        for (j = 0; j < 4; j++) {
            B3D_DelLight(i * 4 + 2 + j);
        }
    }
    if (D_00583880 != NULL) {
        slots = (MsModelSlot *)D_00583880->state;
        for (i = 0; i < 3; i++) {
            func_00517168(&slots[i]);
        }
    }
}

/* from ovl/tmap/work/port/openMsModel2.c */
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
    if (D_00583880 == NULL) {
        D_00583880 = SYS_RgstTask((void (*)(Task *))func_005172B8, 0xC0, 0x18);
        if (D_00583880 == NULL) {
            return -1;
        }
        slots = (MsModelSlot *)D_00583880->state;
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
        slots = (MsModelSlot *)D_00583880->state;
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

/* from ovl/tmap/work/port/openMsModel.c */
/* Opens an MS model slot in the scene of the given camera with the default setting. */
s32 openMsModel(s16 id, s16 msNo, s16 camera)
{
    return openMsModel2(id, msNo, ((B3dCamera *)B3D_GetCamera(camera))->unk11, 0x27);
}

/* from ovl/tmap/work/port/waitMsModel.c */
/* Returns 1 when the MS model of a slot has finished loading (state 0x1E or 0x1F). */
s32 waitMsModel(s16 id)
{
    MsModelSlot *slot;

    if (D_00583880 == NULL) {
        return 0;
    }
    slot = &((MsModelSlot *)D_00583880->state)[id];
    if (slot->state == 0x1E) {
        return 1;
    }
    return slot->state == 0x1F;
}

/* from ovl/tmap/work/port/cutMsModel.c */
/* Stops the animation of a slot's MS model and marks the slot idle; returns the model handle. */
s32 cutMsModel(s16 id)
{
    MsModelSlot *slot;
    B3dModelParam *model;

    if (D_00583880 == NULL) {
        return -1;
    }
    slot = &((MsModelSlot *)D_00583880->state)[id];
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

/* from ovl/tmap/work/port/closeMsModel.c */
/* Releases the MS model of a slot; returns the slot or -1 when the task is not running. */
s32 closeMsModel(s16 id)
{
    s32 ret;

    if (D_00583880 != NULL) {
        func_00517168(&((MsModelSlot *)D_00583880->state)[id]);
        ret = id;
    } else {
        ret = -1;
    }
    return ret;
}

/* from ovl/tmap/work/port/setMsModel.c */
/* Sets the position and/or rotation of a slot's MS model. */
s32 setMsModel(s16 id, B3dV3d *pos, B3dV3d *rot)
{
    MsModelSlot *slots;

    if (D_00583880 == NULL) {
        return -1;
    }
    slots = (MsModelSlot *)D_00583880->state;
    if (pos != NULL) {
        slots[id].pos = *pos;
    }
    if (rot != NULL) {
        slots[id].rot = *rot;
    }
    return id;
}

/* from ovl/tmap/work/port/sceneMsModel.c */
/* Moves a slot's MS model to the scene of the given camera. */
s32 sceneMsModel(s16 id, s16 camera)
{
    MsModelSlot *slots;
    B3dCamera *cam;
    s32 ret;

    if (D_00583880 != NULL) {
        slots = (MsModelSlot *)D_00583880->state;
        cam = (B3dCamera *)B3D_GetCamera(camera);
        slots += id;
        slots->scene = cam->unk11;
        ret = id;
    } else {
        ret = -1;
    }
    return ret;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TownNaibu_TopMenuSelectChk);

/* from ovl/tmap/work/port/TownNaibu_GetSellPrice.c */
/* Returns the price a shop pays for an item (half its value), or -1 when it cannot be sold. */
s32 TownNaibu_GetSellPrice(s16 itemNo, s16 shopNo)
{
    s32 price = GLB_DATA->unk22FC[itemNo].unk24;

    if (price < 0) {
        return -1;
    }
    return price / 2;
}

/* from ovl/tmap/work/port/TownNaibu_GetStockUnitSellPrice.c */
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

/* from ovl/tmap/work/port/TownNaibu_GetBuyPrice.c */
/* Returns the price of an item in a shop: its value scaled by the shop's price rate (percent). */
s32 TownNaibu_GetBuyPrice(s16 itemNo, s16 shopNo)
{
    return GLB_DATA->unk22FC[itemNo].unk24 * glb_shop[shopNo].priceRate / 100;
}

/* from ovl/tmap/work/port/TownNaibu_BuyItem.c */
/* Adds the bought items to the item box and pays for them. */
void TownNaibu_BuyItem(s32 item, s8 num, s32 price)
{
    u16 itemNo = (u16)item;
    func_691B60(itemNo, num);
    GLB_DATA->unk0 -= price;
    if (GLB_DATA->unk0 < 0) {
        GLB_DATA->unk0 = 0;
    }
}

/* from ovl/tmap/work/port/TownNaibu_SellItem.c */
/* Removes the sold items from the item box and adds the money (capped at 999999). */
void TownNaibu_SellItem(s16 itemNo, s8 num, s32 price)
{
    func_691B60((u16)itemNo, -num);
    GLB_DATA->unk0 += price;
    if (GLB_DATA->unk0 >= 999999) {
        GLB_DATA->unk0 = 999999;
    }
}

/* from ovl/tmap/work/port/TownNaibu_SellStokcUnit.c */
/* Sells a stocked unit: adds the money (capped at 999999), removes its item and clears the stock slot. */
void TownNaibu_SellStokcUnit(u8 stockNo)
{
    GlbRecBD8 *unit = &GLB_DATA->unkBD8[stockNo];

    GLB_DATA->unk0 += TownNaibu_GetStockUnitSellPrice(stockNo);
    if (GLB_DATA->unk0 >= 999999) {
        GLB_DATA->unk0 = 999999;
    }
    func_691B60(unit->unk20[0], -1);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TownNaibu_KonyujiSobiChk);

/* from ovl/tmap/work/port/TownNaibu_GetYadoyaCredit.c */
/* Returns the inn's two prices (stay and rest) for inn number no. */
s32 TownNaibu_GetYadoyaCredit(u8 no, s32 *credit)
{
    s32 stayCredit = glb_yadoya[no].stayCredit;
    s32 restCredit = glb_yadoya[no].restCredit;

    credit[0] = stayCredit;
    credit[1] = restCredit;
    return 0;
}

/* from ovl/tmap/work/port/TownNaibu_ShukuhakuShuri.c */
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

/* from ovl/tmap/work/port/TownNaibu_Kyukei.c */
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

/* from ovl/tmap/work/port/TownNaibu_AddGuestChk.c */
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

/* from ovl/tmap/work/port/TownNaibu_AddGuest.c */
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
    func_695360(no, flags & 1, flag2, flag4, flag8);
}

/* from ovl/tmap/work/port/TownNaibu_SubPtMemberChk.c */
/* Returns 1 when character no may be taken out of the party, -1 when not. */
s32 TownNaibu_SubPtMemberChk(u8 no)
{
    if (GLB_DATA->unk1880[no].unk76 & 1) {
        return 1;
    }
    return -1;
}

/* from ovl/tmap/work/port/TownNaibu_SubGuest.c */
/* Takes character no out of the party: clears the member slot and closes the gap in the party order. */
void TownNaibu_SubGuest(u8 no)
{
    s32 slot;
    s32 i;

    for (slot = 0; slot < 6; slot++) {
        if (GLB_DATA->unkB90[slot].unk0 == no) {
            func_695E50(no, slot);
            func_695F30(no, slot);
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

/* from ovl/tmap/work/port/TownNaibu_MakeGuestAddList.c */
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

/* from ovl/tmap/work/port/TownNaibu_MakeGuestSubList.c */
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TownNaibu_MsKyokaCostLevel);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TownNaibu_GetMsKaizoParam);

/* from ovl/tmap/work/port/TownNaibu_HpKaizo.c */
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
        add = func_696018((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk2, ms->unk12, 0);
        slot->unk4 = func_696120(slot->unk4, ms->unk16[0], add);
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
        ms->unk16[0] += func_696018((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk2, ms->unk12, 0);
        ms->unk12++;
        hp = ms->unk16[0];
        return (hp > 9999) ? 9999 : hp;
    }
}

/* from ovl/tmap/work/port/TownNaibu_SokoKaizo.c */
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

/* from ovl/tmap/work/port/TownNaibu_UndoKaizo.c */
/* Raises the mobility upgrade level of a unit's MS (stock == 0) or a stocked MS by one and returns the new mobility (max 999). */
s32 TownNaibu_UndoKaizo(s16 no, s8 stock)
{
    u16 partNo;

    if (stock == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[no];
        s16 speed;

        partNo = ms->unk52[0];
        ms->unk16[4] += func_696018((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkC, ms->unk14, 2);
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
        ms->unk16[4] += func_696018((s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unkC, ms->unk14, 2);
        ms->unk14++;
        speed = ms->unk16[4];
        return (speed > 999) ? 999 : speed;
    }
}

/* from ovl/tmap/work/port/TownNaibu_KogekiKaizo.c */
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
        ms->unk16[1] += func_696018(base1, level, 1);
        ms->unk16[2] += func_696018(base2, level, 1);
        ms->unk13++;
        out[0] = (s16)ms->unk16[1];
        out[1] = (s16)ms->unk16[2];
    } else {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[no];

        level = ms->unk13;
        partNo = ms->unk20[0];
        base1 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk6;
        base2 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partNo].unk20].unk8;
        ms->unk16[1] += func_696018(base1, level, 1);
        ms->unk16[2] += func_696018(base2, level, 1);
        ms->unk13++;
        out[0] = (s16)ms->unk16[1];
        out[1] = (s16)ms->unk16[2];
    }
}

/* from ovl/tmap/work/port/TownNaibu_PartsColorNameChangeChk.c */
/* Returns 1 when the character in party slot may have parts colour and name changed (flag 4 clear). */
s32 TownNaibu_PartsColorNameChangeChk(u8 slot)
{
    if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk76 & 4) {
        return 0;
    }
    return 1;
}

/* from ovl/tmap/work/port/TownNaibu_GetPartsHenkaryo.c */
/* Works out the MS status values after swapping one part: current values plus the difference between the new and the old part. */
void TownNaibu_GetPartsHenkaryo(TownPartsHenkoParam *param, s32 *out)
{
    TownMsStatus now;
    TownMsStatus oldParts;
    TownMsStatus newParts;
    u16 i;

    func_0051A538(param->msNo, &now, param->kind);
    if (param->kind == 0) {
        func_0051A660(param->msNo, &now.val[3], param->unk8);
    }
    func_0051A8C8(func_0051A7B8(param->msNo, param->slot, param->kind), &oldParts);
    func_0051A8C8(param->newItemNo, &newParts);
    out[0] = now.val[0] + (newParts.val[0] - oldParts.val[0]) * now.val[7] / 10000;
    out[1] = now.val[1] + (newParts.val[0] - oldParts.val[0]);
    out[2] = now.val[2] + (newParts.val[1] - oldParts.val[1]);
    out[3] = now.val[3] + (newParts.val[2] - oldParts.val[2]);
    out[4] = now.val[4] + (newParts.val[3] - oldParts.val[3]);
    out[5] = now.val[5] + (newParts.val[4] - oldParts.val[4]);
    out[6] = now.val[6] + (newParts.val[5] - oldParts.val[5]);
    out[0] = func_695C00(out[0], 1);
    out[1] = func_695C00(out[1], 1);
    for (i = 2; i < 7; i++) {
        out[i] = func_695C00(out[i], 0);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TownNaibu_MsPartsHenko);

/* from ovl/tmap/work/port/TownNaibu_MsNorikaeKanoChk.c */
/* Returns whether the MS of the party member at this position in the party order may be changed. */
s32 TownNaibu_MsNorikaeKanoChk(u8 order)
{
    if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[order]].unk0].unk76 & 8) {
        return 0;
    }
    return 1;
}

/* from ovl/tmap/work/port/TownNaibu_MsNorikae.c */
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
            sum0 += func_696018(base0, i, 0);
        }
        for (i = 0; i < ms->unk13; i++) {
            sum1 += func_696018(base1, i, 1);
            sum2 += func_696018(base2, i, 1);
        }
        for (i = 0; i < ms->unk14; i++) {
            sum4 += func_696018(base4, i, 2);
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
        func_6949C0(msNo, -1);
        func_6951C8(func_695C38(msNo), &ms->unk74);
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF && GLB_DATA->unkB90[i].unk0 == msNo) {
                GLB_DATA->unkB90[i].unk4 = ms->unk16[0];
                GLB_DATA->unkB90[i].unk1 = ms->unk15;
            }
        }
    }
}

/* from ovl/tmap/work/port/func_0051A538.c */
/* Reads the current status values of an MS (kind 0) or of a stock unit (kind 1). */
void func_0051A538(u16 msNo, TownMsStatus *status, s8 kind)
{
    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
        s32 memberNo = func_6962D8(msNo);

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

/* from ovl/tmap/work/port/func_0051A660.c */
/* Status values of an MS without the bonuses of the listed equipment items it has fitted. */
void func_0051A660(u16 msNo, s32 *out, s32 arg2)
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

/* from ovl/tmap/work/port/func_0051A7B8.c */
/* Item number fitted in a parts slot of an MS (kind 0) or of a stock unit (kind 1); -1 if there is no such slot. */
s32 func_0051A7B8(u16 msNo, s8 slot, s8 kind)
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

/* from ovl/tmap/work/port/func_0051A8C8.c */
/* Status bonuses of a parts item (all zero for no item). */
void func_0051A8C8(u16 itemNo, TownMsStatus *param)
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

/* from ovl/tmap/work/port/func_0051A968.c */
/* Writes new status values back to an MS (kind 0) or a stock unit (kind 1). */
void func_0051A968(s16 msNo, TownPartsHenkoWork *work, s8 kind)
{
    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
        s16 memberNo = func_6962D8(msNo);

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

/* from ovl/tmap/work/port/func_0051AA78.c */
/* Puts an item into a parts slot of an MS (kind 0) or a stock unit (kind 1); removing one of the four option parts closes the gap. */
void func_0051AA78(s16 msNo, u16 itemNo, s8 slot, s8 kind)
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

/* from ovl/tmap/work/port/func_0051AC18.c */
/* Finds the equipment entry of an MS that holds the given part (for slots 6 and 7 only an entry of type 3 or 4); -1 if none. */
s32 func_0051AC18(s16 msNo, u16 infoNo, u8 slot)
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

/* from ovl/tmap/work/port/func_0051ACC0.c */
/* Works out the status values of an MS after one part is swapped (current values plus new part minus old part). */
void func_0051ACC0(TownPartsHenkoParam *param, TownPartsHenkoWork *work)
{
    TownMsStatus now;
    TownMsStatus oldParts;
    TownMsStatus newParts;

    func_0051A538(param->msNo, &now, param->kind);
    func_0051A8C8(func_0051A7B8(param->msNo, param->slot, param->kind), &oldParts);
    func_0051A8C8(param->newItemNo, &newParts);
    work->val[0] = now.val[0] + (newParts.val[0] - oldParts.val[0]) * now.val[7] / 10000;
    work->val[1] = now.val[1] + (newParts.val[0] - oldParts.val[0]);
    work->val[2] = now.val[2] + (newParts.val[1] - oldParts.val[1]);
    work->val[3] = now.val[3] + (newParts.val[2] - oldParts.val[2]);
    work->val[4] = now.val[4] + (newParts.val[3] - oldParts.val[3]);
    work->val[5] = now.val[5] + (newParts.val[4] - oldParts.val[4]);
    work->val[6] = now.val[6] + (newParts.val[5] - oldParts.val[5]);
}

/* from ovl/tmap/work/port/EvtScene_SetSceneAdr.c */
void EvtScene_SetSceneAdr(s32 arg0) {
    D_0059FC88 = arg0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EvtScene_Init);

/* from ovl/tmap/work/port/EvtScene_EndChk.c */
/* Returns the battle result flag. */
s8 EvtScene_EndChk(void)
{
    return D_0059FC84;
}

/* from ovl/tmap/work/port/func_0051BC00.c */
/* Event scene task: waits for the scene's stream, runs the scene frame by frame, then tears it down and gives control back to the field. */
void func_0051BC00(Task *task)
{
    EvtSceneWork *work;
    EvtScene *scene;
    B3dCamera *camera;
    B3dModel *model;
    B3dLightSlot *light;
    s32 handle;
    s32 stat;
    s32 i;

    work = (EvtSceneWork *)D_0059FC80->state;
    scene = D_0059FC8C;
    if (work->unk26 == 0) {
        if (func_0051D590(D_005A0568) != 0) {
            work->unk26 = 1;
        }
        return;
    }
    if (work->unk26 == 1 && D_005A0568 >= 0) {
        if (SNDDRV_IsReadyPlayStart(D_005A0568) != 0) {
            work->unk26 = 2;
        }
        return;
    }
    func_0051D5E8(scene, work);
    if (work->unk26 == 3) {
        if (func_0051C468(scene, work) != 0) {
            work->unk26 = 4;
        }
        return;
    }
    if (D_005839C0 == 1) {
        return;
    }
    if ((u16)work->unk1C == 0) {
        camera = B3D_GetCamera(3);
        camera->unk20 |= 1;
        FMAP_TaskDispOn();
    }
    if ((u16)work->unk1C < scene->unk8) {
        func_0051C1C0(scene, work);
        func_0051C648(scene, work);
        func_0051C8C8(scene, work);
        handle = -1;
        func_0051C978(scene, work, &handle);
        func_0051D510(handle);
        func_0051CB70(scene, work);
        func_0051CD08(scene, work);
        func_0051CF80(scene, work);
        func_0051D048(scene, work);
    } else if ((u16)work->unk1C == scene->unk8) {
        for (i = 0; i < D_0059FD24; i++) {
            B3D_GetParticle(D_0059FD10[i])->unkA = 0;
        }
        for (i = 0; i < D_0059FD78; i++) {
            MEFFECT_EffectGetWork(D_0059FD28[i])->unk0 = 0xFE;
        }
        for (i = 0; i < D_005A0560; i++) {
            MEFFECT_EffectGetWork(D_005A0538[i])->unk0 = 0xFE;
        }
        for (i = 0; i < D_0059FD08; i++) {
            model = B3D_GetModel(D_0059FC90[i]);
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
        func_0051DC70();
        FMAP_TaskDispOff();
        if (D_005A0564 >= 0) {
            SNDDRV_StopSound(D_005A0564);
        }
        if (D_005A0568 >= 0) {
            SNDDRV_StopSound(D_005A0568);
        }
        work->unk27 = 1;
    } else if (work->unk27 != 0) {
        for (i = 0; i < D_0059FD78; i++) {
            if (D_0059FD28[i] >= 0) {
                if (MEFFECT_EffectGetWork(D_0059FD28[i])->unk0 != 0xFF) {
                    return;
                }
                MEFFECT_EffectDel(D_0059FD28[i]);
                D_0059FD28[i] = -1;
            }
        }
        for (i = 0; i < D_005A0560; i++) {
            if (D_005A0538[i] >= 0) {
                if (MEFFECT_EffectGetWork(D_005A0538[i])->unk0 != 0xFF) {
                    return;
                }
                MEFFECT_EffectDel(D_005A0538[i]);
                D_005A0538[i] = -1;
            }
        }
        if (D_005A0564 >= 0) {
            stat = SNDDRV_GetStat(D_005A0564);
            if (stat != 0 && stat != 4) {
                return;
            }
            D_005A0564 = -1;
        }
        if (D_005A0568 >= 0) {
            stat = SNDDRV_GetStat(D_005A0568);
            if (stat != 0 && stat != 4) {
                return;
            }
            D_005A0568 = -1;
        }
        for (i = 0; i < scene->lightCount; i++) {
            if (D_0059FD80[i] >= 0) {
                B3D_DelLight(D_0059FD80[i]);
                D_0059FD80[i] = -1;
            }
        }
        if (scene->unk10 > 0) {
            for (i = 0; i < 2; i++) {
                B3D_DelLight(D_0059FE18[i]);
            }
        }
        FMAP_CameraMode(0);
        light = B3D_GetLight(0);
        light->unkA |= 1;
        light = B3D_GetLight(1);
        light->unkA |= 1;
        FMAP_TaskSleepOff();
        SYS_DelTask(D_0059FC80);
        D_0059FC80 = NULL;
        D_0059FC84 = 1;
        D_005839C0 = 0;
        return;
    }
    if ((u16)work->unk1C <= 0xFFFE) {
        work->unk1C++;
    }
}

/* from ovl/tmap/work/port/func_0051C1C0.c */
/* Runs the scene's sound commands due on the current frame: stops, starts, pauses or fades the sounds they name. */
void func_0051C1C0(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneCommand *cmd;
    s32 mode;
    s8 stop;

    for (; work->unk1E < (s16)scene->commandCount; work->command++, work->unk1E++) {
        cmd = work->command;
        if ((u16)work->unk1C != cmd->frame) {
            return;
        }
        mode = func_0051D4B8(cmd->type);
        if (mode == 0) {
            if (cmd->code == D_005A0568) {
                D_005A0568 = -1;
            } else if (cmd->code == *(s32 *)0x01FFF878 || cmd->code == *(s32 *)0x01FFF87C) {
            } else if (cmd->code == D_005A0564) {
                D_005A0564 = -1;
            } else {
                for (;;) {
                }
            }
            if (SNDDRV_StopSound(cmd->code) < 0) {
                for (;;) {
                }
            }
        } else if (mode == 1) {
            if (cmd->code == D_005A0568) {
                if (SNDDRVN_StreamPause(D_005A0568, 0) < 0) {
                    for (;;) {
                    }
                }
            } else {
                if (SNDDRV_StartSound(cmd->code) < 0) {
                    for (;;) {
                    }
                }
                if (cmd->type == 1) {
                    D_005A0564 = cmd->code;
                } else {
                    *(s32 *)0x01FFF878 = cmd->code;
                }
            }
        } else if (mode == 2) {
            SNDDRV_StreamFade(cmd->code, cmd->unkA, cmd->unk6, cmd->unk8, 0);
            if (cmd->type == 2) {
                D_005A0564 = cmd->code;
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

/* from ovl/tmap/work/port/func_0051C468.c */
/* Runs the scene's remaining sound commands at scene end (stops, starts or fades the sounds they name); returns 0 if a sound could not be started. */
s32 func_0051C468(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneCommand *cmd;
    s32 mode;

    for (; work->unk1E < (s16)scene->commandCount; work->command++, work->unk1E++) {
        cmd = work->command;
        mode = func_0051D4B8(cmd->type);
        if (mode == 0) {
            if (cmd->code == *(s32 *)0x01FFF878 || cmd->code == *(s32 *)0x01FFF87C) {
                SNDDRV_EndSound(cmd->code);
            } else if (cmd->code == D_005A0564) {
                SNDDRV_EndSound(cmd->code);
                D_005A0564 = -1;
            } else if (cmd->code == D_005A0568) {
                SNDDRV_EndSound(cmd->code);
                D_005A0568 = -1;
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
            } else if (cmd->code == D_005A0564) {
                SNDDRV_EndSound(cmd->code);
                D_005A0564 = -1;
            } else if (cmd->code == D_005A0568) {
                SNDDRV_EndSound(cmd->code);
                D_005A0568 = -1;
            }
        }
    }
    return 1;
}

/* from ovl/tmap/work/port/func_0051C648.c */
/* Runs the scene's sound commands due at the current frame: stop, start, set the volume or fade each named sound. */
void func_0051C648(EvtScene *scene, EvtSceneWork *work)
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

/* from ovl/tmap/work/port/func_0051C7F8.c */
/* At scene end, stops every remaining plain sound command's sound that is still playing. */
void func_0051C7F8(EvtScene *scene, EvtSceneWork *work)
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

/* from ovl/tmap/work/port/func_0051C8C8.c */
/* Shows the scene message that starts at the current frame and removes the ones that end at it. */
void func_0051C8C8(EvtScene *scene, EvtSceneWork *work)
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

/* from ovl/tmap/work/port/func_0051C978.c */
/* Starts or stops the screen effects scheduled for the current frame; a started fade effect (11..19) is stored in *fade. */
void func_0051C978(EvtScene *scene, EvtSceneWork *work, s32 *fade)
{
    s32 id;

    while (work->unk21 < D_005A0520) {
        if ((u16)work->unk1C != D_005A03E0[work->unk21].frame) {
            return;
        }
        id = D_005A03E0[work->unk21].id;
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

/* from ovl/tmap/work/port/func_0051CA68.c */
/* Applies the scene's first scheduled screen effect of kind 0..4 (searches the sorted effect list until one is found). */
void func_0051CA68(EvtScene *scene)
{
    s32 i;
    s32 id;

    for (i = 0; ; i++) {
        id = D_005A03E0[i].id;
        if (id < 100) {
            id--;
            if ((u32)id < 5) {
                func_0051D510(id);
                break;
            }
        }
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0051CAC0);

/* from ovl/tmap/work/port/func_0051CB70.c */
/* Swaps between the scene's own lights and the two default lights during the light-switch periods that start or end at the current frame. */
void func_0051CB70(EvtScene *scene, EvtSceneWork *work)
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
                if (D_0059FD80[i] >= 0) {
                    light = B3D_GetLight(D_0059FD80[i]);
                    light->unkA = (u16)light->unkA & 0xFFFE;
                }
            }
            for (i = 0; i < 2; i++) {
                if (D_0059FE18[i] >= 0) {
                    light = B3D_GetLight(D_0059FE18[i]);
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
            if (D_0059FE18[i] >= 0) {
                light = B3D_GetLight(D_0059FE18[i]);
                light->unkA = (u16)light->unkA & 0xFFFE;
            }
        }
        for (i = 0; i < 5; i++) {
            if (D_0059FD80[i] >= 0) {
                light = B3D_GetLight(D_0059FD80[i]);
                light->unkA |= 7;
            }
        }
        state = 2;
        work->unk10 = (EvtSceneLightSwitch *)work->unk10 + 1;
        work->unk22++;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0051CD08);

/* from ovl/tmap/work/port/func_0051CF80.c */
/* Starts the next camera field-of-view interpolation key of the event scene when its frame is reached. */
void func_0051CF80(EvtScene *scene, EvtSceneWork *work)
{
    EvtSceneFovKey *key;
    f32 start;
    f32 end;
    u16 length;

    if (work->unk24 < scene->fovKeyCount) {
        key = (EvtSceneFovKey *)work->unk18;
        if ((u16)work->unk1C == key->frame) {
            if (D_005A0532 != 0) {
                for (;;) {
                }
            }
            start = key->start;
            end = key->end;
            length = key->length;
            D_005A0530 = length;
            D_005A0528 = start;
            D_005A052C = end;
            D_005A0532 = 1;
            D_005A0524 = (end - start) * 100.0f / (f32)D_005A0530;
            work->unk18 = (EvtSceneFovKey *)work->unk18 + 1;
            work->unk24++;
        }
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0051D048);

/* from ovl/tmap/work/port/func_0051D408.c */
/* Light update callback: copies the world matrix of the model node the light is attached to into the light's matrix. */
void func_0051D408(s32 handle)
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

/* from ovl/tmap/work/port/func_0051D4B8.c */
/* Maps an event scene command type to its group (0-3), or -1 for an unknown type. */
s32 func_0051D4B8(s16 type)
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

/* from ovl/tmap/work/port/func_0051D510.c */
/* Sets the screen fade colour of the event camera (black, white or red) for fade mode `mode`. */
void func_0051D510(s32 mode)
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

/* from ovl/tmap/work/port/func_0051D590.c */
/* Registers sound `code`, pauses its stream and starts it; returns 1 when everything succeeded. */
s32 func_0051D590(s32 code)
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

/* from ovl/tmap/work/port/func_0051D5E8.c */
/* Event scene pause: START pauses sounds, particles, effects and screen effects and shows the pause panel; while paused, triangle skips the scene and circle resumes it. */
void func_0051D5E8(EvtScene *scene, EvtSceneWork *work)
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
    if (D_005839C0 == 0) {
        if (!(sys_padTrig[0] & 0x800)) {
            return;
        }
        if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
            SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 1);
        }
        if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
            SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 1);
        }
        if (D_005A0564 >= 0) {
            SNDDRVN_StreamPause(D_005A0564, 1);
        }
        if (D_005A0568 >= 0) {
            SNDDRVN_StreamPause(D_005A0568, 1);
        }
        for (i = 0; i < D_0059FD24; i++) {
            particle = B3D_GetParticle(D_0059FD10[i]);
            particle->unkA = (u16)particle->unkA & ~0x10;
        }
        for (i = 0; i < D_0059FD78; i++) {
            MEFFECT_EffectGetWork(D_0059FD28[i])->unk0 = 2;
        }
        for (i = 0; i < 19; i++) {
            if (ESEF_ScreenEffectQuery(i) != 0) {
                ESEF_ScreenEffectPause(i, 1);
            }
        }
        CPT_PauseOnEffectModelAnime();
        D_005839C0 = 1;
        func_0051DBA8();
    } else if (D_005839C0 == 1) {
        if (sys_padTrig[0] & 0x10) {
            if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 0);
            }
            if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 0);
            }
            if (D_005A0564 >= 0) {
                SNDDRVN_StreamPause(D_005A0564, 0);
            }
            if (D_005A0568 >= 0) {
                SNDDRVN_StreamPause(D_005A0568, 0);
                SNDDRV_SetVolume(D_005A0568, 0);
            }
            func_0051CAC0(scene, work);
            if (func_0051C468(scene, work) != 0) {
                work->unk26 = 4;
            } else {
                work->unk26 = 3;
            }
            for (i = 0; i < D_0059FD24; i++) {
                particle = B3D_GetParticle(D_0059FD10[i]);
                particle->unkA = (u16)particle->unkA & ~0x10;
            }
            CPT_PauseOffEffectModelAnime();
            func_0051C7F8(scene, work);
            work->unk1C = scene->unk8;
            D_005839C0 = 2;
        } else if (sys_padTrig[0] & 0x20) {
            if (*(s32 *)0x01FFF878 >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF878) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF878, 0);
            }
            if (*(s32 *)0x01FFF87C >= 0 && SNDDRV_GetStat(*(s32 *)0x01FFF87C) == 2) {
                SNDDRVN_StreamPause(*(s32 *)0x01FFF87C, 0);
            }
            if (D_005A0564 >= 0) {
                SNDDRVN_StreamPause(D_005A0564, 0);
            }
            if (D_005A0568 >= 0) {
                SNDDRVN_StreamPause(D_005A0568, 0);
            }
            for (i = 0; i < D_0059FD24; i++) {
                particle = B3D_GetParticle(D_0059FD10[i]);
                particle->unkA |= 0x10;
            }
            for (i = 0; i < D_0059FD78; i++) {
                MEFFECT_EffectGetWork(D_0059FD28[i])->unk0 = 1;
            }
            for (i = 0; i < 19; i++) {
                if (ESEF_ScreenEffectQuery(i) != 0) {
                    ESEF_ScreenEffectPause(i, 0);
                }
            }
            CPT_PauseOffEffectModelAnime();
            func_0051DC70();
            D_005839C0 = 0;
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

/* from ovl/tmap/work/port/func_0051DBA8.c */
/* Sets up and links the translucent black full-screen 2D prim (0x6BE) shown behind the event scene's pause text. */
void func_0051DBA8(void)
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

/* from ovl/tmap/work/port/func_0051DC70.c */
/* Removes the event scene's pause screen overlay (2D prim 0x6BE) while the scene is paused. */
void func_0051DC70(void)
{
    if (D_005839C0 != 0) {
        B3D_UnLink2DDrawPrim(0x6BE);
    }
}

/* from ovl/tmap/work/port/func_0051DC98.c */
/* Builds a rotation matrix from a quaternion given as (w, x, y, z). */
void func_0051DC98(f32 m[4][4], f32 q[4])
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

/* from ovl/tmap/work/port/func_0051DD70.c */
/* Rotates the vector D_0058DB90 by the quaternion q (w, x, y, z) into out. */
void func_0051DD70(f32 out[4], f32 q[4])
{
    f32 m[4][4];

    func_0051DC98(m, q);
    sceVu0ApplyMatrix(out, m, D_0058AE00);
}

/* from ovl/tmap/work/port/func_0051DDB0.c */
/* Converts a quaternion (x, y, z, w) into Euler angles; each output pointer may be NULL. */
void func_0051DDB0(f32 *outX, f32 *outY, f32 *outZ, f32 qx, f32 qy, f32 qz, f32 qw)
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

/* from ovl/tmap/work/port/func_0051E320.c */
/* Returns 1 when the two strings are equal, else 0. */
s32 func_0051E320(u8 *a, u8 *b)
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

/* from ovl/tmap/work/port/FMAP_PlayerWorkGet.c */
/* Returns the field map player work. */
FmapPlayerWork *FMAP_PlayerWorkGet(void)
{
    return &FMAP_glb_player;
}

/* from ovl/tmap/work/port/FMAP_PlayerSet.c */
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

/* from ovl/tmap/work/port/FMAP_ChengSet.c */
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

/* from ovl/tmap/work/port/FMAP_ChengGet.c */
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_PlayerMode);

/* from ovl/tmap/work/port/FMAP_TaskModeSet.c */
/* Sets mode bits in the field map task's state. */
void FMAP_TaskModeSet(s16 mode)
{
    if (FMAP_glb_task_info != NULL) {
        FMAP_glb_task_info->state[1] |= mode;
    }
}

/* from ovl/tmap/work/port/FMAP_TaskModeReset.c */
/* Clears mode bits in the field map task's state. */
void FMAP_TaskModeReset(s16 mode)
{
    if (FMAP_glb_task_info != NULL) {
        FMAP_glb_task_info->state[1] &= ~mode;
    }
}

/* from ovl/tmap/work/port/FMAP_TaskOpen.c */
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
        task = SYS_RgstTask(func_00530080, sizeof(FmapTaskWork), 0x18);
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
        func_005325C8(0x80000, 0x80);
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
        func_00537720();
    }
    return FMAP_TaskStatusChk();
}

/* from ovl/tmap/work/port/FMAP_TaskClose.c */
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

/* from ovl/tmap/work/port/FMAP_TaskReset.c */
/* Releases the field map resources and deletes its task at once. */
void FMAP_TaskReset(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        func_0052E720(0);
        func_00533660();
        func_005319E8();
        func_00532770(work->unk6);
        func_00532668();
        work->state = 0xFF;
        SYS_DelTask(FMAP_glb_task_info);
        FMAP_glb_task_info = NULL;
    }
}

/* from ovl/tmap/work/port/FMAP_TaskStatusChk.c */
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

/* from ovl/tmap/work/port/FMAP_TaskSuspend.c */
/* Suspends the field map task and returns its status. */
s32 FMAP_TaskSuspend(void)
{
    if (FMAP_glb_task_info != NULL) {
        ((FmapTaskWork *)FMAP_glb_task_info->state)->flags |= 1;
    }
    return FMAP_TaskStatusChk();
}

/* from ovl/tmap/work/port/FMAP_TaskSleep.c */
/* Removes the fade task and its resources. */
void FMAP_TaskSleep(void)
{
    FMAP_TaskStatusChk();
}

/* from ovl/tmap/work/port/FMAP_TaskWakeup.c */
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

/* from ovl/tmap/work/port/FMAP_TaskDispOff.c */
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

/* from ovl/tmap/work/port/FMAP_TaskDispOn.c */
/* Shows the field map again: camera and effects. */
void FMAP_TaskDispOn(void)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        ((B3dCamera *)B3D_GetCamera(work->camera[0]))->unk11 = work->unk58[D_0058ADB0];
        FMAP_effect_DispOn();
        work->flags &= ~8;
    }
}

/* from ovl/tmap/work/port/FMAP_CameraMode.c */
/* Sets the field camera mode and restarts its movement. */
void FMAP_CameraMode(s32 mode)
{
    FMAP_glb_camera.mode = mode;
    FMAP_glb_camera.moved = 0;
}

/* from ovl/tmap/work/port/FMAP_CameraAngle.c */
/* Sets the field camera distance, angle and speed with the default field of view. */
void FMAP_CameraAngle(s16 dist, s16 angle, s16 speed)
{
    FMAP_CameraAngle2(dist, angle, speed, 10);
}

/* from ovl/tmap/work/port/FMAP_CameraAngle2.c */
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_MsReload);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0051EE78);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_chkMsReloadIsEnd);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_MsFree);

/* from ovl/tmap/work/port/FMAP_TaskPad.c */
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_TaskTrg);

/* from ovl/tmap/work/port/FMAP_TaskInit.c */
/* Clears the info window task pointer. */
void FMAP_TaskInit(void)
{
    FMAP_glb_task_info = NULL;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_Encount);

/* from ovl/tmap/work/port/FMAP_EncountTeam.c */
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
        if (func_00532AB8(work->unk68)) {
            return 0;
        }
        handle = FMAP_maddress(work->unk68)->unk90;
        while (!func_00532AB8(handle)) {
            area = func_00532A78(handle);
            if (area->tag == 0x434E45 &&
                FMAP_glb_player.pos[1] <= area->yMax && area->yMin <= FMAP_glb_player.pos[1] &&
                area->x <= FMAP_glb_player.pos[0] && FMAP_glb_player.pos[0] < area->x + area->width &&
                area->z <= FMAP_glb_player.pos[2] && FMAP_glb_player.pos[2] < area->z + area->depth) {
                /* skip the area's variable-size tables (2-byte aligned) to its team list */
                data = (u8 *)(((((u32)area + area->unk38 * area->unk3A * 0x18 + 0x6D) & ~1) + area->unk1A * 0x14 + 1) & ~1);
                team->unk0 = func_00522000(zokusei);
                src = (u16 *)(data + 2);
                for (i = 0; i < 5; i++) {
                    team->unk2[i] = src[teamNo * 6 + i];
                }
                team->unkC = 0;
                return 1;
            }
            handle = func_00532AC0(handle);
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_EncountChk);

/* from ovl/tmap/work/port/FMAP_EncountHendou.c */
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

/* from ovl/tmap/work/port/FMAP_EncountRitsu.c */
/* Returns the field map's current encounter rate (0 without a field map work). */
f32 FMAP_EncountRitsu(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work == NULL) {
        return 0.0f;
    }
    return work->unk88;
}

/* from ovl/tmap/work/port/func_0051F650.c */
/* Returns a random number in [0, range). */
s32 func_0051F650(s32 range)
{
    if (range <= 0x100) {
        return ((RND_Godo0() >> 8) * range) >> 24;
    }
    return (s32)((RND_Godo0() >> 16) * range) >> 16;
}

/* from ovl/tmap/work/port/func_0051F6A8.c */
/* Turns on the slot operation guide display. */
void func_0051F6A8(void)
{
    D_00654B22 = 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0051F6B8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0051F6F8);

/* from ovl/tmap/work/port/func_00520260.c */
/* Returns 1 when the party's best level reaches the strongest pending enemy's level plus the signed 7-bit level offset at 0x01FFFD20. */
s32 func_00520260(void)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00520390);

/* from ovl/tmap/work/port/func_005205D0.c */
/* Returns the height of the face's plane (plane: a*x + b*y + c*z + d = 0) at the x/z of pos. */
f32 func_005205D0(f32 *pos, FmapHitFace *face)
{
    return (-face->plane[0] * pos[0] - face->plane[2] * pos[2] - face->plane[3]) / face->plane[1];
}

/* from ovl/tmap/work/port/func_00520608.c */
/* Returns 1 when the x/z of pos lies inside the face's triangle (on the inner side of all three edges). */
s32 func_00520608(f32 *pos, FmapHitFace *face)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00520700);

/* from ovl/tmap/work/port/func_00521248.c */
/* Moves a position against the map collision with mode 0 (wrapper of func_005227E8). */
s32 func_00521248(f32 *pos, void *obj, f32 *move, f32 *out, u8 flags)
{
    return func_00521268(pos, obj, move, out, flags, 0);
}

/* from ovl/tmap/work/port/func_00521268.c */
/* Moves pos by move against the map's ground; when blocked, finds the last free point and slides sideways (out = result, returns 1 when blocked). */
s32 func_00521268(f32 *out, f32 *move, f32 *pos, void *obj, u8 flags, s8 retry)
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
    if ((flags & 1) && retry == 0 && func_00520390(obj, pos[0], pos[1], pos[2])) {
        flags &= 0xFE;
    }
    ng[0] = pos[0] + move[0];
    ng[1] = pos[1] + move[1];
    ng[2] = pos[2] + move[2];
    ng[3] = 1.0f;
    if (func_00520700(ng, obj, &y, flags)) {
        out[0] = ng[0];
        out[1] = y;
        out[2] = ng[2];
        out[3] = 1.0f;
        if (map->type == 0) {
            while (D_0062A5A0 < out[0]) {
                out[0] -= D_0062A5A0;
            }
            while (out[0] < 0.0) {
                out[0] += D_0062A5A0;
            }
            while (D_0062A5A4 < out[2]) {
                out[2] -= D_0062A5A4;
            }
            while (out[2] < 0.0) {
                out[2] += D_0062A5A4;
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
        if (func_00520700(mid, obj, &y, flags)) {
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
            if (func_00520700(mid, obj, &y, flags)) {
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
        return func_00521268(out, move, pos, obj, 0, 0);
    }
    out[0] = ok[0];
    out[1] = ok[1];
    out[2] = ok[2];
    out[3] = ok[3];
    if (map->type == 0) {
        while (D_0062A5A0 < out[0]) {
            out[0] -= D_0062A5A0;
        }
        while (out[0] < 0.0) {
            out[0] += D_0062A5A0;
        }
        while (D_0062A5A4 < out[2]) {
            out[2] -= D_0062A5A4;
        }
        while (out[2] < 0.0) {
            out[2] += D_0062A5A4;
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_GetTikeiZokusei);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00521D70);

/* from ovl/tmap/work/port/func_00522000.c */
/* Maps a terrain attribute to its terrain kind (table for the first 12, attribute - 4 otherwise). */
u16 func_00522000(u8 zokusei)
{
    if (zokusei >= 12) {
        return zokusei - 4;
    }
    return D_0058AE10[zokusei];
}

/* from ovl/tmap/work/port/FMAP_GetPlayerTikei.c */
/* Returns the terrain kind under the player (attribute 1 when none was found). */
u16 FMAP_GetPlayerTikei(void)
{
    s16 zokusei = FMAP_GetTikeiZokusei(FMAP_glb_player.pos);

    if (zokusei < 0) {
        zokusei = 1;
    }
    return func_00522000(zokusei);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_GetPlayerIriguchiPosition);

/* from ovl/tmap/work/port/FMAP_GetSavePointPosition.c */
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

    for (handle = map->unk88; !func_00532AB8(handle); handle = func_00532AC0(handle)) {
        block = (FmapPointBlock *)func_00532A78(handle);
        func_00530CC8(block->cond);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005222A0);

/* from ovl/tmap/work/port/func_00522678.c */
/* Clears the field map task's pending entries (unk18/unk1C and the unk40/unk48 slots). */
void func_00522678(void)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005226E8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00522D38);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00522F38);

/* from ovl/tmap/work/port/func_00523040.c */
/* Finds the nearest NPC inside the player's 120-degree front cone and in reach, and stores its id as the talk target. */
s32 func_00523040(void)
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
    if (func_00532AB8(work->unk68) != 0) {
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
    sceVu0ApplyMatrix(left, rot, D_005849E0);
    angle = FMAP_glb_player.rot[1] + 1.0471975511965976 + 1.5707963267948966;
    while (angle > 3.141592653589793) {
        angle = angle - 6.283185307179586;
    }
    sceVu0UnitMatrix(rot);
    sceVu0RotMatrixY(rot, rot, angle);
    sceVu0ApplyMatrix(right, rot, D_005849E0);

    map = FMAP_maddress(work->unk68);
    self = (FmapNpcEntry *)func_00528CF0(map->unk88, -1, FMAP_glb_player.unk10, -1, -1);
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
    for (handle = map->unk88; func_00532AB8(handle) == 0; handle = func_00532AC0(handle)) {
        block = (FmapNpcBlock *)func_00532A78(handle);
        if (func_00530CC8(block->cond) == 0) {
            continue;
        }
        npc = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
                if (func_00530CC8(&npc->cond) == 0) {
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005236E8);

/* from ovl/tmap/work/port/FMAP_IventChk.c */
/* Copies the field map's pending event info into *info; returns whether an event is pending. */
s32 FMAP_IventChk(FmapIventInfo *info)
{
    FmapIventInfo *ivent = (FmapIventInfo *)(FMAP_glb_task_info->state + 0x18);

    *info = *ivent;
    return ivent->active != 0;
}

/* from ovl/tmap/work/port/FMAP_ChkID.c */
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

/* from ovl/tmap/work/port/FMAP_getMapAreaNo.c */
/* Splits a map number into its field map number, area number and map kind using the area start table. */
void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind)
{
    s16 i;
    s16 no;
    s16 area;
    s16 type;

    for (i = 1; mapNo >= D_0058AE20[i]; i++) {
    }
    no = i;
    area = mapNo - D_0058AE20[no - 1] + 1;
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

/* from ovl/tmap/work/port/FMAP_getFmapNo.c */
/* Inverse of FMAP_getMapAreaNo: builds the map number of an area of a field map of the given kind. */
s16 FMAP_getFmapNo(s16 fmapNo, s16 areaNo, s16 kind)
{
    s16 index = fmapNo - 1;
    s16 start;

    switch (kind) {
    case 0:
        start = D_0058AE20[index];
        areaNo = 1;
        break;
    case 1:
        start = D_0058AE20[index + 2];
        break;
    case 2:
        start = D_0058AE20[index + 16];
        break;
    }
    return start + areaNo - 1;
}

/* from ovl/tmap/work/port/func_00524178.c */
/* Starts sound 0x10D unless it is already playing. */
void func_00524178(void)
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

/* from ovl/tmap/work/port/func_005241C0.c */
/* Stops sound 0x10D if it is playing. */
void func_005241C0(void)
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

/* from ovl/tmap/work/port/FMAP_IventOpenDoor.c */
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
        func_0052D2A0(mdl + 0x4C, id, 1, 4.0f, 0.0f);
    }
    for (i = 0; D_00584A60[i].id != -1; i++) {
        if (D_00584A60[i].id == id) {
            SNDDRV_StartSound(D_00584A60[i].soundNo);
            break;
        }
    }
    if (D_00584A60[i].id == -1) {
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
        func_00522D38(id, info);
    }
    return 1;
}

/* from ovl/tmap/work/port/FMAP_IventCloseDoor.c */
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
        func_0052D2A0(mdl + 0x4C, id, 1, -4.0f, 0.0f);
    }
    for (i = 0; D_00584A60[i].id != -1; i++) {
        if (D_00584A60[i].id == id) {
            SNDDRV_StartSound(D_00584A60[i].soundNo);
            break;
        }
    }
    if (D_00584A60[i].id == -1) {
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

/* from ovl/tmap/work/port/FMAP_IventOpenDoor2.c */
/* Opens door model `id` of the current map at once (fast animation, no sound). */
s32 FMAP_IventOpenDoor2(s16 id)
{
    u8 *mdl;

    if ((u32)(id - 0xAF0) >= 0x222) {
        return 0;
    }
    mdl = FMAP_MdlSerch(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList, -1, id, -1);
    if (mdl != NULL) {
        func_0052D2A0(mdl + 0x4C, id, 1, 1000.0f, 0.0f);
    }
    return 1;
}

/* from ovl/tmap/work/port/FMAP_IventOpenBox.c */
/* Starts the opening animation and sound of treasure box `id` of the current map; *state is set to -1. */
s32 FMAP_IventOpenBox(s16 id, s16 *state)
{
    s32 box;
    u16 no = id - 0x7D0;

    if (no >= 0x2B2) {
        return 0;
    }
    *state = -1;
    box = func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, id, -1, -1);
    if (box != 0) {
        func_0052D2A0((void *)(box + 0x54), id, 1, 1.0f, 0.0f);
        if (no < 0x9B) {
            SNDDRV_StartSound(0x134);
        } else {
            SNDDRV_StartSound(0x10A);
        }
    }
    return 1;
}

/* from ovl/tmap/work/port/FMAP_IventCloseBox.c */
/* Plays the opening animation of treasure box `id` of the current map backwards (closes it). */
s32 FMAP_IventCloseBox(s16 id)
{
    s32 box;

    if ((u32)(id - 0x7D0) >= 0x2B2) {
        return 0;
    }
    box = func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, id, -1, -1);
    if (box != 0) {
        func_0052D2A0((void *)(box + 0x54), id, 1, -1.0f, 0.0f);
    }
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_IventMoveElevator);

/* from ovl/tmap/work/port/FMAP_IventStatElevator.c */
/* Returns 1 while an elevator ride started by FMAP_IventMoveElevator is running. */
s32 FMAP_IventStatElevator(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work->flags & 0x10) {
        return 1;
    }
    return 0;
}

/* from ovl/tmap/work/port/func_00524948.c */
/* Clears the player's stick latch once the left stick is released or turned away from the latched direction. */
void func_00524948(void)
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

/* from ovl/tmap/work/port/FMAP_getHoukouKeyVector.c */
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

/* from ovl/tmap/work/port/func_00524D80.c */
/* Builds a rotation matrix (yaw, then pitch) that turns the +Z axis toward `dir`; returns 0 for a zero vector. */
s32 func_00524D80(f32 m[4][4], f32 dir[4])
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

/* from ovl/tmap/work/port/func_00524F70.c */
/* Builds in `m` the rotation (yaw, then pitch) that turns the +Z axis toward `dir`; returns 0 for a zero vector. */
s32 func_00524F70(f32 m[4][4], f32 dir[4])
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

/* from ovl/tmap/work/port/FMAP_MoveVectorCamera_calc.c */
/* Builds the camera's movement matrix from its horizontal view direction and latches the analog stick. */
void FMAP_MoveVectorCamera_calc(void)
{
    f32 dir[4];

    dir[0] = FMAP_glb_camera.unk20[0] - FMAP_glb_camera.unk30[0];
    dir[1] = 0.0f;
    dir[2] = FMAP_glb_camera.unk20[2] - FMAP_glb_camera.unk30[2];
    dir[3] = 1.0f;
    func_00524D80(FMAP_glb_camera.moveMatrix, dir);
    FMAP_glb_player.stickX = D_003C9890;
    FMAP_glb_player.stickY = D_003C9898;
}

/* from ovl/tmap/work/port/FMAP_MoveVectorCamera.c */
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

/* from ovl/tmap/work/port/func_00525210.c */
/* Advances the sway of map object `id` (0x2E4/0x2E5): eases the amplitude toward its target and returns the sine offset. */
f32 func_00525210(s16 id)
{
    s16 i = id - 0x2E4;

    D_0058AF88[i] += 1.0f;
    while (D_0058AF80[i] < D_0058AF88[i]) {
        D_0058AF88[i] -= D_0058AF80[i];
    }
    if (D_0058AF70[i] < D_0058AF78[i]) {
        D_0058AF70[i] = D_0058AF70[i] + 0.02;
        if (D_0058AF78[i] < D_0058AF70[i]) {
            D_0058AF70[i] = D_0058AF78[i];
        }
    }
    if (D_0058AF70[i] > D_0058AF78[i]) {
        D_0058AF70[i] = D_0058AF70[i] - 0.1;
        if (D_0058AF70[i] < D_0058AF78[i]) {
            D_0058AF70[i] = D_0058AF78[i];
        }
    }
    return (D_0058AF70[i] != 0.0) ? sinf(D_0058AF88[i] * 6.283185307179586 / D_0058AF80[i]) * D_0058AF70[i] : 0.0f;
}

/* from ovl/tmap/work/port/func_00525468.c */
/* Sets the target sway amplitude of the swaying map object 0x2E4 or 0x2E5. */
void func_00525468(s16 id)
{
    switch (id) {
    case 0x2E4:
        D_0058AF78[0] = 0.5f;
        break;
    case 0x2E5:
        D_0058AF78[1] = 1.0f;
        break;
    }
}

/* from ovl/tmap/work/port/func_005254B0.c */
/* Clears the target sway amplitude of swaying map object `id` (0x2E4 or 0x2E5). */
void func_005254B0(s16 id)
{
    D_0058AF78[(s16)(id - 0x2E4)] = 0.0f;
}

/* from ovl/tmap/work/port/func_005254D8.c */
/* Per-frame player movement on the field map: walking with the stick, climbing/landing states and syncing the MS object. */
void func_005254D8(s16 mode)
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
    msNo = func_005368E0();
    obj = (FmapMsObj *)func_00528CF0(map->unk88, -1, msNo, -1, -1);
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
    if (D_0058519F & 2) {
        return;
    }

    switch ((s16)FMAP_glb_player.movementState) {
    case 1:
        if (func_00520700(FMAP_glb_player.pos, obj, &groundY, 4) != 0) {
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
                func_00525468(msNo);
                FMAP_glb_player.movementState = 2;
            }
        }
        break;
    case 2:
        if (func_00520700(FMAP_glb_player.pos, obj, &groundY, 4) != 0) {
            FMAP_glb_player.pos[1] = groundY;
        }
        func_00525468(msNo);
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
                func_00521248(FMAP_glb_player.pos, vec, FMAP_glb_player.pos, (f32 *)obj, 4);
                angle = func_00526868(D_005849E0, vec);
                FMAP_glb_player.rot[1] = func_00526A90(FMAP_glb_player.rot[1], angle, len / speed * 0.25f * 3.141592653589793);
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
            if (func_00520700(FMAP_glb_player.pos, obj, &groundY, 8) != 0) {
                work->unk40[0] = 0x12B9;
            } else {
                work->unk48[0] = 0x12BA;
            }
        }
        break;
    case 3:
        func_005254B0(msNo);
        FMAP_glb_player.rot[1] = func_00526A90(FMAP_glb_player.rot[1], 0.0f, 0.083f);
        if (func_00520700(FMAP_glb_player.pos, obj, &groundY, 10) != 0) {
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
            if (func_0052E7A0() != 0 && FMAP_glb_player.pos[1] == groundY) {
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
        func_005254B0(msNo);
        if (func_00520700(FMAP_glb_player.pos, obj, &groundY, 10) != 0) {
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
        FMAP_glb_player.rot[0] = func_00526A90(FMAP_glb_player.rot[0], -0.785f, 0.008f);
        FMAP_glb_player.rot[1] = func_00526A90(FMAP_glb_player.rot[1], 1.57f, 0.083f);
        FMAP_glb_player.pos[1] += 0.1f;
        FMAP_glb_player.pos[0] += 0.5f;
        if (FMAP_glb_player.pos[1] >= 45.0f) {
            FMAP_CameraMode(-1);
            FMAP_glb_player.movementState = 6;
        }
        break;
    case 6:
        FMAP_glb_player.rot[0] = func_00526A90(FMAP_glb_player.rot[0], -0.785f, 0.008f);
        FMAP_glb_player.rot[1] = func_00526A90(FMAP_glb_player.rot[1], 1.57f, 0.083f);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00525D50);

/* from ovl/tmap/work/port/func_00526868.c */
/* Signed angle on the XZ plane from vector a to vector b (radians). */
f32 func_00526868(B3dV3d *a, B3dV3d *b)
{
    f32 angle;

    angle = acos((f32)((a->x * b->x + a->z * b->z)
                       / (sqrt(a->x * a->x + a->z * a->z) * sqrt(b->x * b->x + b->z * b->z))));
    if (a->z * b->x + -a->x * b->z < 0.0) {
        return -angle;
    }
    return angle;
}

/* from ovl/tmap/work/port/func_00526990.c */
/* Difference of two angles wrapped into [-pi, pi]. */
f32 func_00526990(f32 from, f32 to)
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

/* from ovl/tmap/work/port/func_00526A90.c */
/* Turns angle cur toward target by at most step, result wrapped into [-pi, pi). */
f32 func_00526A90(f32 cur, f32 target, f32 step)
{
    f32 diff;

    diff = func_00526990(cur, target);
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

/* from ovl/tmap/work/port/func_00526C00.c */
/* Per-frame update of one field NPC: turning, walking and moving toward targets, ground following, animation, face animation and syncing its models. */
void func_00526C00(s16 mapNo, FmapNpc *npc, s32 active)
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

    if (active == 0 || func_00530CC8(npc->cond) == 0 || npc->model == -1) {
        if (npc->unk82 >= 0) {
            for (slot = 0; slot < npc->unk83; slot++) {
                func_0052E200(npc->unk82 + slot, -1);
            }
            npc->unk82 = -1;
        }
        return;
    }
    if (npc->model != FMAP_NPC_ANIM(npc)->model) {
        if (npc->unk82 >= 0) {
            for (slot = 0; slot < npc->unk83; slot++) {
                func_0052E200(npc->unk82 + slot, -1);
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
    if ((D_0058519F & 2) && mdl != NULL && mdl->model != -1) {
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
            angle = func_00526868((B3dV3d *)D_005849E0, (B3dV3d *)vec);
            break;
        case -2:
            angle = npc->target[1];
            break;
        default:
            other = (FmapNpc *)func_00528CF0(map->unk88, -1, npc->linkNo, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                angle = func_00526868((B3dV3d *)D_005849E0, (B3dV3d *)vec);
            }
            break;
        }
        npc->rot[1] = func_00526A90(npc->rot[1], angle, npc->turnSpeed);
        if (oldRot == npc->rot[1]) {
            npc->flags &= ~2;
        }
        angle = func_00526990(npc->rot[1], angle);
        if (angle > -0.3490658503988659 && angle < 0.3490658503988659) {
            switch (FMAP_ChkID(npc->model)) {
            case 0:
                if (npc->animeIdle != -1) {
                    anim = npc->animeIdle;
                } else if (npc->anime != -1) {
                    anim = npc->anime;
                } else {
                    anim = func_0052CCC0(other->model, 2);
                }
                tbl = NULL;
                break;
            case 1:
                if (npc->animeIdle == -1) {
                    anim = func_0052CCC0(npc->model, 1);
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
                anim = func_0052CCC0(npc->model, 8);
                break;
            case 1:
                tbl = NULL;
                anim = func_0052CCC0(npc->model, 9);
                break;
            }
        }
        if (anim != -1) {
            if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                func_0052D2A0(npc->animWork, anim, 0, 1.0f, 0.2f);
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
                other = (FmapNpc *)func_00528CF0(map->unk88, -1, npc->moveLink, -1, -1);
                if (other != NULL) {
                    vec[0] = other->pos[0] - npc->pos[0];
                    vec[1] = 0.0f;
                    vec[2] = other->pos[2] - npc->pos[2];
                    vec[3] = 1.0f;
                    npc->rot[1] = func_00526A90(npc->rot[1], func_00526868((B3dV3d *)D_005849E0, (B3dV3d *)vec), 0.4f);
                }
            } else {
                vec[0] = npc->movePos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = npc->movePos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00526A90(npc->rot[1], func_00526868((B3dV3d *)D_005849E0, (B3dV3d *)vec), 0.4f);
            }
            if (npc->moveLink != -1) {
                other = (FmapNpc *)func_00528CF0(map->unk88, -1, npc->moveLink, -1, -1);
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
                        func_00521248(vec, vec, pos, (f32 *)npc, 0);
                    } else {
                        func_00521248(vec, vec, pos, (f32 *)npc, 1);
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
                        func_00521248(vec, vec, pos, (f32 *)npc, 0);
                    } else {
                        func_00521248(vec, vec, pos, (f32 *)npc, 1);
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
                    anim = func_0052CCC0(npc->model, 8);
                    break;
                case 2:
                    tbl = NULL;
                    anim = func_0052CCC0(npc->model, 9);
                    break;
                }
                if (npc->model >= 1 && npc->model < 60) {
                    switch (mode) {
                    case 0:
                        tbl = NULL;
                        break;
                    case 1:
                        tbl = D_005849F0;
                        break;
                    case 2:
                        tbl = D_00584A08;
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
                    anim = func_0052CCC0(npc->model, 1);
                }
                    tbl = NULL;
                    func_005241C0();
                    break;
                case 1:
                    anim = func_0052CCC0(npc->model, 9);
                    tbl = D_00584A20;
                    break;
                case 2:
                    anim = func_0052CCC0(npc->model, 10);
                    tbl = D_00584A38;
                    break;
                }
                break;
            }
            if (anim != -1) {
                if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                    func_0052D2A0(npc->animWork, anim, 0, 1.0f, 0.2f);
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
            other = (FmapNpc *)func_00528CF0(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00526A90(npc->rot[1], func_00526868((B3dV3d *)D_005849E0, (B3dV3d *)vec), 0.4f);
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            npc->rot[1] = func_00526A90(npc->rot[1], func_00526868((B3dV3d *)D_005849E0, (B3dV3d *)vec), 0.4f);
        }
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_00528CF0(map->unk88, -1, npc->moveLink, -1, -1);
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
                func_00521248(vec, vec, pos, (f32 *)npc, 1);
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
                func_00521248(vec, vec, pos, (f32 *)npc, 1);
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
                func_00521248(vec, vec, pos, (f32 *)npc, 1);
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
                    anim = func_0052CCC0(npc->model, 2);
                    break;
                case 1:
                    tbl = NULL;
                    anim = func_0052CCC0(npc->model, 1);
                    break;
                }
            }
        }
        if (anim != -1) {
            if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                func_0052D2A0(npc->animWork, anim, 0, 1.0f, 0.2f);
                FMAP_NPC_ANIM(npc)->se = tbl;
                FMAP_NPC_ANIM(npc)->nextSpeed = 1.0f;
            }
        }
    }

    /* move straight toward the move target in 3D (no collision) */
    if (npc->flags & 0x10) {
        npc->flags |= 0x200;
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_00528CF0(map->unk88, -1, npc->moveLink, -1, -1);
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
        func_00525468(npc->model);
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_00528CF0(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00526A90(npc->rot[1], func_00526868((B3dV3d *)D_005849E0, (B3dV3d *)vec), 0.4f);
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            npc->rot[1] = func_00526A90(npc->rot[1], func_00526868((B3dV3d *)D_005849E0, (B3dV3d *)vec), 0.4f);
        }
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_00528CF0(map->unk88, -1, npc->moveLink, -1, -1);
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
                    func_00521248(vec, vec, pos, (f32 *)npc, 4);
                } else {
                    func_00521248(vec, vec, pos, (f32 *)npc, 5);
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
                    func_00521248(vec, vec, pos, (f32 *)npc, 4);
                } else {
                    func_00521248(vec, vec, pos, (f32 *)npc, 5);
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
        func_005254B0(npc->model);
        pos[0] = npc->pos[0];
        pos[1] = npc->pos[1];
        pos[2] = npc->pos[2];
        if (func_00520700(pos, npc, &groundY, 4) != 0) {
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
            func_00525468(npc->model);
            npc->flags &= ~0x140;
        }
        npc->pos[1] = pos[1];
    }

    /* settle onto the ground */
    if (npc->flags & 0x80) {
        npc->flags |= 0x200;
        func_005254B0(npc->model);
        pos[0] = npc->pos[0];
        pos[1] = npc->pos[1];
        pos[2] = npc->pos[2];
        if (func_00520700(pos, npc, &groundY, 10) != 0) {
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
        slot = func_0052DBA0(1);
        if (slot != -1) {
            npc->unk83 = 1;
            switch (FMAP_ChkID(npc->model)) {
            case 0:
            case 4:
                func_0052E200(slot, D_005956B0[npc->model - 1]);
                break;
            case 12:
                func_0052E1D0(slot, 0x637C, npc->model);
                break;
            case 10:
                func_0052E200(slot, D_00595668[npc->model - 0x2E4]);
                break;
            case 1:
                func_0052E228(slot, npc->model);
                break;
            case 5:
                func_0052E1D0(slot, 0x4ED3, npc->model);
                break;
            case 9:
                func_0052E1D0(slot, 0x4EDF, npc->model);
                break;
            case 3:
                val = -1;
                for (i = 0; D_00583C88[i].id != -1; i++) {
                    if (D_00583C88[i].id == npc->model) {
                        val = D_00583C88[i].no;
                        break;
                    }
                }
                if (val == -1) {
                    val = npc->model > 0x86A;
                }
                func_0052E1D0(slot, D_00595B90[val], npc->model);
                break;
            case 8:
                if (D_00595BA0[FMAP_getCokpitID(npc->model)].face1 != -1) {
                    slot = func_0052DBA0(2);
                    if (slot >= 0) {
                        func_0052E1D0(slot, D_00595BA0[FMAP_getCokpitID(npc->model)].face0, npc->model);
                        func_0052E1D0(slot + 1, D_00595BA0[FMAP_getCokpitID(npc->model)].face1, npc->model + 0x16);
                        npc->unk83 = 2;
                    }
                } else {
                    func_0052E1D0(slot, D_00595BA0[FMAP_getCokpitID(npc->model)].face0, npc->model);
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
        func_0052D2A0(npc->animWork, npc->anime, 0, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
        npc->animeNext = npc->anime;
    }
    if (npc->animeIdle != -1 && FMAP_chkNpcAnimeIsEnd(npc) != 0
        && FMAP_NPC_ANIM(npc)->cur != npc->animeIdle && !(FMAP_NPC_ANIM(npc)->no & 0x8000)) {
        func_0052D2A0(npc->animWork, npc->animeIdle, 1, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
        npc->animeNext = npc->anime = npc->animeIdle;
    }
    func_0052CD88(npc->animWork);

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
            if (D_006205A0[0] == 'N' && D_006205A0[1] == 'A' && D_006205A0[2] == 'C') {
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
                            data = D_006205A0 + ((s32 *)(D_006205A0 + 12))[npc->faceAnime];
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
                        data = D_006205A0 + ((s32 *)(D_006205A0 + 12))[npc->faceAnimeIdle];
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
            if (D_00627DA0[0] == 'F' && D_00627DA0[1] == 'A' && D_00627DA0[2] == 'C'
                && EVPF_PachiGetHandle(npc->model) != -1) {
                if (npc->faceHandle == -1) {
                    for (n = 0; n < 24 && FMAP_get_faceHandl[n] != 0; n++) {
                    }
                    FMAP_get_faceHandl[n] = 1;
                    npc->faceHandle = n;
                }
                if (npc->face != npc->faceCur) {
                    EVPF_PachiCharaFaceStart(npc->model, npc->faceHandle, D_00627DA0 + ((s32 *)(D_00627DA0 + 12))[npc->face], npc->face);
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
            mdl = (FmapMdlObj *)func_00532AC0((s32)mdl);
        }
    }
}

/* from ovl/tmap/work/port/func_00528A18.c */
/* Calls func_00528180(mode, npc, list condition) for every NPC of the current map. */
void func_00528A18(s16 mode)
{
    FmapTaskWork *work;
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    s32 handle;
    s32 active;
    s16 i;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (func_00532AB8(work->unk68)) {
        return;
    }
    for (handle = FMAP_maddress(work->unk68)->unk88; !func_00532AB8(handle); handle = func_00532AC0(handle)) {
        block = func_00532A78(handle);
        npc = block->entry;
        active = func_00530CC8(block->cond);
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                func_00526C00(mode, npc, active);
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

/* from ovl/tmap/work/port/FMAP_NpcDelete.c */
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
                    func_0052E200(j + npc->objStart, -1);
                }
                {
                    register s32 emptySlot __asm__("$2") = -1;
                    __asm__ ("" : "+r"(emptySlot));
                    npc->objStart = emptySlot;
                }
            }
            if (npc->obj0 != -1) {
                func_0052E200(npc->obj0, -1);
            }
            if (npc->obj1 != -1) {
                func_0052E200(npc->obj1, -1);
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

/* from ovl/tmap/work/port/func_00528CF0.c */
/* Searches the NPC lists from `handle` on for an NPC matching flags/msNo/id/objStart (-1 = any); returns it or 0. */
s32 func_00528CF0(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart)
{
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    s16 i;

    for (; !func_00532AB8(handle); handle = func_00532AC0(handle)) {
        block = func_00532A78(handle);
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

/* from ovl/tmap/work/port/func_00528E38.c */
/* Searches the gate points (stored after the NPCs of each list) for one matching gate/id (-1 = any). */
FmapGatePoint *func_00528E38(s32 handle, s32 gate, s32 id)
{
    FmapNpcBlock *block;
    FmapGatePoint *gates;
    s16 i;

    for (; !func_00532AB8(handle); handle = func_00532AC0(handle)) {
        block = func_00532A78(handle);
        gates = (FmapGatePoint *)&block->entry[block->entryNum];
        for (i = 0; i < block->gateNum; i++) {
            if ((gate == -1 || gates[i].gate == gate) && (id == -1 || gates[i].id == id)) {
                return &gates[i];
            }
        }
    }
    return NULL;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_getNpcData);

/* from ovl/tmap/work/port/FMAP_setNpcDisp.c */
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

/* from ovl/tmap/work/port/FMAP_setNpcLink.c */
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

/* from ovl/tmap/work/port/FMAP_setNpcXYZ.c */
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

/* from ovl/tmap/work/port/FMAP_setNpcXZ.c */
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

/* from ovl/tmap/work/port/FMAP_setNpcY.c */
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

/* from ovl/tmap/work/port/FMAP_setNpcZmode.c */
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

/* from ovl/tmap/work/port/FMAP_getNpcXYZ.c */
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

/* from ovl/tmap/work/port/FMAP_setNpcRoteto.c */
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcRotetoY);

/* from ovl/tmap/work/port/FMAP_calcNpcRotetoYV.c */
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
            rotY = func_00526A90(npc->rot[1], func_00526868(D_005849E0, dir), rate);
            if (npc->rot[1] != rotY) {
                npc->rot[1] = rotY;
                return 1;
            }
            return 0;
        }
    }
    return 1;
}

/* from ovl/tmap/work/port/FMAP_calcNpcRotetoYR.c */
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
            rotY = func_00526A90(npc->rot[1], angle, rate);
            if (npc->rot[1] != rotY) {
                npc->rot[1] = rotY;
                return 1;
            }
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_getNpcRoteto);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_getNpcRoteto2);

/* from ovl/tmap/work/port/FMAP_setNpcAnime.c */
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
            func_0052D2A0(npc->animWork, anime, mode, speed, start);
            npc->animeNext = anime;
        }
    }
    return prev;
}

/* from ovl/tmap/work/port/FMAP_getNpcAnime.c */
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

/* from ovl/tmap/work/port/FMAP_chkNpcAnimeIsEnd.c */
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

/* from ovl/tmap/work/port/FMAP_setNpcModel.c */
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

/* from ovl/tmap/work/port/FMAP_getNpcModel.c */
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

/* from ovl/tmap/work/port/FMAP_chkNpcLoadIsEnd.c */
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

/* from ovl/tmap/work/port/FMAP_chkNpcAtari.c */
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
    return func_00520700(pos, npc, outY, 3) != 0;
}

/* from ovl/tmap/work/port/func_00529740.c */
/* Steps over one command of a map event stream (0x14, 0xC, 4 or 8 bytes); returns the next command. */
u16 *func_00529740(u16 *cmd)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00529790);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005298A8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005299D8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0052A218);

/* from ovl/tmap/work/port/FMAP_chkNpcIdoHosei.c */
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
    return func_00521248(hit, move, pos, (f32 *)npc, 3);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcLookAtNpc);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcLookAtNpc2);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcLookAtPos);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcLook);

/* from ovl/tmap/work/port/FMAP_chkNpcLookAtIsEnd.c */
/* Returns 1 when the NPC has finished turning. */
s32 FMAP_chkNpcLookAtIsEnd(FmapNpc *npc)
{
    if (npc->flags & 2) {
        return 0;
    }
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcMoveXZ);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcSlidXZ);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcShiftXYZ);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcMoveNPC);

/* from ovl/tmap/work/port/FMAP_setNpcStop.c */
/* Stops the NPC's current move (clears the moving flag). */
s32 FMAP_setNpcStop(FmapNpc *npc)
{
    if (npc == NULL) {
        return 0;
    }
    npc->flags &= ~4;
    return 1;
}

/* from ovl/tmap/work/port/FMAP_chkNpcMoveIsEnd.c */
/* Returns 1 when the NPC has no move or turn in progress. */
s32 FMAP_chkNpcMoveIsEnd(FmapNpc *npc)
{
    return (npc->flags & 0xFC) == 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setNpcMoveOFF);

/* from ovl/tmap/work/port/FMAP_setNpcMoveAUTO.c */
/* Gives the NPC back to its automatic movement (clears the scripted-move flag). */
s32 FMAP_setNpcMoveAUTO(FmapNpc *npc)
{
    if (npc == NULL) {
        return 0;
    }
    npc->flags &= ~0x800;
    return 1;
}

/* from ovl/tmap/work/port/FMAP_getCokpitID.c */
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
        for (i = 0; D_0058AFA0[i].msNo != -1 && D_0058AFA0[i].msNo != key; i++) {
        }
        {
            register s32 rank __asm__("$5");
            register s32 base __asm__("$3");
            register s32 cockpit __asm__("$2");

            rank = D_0058AF90[id - 0x453];
            base = D_0058AFA0[i].cokpit;
            __asm__ ("" : "+r"(rank), "+r"(base));
            cockpit = base + rank * 2;
            return cockpit;
        }
    }
    if ((u16)(id - 0x45E) < 29) {
        key = GLB_DATA->unk1DA8[id - 0x45E].unk52[0];
        for (i = 0; D_0058AFA0[i].msNo != -1 && D_0058AFA0[i].msNo != key; i++) {
        }
        {
            register s32 rank __asm__("$5");
            register s32 base __asm__("$3");
            register s32 cockpit __asm__("$2");

            rank = D_0058AF90[id - 0x453];
            base = D_0058AFA0[i].cokpit;
            __asm__ ("" : "+r"(rank), "+r"(base));
            cockpit = base + rank * 2;
            __asm__ ("" : "+r"(cockpit));
            return cockpit + 10;
        }
    }
    return (s16)(id - 0x47B);
}

/* from ovl/tmap/work/port/func_0052AED8.c */
/* Sets up a map model object from its data block (animation, textures, then the model, particle or scene) and attaches its shadow model. */
void func_0052AED8(FmapModelObj *obj, u8 *data)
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
            obj->texHandle = func_00532008(data + (obj->animSize + 0x84), -1);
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
        obj->handle = func_00531E20(data + (obj->animSize + obj->texSize + 0x84), tex, -1);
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
        obj->handle = func_00531B30(data + (obj->animSize + obj->texSize + 0x84), tex, -1);
    } else {
        obj->handle = func_00531C70(kage, -1);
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
    func_0052D2A0((FmapAnimBlend *)&obj->animWork, obj->animeInit, 1, 1.0f, ((FmapB3dModelAnim *)model)->time);

    /* shadow model: a per-id table entry first, else by character kind */
    for (i = 0; D_00584858[i].id != -1; i++) {
        if (D_00584858[i].id == obj->id) {
            break;
        }
    }
    if (D_00584858[i].id == -1) {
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
            obj->kage = func_00531C70(kage, -1);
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
        switch (D_00584858[i].type) {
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
            obj->kage = func_00531C70(kage, -1);
            obj->node = D_00584858[i].node;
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

/* from ovl/tmap/work/port/func_0052B548.c */
/* Updates a map model object: places its model/particle/effect at the object's position (wrapping on loop maps), its shadow and its animation. */
void func_0052B548(FmapModelObj *obj, u8 noAnim)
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
        if (D_0058519F & 2) {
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
            if (obj->pos[0] - FMAP_glb_player.pos[0] > D_0062A5A8) {
                v->x = obj->pos[0] - D_0062A5A0;
            } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_0062A5A8) {
                v->x = D_0062A5A0 + obj->pos[0];
            } else {
                v->x = obj->pos[0];
            }
            v->y = obj->pos[1];
            if (obj->pos[2] - FMAP_glb_player.pos[2] > D_0062A5AC) {
                v->z = obj->pos[2] - D_0062A5A4;
            } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_0062A5AC) {
                v->z = D_0062A5A4 + obj->pos[2];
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
        if (func_00530CC8(obj->cond)) {
            if (obj->handle == -1) {
                id = obj->id;
                if (obj->id >= 0x779) {
                    obj->handle = -2;
                    break;
                }
                for (i = 0; D_00584268[i].id != -1 && D_00584268[i].id != (s16)id; i++) {
                }
                if ((u16)(D_00584268[i].param + 1) < 2) {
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
                    eff->unk1 = D_00584268[i].param - 1;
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
        if (func_00530CC8(obj->cond)) {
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
                    for (i = 0; D_00584780[i].id != -1 && D_00584780[i].id != obj->id; i++) {
                    }
                    obj->handle = MEFFECT_EffectStart(4);
                    smoke = (FmapEffectWork *)MEFFECT_EffectGetWork(obj->handle);
                    smoke->unk14 = D_00584780[i].param;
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

            if (obj->handle != -1 && !(obj->kage & 0x8000) && func_00530CC8(obj->cond)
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
                    while (kage->matrix->pos.x - obj->pos[0] > D_0062A5A0) {
                        kage->matrix->pos.x -= D_0062A5A0;
                    }
                    while (kage->matrix->pos.x - obj->pos[0] < -D_0062A5A0) {
                        kage->matrix->pos.x += D_0062A5A0;
                    }
                    while (kage->matrix->pos.z - obj->pos[2] > D_0062A5A4) {
                        kage->matrix->pos.z -= D_0062A5A4;
                    }
                    while (kage->matrix->pos.z - obj->pos[2] < -D_0062A5A4) {
                        kage->matrix->pos.z += D_0062A5A4;
                    }
                }
                sceVu0UnitMatrix(m);
                if (obj->node == -1 || !(obj->node & 0x4000)) {
                    pos[0] = kage->matrix->pos.x;
                    pos[1] = height;
                    alt = NULL;
                    pos[2] = kage->matrix->pos.z;
                    face = func_00521D70(pos, &height);
                    if (face == NULL) {
                        pos[0] = obj->pos[0];
                        pos[1] = obj->pos[1];
                        pos[2] = obj->pos[2];
                        face = alt = func_00521D70(pos, &height);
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
                            face2 = func_00521D70(pos, NULL);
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
                    if (obj->pos[0] - FMAP_glb_player.pos[0] > D_0062A5A8) {
                        kage->matrix->pos.x = kage->matrix->pos.x - D_0062A5A0;
                    } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_0062A5A8) {
                        kage->matrix->pos.x = kage->matrix->pos.x + D_0062A5A0;
                    }
                    if (obj->pos[2] - FMAP_glb_player.pos[2] > D_0062A5AC) {
                        kage->matrix->pos.z = kage->matrix->pos.z - D_0062A5A4;
                    } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_0062A5AC) {
                        kage->matrix->pos.z = kage->matrix->pos.z + D_0062A5A4;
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
        if (D_0058519F & 2) {
            if (!(noAnim & 1) && obj->handle != -1
                && ((u16)obj->id - 0x491 < 10U || (u16)obj->id - 0x469 < 11U)) {
                model = (FmapB3dModel *)B3D_GetModel(obj->handle);
                func_0052CD88(&obj->animWork);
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
            if (func_00530CC8(obj->cond)) {
                if (!(noAnim & 1)) {
                    func_0052CD88(&obj->animWork);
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
                        if (obj->pos[0] - FMAP_glb_player.pos[0] > D_0062A5A8) {
                            v->x = obj->pos[0] - D_0062A5A0;
                        } else if (obj->pos[0] - FMAP_glb_player.pos[0] < -D_0062A5A8) {
                            v->x = D_0062A5A0 + obj->pos[0];
                        } else {
                            v->x = obj->pos[0];
                        }
                        v->y = obj->pos[1];
                        switch (obj->id) {
                        case 0x2E4:
                        case 0x2E5:
                            v->y += func_00525210(obj->id);
                            break;
                        }
                        if (obj->pos[2] - FMAP_glb_player.pos[2] > D_0062A5AC) {
                            v->z = obj->pos[2] - D_0062A5A4;
                        } else if (obj->pos[2] - FMAP_glb_player.pos[2] < -D_0062A5AC) {
                            v->z = D_0062A5A4 + obj->pos[2];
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

/* from ovl/tmap/work/port/func_0052C7E8.c */
/* Updates every model object of the current map (func_0052CAC8 with animation), unless the map has no model list. */
void func_0052C7E8(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s32 handle;

    if (func_00532AB8(work->unk68) == 0) {
        handle = FMAP_maddress(work->unk68)->mdlList;
        while (func_00532AB8(handle) == 0) {
            func_0052B548(func_00532A78(handle), 0);
            handle = func_00532AC0(handle);
        }
    }
}

/* from ovl/tmap/work/port/func_0052C860.c */
/* Releases the map's finished effects and their unused sozai; returns whether any effect slot was in use. */
s32 func_0052C860(void)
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

/* from ovl/tmap/work/port/func_0052CA10.c */
/* Releases a map model object: hands its effect to the map's effect list or deletes its model/scene, shadow, texture and animation. */
void func_0052CA10(FmapModelObj *obj)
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
                work->unk58[0] = B3D_MakeSceneSpace(&D_00585278[0], &D_00585278[1], work->unk58[0]);
            } else if (obj->type == 2) {
                func_00531FE0(obj->handle);
            } else {
                func_00531DA0(obj->handle);
            }
            obj->handle = -1;
        }
        if (obj->kage != -1) {
            func_00531DA0(obj->kage & 0x7FFF);
            obj->kage = -1;
        }
        if (obj->texHandle != -1) {
            no = obj->texNo;
            obj->texNo = -1;
            if (no == -1 || FMAP_TxHandleSerch(no) == -1) {
                func_00532138(obj->texHandle);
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

/* from ovl/tmap/work/port/func_0052CCC0.c */
/* Returns the animation number of animation kind `kind` for map model id `id` (-1 when the id has no animations). */
s16 func_0052CCC0(s16 id, s16 kind)
{
    switch (FMAP_ChkID(id)) {
    case 1:
        return kind + 5000;
    case 0:
    case 4:
        if (id >= 60) {
            return D_00583B48[id - 1] * 86 + (s16)(kind + 5020);
        }
        return D_00595670[id - 1] * 86 + kind + 5794;
    default:
        return -1;
    }
}

/* from ovl/tmap/work/port/func_0052CD88.c */
/* Advances an animation blend slot by one frame: finishes the blend into the next animation, resolves animation handles, plays sound cues and wraps or clamps the animation times. */
void func_0052CD88(FmapAnimBlend *anim)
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
                    slot = func_0052DBA0(1);
                    if (slot != -1) {
                        func_0052E200(slot, D_00595C08[anim->next - 5000]);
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
                slot = func_0052DBA0(1);
                if (slot != -1) {
                    func_0052E200(slot, D_00595C08[anim->cur - 5000]);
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

/* from ovl/tmap/work/port/func_0052D2A0.c */
/* Requests animation `id` on an animation blend slot: mode 1 forces a restart, a blend time of 999 means "use the table default", short blends switch at once; returns the current animation. */
s32 func_0052D2A0(FmapAnimBlend *anim, s32 id, s32 mode, f32 speed, f32 blendTime)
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
            blendTime = D_005839F0[(id - 5020) % 86];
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0052D4F0);

/* from ovl/tmap/work/port/func_0052DBA0.c */
/* Finds the first run of `num` free split-model slots (from slot 6 on); returns its first slot or -1. */
s16 func_0052DBA0(s16 num)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0052DC80);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0052E178);

/* from ovl/tmap/work/port/func_0052E1D0.c */
/* Sets split-load slot `no` to file `fileNo` (no MS model). */
void func_0052E1D0(s16 no, s32 fileNo, s16 arg2)
{
    func_0052E258(no, fileNo, -1, arg2);
}

/* from ovl/tmap/work/port/func_0052E200.c */
/* Sets split-load slot `no` to file `fileNo` (no MS model, no extra parameter). */
void func_0052E200(s16 no, s32 fileNo)
{
    func_0052E258(no, fileNo, -1, -1);
}

/* from ovl/tmap/work/port/func_0052E228.c */
/* Sets split-load slot `no` to MS model `msNo` (no file). */
void func_0052E228(s16 no, s16 msNo)
{
    func_0052E258(no, -1, msNo, -1);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0052E258);

/* from ovl/tmap/work/port/func_0052E720.c */
/* Releases split-load slots 63 down to 0 (mode 0) or down to 1 (mode 1). */
void func_0052E720(u8 mode)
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
        func_0052E200(i, -1);
    }
}

/* from ovl/tmap/work/port/func_0052E7A0.c */
/* Returns 1 when no split load is busy (every slot idle, loaded or finished). */
s32 func_0052E7A0(void)
{
    u32 i;

    if (D_0058519E) {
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0052E810);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0052E848);

/* from ovl/tmap/work/port/func_0052ECD8.c */
/* Per-frame camera update of the field map: runs the camera mode's handler once the map is ready. */
void func_0052ECD8(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s8 mode;
    s32 unused[4];   /* unused local of the original: gives the 0x30 stack frame */

    if (func_00532AB8(work->unk68) != 0) {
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
        func_0052ED60();
    } else {
        func_0052F9C0();
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0052ED60);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0052F9C0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00530080);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00530CC8);

/* from ovl/tmap/work/port/func_00530E80.c */
/* Returns the handle of the first model in the list whose number (cond[1] without bit 15) is no, or 0. */
s32 func_00530E80(s32 handle, s32 no)
{
    FmapModelObj *obj;

    for (; func_00532AB8(handle) == 0; handle = func_00532AC0(handle)) {
        obj = func_00532A78(handle);
        if ((obj->cond[1] & ~0x8000) == no) {
            return handle;
        }
    }
    return 0;
}

/* from ovl/tmap/work/port/FMAP_MdlSerch.c */
/* Finds the model in the list matching number, model id and kind (-1 = any); NULL if none. */
u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind)
{
    FmapModelObj *obj;

    for (; func_00532AB8(list) == 0; list = func_00532AC0(list)) {
        obj = func_00532A78(list);
        if ((no == -1 || (obj->cond[1] & ~0x8000) == no) && (id == -1 || obj->id == id)
            && (kind == -1 || (s16)obj->cond[2] == kind)) {
            return (u8 *)obj;
        }
    }
    return NULL;
}

/* from ovl/tmap/work/port/FMAP_AnHandleSerch.c */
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
    for (; func_00532AB8(list) == 0; list = func_00532AC0(list)) {
        obj = func_00532A78(list);
        if ((obj->animNo & 0x7FFF) == anim) {
            return obj->animHandle | (obj->animNo & 0x8000);
        }
    }
    return -1;
}

/* from ovl/tmap/work/port/FMAP_TxHandleSerch.c */
/* Returns the texture handle of the current map's model using texture tex, or -1. */
s16 FMAP_TxHandleSerch(s16 tex)
{
    s32 list;
    FmapModelObj *obj;

    if (tex == -1) {
        return -1;
    }
    list = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList;
    for (; func_00532AB8(list) == 0; list = func_00532AC0(list)) {
        obj = func_00532A78(list);
        if (obj->texNo == tex) {
            return obj->texHandle;
        }
    }
    return -1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_MlHandleSerch);

/* from ovl/tmap/work/port/FMAP_getModelTaikei.c */
/* Returns the body type (taikei) of model id, or -1 when the id is not a plain model id. */
s32 FMAP_getModelTaikei(s16 id)
{
    if (FMAP_ChkID(id) != 0) {
        return -1;
    }
    return D_00583B48[id - 1];
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005311D0);

/* from ovl/tmap/work/port/func_005319E8.c */
/* Deletes the field map's lights (3 on maps 0x298-0x2CC, else 2), its camera and its scene. */
s32 func_005319E8(void)
{
    FmapTaskWork *work;
    s16 lightCount;
    s16 i;

    lightCount = 2;
    if (D_005851A4 >= 0x298 && D_005851A4 <= 0x2CC) {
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

/* from ovl/tmap/work/port/func_00531B30.c */
/* Registers a model in a B3D model slot: the given slot, or (slot == -1) the first free one of the slot bitmap; marks the slot used and counts it. */
s32 func_00531B30(B3dChunkHeader *data, s32 texDicHandle, s32 slot)
{
    s16 i;
    s16 bit;

    if (slot == -1) {
        for (i = 0; i < 16; i++) {
            if (D_0062A630[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0062A630[i] >> bit) & 1)) {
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
    D_005850D0[slot]++;
    D_0062A630[(s16)(slot / 8)] |= 1 << (slot % 8);
    return B3D_SetModel(data, texDicHandle, slot + 0x1A);
}

/* from ovl/tmap/work/port/func_00531C70.c */
/* Clones model id into a free (or the given) model handle from the 0x1A.. pool and returns the result. */
s32 func_00531C70(s32 id, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 16; i++) {
            if (D_0062A630[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0062A630[i] >> bit) & 1)) {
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
    D_005850D0[handle]++;
    D_0062A630[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_CloneModel(id, handle + 0x1A);
}

/* from ovl/tmap/work/port/func_00531DA0.c */
/* Frees a model handle of the 0x1A.. pool (clears its bitmap bit, drops its use count) and deletes the model. */
s32 func_00531DA0(s32 handle)
{
    handle -= 0x1A;
    D_0062A630[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_005850D0[handle]--;
    return B3D_DelModel(handle + 0x1A);
}

/* from ovl/tmap/work/port/func_00531E20.c */
/* Sets up a particle under a free (or the given) handle from the 0xC.. pool, resets its frame and returns the handle. */
s32 func_00531E20(B3dChunkHeader *data, s32 texDicHandle, s32 handle)
{
    s16 i;
    s16 bit;
    B3dParticle *particle;
    B3dMatrix *matrix;

    if (handle == -1) {
        for (i = 0; i < 1; i++) {
            if (D_0062A640[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0062A640[i] >> bit) & 1)) {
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
    D_0062A640[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    handle += 0xC;
    B3D_SetParticle(data, texDicHandle, handle);
    particle = B3D_GetParticle(handle);
    particle->unkC = ((FmapTaskWork *)FMAP_glb_task_info->state)->unk58[D_0058ADB0];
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

/* from ovl/tmap/work/port/func_00531FE0.c */
/* Deletes a particle and returns its handle. */
s32 func_00531FE0(s32 handle)
{
    B3D_DelParticle(handle);
    return handle;
}

/* from ovl/tmap/work/port/func_00532008.c */
/* Registers a texture dictionary under a free (or the given) handle from the 0x42.. pool. */
s32 func_00532008(B3dChunkHeader *data, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 5; i++) {
            if (D_0062A648[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0062A648[i] >> bit) & 1)) {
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
    D_00585090[handle]++;
    D_0062A648[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_SetTextureDictionary(data, handle + 0x42);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00532138);

/* from ovl/tmap/work/port/FMAP_B3D_SetAnimation.c */
/* Registers an animation under a free (or the given) handle from the 0x17.. pool. */
s32 FMAP_B3D_SetAnimation(B3dChunkHeader *chunk, s32 handle)
{
    s16 i;
    s16 bit;

    if (handle == -1) {
        for (i = 0; i < 8; i++) {
            if (D_0062A650[i] != 0xFF) {
                for (bit = 0; bit < 8; bit++) {
                    if (!((D_0062A650[i] >> bit) & 1)) {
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
    D_00585150[handle]++;
    D_0062A650[(s16)(handle / 8)] |= 1 << (handle - handle / 8 * 8);
    return B3D_SetAnimation(chunk, handle + 0x17);
}

/* from ovl/tmap/work/port/FMAP_B3D_DelAnimation.c */
/* Frees an animation handle of the 0x17.. pool and deletes the animation. */
s32 FMAP_B3D_DelAnimation(s32 handle)
{
    handle &= 0x7FFF;
    handle -= 0x17;
    D_0062A650[(s16)(handle / 8)] &= ~(1 << (handle - handle / 8 * 8));
    D_00585150[handle]--;
    return B3D_DelAnimation(handle + 0x17);
}

/* from ovl/tmap/work/port/FMAP_LDMS_SetModel.c */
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
    D_0058BE48[no] = result;
    D_0058BE58[no] = modelId;
    D_0058BE60[no] = flags;
    D_0058BE68[no] = 0xFF;
    return result;
}

/* from ovl/tmap/work/port/FMAP_LDMS_RemoveModel.c */
/* Removes field model slot no and resets its cached flags, light id and light mode. */
void FMAP_LDMS_RemoveModel(u8 no)
{
    LDMS_RemoveModel(no, D_0058BE60[no]);
    D_0058BE60[no] = 7;
    D_0058BE58[no] = 0xFF;
    D_0058BE68[no] = 0xFF;
}

/* from ovl/tmap/work/port/FMAP_LDMS_LightModelDisp.c */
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
    if (D_0058BE58[no] != lightNo || D_0058BE68[no] != mode) {
        LDMS_LightModelDisp(no, lightNo, disp, mode);
        D_0058BE68[no] = mode;
    }
}

/* from ovl/tmap/work/port/func_005325C8.c */
/* Initialises the field memory pool: handle table of handleNum entries, then one free block and an end marker. */
void func_005325C8(s32 size, s16 handleNum)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    s32 *table = D_005A0570;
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

void func_00532668(void) {
}

/* from ovl/tmap/work/port/func_00532670.c */
/* Allocates size bytes from the field memory pool (first fit, splitting the free block) and returns its handle; hangs when full. */
u16 func_00532670(u32 size, s16 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap = (u8 *)&D_005A0570[work->handleNum];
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
                block->handle = func_00532998(offset, handle);
                return block->handle;
            }
            if (freeSize == size) {
                block->handle = func_00532998(offset, handle);
                return block->handle;
            }
        }
        offset = block->next;
        block = (FmapMemBlock *)(heap + offset);
    }
    while (1) {
    }
}

/* from ovl/tmap/work/port/func_00532770.c */
/* Frees a field memory block given by handle or by data address, merging it with free neighbours; returns 0 if unused. */
s32 func_00532770(s32 handle)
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
    heap = (u8 *)D_005A0570;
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

/* from ovl/tmap/work/port/func_00532898.c */
/* Compacts the field memory pool by one step: moves the first used block that follows a free block down into it. */
void func_00532898(void)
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

    heap = (u8 *)&D_005A0570[work->handleNum];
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
                D_005A0570[block->handle] = offset;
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

/* from ovl/tmap/work/port/func_00532998.c */
/* Stores a block offset in the field memory handle table; handle -1 takes the first free handle from 1 on. */
u16 func_00532998(s32 offset, s16 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    s32 *table = D_005A0570;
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

/* from ovl/tmap/work/port/FMAP_maddress.c */
/* Returns the data address of field memory handle no (just after its block header), or -1 if unused. */
FmapMapData *FMAP_maddress(s16 no)
{
    s32 *table = D_005A0570;
    s32 offset = table[no];
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    u8 *heap;

    if (offset == -1) {
        return (FmapMapData *)offset;
    }
    heap = (u8 *)&table[work->handleNum];
    return (FmapMapData *)(heap + offset + sizeof(FmapMemBlock));
}

/* from ovl/tmap/work/port/func_00532A78.c */
/* Resolves a list handle: a small number is a map number (looked up), anything else is already a pointer. */
void *func_00532A78(s32 handle)
{
    if ((u32)(handle - 1) < 0xFFFFF) {
        return FMAP_maddress(handle);
    }
    return (void *)handle;
}

/* from ovl/tmap/work/port/func_00532AB8.c */
/* Returns 1 if a list handle is the end of the list (0). */
s32 func_00532AB8(s32 handle)
{
    return handle == 0;
}

/* from ovl/tmap/work/port/func_00532AC0.c */
/* Returns the handle of the next element after `handle`. */
s32 func_00532AC0(s32 handle)
{
    return ((FmapListNode *)func_00532A78(handle))->next;
}

/* from ovl/tmap/work/port/func_00532AE0.c */
/* Inserts element `handle` at the head of the doubly linked list `*list`. */
void func_00532AE0(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_00532A78(handle);
    if (*list != 0) {
        ((FmapListNode *)func_00532A78(*list))->prev = handle;
    }
    node->prev = 0;
    node->next = *list;
    *list = handle;
}

/* from ovl/tmap/work/port/func_00532B48.c */
/* Unlinks element `handle` from the doubly linked list `*list`. */
void func_00532B48(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_00532A78(handle);
    if (node->prev != 0) {
        ((FmapListNode *)func_00532A78(node->prev))->next = node->next;
    } else {
        *list = node->next;
    }
    if (node->next != 0) {
        ((FmapListNode *)func_00532A78(node->next))->prev = node->prev;
    }
}

/* from ovl/tmap/work/port/FMAP_DISC_RegistReadFile.c */
/* Starts reading file `fileId` unless a read or cancel of the same file is still pending (then returns -1). */
s8 FMAP_DISC_RegistReadFile(u16 fileId, u8 type, u32 arg2)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if ((D_00620570[i] != -1 || D_00620580[i] != -1) && fileId == D_00620590[i]) {
            return -1;
        }
    }
    return _DISC_RegistReadFile(fileId, type, arg2);
}

/* from ovl/tmap/work/port/func_00532C58.c */
/* Clears the table of pending read cancels. */
void func_00532C58(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        D_00620570[i] = -1;
        D_00620580[i] = -1;
    }
}

/* from ovl/tmap/work/port/func_00532CA8.c */
/* Advances the pending read cancels: issues cancels that the disc accepted, and drops the ones that have finished. */
void func_00532CA8(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if (D_00620570[i] != -1 && DISC_ReadCancel(D_00620570[i]) != -2) {
            D_00620580[i] = D_00620570[i];
            D_00620570[i] = -1;
        }
        if (D_00620580[i] != -1) {
            if ((s16)DISC_CancelChk(D_00620580[i]) != 0) {
                D_00620580[i] = -1;
            }
        }
    }
}

/* from ovl/tmap/work/port/FMAP_DISC_ReadCancelIsEnd.c */
/* Returns 1 when no cancelled disc read is still pending in either cancel list. */
s32 FMAP_DISC_ReadCancelIsEnd(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if (D_00620570[i] != -1 || D_00620580[i] != D_00620570[i]) {
            return 0;
        }
    }
    return 1;
}

/* from ovl/tmap/work/port/FMAP_DISC_ReadCancel.c */
/* Cancels a disc read; if the cancel is deferred, remembers the read id and file in a free slot. */
void FMAP_DISC_ReadCancel(s16 readId, s16 fileNo)
{
    s16 i;

    switch (DISC_ReadCancel(readId)) {
    case -1:
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (D_00620570[i] == -1 && D_00620580[i] == -1) {
                D_00620580[i] = readId;
                D_00620590[i] = fileNo;
                return;
            }
        }
        break;
    case -2:
        for (i = 0; i < 8; i++) {
            if (D_00620570[i] == -1 && D_00620580[i] == -1) {
                D_00620570[i] = readId;
                D_00620590[i] = fileNo;
                return;
            }
        }
        break;
    }
}

/* from ovl/tmap/work/port/FMAP_sakiyomi_open.c */
/* Starts the preload ("sakiyomi") task and clears its request tables. */
void FMAP_sakiyomi_open(void)
{
    Task *task;

    task = SYS_RgstTask(func_00533290, 0x90, 0x18);
    task->state[0] = 0;
    FMAP_glb_task_saki_info = (s32)task;
    func_00532C58();
    func_00532FE8();
}

/* from ovl/tmap/work/port/FMAP_sakiyomi_close.c */
/* Stops the preload task: deletes it now if no cancelled read is pending, else asks it to finish. */
void FMAP_sakiyomi_close(void)
{
    u8 *state;

    state = ((Task *)FMAP_glb_task_saki_info)->state;
    func_00533660();
    if (FMAP_DISC_ReadCancelIsEnd()) {
        *state = 0xFF;
        SYS_DelTask((Task *)FMAP_glb_task_saki_info);
        FMAP_glb_task_saki_info = 0;
    } else {
        *state = 0xFE;
    }
}

/* from ovl/tmap/work/port/FMAP_sakiyomi_closeIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 FMAP_sakiyomi_closeIsEnd(void)
{
    return FMAP_glb_task_saki_info == 0;
}

/* from ovl/tmap/work/port/func_00532FE8.c */
/* Empties the preload task's request list. */
void func_00532FE8(void)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00533040);

/* from ovl/tmap/work/port/func_00533290.c */
/* Preload task: services the next pending request round-robin and handles the close request. */
void func_00533290(Task *task)
{
    FmapSakiWork *work;
    s16 i;

    func_00532CA8();
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        s16 cur = work->cur;

        if (work->fileNo[cur] != -1 && work->readId[cur] != -2) {
            func_00533040(cur);
            break;
        }
        work->cur++;
        if (work->cur >= 20) {
            work->cur = 0;
        }
    }
    switch (work->state) {
    case 0xFE:
        func_00533660();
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

/* from ovl/tmap/work/port/func_005333A0.c */
/* Queues a file for preloading unless it is already loaded/split or already queued. */
void func_005333A0(s16 fileNo, s16 mode)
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

/* from ovl/tmap/work/port/func_005334B8.c */
/* Removes a file from the preload list, finishing (open/expand) or cancelling its disc read. */
void func_005334B8(s16 fileNo)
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

/* from ovl/tmap/work/port/func_00533660.c */
/* Removes every file from the preload list. */
void func_00533660(void)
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
            func_005334B8(work->fileNo[i]);
        }
    }
}

/* from ovl/tmap/work/port/func_005336E8.c */
/* Returns 1 while a file of the preload list is still loading; finishes and frees a loaded entry. */
s32 func_005336E8(s16 fileNo)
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

/* from ovl/tmap/work/port/func_00533820.c */
/* Returns 1 when every request of the preload list has finished loading (or the list is empty). */
s32 func_00533820(void)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00533898);

/* from ovl/tmap/work/port/func_00533A18.c */
/* Projects vec onto the direction of axis: out = normalize(axis) * dot(vec, normalize(axis)). */
void func_00533A18(f32 out[4], f32 vec[4], f32 axis[4])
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00533A90);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00533D18);

/* from ovl/tmap/work/port/FMAP_MoveAutoOFF.c */
/* Turns automatic player movement off (sets flag 0x40 of the field map task). */
void FMAP_MoveAutoOFF(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->flags |= 0x40;
}

/* from ovl/tmap/work/port/FMAP_MoveAutoON.c */
/* Turns automatic player movement back on (clears flag 0x40 of the field map task). */
void FMAP_MoveAutoON(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->flags &= ~0x40;
}

/* from ovl/tmap/work/port/FMAP_PreloadObj.c */
/* Starts preloading the model file(s) of map object `id` (file chosen by the id's group). */
void FMAP_PreloadObj(s16 id, s8 mode)
{
    s16 no;
    s16 i;

    switch (FMAP_ChkID(id)) {
    case 0:
    case 4:
        func_005333A0(D_005956B0[id - 1], mode);
        break;
    case 12:
        func_005333A0(0x637C, mode);
        break;
    case 10:
        func_005333A0(D_00595668[id - 0x2E4], mode);
        break;
    case 5:
        func_005333A0(0x4ED3, mode);
        break;
    case 3:
        no = -1;
        for (i = 0; D_00583C88[i].id != -1; i++) {
            if (D_00583C88[i].id == id) {
                no = D_00583C88[i].no;
                break;
            }
        }
        if (no == -1) {
            no = 1;
            if (id <= 0x86A) {
                no = 0;
            }
        }
        func_005333A0(D_00595B90[no], mode);
        break;
    case 8:
        func_005333A0(D_00595BA0[FMAP_getCokpitID(id)].face0, mode);
        if (D_00595BA0[FMAP_getCokpitID(id)].face1 != -1) {
            func_005333A0(D_00595BA0[FMAP_getCokpitID(id)].face1, mode);
        }
        break;
    case 7:
        func_005333A0(D_00595C08[id - 0x1388], mode);
        break;
    }
}

/* from ovl/tmap/work/port/func_00534258.c */
/* Creates map object `id` on the loaded field map (an NPC from the template record, or a split model). */
void func_00534258(s16 id)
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
        if (func_00528CF0(map->unk88, -1, -1, id, -1) == 0) {
            tmpl = &D_0058BE70;
            tmpl->unk3A = id;
            tmpl->unk3C = id;
            if ((u32)(id - 1) < 0x139) {
                face = func_0052CCC0(id, 2);
                tmpl->unk74 = face;
            } else {
                face = -1;
                tmpl->unk74 = face;
            }
            tmpl->unk72 = face;
            func_0052D4F0((u8 *)&D_0058BE70, 0xE0, -1, id);
        }
        if (FMAP_ChkID(id) == 10) {
            npc = (FmapNpcEntry *)func_00528CF0(map->unk88, -1, -1, id, -1);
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
        func_0052E200(func_0052DBA0(1), D_00595C08[id - 0x1388]);
        break;
    }
    D_0058519E = 1;
}

/* from ovl/tmap/work/port/FMAP_CreateObj.c */
/* Creates map object `id` now if the field map is loaded, otherwise queues it for later creation. */
void FMAP_CreateObj(s16 id)
{
    FmapTaskWork *work;

    if (FMAP_glb_task_info != NULL) {
        work = (FmapTaskWork *)FMAP_glb_task_info->state;
        if (work != NULL && FMAP_maddress(work->unk68) != NULL) {
            func_00534258(id);
            return;
        }
    }
    D_0062A5B0[D_0058519C++] = id;
}

/* from ovl/tmap/work/port/FMAP_CreateObjStatAll.c */
/* Returns 1 once every requested map object has been created (nothing left loading). */
s32 FMAP_CreateObjStatAll(void)
{
    FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    return func_0052E7A0() == 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005344A8);

/* from ovl/tmap/work/port/FMAP_DeleteObj.c */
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
        for (handle = map->unk88; !func_00532AB8(handle);) {
            block = func_00532A78(handle);
            handle = func_00532AC0(handle);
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
                        func_00532B48(&map->unk88, (s32)block);
                        FMAP_NpcDelete(block);
                        func_00532770((s32)block);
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
        for (mdlHandle = map->mdlList; !func_00532AB8(mdlHandle);) {
            npc = func_00532A78(mdlHandle);
            mdlHandle = func_00532AC0(mdlHandle);
            if ((((FmapMdlBlock *)npc)->unk16 & 0x7FFF) == id) {
                if (func_005344A8(((FmapMdlBlock *)npc)->mapNo) == 1) {
                    func_0052E200(((FmapMdlBlock *)npc)->mapNo, -1);
                } else {
                    func_00532B48(&map->mdlList, (s32)npc);
                    func_0052CA10((FmapModelObj *)npc);
                    func_00532770((s32)npc);
                }
            }
        }
        break;
    }
}

/* from ovl/tmap/work/port/FMAP_PreloadObjCancelAll.c */
/* Removes the fade task and its resources. */
void FMAP_PreloadObjCancelAll(void)
{
    func_00533660();
}

/* from ovl/tmap/work/port/FMAP_setSceneModel.c */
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
        func_0052B548(mdl, 1);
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
            func_0052B548(mdl, 1);
        }
    }
}

/* from ovl/tmap/work/port/FMAP_setLocateModel.c */
/* Moves NPC/model `id` of the current field map onto the position and rotation of gate point `gate`. */
void FMAP_setLocateModel(s16 id, s16 gate)
{
    FmapMapData *map;
    FmapGatePoint *point;
    FmapNpc *npc;
    FmapModelObj *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    point = func_00528E38(map->unk88, gate, -1);
    if (point == NULL) {
        return;
    }
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, id, -1, -1);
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
        func_0052B548(mdl, 1);
    }
}

/* from ovl/tmap/work/port/FMAP_setLocateModelXYZ.c */
/* Moves NPC/model `id` of the current field map to the position (x, y, z). */
void FMAP_setLocateModelXYZ(s16 id, f32 x, f32 y, f32 z)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapModelObj *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, id, -1, -1);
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
        func_0052B548(mdl, 1);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setRotetoModelXYZ);

/* from ovl/tmap/work/port/FMAP_setRotetoModelQut.c */
/* Sets the rotation of NPC/model `id` of the current field map from the quaternion (qx, qy, qz, qw). */
void FMAP_setRotetoModelQut(s16 id, f32 qx, f32 qy, f32 qz, f32 qw)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapModelObj *mdl;
    f32 rot[3];

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    func_0051DDB0(&rot[0], &rot[1], &rot[2], qx, qy, qz, qw);
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, id, -1, -1);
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
        func_0052B548(mdl, 1);
    }
}

/* from ovl/tmap/work/port/FMAP_setTurnModel1.c */
/* Turns NPC `id` towards NPC `target` (or gate point `target` when there is no such NPC) at turn rate `rate`. */
void FMAP_setTurnModel1(s16 id, s16 target, f32 rate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapNpc *other;
    FmapGatePoint *point;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, id, -1, -1);
    if (npc != NULL) {
        other = (FmapNpc *)func_00528CF0(map->unk88, -1, target, -1, -1);
        if (other != NULL) {
            FMAP_setNpcLookAtPos(npc, other->pos[0], other->pos[1], other->pos[2], rate);
            npc->flags |= 0xA00;
        } else {
            point = func_00528E38(map->unk88, target, -1);
            if (point != NULL) {
                FMAP_setNpcLookAtPos(npc, point->pos[0], point->pos[1], point->pos[2], rate);
                npc->flags |= 0xA00;
            }
        }
    }
}

/* from ovl/tmap/work/port/FMAP_setTurnModel2.c */
/* Turns NPC `id` to the facing of gate point `target` (or of NPC `target` when there is no such gate point). */
void FMAP_setTurnModel2(s16 id, s16 target, f32 rate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapNpc *other;
    FmapGatePoint *point;
    f32 rotY;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, id, -1, -1);
    point = func_00528E38(map->unk88, target, -1);
    if (point != NULL) {
        rotY = point->rotY;
    } else {
        other = (FmapNpc *)func_00528CF0(map->unk88, -1, target, -1, -1);
        if (other == NULL) {
            return;
        }
        rotY = other->rot[1];
    }
    FMAP_setNpcLook(npc, rotY, rate);
    npc->flags |= 0xA00;
}

/* from ovl/tmap/work/port/FMAP_setTurnModel3.c */
/* Turns NPC `id` to the absolute facing `deg` (degrees) at turn rate `rate`. */
void FMAP_setTurnModel3(s16 id, s16 deg, f32 rate)
{
    FmapMapData *map;
    FmapNpc *npc;
    f32 rotY;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, id, -1, -1);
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

/* from ovl/tmap/work/port/FMAP_setTurnModel4.c */
/* Turns NPC `id` by `deg` degrees relative to its current facing at turn rate `rate`. */
void FMAP_setTurnModel4(s16 id, s16 deg, f32 rate)
{
    FmapMapData *map;
    FmapNpc *npc;
    f32 rotY;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, id, -1, -1);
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

/* from ovl/tmap/work/port/FMAP_statTurnModel.c */
/* Returns 1 while model `model` of the current map is still turning, 0 when it is done or missing. */
s32 FMAP_statTurnModel(s16 model)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        return FMAP_chkNpcLookAtIsEnd(npc) == 0;
    }
    return 0;
}

/* from ovl/tmap/work/port/FMAP_playMotionModel.c */
/* Plays motion `motion` on model `model`: face motions (0x12C0..0x12E7) go to the neck/face, others start the body animation. */
void FMAP_playMotionModel(s16 model, s16 motion)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        if (motion >= 0x12C0 && motion < 0x12E8) {
            FMAP_playNeckModel(model, motion);
        } else {
            FMAP_setNpcAnime(npc, motion, 1, 1.0f, 999.0f);
            npc->flags |= 0x800;
        }
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_playKihonMotionModel);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_seekMotionModel);

/* from ovl/tmap/work/port/FMAP_cancelMotionModel.c */
/* Stops the motion of model `model` by switching it back to its idle animation. */
void FMAP_cancelMotionModel(s16 model)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        FMAP_setNpcAnime(npc, npc->animeIdle, 0, 1.0f, 999.0f);
    }
}

/* from ovl/tmap/work/port/FMAP_taikiMotionModel.c */
/* Sets the idle (waiting) motion of model `model`: a face motion (0x12C0..0x12E7) or the body idle animation. */
void FMAP_taikiMotionModel(s16 model, s16 motion)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_statMotionModel);

/* from ovl/tmap/work/port/FMAP_playNeckModel.c */
/* Plays face motion `motion` (0x12C0..0x12E7) on model `model`, allocating a face animation slot first if needed. */
void FMAP_playNeckModel(s16 model, s16 motion)
{
    FmapNpc *npc;
    s16 handle;
    s16 n;

    npc = (FmapNpc *)func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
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
            if (npc->faceAnimeIdle != -1 && D_00584210[npc->faceAnimeIdle] != -1 && npc->faceAnime == -1) {
                npc->faceAnime = D_00584210[npc->faceAnimeIdle] - 0x12C0;
            }
            npc->faceAnimeIdle = motion - 0x12C0;
            npc->faceAnimeCur = -1;
        } else {
            npc->flags |= 0x800;
        }
    }
}

/* from ovl/tmap/work/port/FMAP_cancelNeckModel.c */
/* Looks up NPC `model` of the current map (the neck-turn cancel itself does nothing more). */
void FMAP_cancelNeckModel(s16 model)
{
    func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
}

/* from ovl/tmap/work/port/FMAP_statNeckModel.c */
/* Returns 1 while the face animation of NPC `model` is still changing or playing, else 0. */
s32 FMAP_statNeckModel(s16 model)
{
    FmapNpc *npc;
    HFaceAnimBuf *buf;

    npc = (FmapNpc *)func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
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

/* from ovl/tmap/work/port/FMAP_setWalkModel.c */
/* Makes NPC `model` walk to gate point `gate` at the walking speed of its area. */
void FMAP_setWalkModel(s16 model, s16 gate)
{
    FmapMapData *map;
    FmapNpc *npc;
    FmapGatePoint *point;
    f32 speed;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, model, -1, -1);
    if (npc == NULL) {
        return;
    }
    point = func_00528E38(map->unk88, gate, -1);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_setRunModel);

/* from ovl/tmap/work/port/FMAP_setFlyModel.c */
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
        model = func_005368E0();
    }
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, model, -1, -1);
    if (npc == NULL) {
        return;
    }
    point = func_00528E38(map->unk88, gate, -1);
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

/* from ovl/tmap/work/port/FMAP_setFlyModel4.c */
/* Makes NPC `model` (-1 = the player's model) fly to (x, z) at its area's flying speed. */
void FMAP_setFlyModel4(s16 model, f32 x, f32 z)
{
    FmapMapData *map;
    FmapNpc *npc;
    f32 speed;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    if (model == -1) {
        model = func_005368E0();
    }
    npc = (FmapNpc *)func_00528CF0(map->unk88, -1, model, -1, -1);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_statMoveModel);

/* from ovl/tmap/work/port/FMAP_setFaceModel.c */
/* Sets the face of NPC `model` to face number `face` (stored relative to 0x1324). */
void FMAP_setFaceModel(s16 model, s16 face)
{
    FmapNpc *npc;

    npc = (FmapNpc *)func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, model, -1, -1);
    if (npc != NULL) {
        npc->face = face - 0x1324;
    }
}

/* from ovl/tmap/work/port/FMAP_setKageModel.c */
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
        func_0052B548(mdl, 1);
    }
}

/* from ovl/tmap/work/port/FMAP_TaskSleepOn.c */
/* Requests that the victory pose be skipped. */
void FMAP_TaskSleepOn(void)
{
    D_0058519F |= 2;
}

/* from ovl/tmap/work/port/FMAP_TaskSleepOff.c */
/* Clears the field map task's sleep flag (bit 1). */
void FMAP_TaskSleepOff(void)
{
    D_0058519F &= ~2;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_DisebleKorijyon);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00536350);

/* from ovl/tmap/work/port/FMAP_worldMoveLimit.c */
/* Limits the player's movement to `radius` around map object `id`. */
void FMAP_worldMoveLimit(s16 id, f32 radius)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    work->unkF6 = id;
    work->unk100 = radius;
    func_00536350();
}

/* from ovl/tmap/work/port/FMAP_worldMoveLimitCancel.c */
/* Removes the world move limit. */
void FMAP_worldMoveLimitCancel(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    work->unkF6 = -1;
    work->unkF5 = 0;
}

/* from ovl/tmap/work/port/FMAP_worldTimeLimit.c */
/* Sets a world time limit of `sec` seconds (stored in frames). */
void FMAP_worldTimeLimit(s16 sec)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    work->unk104 = sec * 60 / SYS_GetVsyncVal();
}

/* from ovl/tmap/work/port/FMAP_worldTimeLimitCancel.c */
/* Removes the world time limit. */
void FMAP_worldTimeLimitCancel(void)
{
    ((FmapTaskWork *)FMAP_glb_task_info->state)->unk104 = -1;
}

/* from ovl/tmap/work/port/func_005364E0.c */
/* Collects the ids of all NPCs of the current map whose id kind is 0 into `chara` (ids below 60 only) and `all`, each ended by -1. */
void func_005364E0(s16 *chara, s16 *all)
{
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    s32 handle;
    s16 i;

    handle = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88;
    for (; !func_00532AB8(handle); handle = func_00532AC0(handle)) {
        block = func_00532A78(handle);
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

/* from ovl/tmap/work/port/FMAP_getCharaALL.c */
/* Collects the ids of all characters on the current map into `list` (ended by -1). */
void FMAP_getCharaALL(s16 *list)
{
    func_005364E0(list, NULL);
}

/* from ovl/tmap/work/port/FMAP_getModelHandle.c */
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

/* from ovl/tmap/work/port/FMAP_getModelHandle2.c */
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

/* from ovl/tmap/work/port/FMAP_getAnimeHandle.c */
/* Returns the animation handle of animation `id` (without the flag bit). */
s32 FMAP_getAnimeHandle(s16 id)
{
    return FMAP_AnHandleSerch(id) & 0x7FFF;
}

/* from ovl/tmap/work/port/FMAP_CameraClearColor.c */
/* Sets the field camera's clear (background) color. */
void FMAP_CameraClearColor(u8 r, u8 g, u8 b)
{
    D_00585190 = r;
    D_00585191 = g;
    D_00585192 = b;
}

/* from ovl/tmap/work/port/FMAP_setIdoScriptModel.c */
/* Attaches model `id` to the move script `script` (-1 detaches it from every script). */
void FMAP_setIdoScriptModel(s16 id, s16 script)
{
    if (script == -1) {
        func_00529790(-1, id);
    } else {
        func_005298A8(script, id);
    }
}

/* from ovl/tmap/work/port/FMAP_setEyeLightModel.c */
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_getSpeed);

/* from ovl/tmap/work/port/FMAP_setNomalCameraTarget.c */
/* Selects the battle background whose light colours SEB_DrawBg uses. */
void FMAP_setNomalCameraTarget(s16 bgNo)
{
    D_00654B68 = bgNo;
}

/* from ovl/tmap/work/port/func_005368E0.c */
/* Returns the message number for the current game mode in the save data (-1 for none). */
s16 func_005368E0(void)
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

/* from ovl/tmap/work/port/FMAP_IventSetTyakuriku.c */
/* Landing event: hides the landing ship model `msNo` (default: the current ship), or flags state 3 in space. */
void FMAP_IventSetTyakuriku(s16 msNo)
{
    FmapNpc *npc;

    if (msNo == -1) {
        msNo = func_005368E0();
    }
    switch (GLB_DATA->unkB8F) {
    case 0x81:
    case 0x82:
        D_005851A2 = 3;
        break;
    case 0:
    case 1:
    case 2:
    default:
        npc = (FmapNpc *)func_00528CF0(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, msNo, -1, -1);
        if (npc != NULL) {
            npc->flags |= 0xA80;
        }
        break;
    }
}

/* from ovl/tmap/work/port/FMAP_IventStatTyakuriku.c */
/* Returns 1 once the landing event started by FMAP_IventSetTyakuriku has finished. */
s32 FMAP_IventStatTyakuriku(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_005368E0();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        if (func_0052E7A0() == 0) {
            return 0;
        }
        return FMAP_statMoveModel(msNo) == 0;
    case 0x81:
    case 0x82:
        return D_005851A2 != 3;
    default:
        return 0;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_IventSetOriru);

/* from ovl/tmap/work/port/FMAP_IventStatOriru.c */
/* Returns 1 once the ship sent off by FMAP_IventSetOriru has stopped moving. */
s32 FMAP_IventStatOriru(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_005368E0();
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_IventSetToujyo);

/* from ovl/tmap/work/port/FMAP_IventStatToujyo.c */
/* Returns 1 once the ship called by FMAP_IventSetToujyo has arrived (and removes the temporary ship model). */
s32 FMAP_IventStatToujyo(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_005368E0();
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_IventSetRiriku);

/* from ovl/tmap/work/port/FMAP_IventStatRiriku.c */
/* Returns 1 once the take-off of ship `msNo` (default: the current ship) has finished. */
s32 FMAP_IventStatRiriku(s16 msNo)
{
    if (msNo == -1) {
        msNo = func_005368E0();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(msNo) == 0;
    case 0x81:
    case 0x82:
        return D_005851A2 != 1;
    default:
        return 1;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_IventSetUtyuido);

/* from ovl/tmap/work/port/FMAP_IventStatUtyuido.c */
/* Event status check for the space-move event: returns 1 when the event may proceed. */
s32 FMAP_IventStatUtyuido(s16 model)
{
    if (model == -1) {
        model = func_005368E0();
    }
    switch (GLB_DATA->unkB8F) {
    case 0:
    case 1:
    case 2:
        return FMAP_statMoveModel(model) == 0;
    case 0x81:
    case 0x82:
        return D_005851A2 != 5;
    }
    return 1;
}

/* from ovl/tmap/work/port/FMAP_mapMsFree.c */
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

/* from ovl/tmap/work/port/FMAP_MS_close.c */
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

/* from ovl/tmap/work/port/FMAP_getTargetColor.c */
/* Looks up the target color of an id in the effect table (0 when it has none). */
s32 FMAP_getTargetColor(s16 id)
{
    s16 i;
    s16 color;

    for (i = 0; D_00584268[i].id != -1 && D_00584268[i].id != id; i++) {
    }
    color = D_00584268[i].param;
    if (color == -1) {
        return 0;
    }
    return color;
}

/* from ovl/tmap/work/port/func_00537370.c */
/* Placement check for a character: only some characters go through CharaHaichiCheck, others are always placed. */
s32 func_00537370(s32 chara, s32 arg1)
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

/* from ovl/tmap/work/port/FMAP_chkShagewki.c */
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

/* from ovl/tmap/work/port/func_00537550.c */
/* Creates the objects of all NPCs of the map whose model file is not split-loaded and has no animation handle yet. */
void func_00537550(void)
{
    s16 ids[32];
    s16 i;
    s16 j;
    s16 msNo;
    s16 fileNo;

    func_005364E0(NULL, ids);
    for (i = 0; ids[i] != -1; i++) {
        if (FMAP_ChkID(ids[i]) == 0) {
            msNo = func_0052CCC0(ids[i], 8);
            fileNo = D_00595C08[msNo];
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

/* from ovl/tmap/work/port/FMAP_setNpcFollowOnNpc.c */
/* Makes an NPC turn to follow the NPC targetId. */
void FMAP_setNpcFollowOnNpc(FmapNpc *npc, s16 targetId)
{
    func_005377C0(npc->model, targetId);
}

/* from ovl/tmap/work/port/FMAP_setNpcFollowOffNpc.c */
/* Ends the follow (look-at) behaviour of an NPC. */
void FMAP_setNpcFollowOffNpc(FmapNpcEntry *npc)
{
    func_00537888(npc->id);
}

/* from ovl/tmap/work/port/FMAP_chkNpcFollowIsEnd.c */
/* Returns 1 when the NPC's follow slot has finished turning (or there is none). */
s32 FMAP_chkNpcFollowIsEnd(FmapNpcEntry *npc)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_0062A658[i].npcId == npc->id) {
            if (D_0062A658[i].state < 3) {
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

/* from ovl/tmap/work/port/func_00537720.c */
/* Clears all NPC follow slots. */
void func_00537720(void)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        D_0062A658[i].npcId = -1;
    }
}

/* from ovl/tmap/work/port/func_00537760.c */
/* Returns 1 while the NPC has an active (not ended) follow slot. */
s32 func_00537760(s16 npcId)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_0062A658[i].npcId == npcId) {
            if (D_0062A658[i].state == 4) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

/* from ovl/tmap/work/port/func_005377C0.c */
/* Makes NPC npcId turn to follow targetId: retargets its slot (restarting the turn) or takes a free one. */
void func_005377C0(s16 npcId, s16 targetId)
{
    s16 i;

    if (npcId < 1 || npcId > 0x139) {
        return;
    }
    for (i = 0; (u16)i < 8; i++) {
        if (D_0062A658[i].npcId == npcId) {
            D_0062A658[i].targetId = targetId;
            switch (D_0062A658[i].state) {
            case 1:
                break;
            default:
                D_0062A658[i].neckAnim = -1;
                D_0062A658[i].state = 2;
                break;
            }
            return;
        }
    }
    for (i = 0; (u16)i < 8; i++) {
        if (D_0062A658[i].npcId == -1) {
            D_0062A658[i].npcId = npcId;
            D_0062A658[i].targetId = targetId;
            D_0062A658[i].neckAnim = -1;
            D_0062A658[i].state = 1;
            return;
        }
    }
}

/* from ovl/tmap/work/port/func_00537888.c */
/* Marks the follow slot of NPC npcId as ending (state 4). */
void func_00537888(s16 npcId)
{
    s16 i;

    for (i = 0; (u16)i < 8; i++) {
        if (D_0062A658[i].npcId == npcId) {
            break;
        }
    }
    D_0062A658[i].state = 4;
}

/* from ovl/tmap/work/port/func_005378F8.c */
/* Per-frame update of the NPC follow slots: turns each NPC's head toward its target (bone tilt or neck motion).
   0.17453279f / 0.69813114f are 10 and 40 degrees computed with pi = 3.14159. */
void func_005378F8(void)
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
        slot = &D_0062A658[i];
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
            npc = (FmapNpcEntry *)func_00528CF0(map->unk88, -1, slot->npcId, -1, -1);
            target = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, slot->targetId, -1);
            if (npc == NULL || target == NULL) {
                break;
            }
            vec[0] = target->pos[0] - self->pos[0];
            vec[1] = 0.0f;
            vec[2] = target->pos[2] - self->pos[2];
            angle = func_00526868((B3dV3d *)D_005849E0, (B3dV3d *)vec);
            if (npc->face0 == -1) {
                diff = func_00526990(0.0f, angle - self->rot[1]);
                if (diff > -0.17453279f && diff < 0.17453279f) {
                    angle = func_00526A90(slot->angle, 0.0f, 0.1f);
                } else {
                    angle = func_00526A90(slot->angle, angle - self->rot[1], 0.1f);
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
                    model->unk54 = (s32)func_00537CD0;
                }
            } else {
                angle = func_00526990(0.0f, angle - self->rot[1]);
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
            npc = (FmapNpcEntry *)func_00528CF0(map->unk88, -1, slot->npcId, -1, -1);
            if (npc->face0 == -1) {
                slot->angle = func_00526A90(slot->angle, 0.0f, 0.1f);
                if (slot->angle == 0.0f) {
                    slot->npcId = -1;
                    slot->state = 5;
                    break;
                }
                slot->model = self->handle;
                model = B3D_GetModel(self->handle);
                if (model->unk54 == 0) {
                    model->unk54 = (s32)func_00537CD0;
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

/* from ovl/tmap/work/port/func_00537CD0.c */
/* Model callback of a following NPC: tilts its node 1 by the slot's angle and refreshes the skin matrices. */
void func_00537CD0(s32 handle)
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
        if (D_0062A658[i].model == handle) {
            slot = &D_0062A658[i];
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

/* from ovl/tmap/work/port/func_00537EE8.c */
/* Sets the alpha of the map's water models 0x3011..0x3014 to 200 and offsets their texture V by 0, 1/4, 1/2, 3/4. */
void func_00537EE8(void)
{
    FmapMapData *map;
    u8 *mdl;
    s32 alpha = 200;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3011, -1), !func_0053B610(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3012, -1), !func_0053B610(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.25f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3013, -1), !func_0053B610(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.5f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3014, -1), !func_0053B610(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.75f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00538090);

/* from ovl/tmap/work/port/func_00538728.c */
/* Steps the map MS fade (mode 1 in, mode 2 out, 16 per frame) and applies the alpha to every model 0x44C. */
void func_00538728(void)
{
    FmapMapData *map;
    u8 *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    switch (D_0058BF52) {
    case 0:
        return;
    case 1:
        D_0058BF54 += 0x10;
        if (D_0058BF54 >= 0xFF) {
            D_0058BF52 = 0;
            D_0058BF54 = 0xFF;
        }
        break;
    case 2:
        D_0058BF54 -= 0x10;
        if (D_0058BF54 < 0) {
            D_0058BF54 = 0;
            D_0058BF52 = 0;
        }
        break;
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x44C, -1), !func_0053B610(mdl)) {
        if (*(s16 *)(mdl + 0x22) != -1) {
            B3D_ModelSetMaterialAlpha(D_0058BF54, *(s16 *)(mdl + 0x22), -1);
        }
        if (*(s16 *)(mdl + 0x24) != -1) {
            B3D_ModelSetMaterialAlpha(D_0058BF54, *(s16 *)(mdl + 0x24), -1);
        }
        mdl = (u8 *)func_0053B618(mdl);
    }
}

/* from ovl/tmap/work/port/FMAP_effect_woldMSalphaStart.c */
/* Starts the map MS fade: mode 1 fades in from alpha 0, mode 2 fades out from alpha 255. */
void FMAP_effect_woldMSalphaStart(s16 mode)
{
    D_0058BF52 = mode;
    switch (D_0058BF52) {
    case 1:
        D_0058BF54 = 0;
        break;
    case 2:
        D_0058BF54 = 0xFF;
        break;
    }
}

/* from ovl/tmap/work/port/func_005388A8.c */
/* Fades the town-effect model 0x3017 in on certain terrain and keeps it spinning above the player. */
void func_005388A8(void)
{
    FmapTaskWork *work;
    FmapModelObj *obj;
    s32 zokusei;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    obj = (FmapModelObj *)FMAP_MdlSerch(FMAP_maddress(work->unk68)->mdlList, -1, 0x3017, -1);
    if (func_0053B610(obj) != 0) {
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
            D_0058BF58 = 25.0f;
            break;
        default:
            D_0058BF58 = 0.0f;
            break;
        }
        if (D_0058BF58 >= 25.0) {
            D_0058BF56 += 16;
            if (D_0058BF56 > 128) {
                D_0058BF56 = 128;
            }
        } else {
            D_0058BF56 -= 32;
            if (D_0058BF56 < 0) {
                D_0058BF56 = 0;
            }
        }
        if (D_0058BF56 > 0) {
            obj->cond[0] = 0;
            obj->cond[1] = 0;
            obj->pos[0] = FMAP_glb_player.pos[0];
            obj->pos[1] = FMAP_glb_player.pos[1] + 12.5;
            obj->pos[2] = FMAP_glb_player.pos[2];
            obj->rot[1] -= 0.10471975511965977;
            while (obj->rot[1] < -3.141592653589793) {
                obj->rot[1] += 6.283185307179586;
            }
            B3D_ModelSetMaterialAlpha(D_0058BF56, obj->handle, 1);
            return;
        }
    }
    obj->cond[0] = 0;
    obj->cond[1] = 0x8000;
}

/* from ovl/tmap/work/port/func_00538B20.c */
/* Clears the town-event camera shake mode and its velocity, target and offset vectors. */
void func_00538B20(void)
{
    s16 i;

    D_0058BF5C = 0;
    for (i = 0; i < 3; i++) {
        D_0062A700[i] = D_0062A710[i] = D_0062A720[i] = 0.0f;
    }
}

/* from ovl/tmap/work/port/FMAP_effect_town_ev_camera_set.c */
/* Starts a town-event camera shake: sets the shake mode and its initial vertical velocity. */
void FMAP_effect_town_ev_camera_set(s32 mode)
{
    switch (mode) {
    case 1:
        D_0058BF5C = mode;
        D_0062A700[0] = 0.0f;
        D_0062A700[1] = -0.01f;
        D_0062A700[2] = 0.0f;
        break;
    case 2:
        D_0058BF5C = 2;
        D_0062A700[0] = 0.0f;
        D_0062A700[1] = 0.002f;
        D_0062A700[2] = 0.0f;
        break;
    case 3:
        D_0058BF5C = mode;
        D_0062A700[0] = 0.0f;
        D_0062A700[1] = 0.01f;
        D_0062A700[2] = 0.0f;
        break;
    case 4:
        D_0058BF5C = 2;
        D_0062A700[0] = 0.0f;
        D_0062A700[1] = -0.002f;
        D_0062A700[2] = 0.0f;
        break;
    }
}

/* from ovl/tmap/work/port/func_00538C48.c */
/* Steps the town-event camera shake spring and adds the shake offset to the field camera position. */
void func_00538C48(void)
{
    FmapTaskWork *work;
    B3dCamera *camera;
    B3dV3d *pos;
    s16 i;

    if (D_0058BF5C == 0) {
        return;
    }
    if (D_0058BF5C < 0) {
        return;
    }
    if (D_0058BF5C >= 5) {
        return;
    }
    for (i = 0; i < 3; i++) {
        D_0062A720[i] += D_0062A700[i];
        D_0062A700[i] += (D_0062A710[i] - D_0062A720[i]) * 0.5f;
        D_0062A700[i] *= 0.75;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work->camera[0] != -1) {
        camera = B3D_GetCamera(work->camera[0]);
        pos = &camera->matrix->pos;
        pos->x += D_0062A720[0];
        pos->y += D_0062A720[1];
        pos->z += D_0062A720[2];
        B3D_MatrixUpdate(camera->matrix);
    }
}

/* from ovl/tmap/work/port/func_00538DA8.c */
/* Sets up and links the full-screen gradient quad (2D prim 0x6A6) of the town effect. */
void func_00538DA8(void)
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

/* from ovl/tmap/work/port/func_00538E90.c */
void func_00538E90(void) {
    B3D_UnLink2DDrawPrim(0x6A6);
}

/* from ovl/tmap/work/port/func_00538EB0.c */
/* Shows the town-effect gradient quad (sets the draw bit of 2D prim 0x6A6). */
void func_00538EB0(void)
{
    B3D_Get2DDrawPrim(0x6A6)->unk8 |= 1;
}

/* from ovl/tmap/work/port/func_00538ED8.c */
/* Hides the town-effect gradient quad (clears the draw bit of 2D prim 0x6A6). */
void func_00538ED8(void)
{
    B3D_Get2DDrawPrim(0x6A6)->unk8 &= ~1;
}

/* from ovl/tmap/work/port/func_00538F00.c */
/* Per-frame map effects: scrolls the texture UVs of water/sky models of the current map and pulses the brightness of some models. */
void func_00538F00(void)
{
    FmapMapData *map;
    u8 *mdl;
    B3dRwRGBA color;
    s32 level;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    switch ((s16)D_005851A4) {
    case 0x4:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3003, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0025f);
        }
        break;
    case 0x19:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3004, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.008333334f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3005, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0016666667f, 0.0f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0016666667f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3063, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3064, -1);
        if (func_0053B610(mdl) == 0) {
            while (D_0062A6FC > 140) {
                D_0062A6FC -= 140;
            }
            if (D_0062A6FC < 70) {
                level = D_0062A6FC * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            } else {
                level = (140 - D_0062A6FC) * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            }
            B3D_ModelSetMaterialColorInFrame((s32)&color, 0xF, *(s16 *)(mdl + 0x22), 4);
            D_0062A6FC++;
        }
        break;
    case 0x1A:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3006, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.008333334f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3007, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0016666667f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0f, -0.0016666667f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3069, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x306A, -1);
        if (func_0053B610(mdl) == 0) {
            while (D_0062A6FC > 140) {
                D_0062A6FC -= 140;
            }
            if (D_0062A6FC < 70) {
                level = D_0062A6FC * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            } else {
                level = (140 - D_0062A6FC) * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            }
            B3D_ModelSetMaterialColorInFrame((s32)&color, 0xF, *(s16 *)(mdl + 0x22), 4);
            D_0062A6FC++;
        }
        break;
    case 0x1B:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3008, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0011111111f, 0.0f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0011111111f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x306D, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A3, -1);
        if (func_0053B610(mdl) == 0) {
            while (D_0062A6FC > 140) {
                D_0062A6FC -= 140;
            }
            if (D_0062A6FC < 70) {
                level = D_0062A6FC * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            } else {
                level = (140 - D_0062A6FC) * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            }
            B3D_ModelSetMaterialColorInFrame((s32)&color, 0xF, *(s16 *)(mdl + 0x22), 4);
            D_0062A6FC++;
        }
        break;
    case 0x1C:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3009, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0016666667f, 0.0f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0016666667f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3070, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0001f, 0.0f);
        }
        break;
    case 0x2F:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300A, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0055555557f);
        }
        break;
    case 0x35:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3075, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.004166667f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3076, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.004166667f, 0.0f);
        }
        break;
    case 0x36:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3077, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.004166667f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3078, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.004166667f, 0.0f);
        }
        break;
    case 0x93:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300B, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0x94:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300C, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0x95:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300D, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0x96:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300E, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0xB2:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300F, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        break;
    case 0xB3:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3010, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.00033333333f);
        }
        break;
    case 0xE7:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A4, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0005f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A5, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0001724138f, 0.0f);
        }
        break;
    }
}

/* from ovl/tmap/work/port/func_00539888.c */
/* Per-frame texture scrolling and alpha pulsing of the current map's animated models (water, falls, lights). */
void func_00539888(void)
{
    FmapMapData *map;
    u8 *mdl;
    s32 alpha;
    u8 color[4]; /* filled with the pulse alpha but never used */

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    D_0058BF62++;
    if (D_0058BF62 >= 140) {
        D_0058BF62 = 0;
    }
    alpha = (u8)(D_0058BF62 < 70 ? D_0058BF62 * 127 / 70 : (140 - D_0058BF62) * 127 / 70) + 0x80;
    color[0] = color[1] = color[2] = color[3] = alpha;

    switch ((s16)D_005851A4) {
    case 0x10F:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3034, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x110:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3035, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x111:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3036, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x112:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3037, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3038, -1);
        if (!func_0053B610(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3039, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001724138f, 0.0f);
        }
        break;
    case 0x113:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303A, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303B, -1);
        if (!func_0053B610(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), 2);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303C, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001724138f, 0.0f);
        }
        break;
    case 0x114:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303D, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303E, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0025f);
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303F, -1);
        if (!func_0053B610(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3040, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 4, 0.0001724138f, 0.0f);
        }
        break;
    case 0x115:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3041, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x116:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3042, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3043, -1);
        if (!func_0053B610(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3044, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001724138f, 0.0f);
        }
        break;
    case 0x13D:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A6, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x152:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A7, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x153:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A8, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x157:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A9, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x15E:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AA, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x166:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AB, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x167:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AC, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x168:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AD, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x169:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AE, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x16A:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AF, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x1D1:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B0, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B1, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.0025f);
        }
        break;
    case 0x240:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B2, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x241:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B3, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x242:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B4, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B5, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.0025f);
        }
        break;
    case 0x243:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B6, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x246:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B7, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B8, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.0025f);
        }
        break;
    case 0x24B:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B9, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BA, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0f, 0.0025f);
        }
        break;
    case 0x24C:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BB, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x250:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BC, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BD, -1);
        if (!func_0053B610(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0f, 0.0025f);
        }
        break;
    }
}

/* from ovl/tmap/work/port/func_0053A2E0.c */
/* Scrolls the texture V of one animated model of the current map (map 0xCF/0xD0/0xD1/0xD2) by 0.02 per call. */
void func_0053A2E0(void)
{
    FmapMapData *map;
    u8 *mdl;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    switch ((s16)D_005851A4) {
    case 0xCF:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3045, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.02f);
        }
        break;
    case 0xD0:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3047, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.02f);
        }
        break;
    case 0xD1:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x304C, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.02f);
        }
        break;
    case 0xD2:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x304D, -1);
        if (func_0053B610(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.02f);
        }
        break;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053A458);

/* from ovl/tmap/work/port/func_0053A5B8.c */
/* On map 0xE3, eases the value at offset 0x60 of models 0x301B toward a target that changes every 300 frames, and turns on the eye light of model 0x401 once. */
void func_0053A5B8(void)
{
    FmapMapData *map;
    u8 *mdl;

    if ((s16)D_005851A4 != 0xE3) {
        return;
    }
    if (++D_0058BF68 >= 1800) {
        D_0058BF68 = 0;
    }
    switch (D_0058BF68) {
    case 0:
        D_0058BF6C = 0.2f;
        break;
    case 600:
        D_0058BF6C = 0.2f;
        break;
    case 300:
    case 900:
        D_0058BF6C = 0.1f;
        break;
    }
    D_0058BF70 = (D_0058BF70 * 7.0f + D_0058BF6C) * 0.125f;
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x301B, -1), !func_0053B610(mdl)) {
        *(f32 *)(mdl + 0x60) = D_0058BF70;
        mdl = (u8 *)func_0053B618(mdl);
    }
    if (D_0058BF64 == 0) {
        if (FMAP_MdlSerch(map->mdlList, -1, 0x401, -1) != NULL) {
            FMAP_setEyeLightModel(0x401, 0);
            D_0058BF64 = 1;
        }
    }
}

/* from ovl/tmap/work/port/func_0053A760.c */
/* Toggles eight blink timers (150 frames on, 450 off) and applies them as the emitter-enable flag of the particle models of maps 0xF9..0x101. */
void func_0053A760(void)
{
    FmapMapData *map;
    u8 *mdl;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    for (i = 0; i < 8; i++) {
        if (--D_0058BF78[i] > 300) {
            D_0058BF78[i] = 300;
        }
        if (D_0058BF78[i] <= 0) {
            if (D_0058BF88[i] != 0) {
                D_0058BF78[i] = 450;
                D_0058BF88[i] = 0;
            } else {
                D_0058BF78[i] = 150;
                D_0058BF88[i] = 1;
            }
        }
    }
    switch (FMAP_glb_player.unk4) {
    case 0xF9:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x301D, -1);
        if (func_0053B610(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 4, 5, 6 };
            for (i = 0; i < 2; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058BF88[i] != 0) {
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
        if (func_0053B610(mdl) == 0) {
            s16 nodes[8] = { 1, 2, 3, 5, 6, 7, 8, 9 };
            for (i = 0; i < 3; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058BF88[i] != 0) {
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
        if (func_0053B610(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 4, 5, 6 };
            for (i = 0; i < 2; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058BF88[i] != 0) {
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
        if (func_0053B610(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 3, 5, 6 };
            for (i = 0; i < 3; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058BF88[i] != 0) {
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
        if (func_0053B610(mdl) == 0) {
            s16 nodes[5] = { 1, 2, 3, 5, 6 };
            for (i = 0; i < 3; i++) {
                s32 flags = B3D_ParticleGetEmitterFlags(*(s16 *)(mdl + 0x22), nodes[i]);
                if (D_0058BF88[i] != 0) {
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

/* from ovl/tmap/work/port/FMAP_effect_task.c */
/* Per-frame map effects: runs the animated-model/particle effect routine that belongs to the current map. */
void FMAP_effect_task(void)
{
    switch ((s16)D_005851A4) {
    case 0:
        func_00538090();
        func_00538728();
        func_005388A8();
        break;
    case 0xCE ... 0xD3:
        func_0053A2E0();
        break;
    case 0x10F ... 0x116:
        func_00539888();
    case 0x160 ... 0x162:
        func_0053B1B8();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11B:
    case 0x11D ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053B3A0();
        break;
    case 0xE3:
        func_0053A5B8();
        break;
    case 0xF9 ... 0xFB:
    case 0xFD:
    case 0x100 ... 0x101:
        func_0053A760();
        break;
    default:
        func_00538F00();
        func_00539888();
        func_00538C48();
        break;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", FMAP_effect_init);

/* from ovl/tmap/work/port/FMAP_effect_close.c */
/* Shuts down the field-map effects of the current map. */
void FMAP_effect_close(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_00538E90();
        break;
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_0053B258();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053B490();
        break;
    }
}

/* from ovl/tmap/work/port/FMAP_effect_DispOff.c */
/* Hides the field-map effects of the current map. */
void FMAP_effect_DispOff(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_00538ED8();
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_0053B318();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053B550();
        break;
    }
}

/* from ovl/tmap/work/port/FMAP_effect_DispOn.c */
/* Shuts down the field-map effects of the current map. */
void FMAP_effect_DispOn(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_00538EB0();
        break;
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_0053B360();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053B590();
        break;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053B1B8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053B258);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053B318);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053B360);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053B3A0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053B490);

/* from ovl/tmap/work/port/func_0053B550.c */
void func_0053B550(void)
{
    s16 handle = *(s16 *)(FMAP_glb_task_info->state + 0xF2);
    if (handle != -1) MEFFECT_EffectGetWork(handle)->unk1 = 0xff;
}

/* from ovl/tmap/work/port/func_0053B590.c */
/* Clears the flag byte of the field-map task's attached effect, if it has one. */
void func_0053B590(void)
{
    s16 handle = ((FmapTaskEffWork *)FMAP_glb_task_info->state)->effect;

    if (handle != -1) {
        MEFFECT_EffectGetWork(handle)->unk1 = 0;
    }
}

/* from ovl/tmap/work/port/func_0053B5D0.c */
/* Resolves a list handle: a small number is a map number (looked up), anything else is already a pointer. */
void *func_0053B5D0(s32 handle)
{
    if ((u32)(handle - 1) < 0xFFFFF) {
        return FMAP_maddress(handle);
    }
    return (void *)handle;
}

/* from ovl/tmap/work/port/func_0053B610.c */
/* Returns 1 if a list handle is the end of the list (0). */
s32 func_0053B610(s32 handle)
{
    return handle == 0;
}

/* from ovl/tmap/work/port/func_0053B618.c */
/* Returns the handle of the next element after `handle`. */
s32 func_0053B618(s32 handle)
{
    return ((FmapListNode *)func_0053B5D0(handle))->next;
}

/* from ovl/tmap/work/port/func_0053B638.c */
/* Inserts element `handle` at the head of the doubly linked list `*list`. */
void func_0053B638(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_0053B5D0(handle);
    if (*list != 0) {
        ((FmapListNode *)func_0053B5D0(*list))->prev = handle;
    }
    node->prev = 0;
    node->next = *list;
    *list = handle;
}

/* from ovl/tmap/work/port/func_0053B6A0.c */
/* Unlinks element `handle` from the doubly linked list `*list`. */
void func_0053B6A0(s32 *list, s32 handle)
{
    FmapListNode *node;

    node = func_0053B5D0(handle);
    if (node->prev != 0) {
        ((FmapListNode *)func_0053B5D0(node->prev))->next = node->next;
    } else {
        *list = node->next;
    }
    if (node->next != 0) {
        ((FmapListNode *)func_0053B5D0(node->next))->prev = node->prev;
    }
}

/* from ovl/tmap/work/port/GLB_SetCharaUnitStatus.c */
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

/* from ovl/tmap/work/port/GLB_SetCharaUnitSobiIchi.c */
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

/* from ovl/tmap/work/port/GLB_SetCharaUnitExSobi.c */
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

/* from ovl/tmap/work/port/GLB_CheckItemAdd.c */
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

/* from ovl/tmap/work/port/MapNaibu_AcidJikko.c */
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

/* from ovl/tmap/work/port/CharaHaichiCheck.c */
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

/* from ovl/tmap/work/port/CMMF_CMapMainBoot.c */
/* Registers the sub-screen main task with a cleared work area and remembers the boot mode. */
void CMMF_CMapMainBoot(s32 mode)
{
    Task *task;

    task = SYS_RgstTask(func_0053C7E8, 0x94, 0x64);
    memset(task->state, 0, 0x94);
    CMMV_taskcmain = task;
    D_0058BFB0 = mode;
}

/* from ovl/tmap/work/port/CMMF_CMapMainSetVisitFlag.c */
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

/* from ovl/tmap/work/port/CMMF_Rand.c */
/* Returns a random number in the inclusive range [lo, hi]. */
s32 CMMF_Rand(s32 lo, s32 hi)
{
    return (RND_Godo0() >> 1) % (u32)(hi - lo + 1) + lo;
}

/* from ovl/tmap/work/port/func_0053C7E8.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_0053C7E8(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_0058D488[work->unk0](work) != 1);
}

/* from ovl/tmap/work/port/func_0053C848.c */
/* Loading task of the field map: loads the DLL, map files, sub game data and messages, then sets up the map. */
s32 func_0053C848(CmmvMainWork *work)
{
    FmapChengInfo *cheng;

    switch (work->step) {
    case 0:
        SYS_RgstDLL(D_0058D480, 1, 0);
        work->bgFileId = -1;
        work->sceneFileId = -1;
        work->bgReadId = -1;
        work->sceneReadId = -1;
        work->loadFlags = 0;
        work->step = 1;
        break;
    case 1:
        if (!SYS_IsReadyDLL(D_0058D480, 1)) {
            break;
        }
        work->step = 2;
    case 2:
        func_0053D8D8(work);
        work->step = 3;
        break;
    case 3:
        if (!func_0053D980(work)) {
            break;
        }
        work->step = 4;
    case 4:
        if (func_0053CA88(work, D_0058BFB0)) {
            work->step = 5;
        }
        break;
    case 5:
        if (!func_0053CB60(work)) {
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
        work->msgNo = func_0053CF00(D_0058BFB0);
        if (!EVMF_InitMsg(work->msgNo)) {
            break;
        }
        work->step = 9;
    case 9:
        work->unk7C = func_0053D0F0(D_0058BFB0, -1);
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
        func_0053D280(D_0058BFB0);
        MEFFECT_Init();
        EvtSet_EvtFunc(EVENT_funcM);
        LFaceAnimInit();
        MNMF_MapMenuMsgInit();
        func_00541128();
        func_00540DE0(cheng, D_0058BFB0);
        FMAP_ChengSet(cheng);
        EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
        work->flags |= 0x80000000;
        work->flags |= 0x06000000;
        CMMV_hbgm_map = func_0053CCC0(D_0058BFB0, 0);
        work->unk0 = 7;
        work->step = 0;
        return 0;
    }
    return 1;
}

/* from ovl/tmap/work/port/func_0053CA88.c */
/* Starts reading the current field map's background and scene files; returns 0 when a read cannot be registered. */
s32 func_0053CA88(CmmvMainWork *work, s32 kind)
{
    BmapMapFileInfo *info;

    info = func_0053CC08(kind);
    if (info->bgFileId < 0) {
        work->bgReadId = -1;
        return 1;
    }
    if (work->bgReadId < 0) {
        work->bgReadId = _DISC_RegistReadFile(info->bgFileId, 4, (u32)D_0062A740);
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
        work->sceneReadId = _DISC_RegistReadFile(info->sceneFileId, 4, (u32)D_00634740);
        if (work->sceneReadId < 0) {
            return 0;
        }
        work->sceneFileId = info->sceneFileId;
    }
    return 1;
}

/* from ovl/tmap/work/port/func_0053CB60.c */
/* Waits for the field map's background and scene reads; returns 1 when both are done (and sets the scene). */
s32 func_0053CB60(CmmvMainWork *work)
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
        EvtScene_SetSceneAdr(D_00634740);
    }
    return 1;
}

/* from ovl/tmap/work/port/func_0053CC08.c */
/* Returns the file info entry of the current field map from the table of the given kind. */
BmapMapFileInfo *func_0053CC08(s32 kind)
{
    BmapMapFileInfo *table;
    s16 fmapNo;
    s16 mapNo;

    if (kind == 0) {
        table = D_0058BFE8;
        mapNo = *(s16 *)0x01FFF57A;
    } else if (kind == 1) {
        table = D_0058C008;
        mapNo = *(s16 *)0x01FFF57A;
    } else {
        table = D_0058C238;
        mapNo = *(s16 *)0x01FFF57A;
    }
    FMAP_getMapAreaNo(mapNo, &fmapNo, NULL, NULL);
    return &table[fmapNo - 1];
}

/* from ovl/tmap/work/port/func_0053CC88.c */
/* Returns the zero-based field map number of the current map. */
s32 func_0053CC88(void)
{
    s16 fmapNo;

    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, NULL, NULL);
    return fmapNo - 1;
}

/* from ovl/tmap/work/port/func_0053CCC0.c */
/* Picks the BGM of the current field map: the map's default, overridden by the first matching conditional entry. */
s32 func_0053CCC0(s32 kind, s32 checkFlag)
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
    bgm = func_0053CC08(kind)->unk6;
    hensu = EvtGetHensu(6);
    fmapNo = func_0053CC88();
    i = 0;
    while ((area = D_0058CB88[i]) >= 0) {
        track = D_0058CB88[++i];
        if (area == fmapNo && track == bgm) {
            i++;
            switch (D_0058CB88[i++]) {
            case 0:
                if (hensu >= D_0058CB88[i + 1]) {
                    result = D_0058CB88[i];
                }
                break;
            case 1:
                if (mapNo >= D_0058CB88[i + 1] && mapNo <= D_0058CB88[i + 2]) {
                    result = D_0058CB88[i];
                }
                break;
            case 2:
                value = D_0058CB88[i++];
                while (D_0058CB88[i] >= 0) {
                    if (mapNo == D_0058CB88[i]) {
                        result = value;
                        break;
                    }
                    i++;
                }
                break;
            case 3:
                if (checkFlag != 0 && (*(u8 *)0x01FDDB8F & 0x80)) {
                    result = D_0058CB88[i];
                }
                break;
            }
        }
        while (D_0058CB88[i] >= 0) {
            i++;
        }
        i++;
    }
    if (result >= 0) {
        bgm = result;
    }
    if (kind == 2) {
        flagId = -1;
        switch (func_0053CC88()) {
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

/* from ovl/tmap/work/port/func_0053CF00.c */
/* Looks up the replacement for the current map's scene id in the condition table (by event variable 6 or map number). */
s32 func_0053CF00(s32 kind)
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
    sceneId = func_0053CC08(kind)->unkC;
    progress = EvtGetHensu(6);
    /* entries: scene id, condition type, parameters..., negative terminator; a 0 scene id ends the table */
    for (i = 0; (value = D_0058CC40[i]) != 0; i++) {
        if (value == sceneId) {
            i++;
            type = D_0058CC40[i];
            i++;
            switch (type) {
            case 0:
                if (D_0058CC40[i + 1] <= progress) {
                    result = D_0058CC40[i];
                }
                break;
            case 1:
                if (D_0058CC40[i + 1] <= mapNo && mapNo <= D_0058CC40[i + 2]) {
                    result = D_0058CC40[i];
                }
                break;
            case 4:
                if (D_0058CC40[i + 1] <= mapNo && mapNo <= D_0058CC40[i + 2]) {
                    value = D_0058CC40[i];
                    i += 3;
                    while (D_0058CC40[i] >= 0) {
                        if (D_0058CC40[i] <= progress) {
                            result = value;
                        }
                        i++;
                        value++;
                    }
                }
                break;
            }
        }
        while (D_0058CC40[i] >= 0) {
            i++;
        }
    }
    if (result < 0) {
        return sceneId;
    }
    return result;
}

/* from ovl/tmap/work/port/func_0053D0F0.c */
/* Picks the variant of the current map's id from progress (or event variable 0x1C) and stores the variant index in array 0x5F when it changed. */
s32 func_0053D0F0(s32 map, s32 prevId)
{
    s32 id;
    s32 baseId;
    s32 progress;
    s32 fmapNo;
    s32 value;
    s32 n;

    id = baseId = func_0053CC08(D_0058BFB0)->unkE;
    if (id < 0) {
        return -1;
    }
    if (id == 0x643B && (u32)(*(u16 *)0x01FFF57A - 0x4D) < 14) {
        id = baseId = 0x6441;
    }
    progress = EvtGetHensu(6);
    fmapNo = func_0053CC88();
    if (baseId == 0x6477) {
        value = EvtGetHensu(0x1C);
        for (n = 0; n < 6; n++) {
            if (value == D_0058CCD8[fmapNo][n]) {
                id = baseId + n;
                break;
            }
        }
    } else {
        for (n = 0; n < 6; n++) {
            if (D_0058CCD8[fmapNo][n] >= 0 && D_0058CCD8[fmapNo][n] < progress) {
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

/* from ovl/tmap/work/port/func_0053D280.c */
/* Sets the sound effect (reverb) depth of the current area; returns 1 when one was set from the table. */
s32 func_0053D280(s32 kind)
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
        if (areaNo < D_0058CF80[fmapNo].count) {
            SND_SetEffect(D_0058CF80[fmapNo].depth[areaNo]);
            return 1;
        }
    } else {
        SND_SetEffect(0);
    }
    return 0;
}

/* from ovl/tmap/work/port/func_0053D338.c */
/* Closing sequence of the common map main task: stops sounds and effects, runs the exit wipe, closes the field map and deletes the task. */
s32 func_0053D338(CmmvMainWork *work)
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
        func_00541070(work);
        if (wipe && SWEF_SwEffectState() == 5) {
            SWEF_BlurRemove();
        }
        ESEF_ScreenEffectStop(-1);
        func_69C720();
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
            func_005412E0();
            work->unk60 = *(u8 *)0x01FEFF52;
            work->unk62 = 1;
            work->unk64 |= 0xFFC0;
            func_005411C8(&work->unk60);
        } else {
            if (SWEF_FadeSync() != 0) {
                break;
            }
            SWEF_BlurRemove();
            func_00541250();
        }
        ESEF_LFilterRemove();
        ESEF_ScreenEffectStop(0x1B);
        func_0053D750(work);
        work->step = 3;
        break;
    case 3:
        if (FMAP_TaskClose() != 0) {
            break;
        }
        work->step = 4;
    case 4:
        if (wipe) {
            if (func_00541240() == 1) {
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
        func_0053D718(work);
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
            if (D_0058BFB0 == 0 && EvtGetHensu(0x22) == 1) {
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
        SYS_DelDLL(D_0058D480, 1);
        SYS_DelTask(CMMV_taskcmain);
        CMMV_taskcmain = NULL;
        break;
    }
    return 1;
}

/* from ovl/tmap/work/port/func_0053D718.c */
/* Final cleanup of the map main task: frees the encounter radar data, map effects, screen fade and the effect sub-system. */
void func_0053D718(CmmvMainWork *work)
{
    func_0053D9B8(work);
    MEFFECT_Term();
    SWEF_FadeCancel();
    func_00541188();
}

/* from ovl/tmap/work/port/func_0053D750.c */
/* Closes the event message, map menu message, pachi effect and face animation once. */
void func_0053D750(CmmvMainWork *work)
{
    if (!(work->flags & 0x08000000)) {
        work->flags |= 0x08000000;
        EVMF_ExitMsg();
        MNMF_MapMenuMsgExit();
        EVPF_PachiStop();
        HFaceAnimDelTask();
    }
}

/* from ovl/tmap/work/port/CMMF_GetSwEffectInfo.c */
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
    return D_0058D058[index];
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053D8D8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053D980);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053D9B8);

/* from ovl/tmap/work/port/func_0053D9F0.c */
/* Main loop step of the map: shows the entry message, wakes the field map up and then polls events every frame. */
s32 func_0053D9F0(CmmvMainWork *work)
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
            msgNo = func_0053D0F0(D_0058BFB0, work->unk7C);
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
                func_00540FB0(work);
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
        if (D_0058BFB0 != 1 && !(work->unk64 & 1)) {
            work->unk60 = FMAP_GetPlayerTikei();
            work->unk62 = 0;
            work->unk64 |= 0xDF80;
            func_005411C8(&work->unk60);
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
        if (func_0053DD18(work) == 1) {
            FMAP_TaskSuspend();
            SWEF_BlurStop(2);
            return 0;
        }
        if (func_0053DED0(work) == 1) {
            FMAP_TaskSuspend();
            return 1;
        }
        func_0053DC80(work);
        break;
    }
    return 1;
}

/* from ovl/tmap/work/port/func_0053DC80.c */
/* Accumulates walked distance and triggers the acid floor damage effect when it passes the step length. */
void func_0053DC80(CmmvMainWork *work)
{
    if (D_0058BFB0 == 1) {
        return;
    }
    work->unk8C += FMAP_getSpeed();
    if (work->unk8C >= D_0058D478[0]) {
        work->unk8C = 0;
        if (MapNaibu_AcidJikko()) {
            SWEF_BlurStart(0xE);
            SNDDRV_StartSound(0x12C);
            SNDDRV_SetVolume(0x12C, 0x23);
        }
    }
}

/* from ovl/tmap/work/port/func_0053DD18.c */
/* Checks for a pending map event, an encounter or a menu request; returns 1 when the main loop must switch state. */
s32 func_0053DD18(CmmvMainWork *work)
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
            func_00540EB8(&work->ivent);
            map = work->ivent.kind;
            if (map == D_0058BFB0) {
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
        func_00540F18(&work->encount);
        if (encount == 1) {
            func_005412E0();
            flags = work->unk64 | 0xDF80;
            __asm__ ("" : "+r"(flags));
            id = *(u8 *)0x01FEFF52;
            work->unk62 = 0;
            work->unk60 = id;
            work->unk64 = flags;
            func_005411C8(&work->unk60);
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

/* from ovl/tmap/work/port/func_0053DED0.c */
/* Marks the map visited once, then opens the menu or the map screen on a button press; returns 1 when switching state. */
s32 func_0053DED0(CmmvMainWork *work)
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
        if ((D_003C98C0 & 0x100) && (D_0058BFB0 == 0 || D_0058BFB0 == 2)) {
            SNDDRV_StartSound(0x132);
            work->step = 0;
            work->unk0 = 6;
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053DFA8);

/* from ovl/tmap/work/port/func_0053E1D0.c */
/* Opens the in-map menu: turns the partner NPC towards the player, boots the menu with the right BGM and restores the NPC when it closes. */
s32 func_0053E1D0(CmmvMainWork *work)
{
    void *npc;
    s32 bgm;
    register s16 next __asm__("$3");

    switch (work->step) {
    case 0:
        SWEF_BlurStop(1);
        func_00541070(work);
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
        MNMF_MapMenuMainBoot(D_0058BFB0, work->unk4, work->unk8, work->unk6);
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
            func_0053E470(work);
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

/* from ovl/tmap/work/port/func_0053E470.c */
/* Moves to the map stored in event variable 0x12 (an inn stay or save point return) and picks the next main state. */
void func_0053E470(CmmvMainWork *work)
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
    func_00540EB8(&work->ivent);
    EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
    FMAP_TaskDispOff();
    if (work->ivent.kind == D_0058BFB0) {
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

/* from ovl/tmap/work/port/func_0053E570.c */
/* Inn stay sequence: fades out, restores the party, then offers to save and returns to the map. */
s32 func_0053E570(CmmvMainWork *work)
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
        func_00541070(work);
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
            func_0053E470(work);
            break;
        }
        SL_StartSaveKakunin();
        SL_SaveKakuninPadOn();
        SWEF_FadeIn(0xFF, 1, 0);
        work->step++;
        break;
    case 3:
        D_0062A738 = SL_GetSaveKakuninStat();
        if (D_0062A738 == 0) {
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
        if (D_0062A738 != 2) {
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053E830);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053EA80);

/* from ovl/tmap/work/port/func_0053F720.c */
/* Event handler: marks the work when the target is a kind-2 id, then stores the id in event variables 0/1. */
s16 func_0053F720(CmmvMainWork *work, s16 id)
{
    if (FMAP_ChkID(id) == 2) {
        work->flags |= 0x100000;
    }
    EvtSetHensu(0, id);
    EvtSetHensu(1, 1);
    return 2;
}

/* from ovl/tmap/work/port/func_0053F790.c */
/* Event handler: stores the id in event variable 0 and clears variable 1; a kind-2 target also marks the work. */
s16 func_0053F790(CmmvMainWork *work, s16 id)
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

/* from ovl/tmap/work/port/func_0053F840.c */
/* Event handler: stores the id in event variable 0 and sets variable 1. */
s16 func_0053F840(s16 id)
{
    EvtSetHensu(0, id);
    EvtSetHensu(1, 1);
    return 2;
}

/* from ovl/tmap/work/port/func_0053F878.c */
/* Marks the event info as active. */
void func_0053F878(FmapIventInfo *info)
{
    info->active = 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053F888);

/* from ovl/tmap/work/port/func_0053FA08.c */
/* Returns the event NPC entry with this id on the current map, or 0. */
s32 func_0053FA08(s16 id)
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

/* from ovl/tmap/work/port/CMMF_DoEvent_CheckItemBox.c */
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

/* from ovl/tmap/work/port/func_0053FAE8.c */
/* Returns 1 if the item box with this id is still closed (its flag in event array 0x60-0x62 is clear). */
s32 func_0053FAE8(s16 id)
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

/* from ovl/tmap/work/port/func_0053FB68.c */
/* Looks up id in the table D_00596210 (ended by a negative id) and returns its three values; 0 when not found. */
s32 func_0053FB68(s16 id, u16 *out6, u16 *out2, u16 *out4)
{
    s32 i;
    s16 cur;

    if (id == 0x4E8 || id == 0x4EC) {
        return 0;
    }
    for (i = 0; (cur = D_0058D408[i].id) >= 0; i++) {
        if (cur == id) {
            *out2 = D_0058D408[i].unk2;
            *out4 = D_0058D408[i].unk4;
            *out6 = D_0058D408[i].unk6;
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0053FBF8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00540050);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00540108);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00540298);

/* from ovl/tmap/work/port/func_00540778.c */
/* Gives the contents of an item box (item, MS or money); returns the message for a failure, or -1. */
s32 func_00540778(s32 kind, s32 *itemNo, s32 *count)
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
                func_691CA8(-1, 9, *itemNo);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00540900);

/* from ovl/tmap/work/port/func_00540C28.c */
/* Main state 11: waits for screen effect 11 to end, hides the field map and goes back to main state 1. */
s32 func_00540C28(CmmvMainWork *work)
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

/* from ovl/tmap/work/port/func_00540C88.c */
/* Main state 12: switches to main state 7 (step 2) and reports that the frame continues. */
s32 func_00540C88(CmmvMainWork *work)
{
    if (work->step == 0) {
        work->unk0 = 7;
        work->step = 2;
        return 0;
    }
    return 1;
}

/* from ovl/tmap/work/port/func_00540CB0.c */
/* Main state 13: runs the system menu; when it asks for a map change, sets up the move to the chosen map. */
s32 func_00540CB0(CmmvMainWork *work)
{
    s32 result;
    s32 stock;

    switch (work->step) {
    case 0:
        if (work->flags & 0x1000) {
            work->step++;
            work->flags &= ~0x1800;
        } else {
            func_00541070(work);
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
            D_0058BFB4 = (u16)CMMV_RETURN_SAVE->mapNo;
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

/* from ovl/tmap/work/port/func_00540DE0.c */
/* Fills a map change request for the given kind from the saved return map and position. */
void func_00540DE0(FmapChengInfo *info, s32 kind)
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

/* from ovl/tmap/work/port/func_00540E48.c */
/* Saves the player's current field map and position as the map to return to (previous map kept in D_00594DBC). */
void func_00540E48(void)
{
    FmapChengInfo info;

    FMAP_ChengGet(&info);
    D_0058BFB4 = (u16)CMMV_RETURN_SAVE->mapNo;
    CMMV_RETURN_SAVE->mapNo = info.unk2;
    CMMV_RETURN_SAVE->unk2870 = -1;
    CMMV_RETURN_SAVE->pos[0] = info.pos[0];
    CMMV_RETURN_SAVE->pos[1] = info.pos[1];
    CMMV_RETURN_SAVE->pos[2] = info.pos[2];
    CMMV_RETURN_SAVE->rot[0] = info.rot[0];
    CMMV_RETURN_SAVE->rot[1] = info.rot[1];
    CMMV_RETURN_SAVE->rot[2] = info.rot[2];
}

/* from ovl/tmap/work/port/func_00540EB8.c */
/* Sets the map to return to (map number, entry point and position) from a map event (previous map kept in D_00594DBC). */
void func_00540EB8(FmapIventInfo *info)
{
    D_0058BFB4 = (u16)CMMV_RETURN_SAVE->mapNo;
    CMMV_RETURN_SAVE->mapNo = info->mapNo;
    CMMV_RETURN_SAVE->unk2874 = CMMV_RETURN_SAVE->unk2870 = info->unk8;
    CMMV_RETURN_SAVE->pos[0] = info->pos[0];
    CMMV_RETURN_SAVE->pos[1] = info->pos[1];
    CMMV_RETURN_SAVE->pos[2] = info->pos[2];
    CMMV_RETURN_SAVE->rot[0] = info->rot[0];
    CMMV_RETURN_SAVE->rot[1] = info->rot[1];
    CMMV_RETURN_SAVE->rot[2] = info->rot[2];
}

/* from ovl/tmap/work/port/func_00540F18.c */
/* Stores an encounter team in the game data, saves the return map and sets event variable 0x13 to the map number. */
void func_00540F18(FmapEncountTeam *team)
{
    s32 i;

    GLB_DATA->unk12F52 = team->unk0;
    GLB_DATA->unk12F53 = 0xFF;
    GLB_DATA->unk12F5E = 0;
    for (i = 0; i < 5; i++) {
        GLB_DATA->unk12F54[i] = team->unk2[i];
    }
    func_00540E48();
    EvtSetHensu(0x13, GLB_DATA->unk2257A);
}

/* from ovl/tmap/work/port/func_00540F90.c */
/* Removes the fade task and its resources. */
void func_00540F90(void)
{
    func_00540E48();
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00540FB0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00541070);

/* from ovl/tmap/work/port/func_00541128.c */
/* Starts the map's preloading and loader tasks (battle loaders only when not in a town). */
void func_00541128(void)
{
    FMAP_sakiyomi_open();
    SLC_InitLoadBg();
    SLC_InitLoadCamera();
    SMENU_LoadInit();
    LDMS_TaskStart(0xFF);
    if (D_0058BFB0 != 1) {
        LDBA_TaskStart(0xFF);
        LDBE_TaskStart(0xFF);
    }
}

/* from ovl/tmap/work/port/func_00541188.c */
/* Closes the loader tasks started by func_005555B8. */
void func_00541188(void)
{
    LDMS_TaskClose();
    if (D_0058BFB0 != 1) {
        LDBA_TaskClose();
        LDBE_TaskClose();
    }
}

/* from ovl/tmap/work/port/func_005411C8.c */
/* Starts the effect task for a request (if not already running) and hands it the request. */
void func_005411C8(s16 *arg)
{
    CmmvEffectReq *req = (CmmvEffectReq *)arg;
    Task *task;

    req->unk8 = 0;
    if (D_0058BFAC == NULL) {
        task = SYS_RgstTask(func_00541300, 0x10, 0x64);
        memset(task->state, 0, 0x10);
        D_0058BFAC = task;
        *(CmmvEffectReq **)task->state = req;
    }
}

/* from ovl/tmap/work/port/func_00541240.c */
/* Returns 1 while the sub-screen main task exists. */
s32 func_00541240(void)
{
    return D_0058BFAC != NULL;
}

/* from ovl/tmap/work/port/func_00541250.c */
/* Aborts the load task: marks the request done, cancels every load step and deletes the task. */
void func_00541250(void)
{
    CmmvLoadWork *work;
    CmmvLoadStep *step;

    if (D_0058BFAC != NULL) {
        work = (CmmvLoadWork *)D_0058BFAC->state;
        work->unk8 = 0;
        work->req->unk4 |= 6;
        for (step = D_0058D4C0; step->start != NULL; step++) {
            step->cancel((CmmvLoadWork *)D_0058BFAC->state);
        }
        SYS_DelTask(D_0058BFAC);
        D_0058BFAC = NULL;
    }
}

/* from ovl/tmap/work/port/func_005412E0.c */
/* Removes the fade task and its resources. */
void func_005412E0(void)
{
    func_00541250();
}

/* from ovl/tmap/work/port/func_00541300.c */
/* Load task: runs the load step table (start, poll, finish per step) and deletes itself after the last step. */
void func_00541300(Task *task)
{
    CmmvLoadWork *work = (CmmvLoadWork *)D_0058BFAC->state;
    s32 ret;
    s32 again;

    switch (work->phase) {
    case 0:
    start:
        if (work->req->unk8 != 0) {
            return;
        }
        ret = D_0058D4C0[work->step].start(work);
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
        if (D_0058D4C0[work->step].poll(work) == 0) {
            return;
        }
        work->phase = 2;
    case 2:
        again = D_0058D4C0[work->step].finish(work) == 0;
        break;
    default:
        return;
    }
    work->phase = 0;
    work->step++;
    if (D_0058D4C0[work->step].start == NULL) {
        SYS_DelTask(D_0058BFAC);
        D_0058BFAC = NULL;
        return;
    }
    if (again) {
        goto start;
    }
}

/* from ovl/tmap/work/port/func_00541458.c */
/* Load step "background": starts loading the requested BG once the request allows it. */
s32 func_00541458(CmmvLoadWork *work)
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

/* from ovl/tmap/work/port/func_005414C8.c */
/* Load step "background": returns 1 once the BG load has finished. */
s32 func_005414C8(CmmvLoadWork *work)
{
    return SLC_LoadIsEndBg() == 1;
}

/* from ovl/tmap/work/port/func_005414F0.c */
/* Load step "background": flags the request as having its built BG ready. */
s32 func_005414F0(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x80000000;
    }
    return 0;
}

/* from ovl/tmap/work/port/func_00541520.c */
/* Load step "background": cancels the BG load. */
s32 func_00541520(CmmvLoadWork *work)
{
    SLC_CancelLoadBg();
    return 1;
}

/* from ovl/tmap/work/port/func_00541540.c */
/* Load step "camera": starts loading the camera data once the request allows it. */
s32 func_00541540(CmmvLoadWork *work)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005415A8);

/* from ovl/tmap/work/port/func_005415D0.c */
/* Load step "camera": flags the request as having its camera data ready. */
s32 func_005415D0(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x40000000;
    }
    return 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005415F8);

/* from ovl/tmap/work/port/func_00541618.c */
/* Load step "MS models": starts loading the model of the current unit slot, skipping slots not requested. */
s32 func_00541618(CmmvLoadWork *work)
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

/* from ovl/tmap/work/port/func_005416D0.c */
/* Load step "MS models": returns 1 once the current slot's model is loaded (state 2 or 3). */
s32 func_005416D0(CmmvLoadWork *work)
{
    return (u8)(LDMS_GetMSStat(work->unk8 + 1) - 2) < 2;
}

/* from ovl/tmap/work/port/func_00541700.c */
/* Load step "MS models": marks the slot's alternate model as loaded and moves on to the next slot. */
s32 func_00541700(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x20000000 >> work->unk8;
    }
    work->unk8++;
    return 0;
}

/* from ovl/tmap/work/port/func_00541748.c */
/* Load step "MS models": cancels the current slot's model load if it was requested, then moves on. */
s32 func_00541748(CmmvLoadWork *work)
{
    if (work->req->unk4 & (8 >> work->unk8)) {
        LDMS_LoadCancel(work->unk8 + 1);
    }
    work->unk8++;
    return 1;
}

/* from ovl/tmap/work/port/func_005417A8.c */
/* Load step "battle animation": starts the battle animation load if requested and not already built. */
s32 func_005417A8(CmmvLoadWork *work)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00541810);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00541838);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00541860);

/* from ovl/tmap/work/port/func_00541880.c */
/* Load step "battle effects": starts the battle effect load if requested and not already built. */
s32 func_00541880(CmmvLoadWork *work)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005418E8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00541910);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00541938);

/* from ovl/tmap/work/port/func_00541958.c */
/* Load step "status menu": starts the status menu data load if requested and not already built. */
s32 func_00541958(CmmvLoadWork *work)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005419C0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005419E8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00541A10);

/* from ovl/tmap/work/port/func_00541A30.c */
/* Load step "file 4": registers the read of file 4 if requested and not yet in the FIFO; -1 on failure. */
s32 func_00541A30(CmmvLoadWork *work)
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

/* from ovl/tmap/work/port/func_00541AB0.c */
/* Load step "file 4" wait: once the read is done, clears the reading flag and expands file 4; 1 when finished. */
s32 func_00541AB0(CmmvLoadWork *work)
{
    if (DISC_ReadEndChk(work->unkA) != 1) {
        return 0;
    }
    work->unkC = 0;
    DISC_RegistTenkai(4, 1, 0);
    return 1;
}

/* from ovl/tmap/work/port/func_00541B00.c */
/* Load step "file 4" update: nothing to do. */
s32 func_00541B00(CmmvLoadWork *work)
{
    return 0;
}

/* from ovl/tmap/work/port/func_00541B08.c */
/* Load step "file 4" cleanup: cancels the read if it is still running. */
s32 func_00541B08(CmmvLoadWork *work)
{
    if (work->unkC != 0) {
        DISC_ReadCancel(work->unkA);
    }
    return 1;
}

/* from ovl/tmap/work/port/CPT_RgstTask.c */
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

    D_00635740 = SYS_RgstTask(func_005431E0, sizeof(CptWork), 0);
    work = (CptWork *)D_00635740->state;
    D_0058DDE0 = 0;
    for (i = 0; i < 5; i++) {
        work->slot[i].state = 0xFF;
        D_00635778[i].model = -1;
        B3D_MakeSceneSpace(&D_0058DDE8, &D_0058DDF8, i + 8);
        for (j = 0; j < 2; j++) {
            lightNo = i * 2 + 6 + j;
            B3D_MakeLight(kinds[j], lightNo);
            light = B3D_GetLight(lightNo);
            light->unk8 = i + 8;
            light->unk18 = D_0058DB00[j][0];
            light->unk19 = D_0058DB00[j][1];
            light->unk1A = D_0058DB00[j][2];
            light->unk1B = D_0058DB00[j][3];
            *(s32 *)light->pad10 = 0;
            light->unkC = 0.0f;
            light->unkA = 3;
            if (kinds[j] != 0) {
                B3D_QuatConvertToMatrix((B3dMatrix *)light->unk14, D_0058DAF0[0], D_0058DAF0[1], D_0058DAF0[2], D_0058DAF0[3]);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        work->cameraOwner[i] = 0xFF;
        B3D_CreateCamera(D_0058D9B0[i]);
        cam = B3D_GetCamera(D_0058D9B0[i]);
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
        if (D_0058D9D0[i] != -1) {
            B3D_CreateCamera(D_0058D9D0[i]);
            cam = B3D_GetCamera(D_0058D9D0[i]);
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
        D_00635748[i].unk0 = -1;
        D_00635748[i].unk4 = 0;
    }
}

/* from ovl/tmap/work/port/CPT_SetModel.c */
/* Puts the cockpit model pair (`model`, `subModel`) into slot `no`: shows both in the slot's scene at the origin and starts the cockpit effect of cockpit models 0x453..0x484. */
void CPT_SetModel(s32 no, s32 model, s32 subModel)
{
    CptWork *work;
    FmapModelObj *obj;

    work = (CptWork *)D_00635740->state;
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
            D_00635778[no].model = obj->handle;
            CPT_EffectInit(obj->handle, FMAP_getCokpitID(subModel), &D_00635778[no]);
        }
    }
}

/* from ovl/tmap/work/port/CPT_RemoveModel.c */
/* Frees cockpit slot `no`: releases its cameras and hides its two models. */
void CPT_RemoveModel(s32 no)
{
    CptWork *work;
    s32 i;

    work = (CptWork *)D_00635740->state;
    work->slot[no].state = 0xFF;
    D_00635778[no].model = -1;
    for (i = 0; i < 8; i++) {
        if (no == work->cameraOwner[i]) {
            work->cameraOwner[i] = 0xFF;
        }
    }
    FMAP_setSceneModel(work->slot[no].model, -1);
    FMAP_setSceneModel(work->slot[no].subModel, -1);
}

/* from ovl/tmap/work/port/CPT_SetCameraParam.c */
/* Stores the camera parameters of cockpit slot `no` and applies them to every camera the slot owns, widening the view window for camera kinds 1..12 and 13..21. */
void CPT_SetCameraParam(s32 no, s32 param0, s32 param1)
{
    CptWork *work;
    B3dCameraParam *cam;
    s32 i;

    f32 width = 76608.0f;
    f32 height = 74240.0f;
    f32 inverseWidth = (1.0f / 512.0f);

    work = (CptWork *)D_00635740->state;
    work->slot[no].camParam0 = param0;
    work->slot[no].camParam1 = param1;
    for (i = 0; i < 8; i++) {
        if (no != work->cameraOwner[i]) {
            continue;
        }
        func_00544920(D_0058D9B0[i], work->slot[no].model, param0, param1);
        if (work->slot[no].cameraKind >= 1 && work->slot[no].cameraKind <= 12) {
            cam = B3D_GetCamera(D_0058D9B0[i]);
            cam->viewWindow.x = cam->viewWindow.x * D_0058DA10[work->slot[no].cameraKind] * inverseWidth;
        }
        if (work->slot[no].cameraKind >= 13 && work->slot[no].cameraKind <= 21) {
            cam = B3D_GetCamera(D_0058D9B0[i]);
            cam->viewWindow.x = cam->viewWindow.x * width / height;
        }
    }
}

/* from ovl/tmap/work/port/CPT_OpenCockpitGamen.c */
/* Opens the cockpit screen: layouts 0..2 show one or two units, the others three. */
void CPT_OpenCockpitGamen(s32 id0, s32 id1, s32 id2, s32 layout)
{
    if (layout < 3) {
        CPT_OpenCockpitGamen1(id0, id1, layout);
    } else {
        CPT_OpenCockpitGamen2(id0, id1, id2, layout);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", CPT_OpenCockpitGamen1);

/* from ovl/tmap/work/port/CPT_OpenCockpitGamen2.c */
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
    screen = (CptScreen *)D_00635740->state;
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
        B3D_MakeSubRaster(D_0058D9F0[screen->unit[ids[i]].layout], 0, D_0058DA10[screen->unit[ids[i]].layout], 0x1C0, ids[i] * 2 + 0x40);
        camera = B3D_GetCamera(D_0058D9B0[j]);
        func_00544920(D_0058D9B0[j], screen->unit[ids[i]].model, screen->unit[ids[i]].unk18, screen->unit[ids[i]].unk1C);
        camera->viewX = camera->viewX * D_0058DA10[screen->unit[ids[i]].layout] * (1.0f / 512.0f);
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
        prim->unkC = D_0058D9B0[j];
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
        prim->x[0] = D_0058DA30[index][0];
        prim->y[0] = D_0058DA30[index][1];
        prim->z[0] = 65535.0f;
        prim->x[1] = D_0058DA30[index][2];
        prim->y[1] = D_0058DA30[index][3];
        prim->z[1] = 65535.0f;
        prim->x[2] = D_0058DA30[index][4];
        prim->y[2] = D_0058DA30[index][5];
        prim->z[2] = 65535.0f;
        prim->x[3] = D_0058DA30[index][6];
        prim->y[3] = D_0058DA30[index][7];
        prim->z[3] = 65535.0f;
        prim->unkE = opacity;
        B3D_Link2DDrawPrim(ids[i] + 0x261);
        CPT_StartEffectModelAnime(ids[i], D_00635778[ids[i]].model, &D_00635778[ids[i]]);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", CPT_CloseCockpitGamen);

/* from ovl/tmap/work/port/CPT_OpenMonitor.c */
/* Opens monitor window `kind` for cockpit slot `id`: takes a free monitor camera and sets up its four frame parts. */
void CPT_OpenMonitor(s32 id, s32 kind, s32 instant)
{
    u8 partSide[4] = { 0, 1, 0, 1 };
    u8 partType[4] = { 3, 3, 2, 2 };
    CptWork *work;
    CptPart *part;
    s32 cam;
    s32 i;

    work = (CptWork *)D_00635740->state;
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
        part->unk18 = D_0058D9D0[cam];
        part->unk0 = 1;
        part->unk5 = instant;
        part->unk4 = partSide[i];
        part->unk1 = partType[i];
        part->unk16 = 0xFF;
        part->unk12 = id * 16 + 0x27A + i * 4;
        func_00546050(part, kind);
    }
}

/* from ovl/tmap/work/port/CPT_CloseMonitor.c */
/* Closes the monitor window of cockpit slot `id`: frees its camera at once, or starts closing its four frame parts. */
void CPT_CloseMonitor(s32 id, s32 instant)
{
    CptWork *work;
    CptCamera *camera;
    s32 i;

    work = (CptWork *)D_00635740->state;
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
                camera = B3D_GetCamera(D_0058D9B0[i]);
                camera->flags &= ~1;
                break;
            }
        }
        work->slot[id].state = 3;
        func_00545220(&work->slot[id].part[0], instant);
        func_00545220(&work->slot[id].part[1], instant);
        func_00545220(&work->slot[id].part[2], instant);
        func_00545220(&work->slot[id].part[3], instant);
        if (instant == 0) {
            work->slot[id].unk6 = 0;
        }
    }
}

/* from ovl/tmap/work/port/CPT_GetMonitorStat.c */
/* Returns nonzero while cockpit slot `id` owns a monitor camera and its monitor is not in state 2. */
s32 CPT_GetMonitorStat(s32 id)
{
    CptWork *work;
    s32 i;

    work = (CptWork *)D_00635740->state;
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

/* from ovl/tmap/work/port/CPT_DelTask.c */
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
        B3D_DelCamera(D_0058D9B0[i]);
        if (D_0058D9D0[i] != -1) {
            B3D_DelCamera(D_0058D9D0[i]);
        }
    }
    SYS_DelTask(D_00635740);
}

/* from ovl/tmap/work/port/CPT_StartShindoCockpit.c */
/* Starts the shaking ("shindo") of the cockpit model in slot `id` with strength `power`. */
void CPT_StartShindoCockpit(s32 id, u8 power)
{
    CptWork *work;

    work = (CptWork *)D_00635740->state;
    work->slot[id].unk5 = 1;
    work->slot[id].unk4 = 1;
    work->slot[id].unk8 = 0;
    work->slot[id].unk3 = power;
}

/* from ovl/tmap/work/port/CPT_EndShindoCockpit.c */
/* Stops the shaking of the cockpit model in slot `id` and puts its two models back at the origin. */
void CPT_EndShindoCockpit(s32 id)
{
    CptWork *work;

    work = (CptWork *)D_00635740->state;
    work->slot[id].unk5 = 0;
    FMAP_setLocateModelXYZ(work->slot[id].model, 0.0f, 0.0f, 0.0f);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, 0.0f, 0.0f, 0.0f);
}

/* from ovl/tmap/work/port/func_005431E0.c */
/* Cockpit task: runs each camera's model shake and opens/holds/closes its monitor window (sub raster, frame quad and border lines). */
void func_005431E0(Task *task)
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
                func_00543950(id);
                break;
            case 1:
                func_00543B70(id);
                break;
            case 2:
                func_00543C80(id);
                break;
            case 3:
                func_00544120(id);
                break;
            case 4:
                func_005443D8(id);
                break;
            }
        }
        if (work->slot[id].cameraKind < 0xD || work->slot[id].cameraKind >= 0x16) {
            continue;
        }
        func_00545248(&work->slot[id].part[0]);
        func_00545248(&work->slot[id].part[1]);
        func_00545248(&work->slot[id].part[2]);
        func_00545248(&work->slot[id].part[3]);
        kind = work->slot[id].cameraKind - 0xD;
        switch (work->slot[id].state) {
        case 0:
            B3D_MakeSubRaster(D_0058D980[kind] + 2, D_0058D998[kind] + 2, 0xAB, 0x91, id * 2 + 0x40);
            B3D_MakeSubRaster(D_0058D980[kind], D_0058D998[kind], 0xAF, 0x95, id * 2 + 0x41);
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(id + 0x261);
            quad->unk8 = 0x4904;
            quad->unkC = D_0058D9B0[i];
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
                line->unkC = D_0058D9D0[i];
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
            CPT_StartEffectModelAnime(id, D_00635778[id].model, &D_00635778[id]);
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
            func_00544AB8(id + 0x261, work->slot[id].unk6, kind);
            camera = B3D_GetCamera(D_0058D9B0[i]);
            func_00544920(D_0058D9B0[i], work->slot[id].model, work->slot[id].camParam0, work->slot[id].camParam1);
            camera->raster = id + 8;
            camera->rasterId = id * 2 + 0x40;
            camera->flags = (camera->flags & ~4) | 3;
            camera->viewX = camera->viewX * 76608.0f / 74240.0f;
            camera = B3D_GetCamera(D_0058D9D0[i]);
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
            func_00544AB8(id + 0x261, work->slot[id].unk6, kind);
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
                camera = B3D_GetCamera(D_0058D9D0[i]);
                camera->flags &= ~1;
                work->slot[id].state = 0;
                work->cameraOwner[i] = 0xFF;
            }
            break;
        }
    }
}

/* from ovl/tmap/work/port/func_00543950.c */
/* Random cockpit shake of model slot `id`: moves both models to a random offset, flipping the vertical sign each frame. */
void func_00543950(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    halfX = D_0058DE04 / 200000.0f;
    halfZ = D_0058DE0C / 200000.0f;
    work = (CptWork *)D_00635740->state;
    x = (RND_Godo0() % D_0058DE04) / 100000.0f - halfX;
    y = (RND_Godo0() % D_0058DE08) / 100000.0f * work->slot[id].unk4;
    z = (RND_Godo0() % D_0058DE0C) / 100000.0f - halfZ;
    FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
    work->slot[id].unk4 *= -1;
}

/* from ovl/tmap/work/port/func_00543B70.c */
/* Vertical cockpit shake of model slot `id`: a decaying up/down bounce that restarts every D_00596C24 frames. */
void func_00543B70(s32 id)
{
    CptWork *work;
    f32 y;

    work = (CptWork *)D_00635740->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk1C = D_0058DE10;
        SNDDRV_StartSound(0x10C);
    }
    y = work->slot[id].unk1C * work->slot[id].unk4;
    work->slot[id].unk1C = work->slot[id].unk1C / D_0058DE18;
    FMAP_setLocateModelXYZ(work->slot[id].model, 0.0f, y, 0.0f);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, 0.0f, y, 0.0f);
    if (++work->slot[id].unk8 == D_0058DE14) {
        work->slot[id].unk8 = 0;
    }
    work->slot[id].unk4 *= -1;
}

/* from ovl/tmap/work/port/func_00543C80.c */
/* Shakes cockpit model slot `id`: a strong random shake while its counter is positive, a weaker one while it counts back up. */
void func_00543C80(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_00635740->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk8 = -12;
        D_0058DE28 = 5000;
        D_0058DE2C = 10000;
        D_0058DE30 = 5000;
    }
    if (work->slot[id].unk8 > 0) {
        halfX = D_0058DE1C / 200000.0f;
        halfZ = D_0058DE24 / 200000.0f;
        x = (RND_Godo0() % D_0058DE1C) / 100000.0f - halfX;
        y = (RND_Godo0() % D_0058DE20) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_0058DE24) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (--work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = 0xFFFE - (RND_Godo0() & 7);
            D_0058DE28 = 2500;
            D_0058DE2C = 5000;
            D_0058DE30 = 2500;
        }
    } else {
        halfX = D_0058DE28 / 200000.0f;
        halfZ = D_0058DE30 / 200000.0f;
        x = (RND_Godo0() % D_0058DE28) / 100000.0f - halfX;
        y = (RND_Godo0() % D_0058DE2C) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_0058DE30) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (++work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
        }
    }
}

/* from ovl/tmap/work/port/func_00544120.c */
/* Shakes cockpit model slot `id` with a random offset whose range grows by 20% per frame for the first 16 frames. */
void func_00544120(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_00635740->state;
    if (work->slot[id].unk8 == 0) {
        D_0058DE34 = 100;
        D_0058DE38 = 500;
        D_0058DE3C = 100;
    }
    halfX = D_0058DE34 / 200000.0f;
    halfZ = D_0058DE3C / 200000.0f;
    x = (RND_Godo0() % D_0058DE34) / 100000.0f - halfX;
    y = (RND_Godo0() % D_0058DE38) / 100000.0f * work->slot[id].unk4;
    z = (RND_Godo0() % D_0058DE3C) / 100000.0f - halfZ;
    FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
    FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
    work->slot[id].unk4 *= -1;
    if (work->slot[id].unk8 < 16) {
        D_0058DE34 = D_0058DE34 * 1.2f;
        D_0058DE38 = D_0058DE38 * 1.2f;
        D_0058DE3C = D_0058DE3C * 1.2f;
        work->slot[id].unk8++;
    }
}

/* from ovl/tmap/work/port/func_005443D8.c */
/* Shakes cockpit model slot `id`: a random shake with one amplitude while its counter is positive, another while it counts back up. */
void func_005443D8(s32 id)
{
    CptWork *work;
    f32 halfX;
    f32 halfZ;
    f32 x;
    f32 y;
    f32 z;

    work = (CptWork *)D_00635740->state;
    if (work->slot[id].unk8 == 0) {
        work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
    }
    if (work->slot[id].unk8 > 0) {
        halfX = D_0058DE40 / 200000.0f;
        halfZ = D_0058DE48 / 200000.0f;
        x = (RND_Godo0() % D_0058DE40) / 100000.0f - halfX;
        y = (RND_Godo0() % D_0058DE44) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_0058DE48) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (--work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = 0xFFFE - (RND_Godo0() & 7);
        }
    } else {
        halfX = D_0058DE4C / 200000.0f;
        halfZ = D_0058DE54 / 200000.0f;
        x = (RND_Godo0() % D_0058DE4C) / 100000.0f - halfX;
        y = (RND_Godo0() % D_0058DE50) / 100000.0f * work->slot[id].unk4;
        z = (RND_Godo0() % D_0058DE54) / 100000.0f - halfZ;
        FMAP_setLocateModelXYZ(work->slot[id].model, x, y, z);
        FMAP_setLocateModelXYZ(work->slot[id].subModel, x, y, z);
        work->slot[id].unk4 *= -1;
        if (++work->slot[id].unk8 == 0) {
            work->slot[id].unk8 = (RND_Godo0() & 0x3F) + 60;
        }
    }
}

/* from ovl/tmap/work/port/CPT_StartEffectModelAnime.c */
/* Starts effect animation slot `anime` on model `model`: installs the effect pre-render callback and remembers the model and its effect work. */
void CPT_StartEffectModelAnime(s32 anime, s32 model, EvtSceneCockpit *work)
{
    if (model != -1) {
        ((B3dModelParam *)B3D_GetModel(model))->preRender = func_00544D98;
        D_00635748[anime].unk0 = model;
        D_00635748[anime].unk4 = (s32)work;
    }
}

/* from ovl/tmap/work/port/CPT_StopEffectModelAnime.c */
/* Stops effect animation slot `anime`: removes the model's pre-render callback and clears the slot. */
void CPT_StopEffectModelAnime(s32 anime)
{
    if (D_00635748[anime].unk0 != -1) {
        ((B3dModelParam *)B3D_GetModel(D_00635748[anime].unk0))->preRender = 0;
        D_00635748[anime].unk0 = -1;
        D_00635748[anime].unk4 = 0;
    }
}

/* from ovl/tmap/work/port/func_00544920.c */
/* Places cockpit camera `camera` at preset `preset` (height adjusted by the body type of model `id`) and sets its view window for distance `dist`. */
void func_00544920(s32 camera, s32 id, s32 preset, s32 dist)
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
    def = &D_0058D560[preset];
    B3D_QuatConvertToMatrix(cam->matrix, def->quat[0], def->quat[1], def->quat[2], def->quat[3]);
    pos = &cam->matrix->pos;
    pos->x = def->pos.x;
    pos->y = def->pos.y + ofsY;
    pos->z = def->pos.z + 0.08f;
    view = tan(39.598f * 3.1415927f / 180.0f * 0.5f) * 100.0 / dist;
    cam->unk3C = view;
    cam->unk40 = view * 3.0f * 0.25f;
}

/* from ovl/tmap/work/port/func_00544AB8.c */
/* Sets 2D prim `id` to a 171x145 greenish quad whose alpha fades with `level`. */
void func_00544AB8(s32 id, s32 level, s32 kind)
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

/* from ovl/tmap/work/port/CPT_EffectInit.c */
/* Sets up the effect points of cockpit type `cockpit` for model `model`: node, kind and parameters from the type's table, start position from the node's matrix. */
void CPT_EffectInit(s32 model, s32 cockpit, EvtSceneCockpit *work)
{
    B3dAlignedMatrix mtx;
    B3dV3d *axis;
    s32 i;

    for (i = 0; i < D_0058DDD0[cockpit]; i++) {
        switch (cockpit) {
        case 0:
        case 2:
            work->point[i].node = D_0058DC40[i].node;
            work->point[i].kind = D_0058DC40[i].kind;
            work->point[i].unk10 = D_0058DC40[i].unk4;
            work->point[i].unk14 = D_0058DC40[i].unk8;
            break;
        case 1:
        case 3:
            work->point[i].node = D_0058DD30[i].node;
            work->point[i].kind = D_0058DD30[i].kind;
            work->point[i].unk10 = D_0058DD30[i].unk4;
            work->point[i].unk14 = D_0058DD30[i].unk8;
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00544D98);

/* from ovl/tmap/work/port/func_00545220.c */
/* Starts closing a monitor frame part: state 4 (shrink first) when `animate` is nonzero, otherwise state 5 (remove its prims now). */
void func_00545220(CptPart *part, s32 animate)
{
    part->unk5 = animate;
    if (part->unk5 != 0) {
        part->unk0 = 4;
    } else {
        part->unk0 = 5;
    }
}

/* from ovl/tmap/work/port/func_00545248.c */
/* Runs one monitor frame part: 1 = create its four 2D prims and pick the start corner, 2/3 = move in, 4 = shrink, 5 = remove the prims. */
void func_00545248(CptPart *part)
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
            if (((CptWork *)D_00635740->state)->cameraOwner[i] == 0xFF) {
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
        func_00545678(part);
        func_005457C8(part);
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
        func_00545678(part);
        func_005457C8(part);
        break;
    case 4:
        func_00545678(part);
        func_005457C8(part);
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

/* from ovl/tmap/work/port/func_00545678.c */
/* Moves a monitor frame part along its rectangle (x unkA..unkE, y unkC..unk10) by unk2 per frame, turning the corner when it overshoots; counts up to two turns in unk3. */
void func_00545678(CptPart *part)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005457C8);

/* from ovl/tmap/work/port/func_00546050.c */
/* Sets a monitor frame part's rectangle from the position table of monitor `kind` (size 0xAE x 0x94). */
void func_00546050(CptPart *part, s32 kind)
{
    part->unkA = D_0058D980[kind];
    part->unkC = D_0058D998[kind];
    part->unkE = part->unkA + 0xAE;
    part->unk10 = part->unkC + 0x94;
}

/* from ovl/tmap/work/port/func_00546090.c */
/* Sets the animation speed of both playing animations of the current map's model `id`. */
void func_00546090(s16 id, f32 speed)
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

/* from ovl/tmap/work/port/CPT_PauseOnEffectModelAnime.c */
/* Freezes the animations of the cockpit effect models (ids 0x469-0x473, 0x491-0x49A). */
void CPT_PauseOnEffectModelAnime(void)
{
    func_00546090(0x469, 0.0f);
    func_00546090(0x46A, 0.0f);
    func_00546090(0x46B, 0.0f);
    func_00546090(0x46C, 0.0f);
    func_00546090(0x46D, 0.0f);
    func_00546090(0x46E, 0.0f);
    func_00546090(0x46F, 0.0f);
    func_00546090(0x470, 0.0f);
    func_00546090(0x471, 0.0f);
    func_00546090(0x472, 0.0f);
    func_00546090(0x473, 0.0f);
    func_00546090(0x491, 0.0f);
    func_00546090(0x492, 0.0f);
    func_00546090(0x493, 0.0f);
    func_00546090(0x494, 0.0f);
    func_00546090(0x495, 0.0f);
    func_00546090(0x496, 0.0f);
    func_00546090(0x497, 0.0f);
    func_00546090(0x498, 0.0f);
    func_00546090(0x499, 0.0f);
    func_00546090(0x49A, 0.0f);
    D_0058DDE0 = 1;
}

/* from ovl/tmap/work/port/CPT_PauseOffEffectModelAnime.c */
/* Resumes the animations of the cockpit effect models (ids 0x469-0x473, 0x491-0x49A) at normal speed. */
void CPT_PauseOffEffectModelAnime(void)
{
    func_00546090(0x469, 1.0f);
    func_00546090(0x46A, 1.0f);
    func_00546090(0x46B, 1.0f);
    func_00546090(0x46C, 1.0f);
    func_00546090(0x46D, 1.0f);
    func_00546090(0x46E, 1.0f);
    func_00546090(0x46F, 1.0f);
    func_00546090(0x470, 1.0f);
    func_00546090(0x471, 1.0f);
    func_00546090(0x472, 1.0f);
    func_00546090(0x473, 1.0f);
    func_00546090(0x491, 1.0f);
    func_00546090(0x492, 1.0f);
    func_00546090(0x493, 1.0f);
    func_00546090(0x494, 1.0f);
    func_00546090(0x495, 1.0f);
    func_00546090(0x496, 1.0f);
    func_00546090(0x497, 1.0f);
    func_00546090(0x498, 1.0f);
    func_00546090(0x499, 1.0f);
    func_00546090(0x49A, 1.0f);
    D_0058DDE0 = 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EvList_Open);

/* from ovl/tmap/work/port/EvList_Close.c */
/* Closes the event list: deletes its task and tells the window to close. */
s32 EvList_Close(void)
{
    if (D_0058DE68 != 0) {
        SYS_DelTask(D_0058DE60);
        ((BmapWinWork *)D_0058DE64->state)->unk0 = 1;
        D_0058DE68 = 0;
        D_0058DE60 = NULL;
        D_0058DE64 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/EvList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 EvList_GetStat(void)
{
    return D_0058DE68;
}

/* from ovl/tmap/work/port/EvList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 EvList_GetPressButton(void)
{
    return D_006362EC;
}

/* from ovl/tmap/work/port/EvList_GetFloorNo.c */
/* Returns the floor number of the event list entry under the cursor (0 when no list is open). */
s32 EvList_GetFloorNo(void)
{
    if (D_0058DE60 != NULL) {
        return D_0058DE80[((EvListWork *)D_0058DE60->state)->floorIdx[D_0058DE70 + D_006362F0]];
    }
    return 0;
}

/* from ovl/tmap/work/port/func_00546740.c */
/* Event list task: moves the cursor/page with the pad, blinks the cursor, scrolls the bar and prints the floor names. */
void func_00546740(Task *task)
{
    EvListWork *work = (EvListWork *)D_0058DE60->state;
    BmapWinWork *win = (BmapWinWork *)D_0058DE64->state;
    s32 step;
    s32 i;
    s32 floor;
    u16 trig;

    if (D_0058DE68 == 3) {
        D_0058DE68 = 1;
    } else if (D_0058DE68 == 1) {
        trig = sys_padTrig[0];
        if (trig & 0x40) {
            if (work->enable[D_0058DE70 + D_006362F0] == 1) {
                SNDDRV_StartSound(0xFD);
                D_0058DE68 = 2;
                D_006362EC = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (trig & 0x20) {
            SNDDRV_StartSound(0xFE);
            D_0058DE68 = 2;
            D_006362EC = 0;
        } else if (trig & 2) {
            step = D_006362F8 - (D_0058DE70 + D_006362F4);
            step = (step < D_006362F4) ? step : D_006362F4;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0058DE70 += step;
            } else if (D_006362F0 != D_006362F4 - 1) {
                SNDDRV_StartSound(0xFC);
                D_006362F0 = D_006362F4 - 1;
            }
        } else if (trig & 1) {
            step = (D_0058DE70 < D_006362F4) ? D_0058DE70 : D_006362F4;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0058DE70 -= step;
            } else if (D_006362F0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_006362F0 = 0;
            }
        } else if (trig & 0x1000) {
            if (D_006362F0 == 0 && D_0058DE70 == 0) {
                SNDDRV_StartSound(0xFC);
                D_006362F0 = D_006362F4 - 1;
                if (D_006362F8 >= D_006362F4) {
                    D_0058DE70 = D_006362F8 - D_006362F4;
                }
            } else {
                goto cursor_up;
            }
        } else if (sys_padRepeat[0] & 0x1000) {
        cursor_up:
            if (D_006362F0 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_006362F0--;
            } else if (D_0058DE70 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0058DE70--;
            } else if (D_006362F0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_006362F0--;
            }
        } else if (trig & 0x4000) {
            if (D_006362F0 + D_0058DE70 == D_006362F8 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0058DE70 = 0;
                D_006362F0 = 0;
            } else {
                goto cursor_down;
            }
        } else if (sys_padRepeat[0] & 0x4000) {
        cursor_down:
            if (D_006362F0 < D_006362F4 - 2) {
                SNDDRV_StartSound(0xFC);
                D_006362F0++;
            } else if (D_0058DE70 + D_006362F0 < D_006362F8 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0058DE70++;
            } else if (D_006362F0 < D_006362F4 - 1) {
                SNDDRV_StartSound(0xFC);
                D_006362F0++;
            }
        }
    }

    /* cursor blink */
    if (D_0058DE68 == 2) {
        win->unk16 = 50;
    } else if (D_0058DE6C != 0) {
        step = win->unk16;
        step += B3D_GetVSyncInterval();
        if (step <= 100) {
            win->unk16 = step;
        } else {
            win->unk16 = 100;
            D_0058DE6C = 0;
        }
    } else {
        step = win->unk16;
        step -= B3D_GetVSyncInterval();
        if (step < 0) {
            win->unk16 = 0;
            D_0058DE6C = 1;
        } else {
            win->unk16 = step;
        }
    }
    win->unk10 = D_006362F0 * 28 + 8;

    /* scroll bar position */
    if (win->unk17 != 0) {
        win->unk1C = D_006362E8 * (f32)D_0058DE70;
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
        FSF_SetPriority((u16)D_0058DE78 + 4);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 255);
        for (i = 0; i < D_006362F4; i++) {
            if (work->enable[i + D_0058DE70] == 1) {
                FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                FSF_SetFontColor(0xDC, 0xD6, 0x85, 0xFF);
            }
            floor = D_0058DE80[work->floorIdx[i + D_0058DE70]];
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
            } else if (floor == D_0058DE80[0]) {
                FSF_MoveFocus(1, 12.0f, i * 28 + 9);
                FSF_Print("Cancel");
            } else if (floor == D_0058DE80[17]) {
                FSF_MoveFocus(1, 54.0f, i * 28 + 9);
                FSF_Print("R");
            } else {
                FSF_MoveFocus(1, 44.0f, i * 28 + 9);
                FSF_Print("%dF", floor);
            }
        }
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EVENT_funcM);

/* from ovl/tmap/work/port/func_00549D68.c */
/* Event task: waits until map objects, ADX data and effect materials are loaded, then resets the pachi effect and ends. */
void func_00549D68(Task *task)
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

/* from ovl/tmap/work/port/func_00549E00.c */
/* Event task: waits until the model stops moving, then ends. */
void func_00549E00(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_statMoveModel(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00549E70);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00549EE0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00549F50);

/* from ovl/tmap/work/port/func_00549FC0.c */
/* Event task: waits for the NPC to finish turning, shows its message, then lets it walk again and ends. */
void func_00549FC0(Task *task)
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

/* from ovl/tmap/work/port/func_0054A0A8.c */
/* Event task: shows a character message; when done, cancels the character's running motion tasks and ends. */
void func_0054A0A8(Task *task)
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

/* from ovl/tmap/work/port/func_0054A1B0.c */
/* Event task: waits for the floor list to close, stores the chosen floor (0 if cancelled) in event variable 7, then ends. */
void func_0054A1B0(Task *task)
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

/* from ovl/tmap/work/port/func_0054A258.c */
/* Event task: fades the BGM volume in over unk10 frames, then sets the final volume and ends. */
void func_0054A258(Task *task)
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

/* from ovl/tmap/work/port/func_0054A2D8.c */
/* Event task: fades the BGM out over unkC frames from volume unk10, then stops it and ends. */
void func_0054A2D8(Task *task)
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

/* from ovl/tmap/work/port/func_0054A360.c */
/* Event task: waits until the sound has stopped, fires trigger 0 once, then ends. */
void func_0054A360(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s32 stat;

    stat = SNDDRV_GetStat(work->unk8);
    if (stat == 4 || stat == 0) {
        if (D_0058E31C == 0) {
            EVMF_SetTrigger(0, 1);
            D_0058E31C = -1;
        }
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/tmap/work/port/func_0054A410.c */
/* Event task: waits until the ADX data has been read, then ends. */
void func_0054A410(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (SNDDRV_ReadAdxDataEndChk() == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054A480);

/* from ovl/tmap/work/port/func_0054A4F0.c */
/* Event task: opens a treasure box and gives its content (item, unit with its parts, or money), then shows the message. */
void func_0054A4F0(Task *task)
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
            func_691B60((u16)work->unk10, work->unk14);
        } else if (work->unkC == 1) {
            func_691B60((u16)work->unk10, work->unk14);
        } else if (work->unkC == 2) {
            func_691B60((u16)work->unk10, work->unk14);
        } else if (work->unkC == 3) {
            func_691B60((u16)work->unk10, work->unk14);
        } else if (work->unkC == 4) {
            func_691B60(GLB_DATA->unk1BAE8[work->unk10].unk3A[0], 1);
            stock = func_691CA8(-1, 9, GLB_DATA->unk1BAE8[work->unk10].unk3A[0]);
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[1] != 0xFFFF) {
                func_691B60(GLB_DATA->unk1BAE8[work->unk10].unk3A[1], 1);
                func_691CA8(stock, 4, GLB_DATA->unk1BAE8[work->unk10].unk3A[1]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[2] != 0xFFFF) {
                func_691B60(GLB_DATA->unk1BAE8[work->unk10].unk3A[2], 1);
                func_691CA8(stock, 5, GLB_DATA->unk1BAE8[work->unk10].unk3A[2]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[3] != 0xFFFF) {
                func_691B60(GLB_DATA->unk1BAE8[work->unk10].unk3A[3], 1);
                func_691CA8(stock, 6, GLB_DATA->unk1BAE8[work->unk10].unk3A[3]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[4] != 0xFFFF) {
                func_691B60(GLB_DATA->unk1BAE8[work->unk10].unk3A[4], 1);
                func_691CA8(stock, 7, GLB_DATA->unk1BAE8[work->unk10].unk3A[4]);
            }
            if (GLB_DATA->unk1BAE8[work->unk10].unk3A[5] != 0xFFFF) {
                func_691B60(GLB_DATA->unk1BAE8[work->unk10].unk3A[5], 1);
                func_691CA8(stock, 8, GLB_DATA->unk1BAE8[work->unk10].unk3A[5]);
            }
            /* weapons of the unit (unk3A[6..9]) go to slots 0-3 */
            for (i = 0; i < 4; i++) {
                if (*(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100) != 0xFFFF) {
                    func_691B60(*(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100), 1);
                    func_691CA8(stock, i, *(u16 *)((u8 *)&GLB_DATA->unk1BAE8[0].unk3A[6] + i * 2 + work->unk10 * 100));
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

/* from ovl/tmap/work/port/func_0054A8F0.c */
/* Event task: waits until all effect materials are loaded, then ends. */
void func_0054A8F0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_SozaiGetStat(-1) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/tmap/work/port/func_0054A968.c */
/* Event task: waits until the effect in slot work->unk8 has finished, then deletes it, frees the slot and ends. */
void func_0054A968(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_EffectGetWork(D_0058E308[work->unk8])->unk0 == 0xFF) {
        MEFFECT_EffectDel(D_0058E308[work->unk8]);
        D_0058E308[work->unk8] = -1;
        SYS_DelTask(task);
    }
}

/* from ovl/tmap/work/port/func_0054A9F8.c */
/* Event task: waits until effect slot work->unk8 is free, then ends. */
void func_0054A9F8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (D_0058E308[work->unk8] == -1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/tmap/work/port/func_0054AA70.c */
/* Event task: waits until the event scene has ended, then starts the pachi effect and ends. */
void func_0054AA70(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (EvtScene_EndChk() == 1) {
        EVPF_PachiStart();
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054AAE8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054AB58);

/* from ovl/tmap/work/port/func_0054ABC8.c */
/* Event task: waits until the MS work->unk8 has finished its entrance, then ends. */
void func_0054ABC8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_IventStatToujyo((s16)work->unk8) == 1) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054AC40);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054ACB8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054AD30);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054ADA8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054AE20);

/* from ovl/tmap/work/port/func_0054B3F8.c */
/* Event task: waits until effect material 3 is loaded, then clears D_00597150 and ends. */
void func_0054B3F8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (MEFFECT_SozaiGetStat(3) != 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
        D_0058E320 = 0;
    }
}

/* from ovl/tmap/work/port/func_0054B470.c */
/* Event task: waits until the MS reload has finished, then ends. */
void func_0054B470(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (FMAP_chkMsReloadIsEnd() != 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/tmap/work/port/func_0054B4D8.c */
/* Returns the first free event function slot (0 if all are used). */
s32 func_0054B4D8(void)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (gEvtFuncInfo[i].state == 0) {
            return i;
        }
    }
    return 0;
}

/* from ovl/tmap/work/port/func_0054B510.c */
/* Debug print stub: takes printf-style arguments and does nothing (output compiled out). */
void func_0054B510(const char *fmt, ...)
{
}

/* from ovl/tmap/work/port/EVMF_InitMsg.c */
/* Starts loading event message file msgNo (if any) and resets the message system and window state; 0 if the read could not be queued. */
s32 EVMF_InitMsg(s32 msgNo)
{
    s32 i;
    u32 j;

    D_0058E328[0] = msgNo;
    D_0058E330[1] = -1;
    D_0058E330[0] = -1;
    if (msgNo >= 0) {
        D_0058E330[0] = _DISC_RegistReadFile(msgNo, 4, (u32)D_00636338);
        if (D_0058E330[0] < 0) {
            return 0;
        }
    }
    MSF_Init();
    D_0063631C = 0;
    for (i = 0; i < 1; i++) {
        D_00636320[i] = D_00636328[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        D_00640738[j] = 0;
    }
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EVMF_InitNpcMsg);

/* from ovl/tmap/work/port/EVMF_IsUseMsg.c */
/* Waits for the message files to load, then unpacks the system messages and creates the message window and form; 0 while still loading. */
s32 EVMF_IsUseMsg(void)
{
    s32 i;
    s32 id;
    s32 handle;
    u8 *sysFile;

    for (i = 0; i < 2; i++) {
        if (D_0058E330[i] >= 0) {
            if (DISC_ReadEndChk(D_0058E330[i]) != 1) {
                return 0;
            }
            D_0058E330[i] = -1;
        }
    }
    handle = FIFO_GetMemory(0xCB21, D_0058E340.size);
    FIFO_LockMemory(handle);
    sysFile = FIFO_GetAddress(handle);
    PS_DecSlide(sysFile, &D_0058E340);
    D_0058E61C = func_0054D158((MrgArchive *)sysFile, 0);
    D_0058E870[1] = func_0054D158((MrgArchive *)sysFile, 1);
    D_0058E870[7] = func_0054D158((MrgArchive *)sysFile, 2);
    for (id = 0; id < 1; id++) {
        if (MSF_MsgCreate(id, 0, D_0058E9C8, 0) < 0) {
            continue;
        }
        MSF_MsgSetInsertCallBack(id, func_0054C578);
        MSF_MsgSetSelectCallBack(id, func_0054C710);
        MSF_MsgSetPakCallBack(id, func_0054C730);
        MSF_MsgSetAnimCallBack_Wnd(id, EVMF_MsgAnimCallBack);
        MSF_MsgSetAnimCallBack_Pgcur(id, EVMF_MsgAnimCallBack_Pgcur);
        MSF_MsgSetAnimCallBack_Edcur(id, EVMF_MsgAnimCallBack_Edcur);
        MSF_MsgSetSpkColor(id, D_0059B188);
        MSF_MsgSetRegion(id, 8, 0x10, 0x1F0, 0x1A0);
        MSF_MsgSetRegionFlag(id, D_0058E9E8[1]);
        MSF_MsgAdd(id, func_0054D158((MrgArchive *)D_0058EA10, 0), 1);
        if (D_0058E328[0] >= 0) {
            MSF_MsgAdd(id, func_0054D158((MrgArchive *)D_00636338, 0), 1);
        }
        if (D_0058E328[1] >= 0) {
            MSF_MsgAdd(id, func_0054D158((MrgArchive *)D_0063A338, 0), 1);
        }
    }
    MSF_SetupForm(D_00640A68, D_0058E800, D_00640A00, 3, 0, 0x120, 1, 1);
    FIFO_UnLockMemory(handle);
    FIFO_FreeMemory(handle);
    return 1;
}

/* from ovl/tmap/work/port/EVMF_ResetMsg.c */
/* Swaps the current window's message file for msgNo (event or NPC file): first call queues the read, a later call adds it once loaded; 0 when done. */
s32 EVMF_ResetMsg(s32 msgNo, s32 isNpc)
{
    u8 *file;
    s16 state;

    if (isNpc) {
        file = D_0063A338;
    } else {
        file = D_00636338;
    }
    state = D_00636320[D_0063631C];
    switch (state) {
    case 0:
        if (msgNo < 0) {
            return 0;
        }
        MSF_MsgAdd(D_0063631C, func_0054D158((MrgArchive *)file, 0), 0);
        D_00636318 = _DISC_RegistReadFile(msgNo, 4, (u32)file);
        if (D_00636318 >= 0) {
            D_00636320[D_0063631C]++;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(D_00636318) != state) {
            return 1;
        }
        MSF_MsgAdd(D_0063631C, func_0054D158((MrgArchive *)file, 0), 1);
        D_00636320[D_0063631C] = 0;
        return 0;
    }
    return 1;
}

/* from ovl/tmap/work/port/EVMF_ExitMsg.c */
/* Removes the message form and shuts the message system down. */
s32 EVMF_ExitMsg(void)
{
    MSF_RemoveForm(D_00640A68);
    MSF_Exit();
    return 1;
}

/* from ovl/tmap/work/port/EVMF_GetMsgAddr.c */
/* Returns the first message of the event message file; *sysMsg (if given) gets the first system message. */
void *EVMF_GetMsgAddr(void **sysMsg)
{
    if (sysMsg != NULL) {
        *sysMsg = func_0054D158((MrgArchive *)D_0058EA10, 0);
    }
    return func_0054D158((MrgArchive *)D_00636338, 0);
}

/* from ovl/tmap/work/port/EVMF_GetNpcInfo.c */
/* Returns the NPC table of the event message file (NULL if the file has none); *count gets its number of 20-byte entries. */
void *EVMF_GetNpcInfo(u32 *count)
{
    MrgArchive *archive = (MrgArchive *)D_00636338;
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
    return D_00636338 + start;
}

/* from ovl/tmap/work/port/EVMF_GetItemBoxInfo.c */
/* Returns the item box table of the event message file (NULL if the file has none); *count gets its number of 12-byte entries. */
void *EVMF_GetItemBoxInfo(u32 *count)
{
    MrgArchive *archive = (MrgArchive *)D_00636338;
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
    return D_00636338 + start;
}

/* from ovl/tmap/work/port/EVMF_SetCharMsg.c */
/* Event step: shows message msgNo spoken by a character, optionally lip-syncing pak animation pakNo; returns 0 when done, 1 while busy. */
s32 EVMF_SetCharMsg(s32 pakNo, s32 msgNo, s32 fadeIn, s32 autoWait)
{
    s16 state = D_00636328[D_0063631C];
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
            D_0058E334 = -1;
            speed = 0.0f;
            fade = 0.05f;
            flagOn = 1;
        } else if (autoWait) {
            D_0058E334 = autoWait;
            fade = 0.0f;
            speed = EVMA_msg_speed[*(u8 *)0x01FFF573];
            flagOn = 0;
            pos = -1;
        } else {
            fade = 0.0f;
            D_0058E334 = 0;
            flagOn = 1;
            speed = fade;
            pos = 9;
        }
        waitKey = 0;
        if (autoWait) {
            waitKey = 1;
        }
        func_0054C280(flagOn, waitKey, 20, speed, fade);
        func_0054C3D0(msgNo, pos, 0);
        MSF_MsgOn(D_0063631C, msgNo);
        D_0063632C = pakNo;
        if (pakNo >= 0 && autoWait) {
            table = NULL;
            pakData = NULL;
            func_0054C4B8(msgNo, &table);
            if (table != NULL) {
                index = FSF_BSearchSJ_asm(msgNo, (u8 *)table + (table->count * table->keySize + 8), table->count);
                pakData = (u8 *)table + ((u16 *)table->data)[index];
            }
            D_00636330 = pakData;
            EVPF_PakStart(pakNo, pakData, -1);
            D_0058E338 = 0;
            D_0058E33A = 1;
            EVPF_PakPause(1);
        }
        D_00636328[D_0063631C]++;
        break;
    case 1:
        status = MSF_MsgGetStatus(D_0063631C);
        if (D_0063632C >= 0) {
            if (D_0058E334 != 0 && D_0058E33A != 0 && D_0058E338 != 0) {
                EVPF_PakPause(0);
            }
            if (D_0063632C >= 0 && (u32)(status - 1) < 2) {
                if (status == 2 || (u32)(MSF_MsgGeBusy(D_0063631C) - 1) < 2) {
                    if (EVPF_PakQuery() == 1) {
                        EVPF_PakStop(0);
                        D_00636328[D_0063631C]++;
                    }
                }
                break;
            }
        }
        if (status == 0) {
            EVPF_PakStop(0);
            D_0058E334 = -1;
            D_00636328[D_0063631C] = 0;
            return 0;
        }
        break;
    case 2:
        status = MSF_MsgGetStatus(D_0063631C);
        if ((u32)(status - 1) < 2) {
            if (status == state) {
                D_0063632C = -1;
                goto done;
            }
            if ((u32)(MSF_MsgGeBusy(D_0063631C) - 1) < 2) {
                break;
            }
        }
        EVPF_PakStart(D_0063632C, D_00636330, -1);
        D_0058E33A = 1;
        D_0058E338 = 0;
        EVPF_PakPause(0);
    done:
        D_00636328[D_0063631C]--;
        break;
    }
    return 1;
}

/* from ovl/tmap/work/port/EVMF_SetMsg.c */
/* Event step: opens message msgNo at the configured text speed, then waits until it is closed; returns 0 when done, 1 while busy. */
s32 EVMF_SetMsg(s32 msgNo)
{
    switch (D_00636328[D_0063631C]) {
    case 0:
        D_0058E334 = -1;
        func_0054C280(0, 1, 20, EVMA_msg_speed[*(u8 *)0x01FFF573], 0.0f);
        func_0054C3D0(msgNo, -1, 1);
        MSF_MsgOn(D_0063631C, msgNo);
        D_00636328[D_0063631C]++;
        break;
    case 1:
        if (MSF_MsgGetStatus(D_0063631C) == 0) {
            D_0058E334 = -1;
            D_00636328[D_0063631C] = 0;
            return 0;
        }
        break;
    }
    return 1;
}

/* from ovl/tmap/work/port/EVMF_DelMsg.c */
/* Closes the event message window (requesting the close animation when animate is set) and resets its state. */
void EVMF_DelMsg(s32 animate)
{
    MSF_MsgSetFlag(D_0063631C, 0x10000, animate == 0);
    if (animate) {
        MSF_MsgReqOff(D_0063631C);
    }
    D_00636328[D_0063631C] = 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EVMF_SetInsVal);

/* from ovl/tmap/work/port/EVMF_GetInsVal.c */
/* Returns message insert slot idx (0-7), or -1 if idx is out of range. */
s32 EVMF_GetInsVal(u32 idx)
{
    if (idx >= 8) {
        return -1;
    }
    return D_00640738[idx];
}

/* from ovl/tmap/work/port/EVMF_SetPriority.c */
/* Sets the draw priority of the event message window. */
void EVMF_SetPriority(s32 priority)
{
    MSF_MsgSetPriority(D_0063631C, priority);
}

/* from ovl/tmap/work/port/EVMF_SetPageCursor.c */
/* Turns the page cursor flags of the event message window on or off. */
void EVMF_SetPageCursor(s32 on)
{
    MSF_MsgSetFlag(D_0063631C, 0x600000, on);
}

/* from ovl/tmap/work/port/EVMF_SetCamera.c */
/* Sets the camera used by the event message window. */
void EVMF_SetCamera(s32 camera)
{
    MSF_MsgSetCamera(D_0063631C, camera);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EVMF_GetCamera);

/* from ovl/tmap/work/port/EVMF_SetTrigger.c */
/* Sets whether the event message waits for a button trigger (and whether it auto-advances) and assigns the trigger table. */
void EVMF_SetTrigger(s32 useTrigger, s32 waitKey)
{
    if (waitKey) {
        MSF_MsgSetFlag(D_0063631C, 0x800, 0);
        D_0058F630[1] = 0xFFFFFFFF;
    } else {
        D_0058F630[1] = 0;
    }
    MSF_MsgSetFlag(D_0063631C, 0x20000000, useTrigger ? waitKey : 1);
    MSF_MsgTriggerAssign(D_0063631C, D_0058F630);
}

/* from ovl/tmap/work/port/EVMF_SetWndPos.c */
/* Selects the event message window position (region flag) from the position table. */
void EVMF_SetWndPos(s32 pos)
{
    MSF_MsgSetRegionFlag(D_0063631C, D_0058E9E8[pos]);
}

/* from ovl/tmap/work/port/EVMF_SetInsWord.c */
/* Removes the fade task and its resources. */
void EVMF_SetInsWord(void)
{
    EVMF_SetInsVal();
}

/* from ovl/tmap/work/port/func_0054C280.c */
void func_0054C280(s32 flagOn, s32 waitKey, s32 offset, f32 speed, f32 fade)
{
    s32 autoOn = 0;

    MSF_MsgSetSpeed(D_0063631C, speed);
    MSF_MsgSetFade(D_0063631C, 1, fade);
    MSF_MsgSetFade(D_0063631C, 0, fade);
    MSF_MsgSetFlag(D_0063631C, 0xC0100C00, flagOn);
    if (MSF_MsgGetTrigger(D_0063631C, 1) == 0) {
        MSF_MsgSetFlag(D_0063631C, 0x800, 1);
    }
    MSF_MsgSetFlag(D_0063631C, 0x20000000, waitKey);
    MSF_MsgSetFlag(D_0063631C, 0x2000, waitKey == 0);
    if (fade != 0.0f) {
        MSF_MsgSetFlag(D_0063631C, 0x20000000, 0);
        autoOn = 1;
    }
    MSF_MsgTriggerAutoOn(D_0063631C, 3, autoOn);
    MSF_MsgSetOffset(D_0063631C, -1, -1, -1, offset);
    MSF_MsgSetSpaceSize(D_0063631C, 6, 12);
    MSF_MsgSetFlag(D_0063631C, 0x10000, 0);
}

/* from ovl/tmap/work/port/func_0054C3D0.c */
/* Sets the message window position for message code: pos < 0 looks it up in the message file's position table (default 1, or 7 when alt). */
void func_0054C3D0(s32 code, s32 pos, s32 alt)
{
    MrgArchive *file = func_0054C4B8(code, NULL);
    EvmfMsgTable *table;
    u8 *posTable;
    s32 index;

    if (file != NULL) {
        table = func_0054D158(file, 0);
        posTable = func_0054D158(file, 1);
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
        MSF_MsgSetRegionFlag(D_0063631C, D_0058E9E8[pos]);
    }
}

/* from ovl/tmap/work/port/func_0054C4B8.c */
/* Finds which of the three loaded message files has message code in its key table; returns the file (0 if none) and optionally its key table. */
MrgArchive *func_0054C4B8(s32 code, EvmfMsgTable **outTable)
{
    u32 i;

    for (i = 0; i < 3; i++) {
        MrgArchive *file = D_0058F658[i];
        EvmfMsgTable *table = func_0054D158(file, 0);

        if (table != NULL && FSF_BSearchSJ_asm(code, (u8 *)table + (table->count * table->keySize + 8), table->count) >= 0) {
            if (outTable != NULL) {
                *outTable = table;
            }
            return file;
        }
    }
    return 0;
}

/* from ovl/tmap/work/port/func_0054C578.c */
/* Event insert-value lookup: returns in *out the save-data record that insert value idx selects for the given kind (0 = pointer to data, 1 = pointer to the raw value, -1 = unknown kind). */
s32 func_0054C578(s32 arg0, s32 arg1, u32 kind, s32 idx, void **out)
{
    switch (kind) {
    case 0:
        *out = &GLB_DATA->unk1880[0];
        return 0;
    case 1:
    case 8:
    case 32:
        *out = &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[D_00640738[idx]]].unk0];
        return 0;
    case 2:
    case 5:
    case 6:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
        *out = &GLB_DATA->unk1880[D_00640738[idx]];
        return 0;
    case 12:
    case 13:
    case 14:
    case 15:
    case 25:
    case 38:
        *out = &GLB_DATA->unk22FC[D_00640738[idx]];
        return 0;
    case 26:
    case 33:
        *out = &GLB_DATA->unk116D8[D_00640738[idx]];
        return 0;
    case 34:
        *out = &GLB_DATA->unk12024[D_00640738[idx]];
        return 0;
    case 16:
        *out = &GLB_DATA->unk1BAE8[D_00640738[idx]];
        return 0;
    case 17:
    case 18:
        *out = &D_00640738[idx];
        return 1;
    default:
        return -1;
    }
}

/* from ovl/tmap/work/port/func_0054C710.c */
/* Event command: stores value in event variable 7. */
void func_0054C710(s32 arg0, s32 arg1, s32 value)
{
    EvtSetHensu(7, value);
}

/* from ovl/tmap/work/port/func_0054C730.c */
/* Event command: pauses (value != 0) or resumes the event pack playback and records the pause state. */
void func_0054C730(s32 arg0, s32 arg1, s32 pause)
{
    if (pause) {
        EVPF_PakPause(0);
        D_0058E33A = 1;
    } else {
        EVPF_PakPause(1);
        D_0058E33A = 0;
    }
}

/* from ovl/tmap/work/port/EVMF_MsgAnimCallBack.c */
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
    if (D_0058E334 == 0) {
        result = func_0054CBD8(ctx, mode);
        D_0058E338 = result;
        return result;
    }
    anim = &ctx->anim;
    form = anim->form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (anim->fade != 0.0f) {
            for (j = 0; j < 4; j++) {
                elem->colors[j] = D_0058F668[j];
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
    D_0058E338 = result;
    return result;
}

/* from ovl/tmap/work/port/func_0054CBD8.c */
/* Animation of the event message window frame: fade in (mode 0/1) or fade out (mode 2); returns 1 while still busy. */
s32 func_0054CBD8(MsfMsgContext *ctx, s32 mode)
{
    MsfMsgAnim *anim;
    MsfForm *form;
    MsfFormElem *elem;
    s32 busy;
    s32 alpha;
    s32 i;
    s32 j;

    anim = &ctx->anim;
    form = (MsfForm *)D_00640A68;
    busy = 1;
    anim->form = form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (ctx->flags & 0x2000000) {
            func_0054CEF0(ctx, 1, 1);
            anim->fade = 0.0f;
            break;
        }
        if (MSM_AttrForm(form, 1)) {
            MSF_UpdateForm(anim->form, 0x10000000);
        }
        anim->fade = 1.0f;
        func_0054CEF0(ctx, 1, 1);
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

/* from ovl/tmap/work/port/func_0054CEF0.c */
/* Positions the message window: centers it horizontally on the 512-wide screen and/or puts it at y 358. */
void func_0054CEF0(MsfMsgContext *ctx, s32 centerX, s32 setY)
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

/* from ovl/tmap/work/port/EVMF_MsgAnimCallBack_Pgcur.c */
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EVMF_MsgAnimCallBack_Edcur);

/* from ovl/tmap/work/port/func_0054D158.c */
/* Returns the address of entry `index` of an "MRG" archive in memory, or 0 if the header or index is invalid. */
void *func_0054D158(MrgArchive *archive, s32 index)
{
    if (archive->magic != 0x47524D) {
        return 0;
    }
    if (index < 0 || (u32)index >= archive->count) {
        return 0;
    }
    return (u8 *)archive + archive->offsets[index];
}

/* from ovl/tmap/work/port/LFaceAnimInit.c */
/* Clears all 32 lip/face animation buffers: no model, idle, every joint's flags off. */
s32 LFaceAnimInit(void)
{
    u32 i;
    u32 j;

    for (i = 0; i < 32; i++) {
        D_00640B48[i].handle = -1;
        D_00640B48[i].state = 0;
        for (j = 0; j < 21; j++) {
            D_00640B48[i].joint[j].flags = 0;
        }
    }
    return 1;
}

/* from ovl/tmap/work/port/LFaceAnimGetBuf.c */
/* Returns face animation buffer number no. */
LFaceAnimBuf *LFaceAnimGetBuf(s32 no)
{
    return &D_00640B48[no];
}

/* from ovl/tmap/work/port/LFaceAnimSetDefaultBuf.c */
/* Resets face animation buffer no to the rest pose: identity rotations, zero offsets, default joint flags. */
void LFaceAnimSetDefaultBuf(s32 no)
{
    LFaceAnimBuf *buf = &D_00640B48[no];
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

/* from ovl/tmap/work/port/LFaceAnimCallbackFunc.c */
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
        if (D_00640B48[i].handle == handle) {
            buf = &D_00640B48[i];
            break;
        }
    }
    if (buf->state < 0) {
        for (i = 0; i < 21; i++) {
            joint = &buf->joint[i];
            frame = B3D_ModelGetFrame(handle, D_0059B248[i]);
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
            *func_0054E0B8(model->hierarchy[0], node->nodeID) = ((LFaceRwFrame *)frame)->ltm;
        }
    }
    model->unk54 = 0;
}

/* from ovl/tmap/work/port/HFaceAnimInit.c */
/* Clears all 32 face (expression) animation buffers. */
s32 HFaceAnimInit(void)
{
    u32 i;

    for (i = 0; i < 32; i++) {
        D_0064BEC8[i].anim = NULL;
        D_0064BEC8[i].handle = -1;
        D_0064BEC8[i].flags = 0;
    }
    return 1;
}

/* from ovl/tmap/work/port/HFaceAnimGetBuf.c */
/* Returns face (expression) animation buffer number no. */
HFaceAnimBuf *HFaceAnimGetBuf(s32 no)
{
    return &D_0064BEC8[no];
}

/* from ovl/tmap/work/port/HFaceAnimGetAnimDuration.c */
/* Returns the length of a face animation in seconds: its frame count (s16 at +0xE) / 512. */
f32 HFaceAnimGetAnimDuration(u8 *anim)
{
    return *(s16 *)(anim + 0xE) * (1.0f / 512.0f);
}

/* from ovl/tmap/work/port/HFaceAnimGetPakDuration.c */
/* Returns the length in seconds of a packed (mouth shape) face animation: last frame number over the frame rate. */
f32 HFaceAnimGetPakDuration(HFacePakAnim *anim)
{
    return (f32)(anim->numFrames - 1) / anim->fps;
}

/* from ovl/tmap/work/port/HFaceAnimRegistTask.c */
/* Starts the task that plays the high-detail face animations. */
s32 HFaceAnimRegistTask(void)
{
    D_0058F678 = SYS_RgstTask(func_0054D838, 0, 5);
    return 1;
}

/* from ovl/tmap/work/port/HFaceAnimDelTask.c */
/* Stops the high-detail face animation task. */
s32 HFaceAnimDelTask(void)
{
    SYS_DelTask(D_0058F678);
    D_0058F678 = NULL;
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054D838);

/* from ovl/tmap/work/port/func_0054E0B8.c */
/* Returns the matrix of the hierarchy node with the given node ID (pMatrixArray sits at +8). */
B3dAlignedMatrix *func_0054E0B8(B3dHAnimHierarchy *hierarchy, s32 nodeID)
{
    s32 index = RpHAnimIDGetIndex(hierarchy, nodeID);

    return *(B3dAlignedMatrix **)hierarchy->pad8 + index;
}

void MMSF_MapNameStart(void) {
}

/* from ovl/tmap/work/port/MMSF_ApplyItemCount.c */
/* Adds num (may be negative) of an item, clamped to 0..99; returns how many were really moved or -1. */
s32 MMSF_ApplyItemCount(u16 itemNo, s32 num)
{
    s32 have;
    s32 total;

    if (itemNo == 0xFFFF) {
        return -1;
    }
    have = func_691B48(itemNo);
    total = have + num;
    if (have >= 99 && num > 0) {
        return -1;
    }
    if (total >= 100) {
        num = 99 - have;
    } else if (total < 0) {
        num = -have;
    }
    func_691B60(itemNo, num);
    return num < 0 ? -num : num;
}

/* from ovl/tmap/work/port/MEFFECT_Init.c */
/* Clears the map effect tables (material slots, running effects) and starts the effect task. */
s32 MEFFECT_Init(void)
{
    s32 i;

    for (i = 9; i >= 0; i--) {
        D_0064D718[i] = 0;
    }
    for (i = 14; i >= 0; i--) {
        D_0064D728[i] = 0;
    }
    for (i = 19; i >= 0; i--) {
        D_0064D738[i] = 0;
    }
    for (i = 59; i >= 0; i--) {
        D_0064D750[i] = 0;
    }
    for (i = 11; i >= 0; i--) {
        D_0064D790[i] = 0;
    }
    for (i = 9; i >= 0; i--) {
        D_0064D7A0[i] = 0;
    }
    for (i = 433; i >= 0; i--) {
        D_0064D7B0[i].stat = 0;
        D_0064D7B0[i].refCount = 0;
        D_0064D7B0[i].handle = -1;
    }
    for (i = 19; i >= 0; i--) {
        D_0064C2C8[i].id = -1;
    }
    D_0064D7AC = SYS_RgstTask(func_0054EB78, 0x1E, 0xA);
    return 1;
}

/* from ovl/tmap/work/port/MEFFECT_SozaiRegist.c */
/* Requests the effect materials of a material set: each one is marked for loading or gets one more reference. */
s32 MEFFECT_SozaiRegist(s32 set)
{
    u32 i;
    u32 j;
    s32 part;
    s32 no;
    MeffectSozai *sozai;

    for (i = 0; i < 5; i++) {
        part = D_0059C538[set][i];
        if (part == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            no = D_0059B920[part][j];
            if (no == -1) {
                continue;
            }
            sozai = &D_0064D7B0[no];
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MEFFECT_SozaiGetStat);

/* from ovl/tmap/work/port/MEFFECT_SozaiRegistCancel.c */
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
        group = D_0059C538[effectNo][i];
        if (group == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            sozaiNo = D_0059B920[group][j];
            if (sozaiNo == -1) {
                continue;
            }
            sozai = &D_0064D7B0[sozaiNo];
            if (sozai->stat == 2) {
                if (--sozai->refCount == 0) {
                    sozai->stat = 3;
                }
            } else if (sozai->stat == 5) {
                if (--sozai->refCount == 0) {
                    type = D_0059B768[sozaiNo];
                    sozai->stat = 0;
                    if (type == 0) {
                        B3D_DelTexture(D_0064D7B0[sozaiNo].handle);
                        D_0064D718[D_0064D7B0[sozaiNo].handle - 0xA5] = 0;
                    } else if (type == 1) {
                        B3D_DelTextureDictionary(D_0064D7B0[sozaiNo].handle);
                        D_0064D728[D_0064D7B0[sozaiNo].handle - 0x6A] = 0;
                    } else if (type == 2) {
                        B3D_DelAnimation(D_0064D7B0[sozaiNo].handle);
                        D_0064D738[D_0064D7B0[sozaiNo].handle - 2] = 0;
                    } else if (type == 3) {
                        u8 *slots;
                        register s32 handle __asm__("$3");
                        register u8 *entry __asm__("$3");

                        B3D_DelDMorphAnim(D_0064D7B0[sozaiNo].handle);
                        handle = D_0064D7B0[sozaiNo].handle;
                        __asm__ ("la %0, %1" : "=r"(slots) : "i"(D_0064D750), "r"(handle));
                        __asm__ ("" : "+r"(handle), "+r"(slots));
                        __asm__ ("addu %0, %1, %2" : "=r"(entry) : "r"(handle), "r"(slots));
                        *entry = 0;
                    } else {
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_0059B400[sozaiNo])));
                    }
                    D_0064D7B0[sozaiNo].handle = -1;
                }
            } else {
                func_00552458("MEFFECT_SozaiRegistCancel::error");
            }
        }
    }
    return 1;
}

/* from ovl/tmap/work/port/MEFFECT_SozaiDel.c */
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
        group = D_0059C538[effectNo][i];
        if (group == -1) {
            continue;
        }
        for (j = 0; j < 6; j++) {
            sozaiNo = D_0059B920[group][j];
            if (sozaiNo == -1) {
                continue;
            }
            sozai = &D_0064D7B0[sozaiNo];
            if (sozai->stat == 5) {
                if (--sozai->refCount == 0) {
                    type = D_0059B768[sozaiNo];
                    sozai->stat = 0;
                    if (type == 0) {
                        B3D_DelTexture(D_0064D7B0[sozaiNo].handle);
                        D_0064D718[D_0064D7B0[sozaiNo].handle - 0xA5] = 0;
                    } else if (type == 1) {
                        B3D_DelTextureDictionary(D_0064D7B0[sozaiNo].handle);
                        D_0064D728[D_0064D7B0[sozaiNo].handle - 0x6A] = 0;
                    } else if (type == 2) {
                        B3D_DelAnimation(D_0064D7B0[sozaiNo].handle);
                        D_0064D738[D_0064D7B0[sozaiNo].handle - 2] = 0;
                    } else if (type == 3) {
                        B3D_DelDMorphAnim(D_0064D7B0[sozaiNo].handle);
                        D_0064D750[D_0064D7B0[sozaiNo].handle] = 0;
                    } else {
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(D_0059B400[sozaiNo])));
                    }
                    D_0064D7B0[sozaiNo].handle = -1;
                }
            } else {
                func_00552458("MEFFECT_SozaiDel::error \n");
            }
        }
    }
    return 1;
}

/* from ovl/tmap/work/port/MEFFECT_EffectStart.c */
/* Starts a map effect in a free effect slot and returns the slot (-1 when all slots are busy). */
s32 MEFFECT_EffectStart(s32 effectNo)
{
    s32 i;

    for (i = 19; i >= 0; i--) {
        if (D_0064C2C8[i].id == -1) {
            break;
        }
    }
    if (i < 0) {
        func_00552458("EFFECT RUN NO SPACE \n");
        return -1;
    }
    D_0064C2C8[i].id = effectNo;
    D_0064C2C8[i].work[0] = 0;
    return i;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MEFFECT_EffectGetWork);

/* from ovl/tmap/work/port/MEFFECT_EffectDel.c */
/* Frees an effect slot once its effect has finished (state 0xFF); returns -1 while it still runs. */
s32 MEFFECT_EffectDel(s32 slot)
{
    MeffectSlot *effect;

    effect = &D_0064C2C8[slot];
    if (effect->work[0] == 0xFF) {
        effect->id = -1;
        return 1;
    }
    return -1;
}

/* from ovl/tmap/work/port/MEFFECT_GetStat.c */
/* Returns bit 0 when an effect still runs and bit 1 when a material is still loaded or loading. */
s32 MEFFECT_GetStat(void)
{
    s32 stat;
    s32 i;

    stat = 0;
    for (i = 19; i >= 0; i--) {
        if (D_0064C2C8[i].id != -1) {
            stat |= 1;
        }
    }
    for (i = 0x1B1; i >= 0; i--) {
        if (D_0064D7B0[i].stat != 0) {
            stat |= 2;
        }
    }
    return stat;
}

/* from ovl/tmap/work/port/MEFFECT_Term.c */
/* Shuts the map effect system down (complains when effects or materials are still alive). */
s32 MEFFECT_Term(void)
{
    if (MEFFECT_GetStat() != 0) {
        func_00552458("MEFFECT_Term::NG\n");
    }
    SYS_DelTask(D_0064D7AC);
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054EB78);

/* from ovl/tmap/work/port/func_0054EF08.c */
/* Runs a particle map effect: sets the particle up from the effect's materials, follows its position, deletes it on request (0xFE). */
void func_0054EF08(s32 group, MeffectParticleWork *work)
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
            if (D_0064D790[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_0064D790[i] = 1;
            work->particle = i;
            particle = B3D_GetParticle(work->particle);
            fifo = FIFO_GetHandle(DISC_GetFifoId(D_0059B400[D_0059B920[group][0]]));
            texDic = D_0064D7B0[D_0059B920[group][1]].handle;
            B3D_SetParticle(FIFO_GetAddress(fifo), texDic, work->particle);
            anim = D_0059B920[group][2];
            particle->unkC = work->unk1;
            particle->unkA |= 0x11;
            if (anim != -1) {
                particle->unk1C = D_0064D7B0[anim].handle;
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
            func_00552458("particle over \n");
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
        D_0064D790[i] = 0;
        work->stat = 0xFF;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0054F178);

/* from ovl/tmap/work/port/func_0054F550.c */
/* Effect part: one screen sprite whose colour and texture window follow interpolated key frames. */
void func_0054F550(s32 part, MeffectPartWork *work)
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
            if (D_0064D7A0[i] == 0) {
                work->prim[0] = i + 0x6AA;
                D_0064D7A0[i] = 1;
                break;
            }
        }
        if (work->prim[0] >= 0) {
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(work->prim[0]);
            fifo = FIFO_GetHandle(DISC_GetFifoId(D_0059B400[D_0059B920[part][1]]));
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
            quad->unk98 = D_0064D7B0[D_0059B920[part][0]].handle;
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
        handle = FIFO_GetHandle(DISC_GetFifoId(D_0059B400[D_0059B920[part][1]]));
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
        D_0064D7A0[work->prim[0] - 0x6AA] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/tmap/work/port/func_0054FAD0.c */
/* Effect part: a looping animated model (60-frame cycle) with a scrolling texture and node 8 shown in frames 16..57. */
void func_0054FAD0(s32 part, MeffectLoopModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_0064D750[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_0064D750[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_0059B400[D_0059B920[part][0]]))),
                         D_0064D7B0[D_0059B920[part][work->tex + 2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_0064D7B0[D_0059B920[part][1]].handle;
            model->unk58 = 0;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->callback = func_00551EE8;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->time = 0;
            model->matrix->pos = work->pos;
            work->stat = 2;
            work->frame = 0;
        } else {
            func_00552458("model over \n");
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
        D_0064D750[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/tmap/work/port/func_0054FDD0.c */
/* Effect part: an animated model that fades in over 18 frames once started (stat 2), then hides itself again. */
void func_0054FDD0(s32 part, MeffectFadeModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_0064D750[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_0064D750[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_0059B400[D_0059B920[part][0]]))),
                         D_0064D7B0[D_0059B920[part][2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_0064D7B0[D_0059B920[part][1]].handle;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->callback = func_00551FC0;
            model->time = 0;
            model->unk58 = 0;
            model->matrix->pos = work->pos;
            work->stat = 1;
            work->frame = 0;
        } else {
            func_00552458("model over \n");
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
            B3D_ModelSetMaterialAlpha(D_0059CF18[work->frame], work->model, 1);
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
        D_0064D750[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/tmap/work/port/func_00550098.c */
/* Effect part: an animated model that follows the part's position and plays its animation once. */
void func_00550098(s32 part, MeffectAnimModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_0064D750[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_0064D750[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_0059B400[D_0059B920[part][0]]))),
                         D_0064D7B0[D_0059B920[part][work->tex + 1]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->prio = work->prio;
            anim = D_0064D7B0[D_0059B920[part][4]].handle;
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
            func_00552458("model over \n");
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
        D_0064D750[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/tmap/work/port/func_00550308.c */
/* Effect part: the save point model, tinted with the colour of its type, looping a 60-frame animation. */
void func_00550308(s32 part, MeffectSavePointWork *work)
{
    u8 colors[2][4] = { { 0x1F, 0x24, 0xFD, 0xFF }, { 0x1C, 0x5D, 0x13, 0xFF } };
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_0064D750[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_0064D750[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_0059B400[D_0059B920[part][0]]))),
                         D_0064D7B0[D_0059B920[part][2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_0064D7B0[D_0059B920[part][1]].handle;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->callback = func_00552028;
            model->time = 0;
            model->unk58 = 0;
            model->matrix->pos = work->pos;
            if (work->type < 2) {
                B3D_ModelSetMaterialColorInFrame((s32)colors[work->type], 7, work->model, 2);
                B3D_ModelSetMaterialColorInFrame((s32)colors[work->type], 7, work->model, 3);
            } else {
                func_00552458("SAVEPOINT TYPE ERROR \n");
            }
            work->frame = 0;
            work->stat = 2;
        } else {
            func_00552458("model over \n");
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
        D_0064D750[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}

/* from ovl/tmap/work/port/func_005505E8.c */
/* Effect part: a particle system placed with a quaternion rotation, whose emitters are shown/hidden per frame by a key table. */
void func_005505E8(s32 part, MeffectQuatParticleWork *work)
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
            if (D_0064D790[i] == 0) {
                break;
            }
        }
        D_0064D790[i] = 1;
        work->handle = i;
        particle = (MeffectParticle *)B3D_GetParticle(i);
        fifo = FIFO_GetHandle(DISC_GetFifoId(D_0059B400[D_0059B920[part][0]]));
        i = D_0064D7B0[D_0059B920[part][1]].handle;
        B3D_SetParticle(FIFO_GetAddress(fifo), i, work->handle);
        particleFlags = particle->flags | 0x11;
        __asm__ ("" : "+r"(particleFlags));
        anim = D_0059B920[part][3];
        particle->prio = work->prio;
        particle->flags = particleFlags;
        if (anim != -1) {
            animNo = D_0064D7B0[anim].handle;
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
        disp = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_0059B400[D_0059B920[part][2]])));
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
        D_0064D790[i] = 0;
        work->stat = 0xFF;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00550AE8);

/* from ovl/tmap/work/port/func_00551248.c */
/* Runs one frame of a single-part map effect: calls the handler of the effect's first part. */
void func_00551248(s32 slot)
{
    s32 part = D_0059C538[D_0064C2C8[slot].id][0];

    D_0058F680[part](part, D_0064C2C8[slot].work);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005512B0);

/* from ovl/tmap/work/port/func_00551410.c */
/* Effect with seven parts at one position: parts 1-4 restart at frames 13/28/42/1 of a 60-frame cycle. */
void func_00551410(s32 slot)
{
    u8 kind[7] = { 0, 1, 1, 1, 1, 2, 3 };
    MeffectSevenWork *work;
    MeffectModelExWork *ring;
    MeffectObjExWork *flash;
    s32 effectNo;
    s32 handler;
    s32 i;

    effectNo = D_0064C2C8[slot].id;
    work = (MeffectSevenWork *)D_0064C2C8[slot].work;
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
            handler = D_0059C538[effectNo][kind[i]];
            D_0058F680[handler](handler, &work->part[i]);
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
            if (work->frame == D_0059D878[i]) {
                MeffectObjExWork *obj = &work->part[1 + i].obj;
                obj->stat = 2;
                obj->frame = 0;
            }
        }
        for (i = 0; i < sizeof(kind); i++) {
            handler = D_0059C538[effectNo][kind[i]];
            D_0058F680[handler](handler, &work->part[i]);
        }
        work->frame++;
        work->frame = work->frame % 60;
    }
    if (work->stat == 0xFE) {
        for (i = 0; i < sizeof(kind); i++) {
            work->part[i].obj.stat = 0xFE;
            handler = D_0059C538[effectNo][kind[i]];
            D_0058F680[handler](handler, &work->part[i]);
        }
        work->stat = 0xFF;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005517E8);

/* from ovl/tmap/work/port/func_00551978.c */
/* Runs every part handler of the effect in a slot (up to 5 parts, list ends at -1), all on the same work buffer. */
void func_00551978(s32 slot)
{
    u32 i;
    s32 *parts;
    s32 part;

    parts = D_0059C538[D_0064C2C8[slot].id];
    for (i = 0; i < 5 && (part = parts[i]) != -1; i++) {
        D_0058F680[part](part, D_0064C2C8[slot].work);
    }
}

/* from ovl/tmap/work/port/func_00551A48.c */
/* Effect with three parts on nodes 3/11/21 of a unit's model: each part starts and stops at its own frame and follows its node. */
void func_00551A48(s32 slot)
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

    effectNo = D_0064C2C8[slot].id;
    work = (MeffectUnit3Work *)D_0064C2C8[slot].work;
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
                func_00552458("objectID error\n");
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
        D_0058F680[D_0059C538[effectNo][i]](D_0059C538[effectNo][i], &part[i]);
    }
}

/* from ovl/tmap/work/port/func_00551D38.c */
/* Effect on a unit's map model: scales it by the unit's size (units below 0x3FC), follows the model's node 3, then runs its part. */
void func_00551D38(s32 slot)
{
    MeffectUnitWork *work;
    MeffectObjWork *part;
    s32 effectNo;
    s16 unitNo;
    s32 handle;
    B3dMatrix16 *ltm;

    effectNo = D_0064C2C8[slot].id;
    work = (MeffectUnitWork *)D_0064C2C8[slot].work;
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
            func_00552458("objectID error\n");
        }
    }
    if (work->stat == 0xFE) {
        if (part->stat != 0xFF) {
            part->stat = 0xFE;
        }
        work->stat = 0xFF;
    }
    D_0058F680[D_0059C538[effectNo][0]](D_0059C538[effectNo][0], part);
}

/* from ovl/tmap/work/port/func_00551EE8.c */
/* Scales three nodes of a model by the per-frame scale tables (frame number at model+0x5C, first 60 frames only). */
void func_00551EE8(s32 handle)
{
    s32 nodes[3] = { 2, 3, 8 };
    u32 i;
    u32 frame;
    B3dV3d *scales;
    B3dRwFrame *rwFrame;

    frame = *(u32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    for (i = 0; i < 3; i++) {
        scales = D_0058FA70[i];
        rwFrame = B3D_ModelGetFrame(handle, nodes[i]);
        if (rwFrame != NULL && frame < 60) {
            RwFrameScale(rwFrame, &scales[frame], 1);
        }
    }
}

/* from ovl/tmap/work/port/func_00551FC0.c */
/* Scales node 2 of a model by the per-frame scale table (frame number at model+0x5C, first 18 frames only). */
void func_00551FC0(s32 handle)
{
    u32 frame;
    B3dRwFrame *rwFrame;

    frame = *(u32 *)((u8 *)B3D_GetModel(handle) + 0x5C);
    if (frame < 18) {
        rwFrame = B3D_ModelGetFrame(handle, 2);
        if (rwFrame != NULL) {
            RwFrameScale(rwFrame, &D_0059D7A0[frame], 1);
        }
    }
}

/* from ovl/tmap/work/port/func_00552028.c */
/* Pulses two nodes of a model over a 60-frame cycle (scale 1.0 -> 1.05/1.2 -> 1.0, frame number at model+0x5C). */
void func_00552028(s32 handle)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00552178);

/* from ovl/tmap/work/port/func_00552458.c */
/* Debug print stub: takes printf-style arguments and does nothing (output compiled out). */
void func_00552458(const char *fmt, ...)
{
}

/* from ovl/tmap/work/port/MNMF_MapMenuMainBoot.c */
/* Starts the map menu task (once) with the map number, the menu to open and its two parameters. */
void MNMF_MapMenuMainBoot(s32 map, s32 menu, s32 arg8, s32 arg6)
{
    Task *task;
    MnmfMapMenuWork *work;

    if (D_0058FA80 == NULL) {
        task = SYS_RgstTask(func_00552838, sizeof(MnmfMapMenuWork), 100);
        memset(task->state, 0, sizeof(MnmfMapMenuWork));
        work = (MnmfMapMenuWork *)task->state;
        D_0058FA80 = task;
        work->map = map;
        work->menu = menu;
        work->unk8 = arg8;
        work->unk48 = arg6;
    }
}

/* from ovl/tmap/work/port/MNMF_MapMenuMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 MNMF_MapMenuMainQuery(void)
{
    return D_0058FA80 != NULL;
}

/* from ovl/tmap/work/port/MNMF_MapMenuMainBreak.c */
/* Aborts the map menu task: resets its sub windows when the menu is active, then deletes the task. */
void MNMF_MapMenuMainBreak(void)
{
    if (D_0058FA80 != NULL) {
        if (((MnmfMapMenuWork *)D_0058FA80->state)->active != 0) {
            func_6A8258();
            func_6A9FD0();
            func_6ABA40();
            func_6BAAC8();
            func_6BAFE8();
            TMENU_StatusWinReset();
            func_6A6EB0();
        }
        SYS_DelTask(D_0058FA80);
        D_0058FA80 = NULL;
    }
}

/* from ovl/tmap/work/port/MNMF_MapMenuMsgInit.c */
/* Creates message window 1 for the map menu: callbacks, flags, the two message files, speed, colours and region. */
void MNMF_MapMenuMsgInit(void)
{
    s32 sysMsg;
    s32 msg;

    MSF_MsgCreate(1, 0, D_0058FD30, 0);
    MSF_MsgSetInsertCallBack(1, func_005595D0);
    MSF_MsgSetAnimCallBack_Wnd(1, EVMF_MsgAnimCallBack);
    MSF_MsgSetAnimCallBack_Pgcur(1, EVMF_MsgAnimCallBack_Pgcur);
    MSF_MsgSetFlag(1, 0x20800000, 0);
    msg = EVMF_GetMsgAddr(&sysMsg);
    MSF_MsgAdd(1, sysMsg, 1);
    MSF_MsgAdd(1, msg, 1);
    MSF_MsgSetSpaceSize(1, 6, 12);
    MNMF_MapMenuMsgSpeed();
    MSF_MsgSetSpkColor(1, D_0059DAB8);
    MSF_MsgSetRegion(1, 0x1C, 0x12, 0x1C8, 0x19C);
    MSF_MsgSetRegionFlag(1, 0x2400);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MNMF_MapMenuMsgExit);

/* from ovl/tmap/work/port/MNMF_MapMenuMsgSpeed.c */
/* Sets the map menu's message speed from the message-speed option of the save data. */
void MNMF_MapMenuMsgSpeed(void)
{
    MSF_MsgSetSpeed(1, EVMA_msg_speed[*(u8 *)0x01FFF573]);
}

/* from ovl/tmap/work/port/MNMF_GSysMenuMainBoot.c */
/* Starts the system menu task (once) with the menu to open and its parameter. */
void MNMF_GSysMenuMainBoot(s32 menu, s32 param)
{
    Task *task;
    MnmfGSysMenuWork *work;

    if (D_0058FA84 == NULL) {
        task = SYS_RgstTask(func_00559698, sizeof(MnmfGSysMenuWork), 100);
        memset(task->state, 0, sizeof(MnmfGSysMenuWork));
        work = (MnmfGSysMenuWork *)task->state;
        D_0058FA84 = task;
        work->menu = menu;
        work->param = param;
    }
}

/* from ovl/tmap/work/port/MNMF_GSysMenuMainQuery.c */
/* System menu state: 0 = not running, 2 = waiting (flag 0x8000 set), 1 = running. */
s32 MNMF_GSysMenuMainQuery(void)
{
    if (D_0058FA84 != NULL) {
        if (((MnmfGSysMenuWork *)D_0058FA84->state)->flags & 0x8000) {
            return 2;
        }
        return 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MNMF_GSysMenuMainStockIndex);

/* from ovl/tmap/work/port/MNMF_GSysMenuMainSend.c */
/* Resumes the system menu (clears the wait flag), or closes its window and deletes the task. */
void MNMF_GSysMenuMainSend(s32 resume)
{
    MnmfGSysMenuWork *work;

    if (D_0058FA84 != NULL) {
        work = (MnmfGSysMenuWork *)D_0058FA84->state;
        if (resume) {
            work->flags &= 0x7FFF;
        } else {
            GMENU_WinClose();
            SYS_DelTask(D_0058FA84);
            D_0058FA84 = NULL;
        }
    }
}

/* from ovl/tmap/work/port/func_00552838.c */
/* Map menu task: runs the handler of the current mode until one ends the frame, then plays a delayed sound. */
void func_00552838(Task *task)
{
    MnmfMapMenuWork *work;

    do {
        work = (MnmfMapMenuWork *)task->state;
    } while (D_00590140[work->mode](work) != 1);

    if (work->unk56 != 0) {
        if (--work->unk56 == 0) {
            SNDDRV_StartSound(work->unk58);
        }
    }
}

/* from ovl/tmap/work/port/func_005528C8.c */
/* Map menu mode 0: sets up the menu windows once, then switches to the mode of the requested menu. */
s32 func_005528C8(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        func_6A8120();
        func_6A9E50();
        func_6AB678();
        func_6BA9B0();
        func_6BAE80();
        TMENU_StatusWinInit();
        func_6A6610();
        work->step++;
    case 1:
        if (D_00590198[work->menu] != 0x11) {
            func_6A6620(-1, NULL);
        }
        work->unk44 = 1;
        work->unk1E = 8;
        work->unkA = 0;
        work->mode = D_00590198[work->menu];
        work->step = 0;
        return 0;
    }
    return 1;
}

/* from ovl/tmap/work/port/func_005529B0.c */
/* Map menu exit mode: restores what the menu changed (per the flags), then deletes the menu task. */
s32 func_005529B0(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        if (!(work->unk40 & 0x20)) {
            func_6A6E88();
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
        SYS_DelTask(D_0058FA80);
        D_0058FA80 = NULL;
        break;
    }
    return 1;
}

/* from ovl/tmap/work/port/func_00552A60.c */
/* Map menu shop mode: opens the shop menu, waits for a choice and opens the chosen list or leaves. */
s32 func_00552A60(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case -1:
        func_00556C18(work);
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
            func_00557748(work, 1);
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
        if (func_00556B90(work)) {
            if (work->unk20 == 1 && work->unk24 != 5) {
                func_00552C58(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 5) {
                func_005579D8(work);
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

/* from ovl/tmap/work/port/func_00552C58.c */
/* Opens the list chosen in the shop menu (MS lists 0-3, pilot list 4), shows its message and switches mode. */
void func_00552C58(MnmfMapMenuWork *work, s32 list)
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
        func_00557748(work, 0);
        break;
    case 4:
        PilotList_Open(0, 3);
        msg = 10;
        mode = 7;
        func_00557748(work, 0);
        break;
    }
    work->unkC = list;
    msg += (work->unk42 >> list) & 1;
    MSF_MsgOn(work->unk44, work->unk48 + msg);
    work->mode = mode;
    work->step = 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00552D58);

/* from ovl/tmap/work/port/func_005532E0.c */
/* Shows the status values of the selected unit, or the values it would have with part itemNo in the current slot. */
void func_005532E0(BmapPartsShopWork *work, s32 arg1, s32 itemNo)
{
    s32 status[7];
    TownPartsHenkoParam param;
    s32 out[8];
    u16 buf[16];
    s32 chara;
    register s16 msNo;

    func_00557E18(work->chara, arg1, itemNo, status);
    if (itemNo >= 0 && func_00558088(work->chara, work->slot, itemNo, NULL) == -1) {
        func_00558368(work, work->chara, work->slot, itemNo, buf, 0, 0, 1);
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
    func_6A9F30((s16)status[6], (s16)status[0], (s16)status[5], (s16)status[1], (s16)status[3], (s16)status[2], (s16)status[4]);
}

/* from ovl/tmap/work/port/func_00553418.c */
/* Parts shop state machine: pick a unit, open its parts list, try on and buy parts. */
s32 func_00553418(BmapPartsShopWork *work)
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
        if (func_00556D88(work)) {
            s32 result = work->result;
            if (result == 1) {
                work->chara = work->cursor;
                if (work->cancel < 0) {
                    MSList_Bright(50);
                    param.no = work->chara;
                    param.arg = 0xFFFF;
                    func_6BA9D0(0x25, &param);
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
                func_00557648(work);
                ShopMenu_Disp(0);
                MSF_MsgOff(work->msgId);
                return 1;
            } else {
                return 1;
            }
        }
        break;
    case 12:
        func_6BAA78(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        func_6BAA58();
        MSList_Bright(100);
        goto resume;
    case 1:
        func_00557028(work);
        if (work->result == 2) {
            TMENU_StatusWinClose();
            work->state = 0;
            func_00557618(work);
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
        func_6AB688(work->chara, 8, 0x38, 1);
        func_6A9E60(work->chara, 8, 0x12B, 1);
        func_005532E0(work, -1, -1);
        func_00557510(work, 1);
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(0);
        func_6A6990(0x3C, NULL);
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

        func_6AB7B0(&work->result);
        msg = work->cursor - 3;
        if (msg < 0) {
            msg = 0;
        }
        func_6A6990(msg + 0x3C, NULL);
        func_005532E0(work, -1, -1);
        func_00557170(work);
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
            func_005577D8(work);
            return 1;
        } else if (result == 5 || result == 6) {
            func_005575A8(work);
            func_6AB758(work->chara);
            func_6A9F60(work->chara);
            func_005532E0(work, -1, -1);
            return 1;
        } else if (result == 10) {
            func_6BAEA0(0x24, NULL);
            SosaGuide_Close();
            MSList_Suspend(1);
            func_6AB9D0();
            func_6A9F78();
            work->state = 11;
        } else {
            return 1;
        }
        break;
    }
    case 5:
        itemNo = PartsList_GetSelectItem();
        func_6A6990(func_00556B08(itemNo), NULL);
        func_005532E0(work, -1, itemNo);
        if (func_005571D0(work)) {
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
                    error = func_00558088(character, work->slot, (u16)item, arg);
                }
                work->errMsg = error;
                work->flags &= ~1;
                if (work->errMsg == -1) {
                    work->flags2 |= 2;
                    work->errMsg = func_00558368(work, work->chara, work->slot, work->itemNo, items, 1, 0, 0);
                    if (work->errMsg == -1) {
                        goto refresh;
                    }
                    work->flags |= 1;
                }
                PartsList_SetBright(50);
                func_6BA9D0(work->errMsg, (BmapMsgParam *)items);
                work->state = 6;
            } else if (result == 2) {
            close:
                PartsList_Close();
            back:
                func_6AB9E8();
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
        func_6BAA78(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        PartsList_SetBright(100);
        func_6BAA58();
        if (work->flags & 1) {
            func_00558368(work, work->chara, work->slot, work->itemNo, NULL, 1, 1, 0);
        refresh:
            MSDispWindow_Refresh();
            func_005532E0(work, -1, -1);
            goto close;
        }
        PartsInfoPanel_Suspend(0);
        work->state = 5;
        break;
    case 7:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        func_6ABA18();
        func_6A9FA8();
        func_00557568(work);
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
        func_6A6990(D_00590110[work->unk6].msg[work->unkC], NULL);
        FMAP_TaskDispOn();
        SWEF_FadeIn(0x30, 1, 0);
        ESEF_LFilterSetDispChunk(1);
        func_00557618(work);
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
        func_6BAF70(&work->result);
        if (work->result != 1 && work->result != 2) {
            return 1;
        }
        func_6BAF50();
        func_6A9F90();
        if (work->result == 1) {
            work->unk56 = 6;
            work->unk58 = 0x100;
            func_00558820(work);
            func_005532E0(work, -1, -1);
        }
        goto back;
    }
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00553B50);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00553FC8);

/* from ovl/tmap/work/port/func_00554238.c */
/* Map menu pilot list step: pick a pilot, then an MS to put it in (swap pilots between MS, reloading models if needed). */
s32 func_00554238(MnmfMapMenuWork *work)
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
        if (func_00556E88(work) == 0) {
            break;
        }
        result = work->unk20;
        if (result == 1) {
            work->unk10 = work->unk24;
            if (work->unk28 < 0) {
                PilotList_Bright(50);
                pilotParam.no = work->unk10;
                pilotParam.arg = 0xFFFF;
                func_6BA9D0(0x28, &pilotParam);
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
            TMENU_StatusWinOpen(func_00557A48(work->unk10));
            func_005576A8(work);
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
        func_6BAA78(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BAA58();
            PilotList_Bright(100);
            PilotList_Suspend(0);
            work->step = 0;
            break;
        }
        return 1;
    case 1:
        func_00557028(work);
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
            func_00557618(work);
            work->step = 2;
            msg = 12;
            goto msg_on;
        } else {
        pilot_resume:
            func_00557678(work);
            work->step = 0;
            msg = (work->unk42 & 0x10) ? 11 : 10;
            goto msg_on;
        }
    case 2:
        if (func_00556D88(work) == 0) {
            break;
        }
        if (work->unk20 == 1) {
            work->unkE = work->unk24;
            if (work->unk28 < 0) {
                MSList_Bright(50);
                msParam.no = work->unkE;
                msParam.arg = 0xFFFF;
                func_6BA9D0(0x29, &msParam);
                work->step = 7;
                break;
            }
            work->unk50 = func_005592F8(work->unkE);
            if (work->unk50 == -1) {
                if (work->unkE < 0 && func_00559390(work->unk10) != 0) {
                    MSList_Bright(50);
                    swapParam.no = work->unkE;
                    swapParam.arg = 0xFFFF;
                    func_6BAEA0(0x23, &swapParam);
                    work->step = 4;
                    break;
                }
            swap:
                work->unk42 |= 0x10;
                if (func_00557D30(work->unk10) == 0) {
                    work->unk4E = 1;
                }
                if (func_00557D30(work->unkE) == 0) {
                    work->unk4E = 1;
                }
                swapResult = func_00559348(work->unk10, work->unkE);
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
                selection = D_0058FA88;
                __asm__ ("" : "+r"(selection));
                D_0058FA88[0] = pilot;
                __asm__ ("" : : "r"(selection));
                /* Fetch the selected pilot between forming and writing the message address. */
                msg = 13;
                __asm__ ("lui %0, %%hi(D_0064E540)" : "=r"(msgBase) : "r"(msg));
                __asm__ ("lh %0, %1" : "=r"(selectedPilot) : "m"(work->unk10), "r"(msgBase));
                __asm__ volatile ("sw %0, %%lo(D_0064E540)(%1)" : : "r"(msg), "r"(msgBase) : "memory");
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
            func_00557648(work);
            work->unk40 |= 0x800;
            goto status_open;
        }
        return 1;
    case 7:
        func_6BAA78(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BAA58();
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
        func_6BAF70(&work->unk20);
        if ((u32)(work->unk20 - 1) < 2) {
            func_6BAF50();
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
        MSF_MsgOn(work->unk44, work->unk48 + D_0064E540);
        work->step = 3;
        break;
    }
    return 1;
}

/* from ovl/tmap/work/port/func_00554790.c */
/* Map menu MS/pilot shop mode: opens the shop menu, waits for a choice and opens the MS or pilot list, or leaves. */
s32 func_00554790(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case -1:
        func_00556C18(work);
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
            func_00557748(work, 1);
        }
        work->unkA = 1;
        MSF_MsgOn(work->unk44, work->unk48 + (work->unk42 != 0));
        work->step++;
        break;
    case 1:
        ShopMenu_Suspend(0);
        work->step++;
    case 2:
        if (func_00556B90(work)) {
            if (work->unk20 == 1 && work->unk24 != 2) {
                func_00554998(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 2) {
                func_005579D8(work);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00554998);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00554A50);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00554D80);

/* from ovl/tmap/work/port/func_00555080.c */
/* Inn (yadoya) mode: opens the inn menu, waits for a choice and runs it or leaves. */
s32 func_00555080(MnmfMapMenuWork *work)
{
    s32 credit[2];

    switch (work->step) {
    case -1:
        func_00556C18(work);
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
            func_00557748(work, 1);
        }
        work->unkA = 1;
        MSF_MsgOn(work->unk44, work->unk48);
        work->step++;
        break;
    case 1:
        ShopMenu_Suspend(0);
        work->step++;
    case 2:
        if (func_00556B90(work)) {
            if (work->unk20 == 1 && work->unk24 != 5) {
                func_005552C0(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 5) {
                func_005579D8(work);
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

/* from ovl/tmap/work/port/func_005552C0.c */
/* Starts the inn menu entry chosen (stay, rest, leave, add/remove guests), shows its message and switches mode. */
void func_005552C0(MnmfMapMenuWork *work, s32 menu)
{
    s32 msg;
    s32 mode;

    switch (menu) {
    case 0:
        msg = 0;
        if (func_00559420(work->unk8)) {
            msg = 1;
            mode = 12;
            goto confirm;
        }
        break;
    case 1:
        msg = 1;
        if (func_00559468(work->unk8)) {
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
        func_00557748(work, 0);
        break;
    }
    work->unkC = menu;
    if (msg >= 0) {
        MSF_MsgOn(work->unk44, work->unk48 + msg);
    }
    work->mode = mode;
    work->step = 0;
}

/* from ovl/tmap/work/port/func_005553F8.c */
/* Map menu save mode: confirms, fades out, waits for the jingle, then runs the save confirmation and returns to the map. */
s32 func_005553F8(MnmfMapMenuWork *work)
{
    s32 stat;

    switch (work->step) {
    case 0:
        if (func_00556C98(work)) {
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
            func_005594B0(work->unk8);
            work->unk54 = 60;
            work->step = 2;
        }
        break;
    case 2:
        if (SNDDRV_GetStat(0x45) == 4) {
            if (EvtGetHensu(0x12) != -1) {
                work->unk40 |= 0x80;
                func_005579D8(work);
                MSF_MsgOff(work->unk44);
                work->step = 0;
                work->mode = 1;
                return 0;
            }
            if (CMMV_hbgm_plane >= 0) {
                SNDDRV_StartSound(CMMV_hbgm_plane);
            }
            SWEF_FadeIn(0xFF, 1, 0);
            func_00557968(work, 1);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00555688);

/* from ovl/tmap/work/port/func_00555918.c */
/* Map menu game-save mode: stores the player position in the save data, runs the save screen and returns to the menu. */
s32 func_00555918(MnmfMapMenuWork *work)
{
    FmapPlayerWork *player;
    s16 fmapNo;
    u16 kind;
    GlbData *glb;

    switch (work->step) {
    case 0:
        if (SWEF_FadeSync() == 0) {
            if (!(work->unk40 & 0x40)) {
                func_00557968(work, 1);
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
                func_005578E8(work, 1);
                ShopMenu_Bright(100);
                func_6A6990(D_00590110[work->menu].msg[work->unkC], NULL);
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

/* from ovl/tmap/work/port/func_00555B10.c */
/* Map menu "remove member" mode: picks a party member, confirms and removes it, or shows its status. */
s32 func_00555B10(MnmfMapMenuWork *work)
{
    s32 i;
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_00556F58(work)) {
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
                    D_0058FA88[0] = work->unk10;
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
                TMENU_StatusWinOpen(func_00557A48(work->unk10));
                func_00557708(work, 1);
                work->unk40 |= 0x100;
                MSF_MsgOff(work->unk44);
                work->step = 1;
            }
        }
        break;
    case 1:
        func_00557028(work);
        if (work->unk20 == 2) {
            TMENU_StatusWinClose();
            work->unk40 &= ~0x100;
        back:
            func_005576D8(work);
            MSF_MsgOn(work->unk44, work->unk48 + 3);
            func_6A6990(0x34, NULL);
            work->step = 0;
        }
        break;
    case 2:
        if (func_00556C98(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (func_00559560(work->unk10) == 0) {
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

/* from ovl/tmap/work/port/func_00555DF0.c */
/* Map menu "add member" mode: picks a character, confirms and adds it to the party, or shows its status. */
s32 func_00555DF0(MnmfMapMenuWork *work)
{
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_00556F58(work)) {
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
                D_0058FA88[0] = work->unk10;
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
                TMENU_StatusWinOpen(func_00557A48(work->unk10));
                func_00557708(work, 1);
                work->unk40 |= 0x100;
                MSF_MsgOff(work->unk44);
                work->step = 1;
            }
        }
        break;
    case 1:
        func_00557028(work);
        if (work->unk20 == 2) {
            TMENU_StatusWinClose();
            work->unk40 &= ~0x100;
        back:
            func_005576D8(work);
            MSF_MsgOn(work->unk44, work->unk48 + 6);
            func_6A6990(0x35, NULL);
            work->step = 0;
        }
        break;
    case 2:
        if (func_00556C98(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                func_005595A0(work->unk10);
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

/* from ovl/tmap/work/port/func_00556048.c */
/* Map menu shop-counter mode: blur-in effect, opens the shop menu, waits for a choice and opens the chosen sub menu or leaves. */
s32 func_00556048(MnmfMapMenuWork *work)
{
    s32 i;

    switch (work->step) {
    case -1:
        func_00556C18(work);
        if (--work->unk1E == 0) {
            work->step = 3;
        }
        break;
    case 0:
        if (work->unkA == 0) {
            for (i = 0; i < 6; i++) {
                if (func_691600(i) == 1) {
                    func_6917D0(i, func_691700(i) - func_691678(i));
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
                func_6A6620(-1, NULL);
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
        if (func_00556B90(work)) {
            if (work->unk20 == 1 && work->unk24 != 5) {
                func_005562F0(work, work->unk24);
                ShopMenu_Bright(50);
            } else if (work->unk20 == 2 || work->unk24 == 5) {
                func_005579D8(work);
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

/* from ovl/tmap/work/port/func_005562F0.c */
/* Map menu: switches to sub menu `menu` (opens the member list or fades out first), shows its help message. */
void func_005562F0(MnmfMapMenuWork *work, s32 menu)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005563E0);

/* from ovl/tmap/work/port/func_005565C0.c */
/* Map menu "remove member" mode (shop variant): picks a party member, confirms and removes it, or shows its status. */
s32 func_005565C0(MnmfMapMenuWork *work)
{
    s32 i;
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_00556F58(work)) {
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
                    D_0058FA88[0] = work->unk10;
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
                TMENU_StatusWinOpen(func_00557A48(work->unk10));
                func_00557708(work, 1);
                work->unk40 |= 0x100;
                MSF_MsgOff(work->unk44);
                work->step = 1;
            }
        }
        break;
    case 1:
        func_00557028(work);
        if (work->unk20 == 2) {
            TMENU_StatusWinClose();
            work->unk40 &= ~0x100;
        back:
            func_005576D8(work);
            MSF_MsgOn(work->unk44, work->unk48 + 3);
            work->step = 0;
        }
        break;
    case 2:
        if (func_00556C98(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (func_00559560(work->unk10) == 0) {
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

/* from ovl/tmap/work/port/func_00556890.c */
/* Map menu "add member" mode (shop variant): picks a member, confirms and adds it (reloading the MS models if needed), or shows its status. */
s32 func_00556890(MnmfMapMenuWork *work)
{
    s32 msg;

    switch (work->step) {
    case 0:
        if (func_00556F58(work)) {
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
                D_0058FA88[0] = work->unk10;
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
                TMENU_StatusWinOpen(func_00557A48(work->unk10));
                func_00557708(work, 1);
                work->unk40 |= 0x100;
                MSF_MsgOff(work->unk44);
                work->step = 1;
            }
        }
        break;
    case 1:
        func_00557028(work);
        if (work->unk20 == 2) {
            TMENU_StatusWinClose();
            work->unk40 &= ~0x100;
        back:
            func_005576D8(work);
            MSF_MsgOn(work->unk44, work->unk48 + 6);
            work->step = 0;
        }
        break;
    case 2:
        if (func_00556C98(work)) {
            Kakunin2_Close();
            if (work->unk20 == 1) {
                if (func_00557D30(work->unk10) == 0) {
                    work->unk4E = 1;
                }
                func_005595A0(work->unk10);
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

/* from ovl/tmap/work/port/func_00556B08.c */
/* Returns the message number of the name of item `itemNo` (by item kind), or -1 for no item. */
s32 func_00556B08(s32 itemNo)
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

/* from ovl/tmap/work/port/func_00556B90.c */
/* Shop menu step: updates the help message; once the menu is decided stores the button (1 = ok with cursor row, 0 = cancel, else -1); returns 1 then. */
s32 func_00556B90(MnmfMapMenuWork *work)
{
    s32 pos;
    s32 stat;
    s32 button;

    pos = func_00556C18(work);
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

/* from ovl/tmap/work/port/func_00556C18.c */
/* Shop menu: shows the help message of the item under the cursor (row 5 maps to the menu's own entry), returns the cursor row. */
s32 func_00556C18(MnmfMapMenuWork *work)
{
    s32 pos;

    pos = ShopMenu_GetCurosrPos();
    if (pos == 5) {
        pos = D_00590110[work->menu].unk4;
    }
    func_6A6990(D_00590110[work->menu].msg[pos], NULL);
    return pos;
}

/* from ovl/tmap/work/port/func_00556C98.c */
/* Parts shop: waits for the yes/no confirmation; result 1 = yes, 2 = no or cancelled; returns 1 once decided. */
s32 func_00556C98(BmapPartsShopWork *work)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00556D10);

/* from ovl/tmap/work/port/func_00556D88.c */
/* Parts shop MS list step: help message; triangle (3) or ok (1, with MS number and whether it can be chosen) or cancel; returns 1 once decided. */
s32 func_00556D88(BmapPartsShopWork *work)
{
    s32 stat;
    s32 button;

    func_6A6990(D_00590110[work->unk6].msg[work->unkC], NULL);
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

/* from ovl/tmap/work/port/func_00556E88.c */
/* Pilot list step: triangle (3) or ok (1, with character number and whether it can be chosen) or cancel; returns 1 once decided. */
s32 func_00556E88(MnmfMapMenuWork *work)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00556F58);

/* from ovl/tmap/work/port/func_00557028.c */
/* Status window step: shows the help message of the selected entry; L1/R1 (5/6) switch to the previous/next character. */
void func_00557028(BmapPartsShopWork *work)
{
    TMENU_StatusWinGetInfo((KakuninWinInfo *)&work->result);
    func_6A6990(work->cursor + 8, NULL);
    if (sys_padTrig[0] & 0xC) {
        if (sys_padTrig[0] & 4) {
            work->result = 5;
        } else {
            work->result = 6;
        }
        func_005575A8(work);
        TMENU_StatusWinChangeChara(work->chara);
        func_005532E0(work, -1, -1);
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005570A8);

/* from ovl/tmap/work/port/func_00557170.c */
/* Parts list step: triangle (3), L1/R1 (5/6, then calls func_6AEB68) or the list's own result. */
void func_00557170(BmapPartsShopWork *work)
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
        func_6AB9E8();
    } else {
        func_6AB7B0(&work->result);
    }
}

/* from ovl/tmap/work/port/func_005571D0.c */
/* Polls the parts list: once it has finished, stores the result (1 = item chosen, 2 = cancelled, -1 = other). */
s32 func_005571D0(BmapPartsShopWork *work)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00557250);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00557318);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00557398);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00557498);

/* from ovl/tmap/work/port/func_00557510.c */
/* Opens the MS display window for the current unit and the button guide. */
void func_00557510(BmapPartsShopWork *work, s32 on)
{
    MSDispWindow_Open(3);
    MSDispWindow_SetUnitNo(work->chara);
    MSDispWindow_Rotation(on);
    work->flags |= 0x2000;
    SosaGuide_Open(3);
}

/* from ovl/tmap/work/port/func_00557568.c */
/* Closes the MS display window and, if it was opened with it, the button guide. */
void func_00557568(BmapPartsShopWork *work)
{
    MSDispWindow_Close();
    if (work->flags & 0x2000) {
        work->flags &= ~0x2000;
        SosaGuide_Close();
    }
}

/* from ovl/tmap/work/port/func_005575A8.c */
/* Takes the selected character (pilot or member list) or MS from the active list and shows it in the MS window. */
void func_005575A8(BmapPartsShopWork *work)
{
    if (work->flags & 0x400) {
        work->chara = work->unk10 = PilotList_GetCharNo();
    } else if (work->flags & 0x100) {
        work->chara = work->unk10 = MemberList_GetCharaNo();
    } else {
        work->chara = MSList_GetMSNo();
    }
    MSDispWindow_SetUnitNo(work->chara);
}

/* from ovl/tmap/work/port/func_00557618.c */
/* Shows the MS list, resumes it and sets button mode 1. */
void func_00557618(BmapPartsShopWork *work)
{
    MSList_Disp(1);
    MSList_Suspend(0);
    MSList_ButtonMode(1);
}

/* from ovl/tmap/work/port/func_00557648.c */
/* Hides the MS list, keeps it active and sets button mode 2. */
void func_00557648(BmapPartsShopWork *work)
{
    MSList_Disp(0);
    MSList_Suspend(0);
    MSList_ButtonMode(2);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00557678);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005576A8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005576D8);

/* from ovl/tmap/work/port/func_00557708.c */
/* Hides the member list, optionally resumes it, and sets its button mode to 2. */
void func_00557708(MnmfMapMenuWork *work, s32 resume)
{
    MemberList_Disp(0);
    if (resume) {
        MemberList_Suspend(0);
    }
    MemberList_ButtonMode(2);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00557748);

/* from ovl/tmap/work/port/func_005577D8.c */
/* Toggles the control guide (flag 0x2000) with a sound. */
void func_005577D8(MnmfMapMenuWork *work)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00557848);

/* from ovl/tmap/work/port/func_005578E8.c */
/* Shows the shop menu again, restores the status display and optionally the help message. */
void func_005578E8(MnmfMapMenuWork *work, s32 help)
{
    ShopMenu_Disp(1);
    ShopMenu_Refresh();
    if (work->menu == 5) {
        if (work->map == 1) {
            func_00557748(work, 1);
        }
    }
    if (help) {
        func_6A6620(-1, 0);
        work->unk40 &= ~0x20;
    }
}

/* from ovl/tmap/work/port/func_00557968.c */
/* Hides the shop menu and its message, the status display and optionally the help message. */
void func_00557968(MnmfMapMenuWork *work, s32 help)
{
    MSF_MsgOff(work->unk44);
    ShopMenu_Disp(0);
    if (work->map == 1) {
        func_00557748(work, 0);
    }
    if (help) {
        func_6A6E88();
        work->unk40 |= 0x20;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005579D8);

/* from ovl/tmap/work/port/func_00557A38.c */
/* Returns the first word of the global game data. */
s32 func_00557A38(void)
{
    return GLB_DATA->unk0;
}

/* from ovl/tmap/work/port/func_00557A48.c */
/* Identity helper: returns its argument unchanged. */
s32 func_00557A48(s32 value)
{
    return value;
}

/* from ovl/tmap/work/port/func_00557A50.c */
/* Returns byte `slot` (unk12..unk15) of a unit record: negative numbers are stock units (~no), others party units. */
u8 func_00557A50(s32 unitNo, s32 slot)
{
    s32 index = unitNo;
    if (unitNo < 0) index = -1 - unitNo;
    if (unitNo < 0) {
        return (&GLB_DATA->unkBD8[index].unk12)[slot];
    }
    return (&GLB_DATA->unk1DA8[index].unk12)[slot];
}

/* from ovl/tmap/work/port/func_00557A98.c */
/* Returns the type of equipment slot `slot` of party unit `unitNo`, or -1 for a negative unit number. */
s32 func_00557A98(s32 unitNo, s32 slot)
{
    if (unitNo < 0) {
        return -1;
    }
    return GLB_DATA->unk1DA8[unitNo].unk22[slot].type;
}

/* from ovl/tmap/work/port/func_00557AD0.c */
/* Returns the part number of equipment slot `slot` of party unit `unitNo`, or 0xFFFF for a negative unit number. */
u16 func_00557AD0(s32 unitNo, s32 slot)
{
    if (unitNo < 0) {
        return 0xFFFF;
    }
    return GLB_DATA->unk1DA8[unitNo].unk22[slot].part;
}

/* from ovl/tmap/work/port/func_00557B08.c */
/* Copies the 9 part numbers of a unit (negative: stock unit ~no) into `parts` and counts them per kind in `counts`. */
void func_00557B08(s32 unitNo, s32 *parts, u8 *counts)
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

/* from ovl/tmap/work/port/func_00557C90.c */
/* Checks whether part `itemNo` still fits in the 4 slots of `parts` when slot `skip` is replaced (sizes in unk1). */
s32 func_00557C90(s32 *parts, s32 skip, s32 itemNo)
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

/* from ovl/tmap/work/port/func_00557D30.c */
/* Returns the party slot (0..5) whose member record holds unit `unitNo`, or -1 if none. */
s32 func_00557D30(s32 unitNo)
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

/* from ovl/tmap/work/port/func_00557DD0.c */
/* Returns entry `index` of the MS upgrade cost table computed for unit `no` (shop number passed as s8). */
s32 func_00557DD0(s32 shopNo, s32 no, s32 index)
{
    s32 cost[4];

    TownNaibu_MsKyokaCostLevel((s16)no, (s8)shopNo, cost);
    return cost[index];
}

/* from ovl/tmap/work/port/func_00557E18.c */
/* Fills a unit's (no >= 0) or stocked MS's (~no) status values; with preview < 0 also the values one upgrade of `kind` (0 HP, 1 attack, 2 mobility) would give. */
void func_00557E18(s32 no, s32 kind, s32 preview, s32 *status)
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
    func_69BE30(msNo, 0, status, stock);
    if (preview < 0 && kind >= 0 && func_00557A50(no, kind) + 1 < 9) {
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

/* from ovl/tmap/work/port/func_00557F20.c */
/* Buys one upgrade of `kind` (0 HP, 1 attack, 2 mobility) for a unit (no >= 0) or stocked MS (~no); returns whether a further upgrade is still possible. */
s32 func_00557F20(s32 shop, s32 no, s32 kind)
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
        level = func_00557A50(no, i);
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
    level = func_00557A50(no, kind);
    if (level >= 8) {
        return 0;
    }
    total++;
    return total < limit;
}

/* from ovl/tmap/work/port/func_00558088.c */
/* Checks whether item `itemNo` can be put into equipment slot `slot` of a unit: returns -1 if fine, else a message number (0x18 no room, 0x19-0x1C pair conflict, 0x1D/0x1E pair complete); out gets the item and its paired item. */
s32 func_00558088(s32 unitNo, s32 slot, s32 itemNo, u16 *out)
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
        func_00557B08(unitNo, items, (u8 *)kindCount);
        if (func_00557C90(items, slot, itemNo) == 0) {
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

/* from ovl/tmap/work/port/func_00558368.c */
/* Puts item `itemNo` into equipment slot `slot` of a unit (0xFFFF takes the part off). Returns -1, or a message number for a conflict (out[] lists the items involved); with force the change is made anyway (conflicting parts are taken off), checkOnly only checks. */
s32 func_00558368(BmapPartsShopWork *work, s32 chara, s32 slot, s32 itemNo, u16 *out, s32 redraw, s32 force, s32 checkOnly)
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
    func_00557B08(chara, parts, counts);
    if (itemNo == 0xFFFF) {
        if (parts[slot] == itemNo) {
            return -1;
        }
        for (i = 0; i < 6; i++) {
            switch (func_00557A98(chara, i)) {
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
            part = func_00557AD0(chara, i);
            if (part != 0xFFFF) {
                equip = &GLB_EQUIP_TBL[GLB_DATA->unk22FC[part].unk20];
                equipBits = equip->unk10;
                equipKind = equip->unkE;
                switch (func_00557A98(chara, i)) {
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
                if (func_69B938(equipBits, itemNo, 0xFFFF, itemNo, hand) >= 0) {
                    if (out != NULL && count < 8) {
                        out[count] = part;
                        count++;
                    }
                    if ((work->flags & 1) && force != 0 && out == NULL) {
                        removed[i].type = func_00557A98(chara, i);
                        removed[i].part = part;
                    }
                    result = 0x1F;
                }
            }
        }
        for (i = 0; i < 6; i++) {
            if (removed[i].part != 0xFFFF) {
                for (j = 0; j < 6; j++) {
                    part = func_00557AD0(chara, j);
                    if (part != 0xFFFF && part == removed[i].part && func_00557A98(chara, j) == removed[i].type) {
                        func_698118(func_00557D30(msNo), j);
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

/* from ovl/tmap/work/port/func_00558820.c */
/* Auto-equip: take off everything, then equip the best owned part for every slot of the unit. */
void func_00558820(BmapPartsShopWork *work)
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
                    func_698118(func_00557D30(unitNo), i);
                }
            }
        }
    }
    for (i = 8; i >= 0; i--) {
        func_00558368(work, work->chara, i, 0xFFFF, NULL, 0, 1, 0);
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
        if ((s8)GLB_DATA->unk7B2[itemNo] <= func_00558CF8(itemNo)) {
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
            func_00558368(work, work->chara, best[i].slot, best[i].itemNo, NULL, 0, 0, 0);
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
            if ((s8)GLB_DATA->unk7B2[itemNo] <= func_00558CF8(itemNo)) {
                continue;
            }
            score = (s16)info->unk2 + (s16)info->unk6 + (s16)info->unk8 + (s16)info->unkA + (s16)info->unkC + (s8)info->unk4 * 50;
            if (best[0].score >= score) {
                continue;
            }
            result = func_00558088(work->chara, slot, itemNo, NULL);
            if (result == -1 && func_00558368(work, work->chara, slot, itemNo, NULL, 0, 0, 0) == -1) {
                best[0].score = score;
                best[0].itemNo = itemNo;
            }
        }
    }
    MSDispWindow_Refresh();
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00558CF8);

/* from ovl/tmap/work/port/func_00558EB0.c */
/* Sets the per-slot flag of a unit (no >= 0) or MS (no < 0) for one slot, or for all slots when slot is 11. */
void func_00558EB0(s32 no, s32 slot, s32 value)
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
                if (func_00559270(no, 0)) {
                    ms->unk34[6] = value;
                }
            } else if (slot == 7) {
                if (func_00559270(no, 1)) {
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
                if (func_00559270(no, 0)) {
                    unit->unk66[6] = value;
                }
            } else if (slot == 7) {
                if (func_00559270(no, 1)) {
                    unit->unk66[7] = value;
                }
            } else if (slot == 8) {
                if (func_005591D0(idx, 2)) {
                    unit->unk66[8] = value;
                }
            } else if (slot == 9) {
                if (func_005591D0(idx, 3)) {
                    unit->unk66[9] = value;
                }
            } else if (slot == 10) {
                if (func_005591D0(idx, 4)) {
                    unit->unk66[10] = value;
                }
            }
        }
    }
}

/* from ovl/tmap/work/port/func_005591D0.c */
/* Returns 1 when the unit has an active, removable part equipped in a slot of the given type. */
s32 func_005591D0(s32 unitNo, s32 type)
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

/* from ovl/tmap/work/port/func_00559270.c */
/* Checks whether the unit has a part of a kind that occupies weapon side 0 or 1. */
s32 func_00559270(s32 unitNo, s32 side)
{
    s32 items[9];
    s8 kindCount[13];

    func_00557B08(unitNo, items, (u8 *)kindCount);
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

/* from ovl/tmap/work/port/func_005592F8.c */
/* Returns -1 when the unit has parts of kinds 1, 2 and 3 equipped, otherwise 0. */
s32 func_005592F8(s32 unitNo)
{
    s32 items[9];
    s8 kindCount[13];
    s32 result;

    result = -1;
    func_00557B08(unitNo, items, (u8 *)kindCount);
    if (kindCount[1] == 0 || kindCount[2] == 0 || kindCount[3] == 0) {
        result = 0;
    }
    return result;
}

/* from ovl/tmap/work/port/func_00559348.c */
/* Swaps unit msNo with other (a negative value encodes MS -other - 1); returns whether other was an MS. */
s32 func_00559348(s32 msNo, s32 other)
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

/* from ovl/tmap/work/port/func_00559390.c */
/* Returns 1 if the unit has a fitted part (other than part 0x264) whose equip info allows something, else 0. */
s32 func_00559390(s32 unitNo)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00559420);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00559468);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005594B0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00559508);

/* from ovl/tmap/work/port/func_00559560.c */
s32 func_00559560(s16 character)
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
    func_695360(shifted >> 16, flag1, flag2, flag4, flag8);
    return TownNaibu_MakeGuestAddList(list, flags);
}

/* from ovl/tmap/work/port/func_005595A0.c */
/* Removes guest `no` from the party. */
void func_005595A0(s16 no)
{
    func_695740(no, 1, 0, 0);
}

/* from ovl/tmap/work/port/func_005595D0.c */
/* Message argument callback: gives the address of the name/value that argument `type` refers to (1 = a number). */
s32 func_005595D0(s32 arg0, s32 arg1, u32 type, s32 arg3, s32 *out)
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
        *out = 0x01FDE880 + D_0058FA88[0] * 0x78;
        return 0;
    case 9:
    case 16:
        *out = 0x01FDEDA8 + D_0058FA8C * 0x7C;
        return 0;
    case 35:
        *out = 0x01FDF2FC + D_0058FA88[0] * 0x28;
        return 0;
    case 36:
        *out = 0x01FDDBD8 + D_0058FA88[0] * 0x48;
        return 0;
    case 3:
    case 4:
    case 10:
    case 11:
    case 37:
        *out = (s32)D_0058FA88;
        return 1;
    }
    return -1;
}

/* from ovl/tmap/work/port/func_00559698.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_00559698(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_005901A8[work->unk0](work) != 1);
}

/* from ovl/tmap/work/port/func_005596F8.c */
/* Map menu mode: sets up the menu message once, then returns to mode 2 (no map) or 3. */
s32 func_005596F8(MnmfMapMenuWork *work)
{
    switch (work->step) {
    case 0:
        func_6A6610();
        work->step++;
    case 1:
        func_6A6620(-1, NULL);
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

/* from ovl/tmap/work/port/func_00559780.c */
/* Closes the menu windows and deletes the menu task. */
s32 func_00559780(void)
{
    func_6A6E88();
    SYS_DelTask(D_0058FA84);
    D_0058FA84 = NULL;
    return 1;
}

/* from ovl/tmap/work/port/func_005597B8.c */
/* E-CAP exchange shop (MS upgrade with item 0x37C): pick an item, confirm, pay and play the effect. */
s32 func_005597B8(BmapEcapShopWork *work)
{
    s32 cost;

    switch (work->state) {
    case 0:
        func_6A6E88();
        MSF_MsgOn(work->msgId, work->msgBase);
        MSF_MsgSetFlag(work->msgId, 0x20600000, 1);
        work->state = 1;
        break;
    case 1:
        if (MSF_MsgGetStatus(work->msgId) != 0) {
            return 1;
        }
        MSF_MsgSetFlag(work->msgId, 0x20600000, 0);
        func_6A6620(-1, NULL);
        func_00559ED8(work, 1);
        MSF_MsgOn(work->msgId, work->msgBase + 1);
        work->state = 2;
        break;
    case 2:
        GMENU_WinGetInfo(&work->info);
        func_6A6990(0x65, NULL);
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
            func_00559ED8(work, 0);
            MSF_MsgOff(work->msgId);
            work->state = 0;
            work->done = 1;
            return 0;
        } else {
            return 1;
        }
        break;
    case 3:
        if (func_00556D10(work) == 0) {
            break;
        }
        if (work->info.result == 1) {
            if ((s8)GLB_DATA->unk7B2[0x37C] != 0) {
                cost = func_00559FF0(work);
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
            func_00559ED8(work, 3);
            work->state = 2;
        }
        Kakunin2_Close();
        return 1;
    case 4:
        if (ESEF_ScreenEffectQuery(0xB) != 0) {
            return 1;
        }
        func_6A6E88();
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
        func_6A6620(-1, NULL);
        GMENU_WinDispON_OFF(1);
        ECAPW_WinOpen(0x37C);
        GMENU_WinUpdate();
        func_6A6990(0x65, NULL);
        D_0058FA88[0] = work->unk34;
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00559AF8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00559ED8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00559FF0);

/* from ovl/tmap/work/port/MNMF_GSysCreateStockMS.c */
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
        if (info->items[i] >= 0 && func_691B48((u16)info->items[i]) >= 99) {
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
        stockNo = func_691CA8(-1, 9, item);
    }
    item = info->items[1];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_691CA8(stockNo, 4, item);
    }
    item = info->items[2];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_691CA8(stockNo, 5, item);
    }
    item = info->items[3];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_691CA8(stockNo, 6, item);
    }
    item = info->items[4];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_691CA8(stockNo, 7, item);
    }
    item = info->items[5];
    if (item >= 0) {
        MMSF_ApplyItemCount(item, 1);
        func_691CA8(stockNo, 8, item);
    }
    parts = &info->items[6];
    for (i = 0; i < 4; i++, parts++) {
        item = *parts;
        if (item >= 0) {
            MMSF_ApplyItemCount(item, 1);
            func_691CA8(stockNo, i, item);
        }
    }
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_SetupForm);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_UpdateForm);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_RemoveForm);

/* from ovl/tmap/work/port/MSM_AttrForm.c */
s32 MSM_AttrForm(Task *task, s32 mask)
{
    return (((s32 *)task->state)[12] & mask) != 0;
}

/* from ovl/tmap/work/port/MSF_Setup2DColWnd.c */
/* Sets up an untextured window element filled with one color. */
s32 MSF_Setup2DColWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor color, s16 x, s16 y, u8 alpha, u32 attr)
{
    MsfColor colors[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        colors[i] = color;
    }
    return func_0055ACA0(elem, type, prio, -1, width, height, colors, NULL, x, y, alpha, attr);
}

/* from ovl/tmap/work/port/MSF_Setup2DGrdWnd.c */
/* Sets up an untextured window element with a color gradient (one color per corner). */
s32 MSF_Setup2DGrdWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor *colors, s16 x, s16 y, u8 alpha, u32 attr)
{
    return func_0055ACA0(elem, type, prio, -1, width, height, colors, NULL, x, y, alpha, attr);
}

/* from ovl/tmap/work/port/MSF_Setup2DSprite.c */
/* Sets up a textured sprite element, first loading the image into the texture slot if one is given. */
s32 MSF_Setup2DSprite(MsfFormElem *elem, s32 type, s32 prio, s32 texture, void *image, MsfUV *uv, s16 x, s16 y, u8 alpha, u32 attr)
{
    B3dTexture *tex;

    if (image != NULL && B3D_SetImageTexture(image, 0, 1, -1, texture) < 0) {
        return 0;
    }
    tex = B3D_GetTexture(texture);
    return func_0055ACA0(elem, type, prio, texture, tex->width, tex->height, D_005901B8, uv, x, y, alpha, attr);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_Update2D);

/* from ovl/tmap/work/port/MSF_Remove2D.c */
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

/* from ovl/tmap/work/port/func_0055ACA0.c */
/* Sets up a textured 2D quad prim at (x, y) of size w x h and fills a form element for it; returns 1 on success. */
s32 func_0055ACA0(MsfFormElem *elem, s32 primId, s32 type, s32 texture, u16 w, u16 h, MsfColor *colors, MsfRect *rect, s16 x, s16 y, u8 unkE, u32 flags)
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

/* from ovl/tmap/work/port/MSF_Init.c */
/* Starts the message system: registers its task and marks both message contexts free. */
void MSF_Init(void)
{
    MsfMsgContext *ctx;
    s32 i;

    if (D_005901C8.task == NULL) {
        D_005901C8.task = SYS_RgstTask(func_0055C788, 0, 1);
        ctx = D_005901C8.ctx = D_0064E858;
        D_005901C8.unk4 = 0;
        for (i = 0; i < 2; i++) {
            ctx->msg = -1;
            ctx++;
        }
    }
}

/* from ovl/tmap/work/port/MSF_Exit.c */
/* Shuts the message system down: destroys both messages and removes its task. */
void MSF_Exit(void)
{
    s32 i;

    if (D_005901C8.task != NULL) {
        for (i = 0; i < 2; i++) {
            MSF_MsgDestroy(i);
        }
        SYS_DelTask(D_005901C8.task);
        D_005901C8.task = NULL;
    }
}

/* from ovl/tmap/work/port/MSF_MsgCreate.c */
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
    ctx = &D_005901C8.ctx[id];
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
        formDef = D_00590248[id];
        formWork = &D_0064F1B8[id];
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
            slFormDef = D_005902C0[id];
            slFormWork = &D_0064F220[id];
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

/* from ovl/tmap/work/port/MSF_MsgDestroy.c */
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

/* from ovl/tmap/work/port/MSF_MsgAdd.c */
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

/* from ovl/tmap/work/port/MSF_MsgSetInsertCallBack.c */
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetSelectCallBack);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetSoundCallBack);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetPakCallBack);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetAnimCallBack_Wnd);

/* from ovl/tmap/work/port/MSF_MsgSetAnimCallBack_Pgcur.c */
s32 MSF_MsgSetAnimCallBack_Pgcur(s32 id, void *callback)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);
    if (ctx != NULL && ((s8 *)ctx)[0x230] != -1) {
        *(void **)((u8 *)ctx + 0x238) = callback;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetAnimCallBack_Edcur);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetAnimCallBack_Slcur);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgOn);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgOff);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgReqOff);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgGetStatus);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgGeBusy);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgGetWndStatus);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgGetContext);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetPosition);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetOffset);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetColor);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetSpeed);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetPriority);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetSpkColor);

/* from ovl/tmap/work/port/MSF_MsgSetSpaceSize.c */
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetCamera);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgGetCamera);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetFlag);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgTriggerAssign);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgGetTrigger);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgTriggerOn);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgTriggerAutoOn);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetFade);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgGetSizeMax);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetRegion);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgSetRegionFlag);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSF_MsgGetLetterNum);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055C788);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055C858);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055CAC0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055CBF0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055CCB8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055CD98);

/* from ovl/tmap/work/port/func_0055DB58.c */
/* Advances to the next text line; returns 1 while the window still has room, 0 when its line count is reached. */
s32 func_0055DB58(MsfMsgContext *ctx, u8 *text, s32 *line)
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

/* from ovl/tmap/work/port/func_0055DBE8.c */
/* Advances the column and pixel width counters past one character (or a tab); returns the character's width. */
s32 func_0055DBE8(MsfMsgContext *ctx, u8 *text, s32 printable, s32 len, s32 *column, s32 *width)
{
    s32 charWidth;
    s32 cells;

    charWidth = 0;
    if (printable != 0) {
        if (ctx->attr & 0x40000) {
            charWidth = func_0055EB28(ctx, (len == 1) ? text[0] : ((text[0] << 8) | text[1]));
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

/* from ovl/tmap/work/port/func_0055DD98.c */
/* After a line-break candidate at text, measures the following characters up to the next break point; returns 1 if they would overflow the line width. */
s32 func_0055DD98(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 column, s32 width)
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
    len = func_0055E018(text[0], text[1]);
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
                        printable = func_0055E398(ctx, str, buf, column, &len, NULL);
                        func_0055DBE8(ctx, str, printable, len, &column, &width);
                        buf += len;
                        str += len;
                        if (ctx->attr & 0x10000000) {
                            register s32 used __asm__("$3") = width;
                            __asm__ ("" : "+r"(used));
                            if (ctx->unk1A8 < used) {
                                return 1;
                            }
                        }
                        if (func_0055E018(str[-len], str[1 - len]) != 0) {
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
            printable = func_0055E398(ctx, text, tmp, column, &len, NULL);
            func_0055DBE8(ctx, text, printable, len, &column, &width);
            text += len;
            buf = tmp + len;
            if (ctx->attr & 0x10000000) {
                register s32 used __asm__("$3") = width;
                __asm__ ("" : "+r"(used));
                if (ctx->unk1A8 < used) {
                    return 1;
                }
            }
            if (func_0055E018(text[-len], text[1 - len]) != 0) {
                return 0;
            }
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055E018);

/* from ovl/tmap/work/port/func_0055E118.c */
/* Expands an insert code (text[0..1]) through the insert callback into buf, wrapping lines; returns the end of the written text. */
u8 *func_0055E118(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 limit, s32 index, s32 *count, s32 *blanks, s32 *column, s32 *width, s32 *line, s32 *full)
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
        printable = func_0055E398(ctx, cursor, buf, *column, &len, blanks);
        *count += printable;
        charWidth = func_0055DBE8(ctx, str, printable, len, column, width);
        buf += len;
        str += len;
        if ((ctx->attr & 0x10020000) == 0x10020000 && func_0055DD98(ctx, str - len, buf, *column, *width) != 0) {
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
                if (func_0055DB58(ctx, str, line) == 0) {
                    if (*count >= ctx->unk88) {
                        ctx->flags |= 0x10000000;
                        if (func_0055E4A8(ctx, (s32)text, 0xFF, NULL, NULL, NULL, NULL) == 0) {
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

/* from ovl/tmap/work/port/func_0055E398.c */
/* Copies one character (1 byte ASCII/kana or 2 byte Shift-JIS) from src to dst, stores its length, counts blanks; returns 1 for a printable character. */
s32 func_0055E398(MsfMsgContext *ctx, u8 *src, u8 *dst, s32 x, s32 *len, s32 *blanks)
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

/* from ovl/tmap/work/port/func_0055E4A8.c */
/* Lays out message text up to `endCode` (or 0xFF): counts lines and returns the widest line (at most 0x1EA), or the character at letter index `endCode & 0x7FFFFFFF` when the sign bit is set. */
s32 func_0055E4A8(MsfMsgContext *ctx, u8 *text, s32 endCode, s32 *linesOut, void *unused, s32 *indent, u8 **end)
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
                    out = (u8 *)&D_0064EDB8;
                    if (r == 1) {
                        sprintf((char *)out, D_0059DE60, *(s32 *)str);
                        str = out;
                    } else if (r != 0) {
                        goto skip_arg;
                    }
                    while (*str != 0) {
                        n = func_0055E398(ctx, str, out, prev, &len, 0);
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
                        w = func_0055DBE8(ctx, str, n, len, &prev, &x);
                        out += len;
                        str += len;
                        if ((ctx->attr & 0x10020000) == 0x10020000 && func_0055DD98(ctx, str - len, out, prev, x)) {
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
            n = func_0055E398(ctx, text, out, prev, &len, 0);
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
            w = func_0055DBE8(ctx, text, n, len, &prev, &x);
            text += len;
            out += len;
            if ((ctx->attr & 0x10020000) == 0x10020000 && func_0055DD98(ctx, text - len, out, prev, x)) {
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

/* from ovl/tmap/work/port/func_0055EB28.c */
/* Width in pixels of one character code (ASCII/kana or Shift-JIS) in the message's font, minus its kerning. */
s32 func_0055EB28(MsfMsgContext *ctx, s32 code)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055EC60);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055F9B8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0055FFA8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00560040);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00560410);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005604C0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00560578);

/* from ovl/tmap/work/port/EVPF_PakStart.c */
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
    pak = D_00590328;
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
    func_00560E60(charaNo, pak, 1, arg2);
}

/* from ovl/tmap/work/port/EVPF_PakStartSnd.c */
/* Looks up sound code `code` in a pack table and starts the matching lip-sync pack for a character. */
s32 EVPF_PakStartSnd(s32 charaNo, EvpfPakSndTable *table, s32 code)
{
    s32 index;

    if (charaNo >= 0) {
        index = FSF_BSearchSJ_asm(code, &table->offset[table->count], table->count);
        if (index >= 0) {
            return func_00560E60(charaNo, (u8 *)table + table->offset[index], 0, -1);
        }
    }
    return 0;
}

/* from ovl/tmap/work/port/EVPF_PakStop.c */
/* Stops the pack player: requests a soft stop (now == 0) or frees it at once. */
void EVPF_PakStop(s32 now)
{
    EvpfPakWork *work;

    if (D_005902F8 != NULL) {
        work = (EvpfPakWork *)D_005902F8->state;
        if (now == 0) {
            if (!(work->flags & 0x10000000)) {
                work->flags |= 0x20000000;
            }
        } else {
            func_00561000(work->unkC);
            SYS_DelTask(D_005902F8);
            D_005902F8 = NULL;
        }
    }
}

/* from ovl/tmap/work/port/EVPF_PakPause.c */
/* Pauses (pause != 0) or resumes the running face/lip-sync pack player. */
void EVPF_PakPause(s32 pause)
{
    EvpfPakWork *work;

    if (D_005902F8 != NULL) {
        work = (EvpfPakWork *)D_005902F8->state;
        if (pause != 0) {
            work->flags |= 0x08000000;
            return;
        }
        work->flags &= ~0x08000000;
    }
}

/* from ovl/tmap/work/port/EVPF_PakQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PakQuery(void)
{
    return D_005902F8 != NULL;
}

/* from ovl/tmap/work/port/EVPF_PachiStart.c */
/* Creates the character face animation ("pachi") task if it is not running yet. */
void EVPF_PachiStart(void)
{
    Task *task;

    if (D_005902FC == NULL) {
        task = SYS_RgstTask(func_00562020, 0x6B4, 1);
        memset(task->state, 0, 0x6B4);
        D_005902FC = task;
        func_00561C38();
    }
}

/* from ovl/tmap/work/port/EVPF_PachiStop.c */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void EVPF_PachiStop(void)
{
    if (D_005902FC != NULL) {
        func_00561E28();
        SYS_DelTask(D_005902FC);
        D_005902FC = NULL;
    }
}

/* from ovl/tmap/work/port/EVPF_PachiQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PachiQuery(void)
{
    return D_005902FC != NULL;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EVPF_PachiReset);

/* from ovl/tmap/work/port/EVPF_PachiCharaFaceStart.c */
/* Starts a face animation on a character: wakes it and looks up the animation for the voice code. */
void EVPF_PachiCharaFaceStart(s32 charaNo, s32 wait, s32 face, s32 code)
{
    EvpfPachiWork *work;
    s32 i;
    s32 j;

    if (D_005902FC == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_005902FC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            EVPF_PachiCharaSleep(charaNo, wait, 1);
            code += 0x1324;
            work->face[i].flags = (work->face[i].flags | 0x2000) & ~0x1000;
            work->face[i].face = face;
            work->face[i].anime = 0;
            for (j = 0; D_00590338[j].code >= 0; j++) {
                if (D_00590338[j].code == code) {
                    work->face[i].anime = D_00590338[j].anime;
                    break;
                }
            }
            work->face[i].unk10 = 0;
            return;
        }
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EVPF_PachiCharaSleep);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EVPF_PachiCharaGetStat);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", EVPF_PachiGetHandle);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00560E60);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00561000);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00561040);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00561C38);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00561E28);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00561ED0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00562020);

/* from ovl/tmap/work/port/func_00562630.c */
void func_00562630(EvpfPachiChara *chara, EvpfPachiSlot *slot)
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
                if (i >= 6 && i < 14) func_00562930(face, joint, i + 6, 0, 1);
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

/* from ovl/tmap/work/port/func_00562930.c */
s32 func_00562930(LFaceAnimBuf *face, LFaceAnimJoint *joint, s32 node, s32 scaleFrom, s32 scaleTo)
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

/* from ovl/tmap/work/port/ESEF_ScreenEffectStart.c */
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
            if (D_00590348[i] == NULL) {
                freeSlot = i;
            } else if (((EsefWork *)D_00590348[i]->state)->id == id) {
                return 0;
            }
        }
        if (freeSlot >= 0) {
            task = SYS_RgstTask(func_00563848, sizeof(EsefWork), 1);
            memset(task->state, 0, sizeof(EsefWork));
            D_00590348[freeSlot] = task;
            work = (EsefWork *)task->state;
            work->id = id;
            work->type = -1;
            return 1;
        }
    }
    return 0;
}

/* from ovl/tmap/work/port/ESEF_ScreenEffectStop.c */
/* Stops screen effect `id` (or every running one except effect 27 when id is -1) and frees its slot. */
s32 ESEF_ScreenEffectStop(s32 id)
{
    Task **slot;
    EsefWork *work;
    s32 i;
    s32 j;

    if (id == -1) {
        for (i = 0; i < 5; i++) {
            if (D_00590348[i] != NULL) {
                work = (EsefWork *)D_00590348[i]->state;
                if (work->id != 27) {
                    if (work->id >= 21 && work->id <= 23) {
                        SWEF_BlurStop(1);
                    }
                    for (j = 0; j < 2; j++) {
                        MSF_Remove2D(&work->sprite[j], 1);
                    }
                    func_00562D28(work);
                    SYS_DelTask(D_00590348[i]);
                    D_00590348[i] = NULL;
                }
            }
        }
        return 1;
    }
    slot = func_00563780(id);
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
    func_00562D28(work);
    SYS_DelTask(*slot);
    *slot = NULL;
    return 1;
}

/* from ovl/tmap/work/port/func_00562D28.c */
/* Ends the effect type of a stopping screen effect unless another running effect still uses it. */
void func_00562D28(EsefWork *work)
{
    EsefWork *other;
    s32 inUse;
    s32 i;

    inUse = 0;
    for (i = 0; i < 5; i++) {
        if (D_00590348[i] != NULL) {
            other = (EsefWork *)D_00590348[i]->state;
            if (other->id != work->id && other->type == work->type) {
                inUse = 1;
                break;
            }
        }
    }
    if (!inUse) {
        if (work->type != 0x17 || SWEF_SwEffectState() == 5) {
            func_00563810(work->type);
        }
    }
}

/* from ovl/tmap/work/port/ESEF_ScreenEffectQuery.c */
/* Returns whether screen effect `id` is still running (effects 11-19 end when their sprite fades out). */
s32 ESEF_ScreenEffectQuery(s32 id)
{
    Task **slot;
    EsefWork *work;

    slot = func_00563780(id);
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

/* from ovl/tmap/work/port/ESEF_ScreenEffectPause.c */
/* Pauses or resumes screen effect `id` (only effects below 20 can be paused). */
s32 ESEF_ScreenEffectPause(s32 id, s32 pause)
{
    Task **slot;
    EsefWork *work;

    slot = func_00563780(id);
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

/* from ovl/tmap/work/port/ESEF_LFilterMakeChunk.c */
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

/* from ovl/tmap/work/port/ESEF_LFilterMake.c */
/* Starts a light filter task in the first free slot with a copy of data; returns the slot or -1. */
s32 ESEF_LFilterMake(EsefLFilterData *data)
{
    Task *task;
    EsefLFilterWork *work;
    s32 id;

    if (data == NULL) {
        return -1;
    }
    for (id = 0; id < 7 && D_00590360[id] != NULL; id++) {
    }
    if (id == 7) {
        return -1;
    }
    task = SYS_RgstTask(func_005647A8, sizeof(EsefLFilterWork), 1);
    memset(task->state, 0, sizeof(EsefLFilterWork));
    D_00590360[id] = task;
    work = (EsefLFilterWork *)task->state;
    work->data = *data;
    work->prims = D_0064F2C0[id];
    work->index = id;
    work->mode = data->mode;
    work->unk2E = 0;
    return id;
}

/* from ovl/tmap/work/port/ESEF_LFilterRemove.c */
/* Deletes every light filter task and unlinks its draw primitives. */
void ESEF_LFilterRemove(void)
{
    EsefLFilterWork *work;
    s32 id;
    s32 count;
    s32 i;

    for (id = 0; id < 7; id++) {
        if (D_00590360[id] != NULL) {
            work = (EsefLFilterWork *)D_00590360[id]->state;
            count = (work->data.mode == 2) ? 1 : 32;
            for (i = 0; i < count; i++) {
                func_00565F78(&work->prims[i]);
            }
            SYS_DelTask(D_00590360[id]);
            D_00590360[id] = NULL;
        }
    }
}

/* from ovl/tmap/work/port/ESEF_LFilterQuery.c */
/* Returns 1 when any light filter task is active. */
s32 ESEF_LFilterQuery(void)
{
    s32 id;

    for (id = 0; id < 7; id++) {
        if (D_00590360[id] != NULL) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/tmap/work/port/ESEF_LFilterGetData.c */
/* Returns the work of light filter slot id, or NULL when the slot is free. */
EsefLFilterWork *ESEF_LFilterGetData(s32 id)
{
    if (D_00590360[id] == NULL) {
        return NULL;
    }
    return (EsefLFilterWork *)D_00590360[id]->state;
}

/* from ovl/tmap/work/port/ESEF_LFilterSetData.c */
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

    task = D_00590360[id];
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

/* from ovl/tmap/work/port/ESEF_LFilterSetDispChunk.c */
/* Shows or hides every active light filter. */
s32 ESEF_LFilterSetDispChunk(s32 show)
{
    s32 id;

    for (id = 0; id < 7; id++) {
        if (D_00590360[id] != NULL) {
            ESEF_LFilterSetDisp(id, show);
        }
    }
    return 1;
}

/* from ovl/tmap/work/port/ESEF_LFilterSetDisp.c */
/* Shows or hides light filter slot id (bit 15 of the flags hides it); returns 0 when the slot is free. */
s32 ESEF_LFilterSetDisp(s32 id, s32 show)
{
    EsefLFilterWork *work;

    if (D_00590360[id] == NULL) {
        return 0;
    }
    work = (EsefLFilterWork *)D_00590360[id]->state;
    if (show) {
        work->flags &= 0x7FFF;
    } else {
        work->flags |= 0x8000;
    }
    return 1;
}

/* from ovl/tmap/work/port/ESEF_LFilterMakeForBattle.c */
/* Sets battle light filter number id (0..0x35) from the table; returns 0 for an invalid number. */
s32 ESEF_LFilterMakeForBattle(u32 id)
{
    if (id >= 0x36) {
        return 0;
    }
    func_005636F8(&D_005905C8[id]);
    return 1;
}

/* from ovl/tmap/work/port/ESEF_LFilterMakeForEventBtl.c */
/* Sets event-battle light filter number id (0..3) from the table; returns 0 for an invalid number. */
s32 ESEF_LFilterMakeForEventBtl(u32 id)
{
    if (id >= 4) {
        return 0;
    }
    func_005636F8(&D_00590A00[id]);
    return 1;
}

/* from ovl/tmap/work/port/func_005636F8.c */
/* Installs a light filter definition (four corner colours and blend flag) as the battle light filter. */
void func_005636F8(EsefLFilterDef *def)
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

/* from ovl/tmap/work/port/func_00563780.c */
/* Returns the slot of the running screen effect with number id, or NULL when it is not running. */
Task **func_00563780(s32 id)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_00590348[i] != NULL && ((EsefScreenWork *)D_00590348[i]->state)->id == id) {
            return &D_00590348[i];
        }
    }
    return NULL;
}

/* from ovl/tmap/work/port/func_005637C8.c */
/* Creates the screen-effect camera (number 0x17) the first time it is needed. */
void func_005637C8(s32 camera)
{
    if (camera == 0x17) {
        if (((B3dCamera *)B3D_GetCamera(0x17))->camera == NULL) {
            B3D_CreateCamera(0x17);
            ((B3dCamera *)B3D_GetCamera(0x17))->unk20 = 3;
        }
    }
}

/* from ovl/tmap/work/port/func_00563810.c */
/* Deletes the screen-effect camera (number 0x17) if it exists. */
void func_00563810(s32 camera)
{
    if (camera == 0x17) {
        if (((B3dCamera *)B3D_GetCamera(0x17))->camera != NULL) {
            B3D_DelCamera(0x17);
        }
    }
}

/* from ovl/tmap/work/port/func_00563848.c */
/* Screen-effect task: runs the handler of the effect number stored in its work. */
void func_00563848(Task *task)
{
    D_00590A50[((EsefScreenWork *)task->state)->id](task);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00563880);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005638E0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00563BC0);

/* from ovl/tmap/work/port/func_00563C20.c */
/* Screen effect 20: captures the frame buffer into a full-screen sprite, then fades the sprite out. */
s32 func_00563C20(EsefScreenWork *work)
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
            if (func_00563780(i) != NULL) {
                ESEF_ScreenEffectStop(i);
            }
        }
        work->fade = D_00590380[work->id];
        work->camera = 0x17;
        work->priority = 0x6B4;
        B3D_MakeNullTexture(0x18, 0x200, 0x1C0, 1, 1, 0x4B);
        func_005637C8(work->camera);
        dma = (B3dDmaPacket *)B3D_GetDmaData(5);
        dma->flags |= 7;
        dma->unk4 = 3;
        dma->unk18 = D_0064F640;
        dma->unk14 = 0x102;
        dma->callback = B3D_MakeFrameBufToTextureRasterPacketCB;
        dma->unk1C = 0x4B;
        dma->unk10 = 0;
        B3D_LinkDmaData(5);
        work->step++;
    case 1:
        if (func_00563780(0x1B) != NULL) {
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00563EF0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00563F50);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00564038);

/* from ovl/tmap/work/port/func_00564098.c */
/* Camera-shake screen effects 24, 26 and 30: jolts camera 3 by a random offset every frame (30 also blurs and ends by itself). */
s32 func_00564098(EsefScreenWork *work)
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
            B3D_SetMatrixLookAt(camera->matrix, &target, &D_00590B40);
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00564340);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005643A0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005644A8);

/* from ovl/tmap/work/port/func_00564508.c */
/* Switch screen effects 25, 28 and 29: stops the field sounds, boots the switch effect, then ends one frame later. */
s32 func_00564508(EsefScreenWork *work)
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00564638);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00564698);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005647A8);

/* from ovl/tmap/work/port/func_00564808.c */
/* Draws a camera-facing ring of 32 2D quad segments around a 3D position (creates the quads on the first call). */
s32 func_00564808(BmapRingMarker *ring)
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
            func_00565DD8(&ring->quads[i], (ring->index << 5) + i + 0x5E5, 3, 1, 1, colors, 0, 0, 0);
            if (ring->alphaMode == 1) {
                ring->quads[i]->unkD = 3;
            }
        }
        ring->step++;
    case 1:
        if (ring->radius != 0.0f) {
            hidden = 0;
            if (func_00565C48(&ring->pos, center) == 0) {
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
                if (func_00565C48(&top, edge) == 0) {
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
                    func_00564CB0(ring, i, center, offset);
                }
            }
        }
        break;
    }
    return 1;
}

/* from ovl/tmap/work/port/func_00564CB0.c */
/* When the ring centre is far off-screen, pulls the centre corners of segment seg-1 (and of the last
   segment) onto the screen edge along the segment's two edges, then updates the segments' corners. */
void func_00564CB0(BmapRingMarker *ring, s32 seg, s32 *center, s32 *offset)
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
    func_00565A38(ring, seg - 1, center, 2);
    func_00565A38(ring, seg - 1, center, 3);
    if (seg == 31) {
        func_00565A38(ring, 31, center, 2);
        func_00565A38(ring, 31, center, 3);
    }
}

/* from ovl/tmap/work/port/func_00565268.c */
/* Draws a camera-facing, rotated panel of 8x4 2D quads with a vertical top-to-bottom color gradient (creates the quads on the first call). */
s32 func_00565268(BmapGradientPanel *panel)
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
                func_00565DD8(&panel->quads[row * 4 + col], (panel->index << 5) + (row * 4 + col) + 0x5E5, 3, 16, 16, colors, 0, 0, 0);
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
        if (func_00565C48(&panel->pos, center) == 0) {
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
        if (func_00565C48(&point, side) == 0) {
            hidden = 1;
        }
        offset.z = 0.0f;
        offset.x = 0.0f;
        offset.y = -panel->height;
        RwV3dTransformVector(&point, &offset, matrix);
        point.x += panel->pos.x;
        point.y += panel->pos.y;
        point.z += panel->pos.z;
        if (func_00565C48(&point, bottom) == 0) {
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

/* from ovl/tmap/work/port/func_00565A38.c */
/* Sets the color of a light filter quad's edge vertex from top to bottom color by its distance ratio to a point. */
void func_00565A38(EsefLFilterWork *work, s32 index, s32 *point, s32 corner)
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

/* from ovl/tmap/work/port/func_00565C48.c */
/* Projects a world position to 512x448 screen coordinates with camera 3; returns 0 if it is behind the camera. */
s32 func_00565C48(B3dV3d *pos, s32 *screen)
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

/* from ovl/tmap/work/port/func_00565D00.c */
/* Light filter step: creates the full-screen quad on the first call, then shows or hides it by the work's flags. */
s32 func_00565D00(EsefLFilterWork *work)
{
    switch (work->unk2E) {
    case 0:
        func_00565DD8(work->prims, (work->index << 5) + 0x5E5, 3, 0x200, 0x1C0, work->data.colors, 0, 0, 1);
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

/* from ovl/tmap/work/port/func_00565DD8.c */
/* Sets up and links a textured w x h 2D quad (prim id) at (x, y) with four vertex colors; stores it in *out. */
s32 func_00565DD8(B3d2DQuadPrim **out, s32 id, s32 mode, u16 w, u16 h, B3dRGBA *colors, s16 x, s16 y, u8 blend)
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

/* from ovl/tmap/work/port/func_00565F78.c */
/* Unlinks the 2D quad *prim (if any); returns 1 when it was unlinked. */
s32 func_00565F78(B3d2DQuadPrim **prim)
{
    if (*prim == NULL) {
        return 0;
    }
    return B3D_UnLink2DDrawPrim(((BmapTexQuadPrim *)*prim)->id) == 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TMMF_TMapMainBoot);

/* from ovl/tmap/work/port/TMMF_TMapMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 TMMF_TMapMainQuery(void)
{
    return CMMV_taskcmain != NULL;
}

/* from ovl/tmap/work/port/CHARFACE_LoadStart.c */
/* Starts (or restarts) loading of the character face textures: registers the loader task, cancels a pending read and resets the work. */
void CHARFACE_LoadStart(void)
{
    CharFaceWork *work;

    if (D_00590B78 != NULL) {
        work = (CharFaceWork *)D_00590B78->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
    } else {
        D_00590B78 = SYS_RgstTask(func_00566080, sizeof(CharFaceWork), 0xFF);
    }
    CHARFACE_DelTexture();
    work = (CharFaceWork *)D_00590B78->state;
    work->unk4 = 0;
    work->state = 0;
    work->unk8 = -1;
    work->readId = -1;
}

/* from ovl/tmap/work/port/CHARFACE_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 CHARFACE_IsEndLoad(void)
{
    return D_00590B78 == 0;
}

/* from ovl/tmap/work/port/func_00566080.c */
/* Task: loads the two face textures of every party slot that has a character and no texture yet. */
void func_00566080(Task *task)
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
            D_00590B78 = NULL;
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
            win_texHList[work->unk4 - 1] = B3D_SetImageTexture(func_69C5B0(file, 0), 1, 0, -1, win_texHTop + (work->unk4 - 1));
            win_texHList[work->unk4 + 5] = B3D_SetImageTexture(func_69C5B0(file, 1), 1, 0, -1, win_texHTop + 5 + work->unk4);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            if (work->unk4 == 6) {
                SYS_DelTask(task);
                D_00590B78 = NULL;
            } else {
                work->state = 0;
            }
        }
        break;
    }
}

/* from ovl/tmap/work/port/CHARFACE_DelTexture.c */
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

/* from ovl/tmap/work/port/ECAPW_WinOpen.c */
/* Opens the small window that shows how many of an item the player holds. */
void ECAPW_WinOpen(u16 itemNo)
{
    EcapwWork *work;

    if (D_0064F768 != NULL) {
        func_00566718();
    }
    D_0064F768 = SYS_RgstTask(func_00566548, sizeof(EcapwWork), 0xFE);
    work = (EcapwWork *)D_0064F768->state;
    work->itemNo = itemNo;
    work->step = 0;
    work->count = (s8)GLB_DATA->unk7B2[itemNo];
    work->fade = 4;
    work->camera = 3;
    work->closing = 0;
    D_0064F728.unk1C = 0xFF;
    D_0064F728.unk0 = 3;
    D_0064F728.unk4 = 0x300;
    D_0064F728.unk8 = 0x153;
    D_0064F728.unkC = 0x38;
    D_0064F728.unk10 = 0xA5;
    D_0064F728.unk14 = 0x1E;
    D_0064F728.unk18 = 0xFF;
    D_0064F728.unk20 = 0x80;
    D_0064F728.unk38 = D_0064F6C0;
    D_0064F728.unk3C = D_0064F708;
    D_0064F728.unk24 = 0;
    D_0064F728.unk28 = 0;
    D_0064F728.unk2C = 0;
    D_0064F728.unk30 = 0;
    D_0064F728.unk34 = 0;
    func_69E290(&D_0064F728);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", ECAPW_WinSuspendON);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", ECAPW_WinSuspendOFF);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", ECAPW_WinClose);

/* from ovl/tmap/work/port/ECAPW_WinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 ECAPW_WinIsEnd(void)
{
    return D_0064F768 == 0;
}

/* from ovl/tmap/work/port/ECAPW_WinUpdate.c */
/* Refreshes the count shown in the item-count window from the save data. */
void ECAPW_WinUpdate(void)
{
    EcapwWork *work = (EcapwWork *)D_0064F768->state;

    work->count = (s8)GLB_DATA->unk7B2[work->itemNo];
}

/* from ovl/tmap/work/port/func_00566548.c */
/* Task of the item-count window: fades it in or out, draws the frame, the label and the count. */
void func_00566548(Task *task)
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
        func_00566718();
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
    D_0064F728.unk18 = alpha;
    func_69E930(&D_0064F728);
    FSF_SetDispArea(0x153, 0x38, 0xA5, 0x1E, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x81);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 4.0f, 7.0f);
    if (work->itemNo == 0x37B) {
        FSF_Print(D_0059E2F8);
    } else {
        FSF_Print(D_0059E308);
    }
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x83, 0x1E, 1);
    FSF_MoveFocus(1, 131.0f, 7.0f);
    FSF_PrintNum(work->count, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/tmap/work/port/func_00566718.c */
/* Closes the item-count window: unlinks its 2D prims and deletes its task. */
void func_00566718(void)
{
    s32 id;

    for (id = 0x300; id < 0x305; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
    SYS_DelTask(D_0064F768);
    D_0064F768 = NULL;
}

/* from ovl/tmap/work/port/GMENU_GetNeedECAP.c */
/* Returns how many E-CAPs item itemNo costs in menu kind 'kind' (0 if it is not on that list). */
u16 GMENU_GetNeedECAP(s32 kind, u16 itemNo)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        if (D_00590B80[D_00590D10[kind] * 7 + i].itemNo == itemNo) {
            return D_00590B80[D_00590D10[kind] * 7 + i].need;
        }
    }
    return 0;
}

/* from ovl/tmap/work/port/GMENU_WinOpen.c */
/* Opens the E-CAP exchange list window for menu kind 'kind' (kind < 0: the player's own item list). */
void GMENU_WinOpen(s32 kind)
{
    GmenuWinWork *work;
    GmenuListParam param;

    if (D_0064F8A8 != NULL) {
        func_00567820();
    }
    D_0064F8A8 = SYS_RgstTask(func_00566D58, sizeof(GmenuWinWork), 0xFE);
    work = (GmenuWinWork *)D_0064F8A8->state;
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
    func_00567740();
    param.camera = work->camera;
    param.prio = 0x2F2;
    param.title = D_00590D08[work->ecapMode];
    param.y = 0xF6 - (8 - work->dispLines) * 0x18;
    param.x = 9;
    param.unk14 = D_00590CF8;
    param.unk18 = D_00590C28;
    param.unk1C = 0;
    param.unk20 = D_00590C38[work->ecapMode];
    param.unk24 = D_00590C78;
    param.unk28 = 0;
    func_69F178(&param);
}

/* from ovl/tmap/work/port/GMENU_WinSuspendON.c */
/* Suspends the E-CAP exchange window: a running window goes to the suspended state. */
void GMENU_WinSuspendON(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_0064F8A8->state;

    if (work->state != 0) {
        work->state = 2;
    }
    work->suspend = 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", GMENU_WinSuspendOFF);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", GMENU_WinDispON_OFF);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", GMENU_WinClose);

/* from ovl/tmap/work/port/GMENU_WinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 GMENU_WinIsEnd(void)
{
    return D_0064F8A8 == 0;
}

/* from ovl/tmap/work/port/GMENU_WinGetInfo.c */
/* Reports the window's result, the item under the cursor and whether that item is locked now. */
void GMENU_WinGetInfo(GmenuWinInfo *info)
{
    GmenuWinWork *work = (GmenuWinWork *)D_0064F8A8->state;

    info->result = work->result;
    info->itemNo = D_0064F8B0[work->top + work->cursor];
    if ((u32)(EvtGetHensu(6) - 0xBA) < 3 && info->itemNo != 0x38E && info->itemNo != 0xFFFF) {
        info->locked = -1;
    } else {
        info->locked = 0;
    }
}

/* from ovl/tmap/work/port/GMENU_WinUpdate.c */
/* Rebuilds the window's item list (held items or the kind's exchange list) and clamps scroll/cursor. */
void GMENU_WinUpdate(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_0064F8A8->state;
    s32 count = 0;
    s32 i;

    if (work->ecapMode == 0) {
        for (i = 0; i < 983; i++) {
            u16 itemNo = GLB_DATA->unk4[i];

            if (itemNo != 0xFFFF && GLB_DATA->unk22FC[itemNo].unk1F == 0
                && GLB_DATA->unkBC94[GLB_DATA->unk22FC[itemNo].unk20].unk1 == 7
                && itemNo != 0x37B && itemNo != 0x37C && (s8)GLB_DATA->unk7B2[itemNo] != 0) {
                D_0064F8B0[count] = itemNo;
                D_0064F900[count] = GLB_DATA->unk7B2[itemNo];
                if ((s8)GLB_DATA->unk7B2[itemNo] < 50) {
                    D_0064F928[count] = 0;
                } else {
                    D_0064F928[count] = 1;
                }
                count++;
            }
        }
        if (count == 0) {
            D_0064F928[0] = 0;
            D_0064F8B0[0] = 0xFFFE;
            count = 1;
        }
    } else {
        for (i = 0; i < 7; i++) {
            u16 itemNo = D_00590B80[D_00590D10[work->kind] * 7 + i].itemNo;

            if (itemNo == 0xFFFF) {
                break;
            }
            D_0064F8B0[count] = itemNo;
            D_0064F900[count] = D_00590B80[D_00590D10[work->kind] * 7 + i].need;
            if ((s8)GLB_DATA->unk7B2[D_0064F8B0[count]] == 99) {
                D_0064F928[count] = 0;
            } else {
                D_0064F928[count] = 1;
            }
            count++;
        }
    }
    D_0064F8B0[count] = 0xFFFF;
    D_0064F928[count] = 1;
    count++;
    for (i = count; i < 40; i++) {
        D_0064F8B0[i] = 0xFFFF;
        D_0064F900[i] = 0;
        D_0064F928[i] = 0;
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

/* from ovl/tmap/work/port/func_00566D58.c */
/* Task of the E-CAP exchange window: list input, then draws the MS list (or the create-item list), frame and cursor. */
void func_00566D58(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_0064F8A8->state;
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
        ret = func_69F5D8((WinPadWork *)&work->dispLines);
        if (ret == 1) {
            if (D_0064F928[work->top + work->cursor] == ret) {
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
        func_00567820();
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
    ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(8, 0x38, D_00590D08[work->ecapMode], 0xF6, 0);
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
                if (D_0064F928[i] == 1) {
                    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
                } else {
                    FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
                }
                y = (f32)(row * 24 + 39);
                FSF_MoveFocus(1, 4.0f, y);
                if (D_0064F8B0[i] == 0xFFFF) {
                    FSF_Print("Cancel");
                } else if (D_0064F8B0[i] == 0xFFFE) {
                    FSF_Print("No MS data available");
                } else {
                    FSF_Print("%s", &GLB_DATA->unk22FC[D_0064F8B0[i]]);
                    FSF_SetRegion(0xB2, 0xE, 1);
                    FSF_MoveFocus(1, 178.0f, y);
                    FSF_PrintNum(D_0064F900[i], 0x4000);
                    FSF_SetRegion(0, 0, 0);
                    num = D_0064F900[i];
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
                    FSF_Print("%s", D_00590D20[rank]);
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
            ft4.x = D_00590D08[work->ecapMode] / 2 + 8;
            ft4.y = 0xB3;
            ft4.prio = 0x81;
            ft4.bright = alpha;
            prim = 0x2F3;
            row = 0;
            for (; i <= last - 1; i++) {
                if (D_0064F928[i] == 1) {
                    ft4.bright = alpha;
                } else {
                    ft4.bright = alpha / 2;
                }
                ft4.data = &D_00590C78[row];
                ft4.primId = prim;
                FSF_SetFontColor(ft4.bright, ft4.bright, ft4.bright, 0xFF);
                p = B3D_Get2DDrawPrim(prim);
                prim++;
                p->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[D_0064F8B0[i]].unk1E + 12]];
                func_69D588(&ft4);
                y = (f32)(row * 24 + 39);
                row++;
                FSF_MoveFocus(1, 35.0f, y);
                FSF_Print("%s", &GLB_DATA->unk22FC[D_0064F8B0[i]]);
                FSF_FlagOn(0x8000);
                FSF_SetRegion(0xE8, 0x1E, 1);
                FSF_MoveFocus(1, 232.0f, y);
                FSF_PrintNum(D_0064F900[i], 0x4000);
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
        func_00567740();
        work->updated = 0;
    }
    D_0064F868.unk34 = work->top;
    D_0064F868.unk18 = alpha;
    func_69E320(&D_0064F868);

    frame.unk0 = 0x2F2;
    frame.unk4 = 1;
    frame.unk8 = 8;
    frame.unkC = 0x38;
    frame.unk10 = D_00590D08[work->ecapMode];
    frame.unk14 = 0xF6;
    frame.unk18 = alpha;
    frame.unk1C = 0xFF;
    frame.unk20 = 0x80;
    frame.unk24 = 0;
    frame.unk28 = (s32)D_00590C38[work->ecapMode];
    frame.unk2C = 0;
    frame.unk30 = 0;
    frame.unk34 = 0;
    frame.unk38 = D_00590CF8;
    func_69F370(&frame);

    cursor.x = 8;
    cursor.prim = 0x2F2;
    cursor.y = 0x38;
    cursor.w = D_00590D08[work->ecapMode];
    cursor.h = 0xF6 - (8 - work->dispLines) * 0x18;
    cursor.alpha = alpha;
    cursor.cursor = work->cursor;
    cursor.lineHeight = 0x18;
    cursor.anim = work->unk4;
    cursor.unk24 = D_00590C38[work->ecapMode];
    func_69FCD8(&cursor);

    if (work->unk7 == 0) {
        for (i = 0; i < 9; i++) {
            switch (D_00590CF8[i]) {
            case 1:
                B3D_Get2DDrawPrim(i + 0x2F2)->unk8 &= ~1;
                break;
            case 2:
                p = B3D_Get2DDrawPrim(i + 0x2F2);
                p->unk8 &= ~1;
                break;
            }
        }
        func_69EAB0(&D_0064F868, 0);
    }
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/tmap/work/port/func_00567740.c */
/* Sets up the scrolling list frame of the E-CAP exchange window from its line count. */
void func_00567740(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_0064F8A8->state;

    D_0064F868.unk0 = work->camera;
    D_0064F868.unk4 = 0x2E7;
    D_0064F868.unk8 = 8;
    D_0064F868.unkC = 0x38;
    D_0064F868.unk10 = D_00590D08[work->ecapMode];
    D_0064F868.unk14 = 0xF6 - (8 - work->dispLines) * 0x18;
    D_0064F868.unk1C = 0xFF;
    D_0064F868.unk18 = 0xFF;
    D_0064F868.unk20 = 0x80;
    D_0064F868.unk24 = 0x27;
    D_0064F868.unk28 = 0xB6;
    D_0064F868.unk2C = work->dispLines;
    D_0064F868.unk30 = work->itemCount;
    D_0064F868.unk34 = 0;
    D_0064F868.unk38 = D_0064F770;
    D_0064F868.unk3C = D_0064F7F0;
    func_69E080(&D_0064F868);
}

/* from ovl/tmap/work/port/func_00567820.c */
/* Closes the window: unlinks its 2D prims 0x2E7..0x2FA and deletes its task. */
void func_00567820(void)
{
    s32 prim;

    for (prim = 0x2E7; prim < 0x2FB; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
    SYS_DelTask((Task *)D_0064F8A8);
    D_0064F8A8 = 0;
}

/* from ovl/tmap/work/n000/INPUTMSNAME_Start.c */
/* Starts the mobile suit name input task for the given unit. */
void INPUTMSNAME_Start(s32 msNo)
{
    InputMsNameWork *work;

    D_0064F950 = SYS_RgstTask(func_005678E8, 0x28, 0x6E);
    if (D_0064F950 == NULL) {
        PS2_SysError2("INPUTMSNAME_OPEN::RGST TASK FAILED\n");
    }
    work = (InputMsNameWork *)D_0064F950->state;
    work->msNo = msNo;
    work->state = 0;
}

/* from ovl/tmap/work/port/INPUTMSNAME_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 INPUTMSNAME_IsEnd(void)
{
    return D_0064F950 == 0;
}

/* from ovl/tmap/work/n000/func_005678E8.c */
/* Mobile suit name input task: name entry, stores the name (trailing full-width spaces cut), then fades out. */
void func_005678E8(Task *task)
{
    s32 info[4];
    InputMsNameWork *work = (InputMsNameWork *)task->state;
    s32 i;
    s32 found;

    switch (work->state) {
    case 0:
        INPUTNAME_Init();
        INPUTNAME_Open(1, work->msNo);
        func_6A6990(0x4F, NULL);
        work->state = 1;
        break;
    case 1:
        INPUTNAME_GetInfo(info);
        if (info[0] == 10) {
            found = 0;
            INPUTNAME_GetName(work->name);
            for (i = 14; i >= 0; i -= 2) {
                if (strncmp(&work->name[i], "\201\100", 2) != 0) { /* not a full-width space */
                    found = 1;
                    work->name[i + 2] = 0;
                    break;
                }
            }
            if (!found) {
                work->name[0] = 0;
            }
            /* msNo >= 0: a unit record (0x7C bytes each); negative: a record of the 0x48-byte table before it */
            if (work->msNo >= 0) {
                strcpy((char *)(0x01FDEDA8 + work->msNo * 0x7C), work->name);
            } else {
                strcpy((char *)(0x01FDDB90 + -work->msNo * 0x48), work->name);
            }
            func_69C110(6);
            work->state = 2;
        } else if (info[0] == 2) {
            func_69C110(6);
            work->state = 2;
        }
        break;
    case 2:
        if (func_69C190() == 1) {
            INPUTNAME_Close();
            work->state = 3;
        }
        break;
    case 3:
        if (INPUTNAME_IsEnd() == 1) {
            func_69C1B8();
            SYS_DelTask(task);
            D_0064F950 = NULL;
        }
        break;
    }
}

/* from ovl/tmap/work/n000/ITEMNUMW_WinOpen.c */
/* Opens the "Owned" window showing how many of an item the player has (0xFFFF: no number shown). */
void ITEMNUMW_WinOpen(u16 itemNo)
{
    ItemNumWinWork *work;

    if (D_0064FA00 != NULL) {
        func_00567E68();
    }
    D_0064FA00 = SYS_RgstTask(func_00567C70, 0xC, 0xFE);
    work = (ItemNumWinWork *)D_0064FA00->state;
    work->state = 0;
    if (itemNo != 0xFFFF) {
        work->num = (s8)((GlbItemNumData *)0x01FDD000)->num[itemNo];
    } else {
        work->num = itemNo;
    }
    work->fade = 4;
    work->camera = 3;
    work->closing = 0;
    D_0064F9C0.unk0 = 3;
    D_0064F9C0.unk4 = 0x2FB;
    D_0064F9C0.unk8 = 0x153;
    D_0064F9C0.unkC = 0x54;
    D_0064F9C0.unk10 = 0xA5;
    D_0064F9C0.unk14 = 0x1E;
    D_0064F9C0.unk1C = 0xFF;
    D_0064F9C0.unk18 = 0xFF;
    D_0064F9C0.unk20 = 0x80;
    D_0064F9C0.unk38 = D_0064F958;
    D_0064F9C0.unk3C = D_0064F9A0;
    D_0064F9C0.unk24 = 0;
    D_0064F9C0.unk28 = 0;
    D_0064F9C0.unk2C = 0;
    D_0064F9C0.unk30 = 0;
    D_0064F9C0.unk34 = 0;
    func_69E290(&D_0064F9C0);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", ITEMNUMW_WinSuspendON);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", ITEMNUMW_WinSuspendOFF);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", ITEMNUMW_WinClose);

/* from ovl/tmap/work/port/ITEMNUMW_WinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 ITEMNUMW_WinIsEnd(void)
{
    return D_0064FA00 == 0;
}

/* from ovl/tmap/work/n000/ITEMNUMW_WinUpdate.c */
/* Changes the item whose owned count the "Owned" window shows (0xFFFF: no number). */
void ITEMNUMW_WinUpdate(u16 itemNo)
{
    ItemNumWinWork *work = (ItemNumWinWork *)D_0064FA00->state;

    if (itemNo != 0xFFFF) {
        work->num = (s8)((GlbItemNumData *)0x01FDD000)->num[itemNo];
    } else {
        work->num = itemNo;
    }
}

/* from ovl/tmap/work/n000/func_00567C70.c */
/* Task of the "Owned" window: fades it in/out and prints the caption and the owned count. */
void func_00567C70(Task *task)
{
    ItemNumWinWork *work = (ItemNumWinWork *)task->state;
    s32 alpha;
    s32 prevCamera;

    switch (work->state) {
    case 0:
        work->state = 2;
        break;
    case 2:
        break;
    case 4:
        func_00567E68();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
    }
    alpha = work->fade * 127 / 4 + 0x80;
    D_0064F9C0.unk18 = alpha;
    func_69E930(&D_0064F9C0);
    FSF_SetDispArea(0x153, 0x54, 0xA5, 0x1E, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x81);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 4.0f, 9.0f);
    FSF_Print("Owned");
    FSF_MoveFocus(1, 146.0f, 9.0f);
    if (work->num != 0xFFFF) {
        FSF_SetFont(0);
        FSF_SetCanning(-1);
        FSF_FlagOn(0x8000);
        FSF_SetRegion(0x66, 0x22, 1);
        FSF_MoveFocus(1, 102.0f, 4.0f);
        FSF_PrintNum(work->num, 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
    }
    FSF_ChangeCamera(prevCamera);
}

/* from ovl/tmap/work/n000/func_00567E68.c */
/* Removes the "Owned" window: unlinks its prims and deletes its task. */
void func_00567E68(void)
{
    s32 prim;

    for (prim = 0x2FB; prim < 0x300; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
    SYS_DelTask(D_0064FA00);
    D_0064FA00 = NULL;
}

/* from ovl/tmap/work/port/TMENU_KaiLvWinInit.c */
/* Clears the info window task pointer. */
void TMENU_KaiLvWinInit(void)
{
    D_0064FAB0 = NULL;
}

/* from ovl/tmap/work/n000/TMENU_KaiLvWinOpen.c */
/* Opens the "Mod Lvl Max" window for a garage slot (or puts an already open one back into its shown state). */
void TMENU_KaiLvWinOpen(s32 garageNo)
{
    KaiLvWinWork *work;

    if (D_0064FAB0 != NULL) {
        work = (KaiLvWinWork *)D_0064FAB0->state;
        work->state = 2;
        return;
    }
    D_0064FAB0 = SYS_RgstTask(func_00568000, 0xC, 0xFE);
    if (D_0064FAB0 == NULL) {
        PS2_SysError2("TMENU_KAILVWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (KaiLvWinWork *)D_0064FAB0->state;
    work->garageNo = garageNo;
    work->fade = 4;
    work->closing = work->state = 0;
    work->camera = 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TMENU_KaiLvWinSuspendON);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TMENU_KaiLvWinSuspendOFF);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TMENU_KaiLvWinClose);

/* from ovl/tmap/work/port/TMENU_KaiLvWinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 TMENU_KaiLvWinIsEnd(void)
{
    return D_0064FAB0 == 0;
}

/* from ovl/tmap/work/port/TMENU_KaiLvWinReset.c */
/* Removes the info window task and its draw prims. */
void TMENU_KaiLvWinReset(void)
{
    if (D_0064FAB0 != NULL) {
        if (((InfowWork *)D_0064FAB0->state)->state != 0) {
            func_00568248();
        }
        SYS_DelTask(D_0064FAB0);
        D_0064FAB0 = NULL;
    }
}

/* from ovl/tmap/work/n000/func_00568000.c */
/* Task of the "Mod Lvl Max" window: creates the frame, fades it in/out and prints the garage slot's level. */
void func_00568000(Task *task)
{
    KaiLvWinWork *work = (KaiLvWinWork *)task->state;
    s32 alpha;
    s32 prevCamera;

    switch (work->state) {
    case 0:
        D_0064FA70.unk0 = work->camera;
        D_0064FA70.unk4 = 0x305;
        D_0064FA70.unk8 = 0x138;
        D_0064FA70.unkC = 0x59;
        D_0064FA70.unk10 = 0xC0;
        D_0064FA70.unk14 = 0x1E;
        D_0064FA70.unk1C = 0xFF;
        D_0064FA70.unk18 = 0xFF;
        D_0064FA70.unk20 = 0x8A;
        D_0064FA70.unk38 = D_0064FA08;
        D_0064FA70.unk3C = D_0064FA50;
        D_0064FA70.unk24 = 0;
        D_0064FA70.unk28 = 0;
        D_0064FA70.unk2C = 0;
        D_0064FA70.unk30 = 0;
        D_0064FA70.unk34 = 0;
        func_69E290(&D_0064FA70);
        work->state = 2;
        break;
    case 2:
        break;
    case 4:
        break;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
    }
    alpha = work->fade * 127 / 4 + 0x80;
    D_0064FA70.unk18 = alpha;
    func_69E930(&D_0064FA70);
    if (work->state == 4) {
        TMENU_KaiLvWinReset();
        return;
    }
    FSF_SetDispArea(0x138, 0x59, 0xC0, 0x1E, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x8B);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 6.0f, 10.0f);
    FSF_Print("Mod Lvl Max");
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x81, 0x2C, 1);
    FSF_MoveFocus(1, 129.0f, 4.0f);
    FSF_PrintNum(glb_garage[work->garageNo].kaiLv, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_ChangeCamera(prevCamera);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00568248);

/* from ovl/tmap/work/port/INPUTNAME_Init.c */
/* Clears the info window task pointer. */
void INPUTNAME_Init(void)
{
    D_0064FAB8 = NULL;
}

/* from ovl/tmap/work/port/INPUTNAME_Open.c */
/* Starts the name input task: mode 0 names the hero, otherwise a character (id >= 0) or mobile suit (id < 0). */
void INPUTNAME_Open(s32 mode, s32 id)
{
    InputNameWork *work;
    s32 i;
    u16 nameMsg;

    D_0064FAB8 = SYS_RgstTask(func_00568670, 0x40, 0xFE);
    if (D_0064FAB8 == NULL) {
        PS2_SysError2("INPUTNAME_OPEN::RGST TASK FAILED\n");
    }
    work = (InputNameWork *)D_0064FAB8->state;
    work->result = -1;
    work->state = 0;
    work->mode = mode;
    if (mode == 0) {
        strcpy((char *)work->name, "            ");
        strcpy((char *)work->name, "Tristan");
        work->titleMsg = D_00590D58[0] + id;
    } else {
        strcpy((char *)work->name, "                ");
        i = 0;
        if (id >= 0) {
            for (; INPUTNAME_GLB->chara[id].name[i] != 0; i++) {
                work->name[i] = INPUTNAME_GLB->chara[id].name[i];
            }
        } else {
            for (; INPUTNAME_GLB->ms[-id - 1].name[i] != 0; i++) {
                work->name[i] = INPUTNAME_GLB->ms[-id - 1].name[i];
            }
        }
        if (id >= 0) {
            nameMsg = GAME_FIXED_DATA->unit[id].modelId;
        } else {
            nameMsg = GAME_FIXED_DATA->ms[~id].modelId;
        }
        work->titleMsg = D_00590D58[mode] + nameMsg;
    }
    work->texture[0] = -1;
    work->texture[1] = -1;
    work->readId = -1;
    work->suspend = 0;
    work->unk16 = 4;
    work->primBase = 0x3FB;
    work->unk3C = 3;
    work->unk38 = 0x80;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", INPUTNAME_SuspendON);

/* from ovl/tmap/work/port/INPUTNAME_SuspendOFF.c */
/* Resumes the name input screen and clears its result. */
void INPUTNAME_SuspendOFF(void)
{
    InputNameWork *work = (InputNameWork *)D_0064FAB8->state;

    work->result = -1;
    work->suspend = 0;
    work->state = 6;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", INPUTNAME_Close);

/* from ovl/tmap/work/port/INPUTNAME_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 INPUTNAME_IsEnd(void)
{
    return D_0064FAB8 == 0;
}

/* from ovl/tmap/work/port/INPUTNAME_GetInfo.c */
/* Stores the result of the name input screen. */
void INPUTNAME_GetInfo(s32 *result)
{
    InputNameWork *work = (InputNameWork *)D_0064FAB8->state;

    *result = work->result;
}

/* from ovl/tmap/work/port/INPUTNAME_GetName.c */
/* Copies the entered name to the caller's buffer. */
void INPUTNAME_GetName(char *dst)
{
    InputNameWork *work = (InputNameWork *)D_0064FAB8->state;

    strcpy(dst, (char *)work->name);
}

/* from ovl/tmap/work/port/INPUTNAME_Reset.c */
/* Removes the name input task with its draw prims, textures and pending disc read. */
void INPUTNAME_Reset(void)
{
    InputNameWork *work;
    s32 i;

    if (D_0064FAB8 != NULL) {
        work = (InputNameWork *)D_0064FAB8->state;
        if (work->state == 5 || work->state == 8) {
            func_69C1B8();
        }
        if (work->state >= 5) {
            for (i = 0; i < 90; i++) {
                B3D_UnLink2DDrawPrim(work->primBase + i);
            }
        }
        if (work->texture[0] != -1) {
            B3D_DelTexture(work->texture[0]);
        }
        if (work->texture[1] != -1) {
            B3D_DelTexture(work->texture[1]);
        }
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
        SYS_DelTask(D_0064FAB8);
        D_0064FAB8 = NULL;
    }
}

/* from ovl/tmap/work/port/func_00568670.c */
/* Task of the name input screen: loads its textures, handles the character table input and draws the screen. */
void func_00568670(Task *task)
{
    char buf[16];
    WinDrawInitParam init;
    WinDrawParam param;
    InputNameWork *work;
    WinQuadPrim *quad;
    B3d2DDrawPrim *prim;
    s32 handle;
    s32 old;
    s32 i;
    s32 found;
    s32 x;
    s32 prevCamera;
    s32 alpha;
    s32 row;
    s32 y;
    s32 idx;

    work = (InputNameWork *)task->state;
    switch (work->state) {
    case 0:
        work->suspend = 0;
        work->cursorAnim = 0;
        work->tab = 0;
        work->cursor = 0;
        work->col = 0;
        work->row = 0;
        work->unk16 = 4;
        work->state = 1;
        func_69C0B8(6);
        func_69C0A0(0);
    case 1:
        work->readId = _DISC_RegistReadFile(0x1C2, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(0x1C2));
            FIFO_LockMemory(handle);
            work->texture[0] = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, win_texHTop + 0x4F);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 3;
        }
        break;
    case 3:
        work->readId = _DISC_RegistReadFile(work->titleMsg, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 4;
        }
        break;
    case 4:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(work->titleMsg));
            FIFO_LockMemory(handle);
            if (work->mode == 0) {
                work->texture[1] = B3D_SetImageTexture(func_69C5B0(FIFO_GetAddress(handle), 0), 1, 0, -1, win_texHTop + 0x50);
            } else {
                work->texture[1] = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, win_texHTop + 0x50);
            }
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            init.unk0 = work->unk3C;
            init.unk4 = work->primBase;
            init.unk8 = 0x200;
            init.unkC = 0x1C0;
            init.unk10 = 0x5A;
            init.unk14 = D_005916F0;
            init.unk18 = (s32)D_00590D60;
            init.unk1C = D_00590D80;
            init.unk20 = (s32)D_00590F30;
            init.unk24 = (s32)D_005916B0[work->mode];
            init.unk28 = (s32)D_005916D0;
            func_69F178(&init);
            B3D_Get2DDrawPrim(work->primBase + 0x59)->unk28 = work->texture[1];
            ((WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase))->unk98 = work->texture[0];
            work->state = 5;
            func_69C0A0(1);
        }
        break;
    case 5:
        if (func_69C168() == 1) {
            func_69C1B8();
            work->state = 6;
        }
        break;
    case 6:
        if (sys_padRepeat[0] & 0x1000) {
            old = work->row;
            if (work->col == D_00590D40[work->tab]) {
                work->row = (old + 4) % 5;
            } else {
                work->row = (old - 1 + D_00590D48[work->tab]) % D_00590D48[work->tab];
            }
            if (!(sys_padTrig[0] & 0x1000)) {
                if (old < work->row) {
                    work->row = old;
                }
            }
            if (old != work->row) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            old = work->row;
            if (work->col == D_00590D40[work->tab]) {
                work->row = (old + 1) % 5;
            } else {
                work->row = (old + 1) % D_00590D48[work->tab];
            }
            if (!(sys_padTrig[0] & 0x4000)) {
                if (work->row < old) {
                    work->row = old;
                }
            }
            if (old != work->row) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x8000) {
            old = work->col;
            work->col = (old + D_00590D40[work->tab]) % (D_00590D40[work->tab] + 1);
            if (!(sys_padTrig[0] & 0x8000)) {
                if (old < work->col) {
                    work->col = old;
                }
            }
            if (old != work->col) {
                SNDDRV_StartSound(0xFC);
            }
            if (work->col != D_00590D40[work->tab]) {
                if (work->row >= D_00590D48[work->tab]) {
                    work->row = D_00590D48[work->tab] - 1;
                }
            } else if (work->row >= 5) {
                work->row = 4;
            }
        } else if (sys_padRepeat[0] & 0x2000) {
            old = work->col;
            work->col = (old + 1) % (D_00590D40[work->tab] + 1);
            if (!(sys_padTrig[0] & 0x2000)) {
                if (work->col < old) {
                    work->col = old;
                }
            }
            if (old != work->col) {
                SNDDRV_StartSound(0xFC);
            }
            if (work->col != D_00590D40[work->tab]) {
                if (work->row >= D_00590D48[work->tab]) {
                    work->row = D_00590D48[work->tab] - 1;
                }
            } else if (work->row >= 5) {
                work->row = 4;
            }
        } else if (sys_padTrig[0] & 4) {
            if (work->cursor > 0) {
                work->cursor--;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 8) {
            if (work->cursor < D_00590D50[work->mode] - 1) {
                work->cursor++;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 2) {
            work->tab = (work->tab + 1) % 3;
            SNDDRV_StartSound(0xFC);
            if (work->col != D_00590D40[work->tab]) {
                if (work->row >= D_00590D48[work->tab]) {
                    work->row = D_00590D48[work->tab] - 1;
                }
            }
        } else if (sys_padTrig[0] & 1) {
            work->tab = (work->tab + 2) % 3;
            SNDDRV_StartSound(0xFC);
            if (work->col != D_00590D40[work->tab]) {
                if (work->row >= D_00590D48[work->tab]) {
                    work->row = D_00590D48[work->tab] - 1;
                }
            }
        } else if (sys_padTrig[0] & 0x800) {
            if (strncmp((char *)work->name, "                  ", D_00590D50[work->mode]) != 0) {
                work->result = 10;
                work->state = 7;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (sys_padTrig[0] & 0x80) {
            found = 0;
            for (i = work->cursor; i < D_00590D50[work->mode]; i++) {
                if (strncmp((char *)&work->name[i], " ", 1) != 0) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                for (i = work->cursor; i < D_00590D50[work->mode] - 1; i++) {
                    strncpy((char *)&work->name[i], (char *)&work->name[i + 1], 1);
                }
                strncpy((char *)&work->name[D_00590D50[work->mode] - 1], " ", 1);
            } else {
                if (work->cursor > 0) {
                    work->cursor--;
                }
                strncpy((char *)&work->name[work->cursor], " ", 1);
            }
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x20) {
            work->result = 2;
            work->state = 7;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->col == D_00590D40[work->tab]) {
                if (work->row == 3) {
                    found = 0;
                    for (i = work->cursor; i < D_00590D50[work->mode]; i++) {
                        if (strncmp((char *)&work->name[i * 2], " ", 1) != 0) {
                            found = 1;
                            break;
                        }
                    }
                    if (found) {
                        for (i = work->cursor; i < D_00590D50[work->mode] - 1; i++) {
                            strncpy((char *)&work->name[i], (char *)&work->name[i + 1], 1);
                        }
                        strncpy((char *)&work->name[D_00590D50[work->mode] - 1], " ", 1);
                    } else {
                        if (work->cursor > 0) {
                            work->cursor--;
                        }
                        strncpy((char *)&work->name[work->cursor], " ", 1);
                    }
                    SNDDRV_StartSound(0xFD);
                } else if (work->row == 4) {
                    if (strncmp((char *)work->name, "                  ", D_00590D50[work->mode]) != 0) {
                        work->result = 10;
                        work->state = 7;
                        SNDDRV_StartSound(0xFD);
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                } else {
                    work->tab = work->row;
                    SNDDRV_StartSound(0xFD);
                    if (work->col != D_00590D40[work->tab]) {
                        if (work->row >= D_00590D48[work->tab]) {
                            work->row = D_00590D48[work->tab] - 1;
                        }
                    }
                }
            } else {
                SNDDRV_StartSound(0xFD);
                idx = work->row * D_00590D40[work->tab] + work->col;
                if (work->tab == 0) {
                    strncpy((char *)&work->name[work->cursor], &D_005917D8[idx], 1);
                } else if (work->tab == 1) {
                    strncpy((char *)&work->name[work->cursor], &D_00591890[idx], 1);
                } else {
                    strncpy((char *)&work->name[work->cursor], &D_00591948[idx], 1);
                }
                if (work->cursor < D_00590D50[work->mode] - 1) {
                    work->cursor++;
                }
            }
        }
        break;
    case 7:
        break;
    case 8:
        work->state = 9;
        break;
    case 9:
        break;
    }
    if (work->state < 5) {
        return;
    }
    if (work->state == 9) {
        INPUTNAME_Reset();
        return;
    }
    alpha = work->unk16 * 127 / 4 + 0x80;
    if (work->suspend) {
        if (work->unk16 > 0) {
            work->unk16--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->unk16 < 4) {
            work->unk16++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    param.unk0 = work->primBase;
    param.unk4 = 0x5A;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = work->unk38;
    param.unk24 = D_00590D80;
    param.unk28 = (s32)D_00590F30;
    param.unk2C = (s32)D_005916B0[work->mode];
    param.unk30 = (s32)D_005916D0;
    param.unk34 = (s32)D_00590D60;
    param.unk38 = D_005916F0;
    func_69F370(&param);
    if (work->mode == 0) {
        prim = B3D_Get2DDrawPrim(work->primBase + 0x53);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(work->primBase + 0x54);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(work->primBase + 0x55);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(work->primBase + 0x56);
        prim->unk8 &= ~1;
    }
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x3E);
    if (work->col != D_00590D40[work->tab]) {
        y = work->row * 0x1C + 0x1C;
        x = work->col * 0x18 + work->col / 5 * 8;
        quad->x[0] += x;
        quad->y[0] += y;
        quad->y[1] = quad->y[0];
        quad->y[2] = quad->y[0] + 22.0f;
        quad->y[3] = quad->y[2];
        quad->x[1] = quad->x[0] + 22.0f;
        quad->x[2] = quad->x[1];
        quad->x[3] = quad->x[0];
    } else {
        y = work->row * 0x20 + 0x20;
        quad->x[0] += 391.0f;
        quad->y[0] += y;
        quad->x[1] = quad->x[0] + 72.0f;
        quad->x[2] = quad->x[1];
        quad->x[3] = quad->x[0];
        quad->y[1] = quad->y[0];
        quad->y[2] = quad->y[0] + 24.0f;
        quad->y[3] = quad->y[2];
    }
    func_6A0820(work->primBase + 0x57, D_00591692, work->cursorAnim, alpha);
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x57);
    x = work->cursor * 12;
    quad->x[0] += x;
    quad->x[1] += x;
    quad->x[2] = quad->x[1];
    quad->x[3] = quad->x[0];
    B3D_Get2DDrawPrim(work->primBase + 0x58)->unk32 = -(x + -0x47);
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x3D);
    y = work->tab * 0x20 + 0x20;
    quad->y[0] += y;
    quad->y[2] += y;
    quad->y[1] = quad->y[0];
    quad->y[3] = quad->y[2];
    FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    FSF_SetPriority((u16)work->unk38 + 6);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->unk3C);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_MOVE_FOCUS(418.0f, 175.0f, 1);
    FSF_Print("Upr Case");
    FSF_MOVE_FOCUS(418.0f, 207.0f, 1);
    FSF_Print("Lwr Case");
    FSF_MOVE_FOCUS(418.0f, 239.0f, 1);
    FSF_Print("#/Symbol");
    FSF_MOVE_FOCUS(418.0f, 271.0f, 1);
    FSF_Print("Delete");
    if (strncmp((char *)work->name, "            ", D_00590D50[work->mode]) == 0) {
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(work->primBase + 0x3C);
        quad->color[0].r >>= 1;
        quad->color[1].r >>= 1;
        quad->color[2].r >>= 1;
        quad->color[3].r >>= 1;
        quad->color[0].g >>= 1;
        quad->color[1].g >>= 1;
        quad->color[2].g >>= 1;
        quad->color[3].g >>= 1;
        quad->color[0].b >>= 1;
        quad->color[1].b >>= 1;
        quad->color[2].b >>= 1;
        quad->color[3].b >>= 1;
        FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
    }
    FSF_MOVE_FOCUS(418.0f, 303.0f, 1);
    FSF_Print("Enter");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    buf[1] = 0;
    for (i = 0; i < D_00590D50[work->mode]; i++) {
        strncpy(buf, (char *)&work->name[i], 1);
        FSF_MOVE_FOCUS(i * 12 + 0xB9, 87.0f, 1);
        FSF_Print("%s", buf);
    }
    if (work->tab == 0) {
        for (row = 0; row < 3; row++) {
            for (i = 0; i < 5; i++) {
                FSF_MOVE_FOCUS(i * 0x18 + 0x1B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591750[i + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x9B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591750[i + 5 + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x11B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591750[i + 10 + row * 15]);
            }
        }
    } else if (work->tab == 1) {
        for (row = 0; row < 3; row++) {
            for (i = 0; i < 5; i++) {
                FSF_MOVE_FOCUS(i * 0x18 + 0x1B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591808[i + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x9B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591808[i + 5 + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x11B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_00591808[i + 10 + row * 15]);
            }
        }
    } else {
        for (row = 0; row < 3; row++) {
            for (i = 0; i < 5; i++) {
                FSF_MOVE_FOCUS(i * 0x18 + 0x1B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_005918C0[i + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x9B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_005918C0[i + 5 + row * 15]);
                FSF_MOVE_FOCUS(i * 0x18 + 0x11B, (row + 1) * 0x1C + 0x8F, 1);
                FSF_Print("%s", D_005918C0[i + 10 + row * 15]);
            }
        }
    }
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_MOVE_FOCUS(32.0f, 386.0f, 1);
    FSF_SetFontColor(alpha * 0x40 / 0xFF, alpha * 0x40 / 0xFF, alpha * 0xE0 / 0xFF, 0xFF);
    FSF_Print("\x81\x7E");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:Input");
    FSF_MOVE_FOCUS(32.0f, 410.0f, 1);
    FSF_SetFontColor(alpha * 0xC2 / 0xFF, alpha * 0x83 / 0xFF, alpha * 0xCB / 0xFF, 0xFF);
    FSF_Print("\x81\xA0");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:Delete");
    FSF_MOVE_FOCUS(159.0f, 386.0f, 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print("L1/R1 button:Move Cursor");
    FSF_MOVE_FOCUS(159.0f, 410.0f, 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print("L2/R2 button:Change types");
    FSF_MOVE_FOCUS(370.0f, 410.0f, 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print("START button:Done");
    FSF_ChangeCamera(prevCamera);
}

/* from ovl/tmap/work/port/SNTEND_LoadStart.c */
void SNTEND_LoadStart(void)
{
    Task *task = SYS_RgstTask(func_00569E80, 12, 255);
    u8 *state = task->state;
    D_00591A5C = task;
    ((s32 *)state)[2] = -1;
    state[0] = 0;
}

/* from ovl/tmap/work/port/SNTEND_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEndLoad(void)
{
    return D_00591A5C == 0;
}

/* from ovl/tmap/work/port/SNTEND_LoadReset.c */
void SNTEND_LoadReset(void)
{
    if (win_texHList[70] != -1) {
        B3D_DelTexture(win_texHList[70]);
        win_texHList[70] = -1;
        if (D_00591A5C != NULL) {
            s32 *state = (s32 *)D_00591A5C->state;
            if (state[2] != -1) {
                DISC_ReadCancel(state[2]);
                state[2] = -1;
            }
            SYS_DelTask(D_00591A5C);
            D_00591A5C = NULL;
        }
    }
}

/* from ovl/tmap/work/port/func_00569E80.c */
void func_00569E80(Task *task)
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
        D_00591A5C = NULL;
        break;
    }
}

/* from ovl/tmap/work/port/SMENU_LoadInit.c */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_00591A5C = NULL;
}

/* from ovl/tmap/work/port/SMENU_LoadStart.c */
void SMENU_LoadStart(s32 mode)
{
    Task *task;
    MenuTextureLoad *load;
    s32 texture = win_texHList[D_00591978[0]];
    if (texture != -1) return;
    if (D_00591A5C != NULL) {
        load = (MenuTextureLoad *)D_00591A5C->state;
        load->mode = mode;
    } else {
        task = SYS_RgstTask(func_0056A030, 12, 255);
        load = (MenuTextureLoad *)task->state;
        D_00591A5C = task;
        load->readId = texture;
        load->mode = mode;
        load->state = 0;
    }
}

/* from ovl/tmap/work/port/SMENU_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SMENU_IsEndLoad(void)
{
    return D_00591A5C == 0;
}

/* from ovl/tmap/work/port/func_0056A030.c */
/* Load the menu texture archive and process the six party portrait slots. */
void func_0056A030(Task *task)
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
                    win_texHList[D_00591978[i]] = B3D_SetImageTexture(func_69C5B0(file, i), 1, 0, -1, win_texHTop + D_00591978[i]);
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
            D_00591A5C = NULL;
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
                win_texHList[work->index - 1] = B3D_SetImageTexture(func_69C5B0(file, 0), 1, 0, -1, win_texHTop + (work->index - 1));
                win_texHList[work->index + 5] = B3D_SetImageTexture(func_69C5B0(file, 1), 1, 0, -1, win_texHTop + 5 + work->index);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            if (work->index == 6) {
                SYS_DelTask(task);
                D_00591A5C = NULL;
            } else {
                work->state = 2;
            }
        }
        break;
    }
}

/* from ovl/tmap/work/port/SMENU_LoadReset.c */
void SMENU_LoadReset(void)
{
    if (D_00591A5C != NULL) {
        s32 *state = (s32 *)D_00591A5C->state;
        if (state[2] != -1) {
            DISC_ReadCancel(state[2]);
            state[2] = -1;
        }
        SYS_DelTask(D_00591A5C);
        D_00591A5C = NULL;
    }
}

/* from ovl/tmap/work/port/TMENU_StatusWinInit.c */
/* Initialises the status screen and the info windows it uses (sub module's PilotInfo/MSInfo/SobiInfo/KaizoLvInfo/MSWin/PartsInfo inits). */
void TMENU_StatusWinInit(void)
{
    D_0064FABC = NULL;
    func_6A2B20();
    func_6A9E50();
    func_6AFC98();
    func_6A8120();
    func_6AB0C0();
    func_6AB678();
}

/* from ovl/tmap/work/port/TMENU_StatusWinOpen.c */
/* Opens the status screen for a character (chara < 0: a stock MS, ~chara), or re-shows it when it is already open. */
void TMENU_StatusWinOpen(s32 chara)
{
    TmenuStatusWinWork *work;
    s32 param[8];

    if (D_0064FABC != NULL) {
        work = (TmenuStatusWinWork *)D_0064FABC->state;
        work->state = 2;
        work->unk4 = -1;
        return;
    }
    D_0064FABC = SYS_RgstTask(func_0056A730, sizeof(TmenuStatusWinWork), 0xFF);
    work = (TmenuStatusWinWork *)D_0064FABC->state;
    if (chara >= 0) {
        work->charaNo = chara;
    }
    func_6A9E60(chara, 0x101, 0x38, 0);
    if (chara >= 0) {
        func_6A2B30(work->charaNo);
        func_6959C8(chara, param, 0);
    } else {
        func_6AB0D0(chara);
        func_6959C8(~chara, param, 1);
    }
    func_6A9F30((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
    func_6AFCA8(chara);
    func_6A8130(chara, 0x101, 0x15D);
    work = (TmenuStatusWinWork *)D_0064FABC->state;
    work->unk4 = -1;
    work->chara = chara;
    work->page = 0;
    work->unk3 = 0;
    work->state = 0;
}

/* from ovl/tmap/work/port/TMENU_StatusWinClose.c */
/* Starts closing the status screen: closes the info windows of the page that is shown. */
void TMENU_StatusWinClose(void)
{
    TmenuStatusWinWork *work = (TmenuStatusWinWork *)D_0064FABC->state;

    work->state = 4;
    if (work->chara >= 0) {
        switch (work->page) {
        case 0:
            func_6A2CA0();
            func_6A9FA8();
            func_6AFDB0();
            func_6A8230();
            break;
        case 1:
            func_6AB220();
            func_6A9FA8();
            func_6ABA18();
            break;
        }
    } else {
        switch (work->page) {
        case 0:
            func_6AB220();
            func_6A9FA8();
            func_6AFDB0();
            func_6A8230();
            break;
        case 1:
            func_6AB220();
            func_6A9FA8();
            func_6ABA18();
            break;
        }
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", TMENU_StatusWinGetInfo);

/* from ovl/tmap/work/port/TMENU_StatusWinIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 TMENU_StatusWinIsEnd(void)
{
    return D_0064FABC == 0;
}

/* from ovl/tmap/work/port/TMENU_StatusWinReset.c */
/* Kills the status window task and all of its sub-windows at once. */
void TMENU_StatusWinReset(void)
{
    if (D_0064FABC != NULL) {
        func_6A2CC8();
        func_6A9FD0();
        func_6AFDD8();
        func_6A8258();
        func_6ABA40();
        func_6AB248();
        SYS_DelTask(D_0064FABC);
        D_0064FABC = NULL;
    }
}

/* from ovl/tmap/work/port/func_0056A730.c */
/* Status window task: switches between the pilot and MS pages, flips the parts page and closes on cancel. */
void func_0056A730(Task *task)
{
    TMenuStatusWinWork *work = (TMenuStatusWinWork *)task->state;
    s32 next;

    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        if (func_6AB090()) {
            if (D_003C98C0 & 0x20) {
                work->state = work->unk4 = 2;
                SNDDRV_StartSound(0xFE);
            } else if (D_003C98C0 & 0x40) {
                next = (work->page + 1) & 1;
                func_0056AA00(work->page, next);
                SNDDRV_StartSound(0xFD);
                work->page = next;
            } else if (D_003C98C8 & 0x8000) {
                next = (work->page + 1) & 1;
                func_0056AA00(work->page, next);
                work->page = next;
                SNDDRV_StartSound(0xFD);
            } else if (D_003C98C8 & 0x2000) {
                next = (work->page + 1) & 1;
                func_0056AA00(work->page, next);
                work->page = next;
                SNDDRV_StartSound(0xFD);
            } else if (D_003C98C0 & 0x10) {
                if (work->page == 1) {
                    SNDDRV_StartSound(0xFD);
                    work->partsPage = 1 - work->partsPage;
                    func_6AB780(work->partsPage);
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

/* from ovl/tmap/work/port/TMENU_StatusWinChangeChara.c */
/* Status window: switches all sub-windows to another party member (chara < 0: a unit given as ~msNo). */
void TMENU_StatusWinChangeChara(s32 chara)
{
    TMenuStatusWinWork *work = (TMenuStatusWinWork *)D_0064FABC->state;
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
                func_6A2CA0();
                func_6AB0D0(chara);
            }
        } else if (chara >= 0) {
            func_6AB220();
            func_6A2B30(work->memberNo);
        }
    }
    work->chara = chara;
    switch (work->page) {
    case 0:
        if (chara >= 0) {
            func_6A2BC8(work->memberNo);
        } else {
            func_6AB190(chara);
        }
        func_6A9F60(work->chara);
        func_6AFD40(work->chara);
        func_6A81E8(work->chara);
        break;
    case 1:
        func_6AB190(chara);
        func_6A9F60(work->chara);
        func_6AB758(work->chara);
        break;
    }
    if (work->chara >= 0) {
        func_6959C8(chara, param, 0);
    } else {
        func_6959C8(~chara, param, 1);
    }
    func_6A9F30((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
}

/* from ovl/tmap/work/port/func_0056AA00.c */
/* Status window: closes the sub-windows of the old page (pilot or MS) and opens the ones of the new page. */
void func_0056AA00(u8 oldPage, u8 newPage)
{
    TMenuStatusWinWork *work = (TMenuStatusWinWork *)D_0064FABC->state;

    if (work->chara >= 0) {
        switch (oldPage) {
        case 0:
            func_6A2CA0();
            func_6AFDB0();
            func_6A8230();
            break;
        case 1:
            func_6AB220();
            func_6ABA18();
            break;
        }
        switch (newPage) {
        case 0:
            func_6A2B30(work->memberNo);
            func_6AFCA8(work->chara);
            func_6A8130(work->chara, 0x101, 0x15D);
            break;
        case 1:
            func_6AB0D0(work->chara);
            func_6AB688(work->chara, 0x101, 0xB1, 0);
            func_6AB780(work->partsPage);
            break;
        }
    } else {
        switch (oldPage) {
        case 0:
            func_6AFDB0();
            func_6A8230();
            break;
        case 1:
            func_6ABA18();
            break;
        }
        switch (newPage) {
        case 0:
            func_6AFCA8(work->chara);
            func_6A8130(work->chara, 0x101, 0x15D);
            break;
        case 1:
            func_6AB688(work->chara, 0x101, 0xB1, 0);
            func_6AB780(work->partsPage);
            break;
        }
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", SUBGAMEN_LoadStart);

/* from ovl/tmap/work/port/SUBGAMEN_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SUBGAMEN_IsEndLoad(void)
{
    return D_0064FAC0 == 0;
}

/* from ovl/tmap/work/port/SUBGAME_LoadReset.c */
/* Frees the sub screen's window and face textures and stops its loader task. */
void SUBGAME_LoadReset(void)
{
    SubBgWork *work;
    s32 i;

    for (i = 0; i < 43; i++) {
        if (win_texHList[D_00591A60[i]] != -1) {
            B3D_DelTexture(win_texHList[D_00591A60[i]]);
            win_texHList[D_00591A60[i]] = -1;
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
    if (D_0064FAC0 != NULL) {
        work = (SubBgWork *)D_0064FAC0->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        SYS_DelTask(D_0064FAC0);
        D_0064FAC0 = NULL;
    }
}

/* from ovl/tmap/work/port/func_0056ACE0.c */
/* Sub screen loader task: loads the window textures, then the face textures of every party member. */
void func_0056ACE0(Task *task)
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
                win_texHList[D_00591A60[i]] = B3D_SetImageTexture(func_69C5B0(file, i), 1, 0, -1, win_texHTop + D_00591A60[i]);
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
            D_0064FAC0 = NULL;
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
            win_texHList[work->index - 1] = B3D_SetImageTexture(func_69C5B0(file, 0), 1, 0, -1, win_texHTop + (work->index - 1));
            win_texHList[work->index + 5] = B3D_SetImageTexture(func_69C5B0(file, 1), 1, 0, -1, win_texHTop + 5 + work->index);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            if (work->index == 6) {
                SYS_DelTask(task);
                D_0064FAC0 = NULL;
            } else {
                work->state = 2;
            }
        }
        break;
    }
}

/* from ovl/tmap/work/n001/ColorList_Open.c */
/* Opens the colour list: starts its task, opens the scroll window and links one colour chip prim per row. */
s32 ColorList_Open(s32 camera)
{
    TmapWinWork *win;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 rowY;
    f32 barLen;
    f32 barScale;

    D_00591B10 = SYS_RgstTask(func_0056B458, 4, (u16)D_00591B24);
    D_0064FAE0 = 38;
    D_0064FADC = 12;
    D_0064FAC8 = 1;
    D_00591B18 = 3;
    D_0064FAD0 = COLOR_LIST_SAVE->cursor;
    D_0064FAD8 = COLOR_LIST_SAVE->top;
    D_0064FAD4 = 0;
    D_00591B14 = func_6A0CA8(D_00591B24 - 1);
    win = (TmapWinWork *)D_00591B14->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk16 = 100;
    win->unk3 = 1;
    win->unk33 = 1;
    win->unk32 = 1;
    win->unkC = 1;
    win->unk17 = 1;
    win->unk4 = 63;
    win->unk6 = 86;
    win->unk8 = 245;
    win->unkA = 298;
    win->unkE = 5;
    win->unk12 = 179;
    win->unk22 = (D_0064FADC - 1) * 24 + 20;
    win->unk14 = 20;
    win->unk10 = D_0059E638[0];
    win->unk20 = D_0059E638[0];
    win->unk1C = 0.0f;
    barScale = (f32)win->unk22 / (f32)D_0064FAE0;
    barLen = barScale * (f32)D_0064FADC;
    D_0064FAC4 = barScale;
    win->unk24 = D_00591B20;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk18 = barLen - 8.0f;
    win->unk30 = D_00591B1C + D_0064FAE0;
    for (i = 0; i < D_0064FADC; i++) {
        prim = B3D_Get2DDrawPrim(D_00591B1C + i);
        prim->unk8 = 0x100;
        prim->unkC = camera;
        prim->unkF = 3;
        prim->unkD = 1;
        prim->unkE = D_00591B20 + 4;
        prim->color.r = 255;
        prim->color.g = 255;
        prim->color.b = 255;
        prim->color.a = 255;
        prim->unk2E = 32;
        prim->unk30 = 16;
        prim->unk28 = -1;
        prim->unk2A = 0;
        prim->unk2C = 0;
        prim->unk32 = 0;
        prim->unk34 = 0;
        prim->unk38 = 1.0f;
        prim->unk3C = 0;
        prim->x = win->unk4 + 191;
        rowY = i * 24 + 8;
        prim->y = win->unk6 + rowY;
        prim->unk48 = ourGlobals.zBufferNear;
        B3D_Link2DDrawPrim(D_00591B1C + i);
    }
    return 1;
}

/* from ovl/tmap/work/port/ColorList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 ColorList_GetStat(void)
{
    return D_00591B18;
}

/* from ovl/tmap/work/port/ColorList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 ColorList_GetPressButton(void)
{
    return D_0064FACC;
}

/* from ovl/tmap/work/n001/ColorList_GetCursorPos.c */
/* Returns the index of the selected colour (cursor row + scroll position). */
s32 ColorList_GetCursorPos(void)
{
    return D_0064FAD0 + D_0064FAD8;
}

/* from ovl/tmap/work/n001/ColorList_Close.c */
/* Closes the colour list: remembers the cursor, deletes the task, closes the window and unlinks the colour chips. */
s32 ColorList_Close(void)
{
    s32 i;

    if (D_00591B18 != 0) {
        COLOR_LIST_SAVE->cursor = D_0064FAD0;
        COLOR_LIST_SAVE->top = D_0064FAD8;
        SYS_DelTask(D_00591B10);
        D_00591B14->state[0] = 1;
        D_00591B18 = 0;
        D_00591B10 = NULL;
        D_00591B14 = NULL;
        for (i = 0; i < D_0064FADC; i++) {
            B3D_UnLink2DDrawPrim(D_00591B1C + i);
        }
        return 1;
    }
    return 0;
}

/* from ovl/tmap/work/n001/ColorList_Suspend.c */
/* Suspends (non-zero) or resumes the colour list; returns 0 when the list is not open. */
s32 ColorList_Suspend(s32 suspend)
{
    if (D_00591B18 != 0) {
        if (suspend) {
            D_00591B18 = 2;
        } else {
            D_00591B18 = 1;
        }
        return 1;
    }
    return 0;
}

/* from ovl/tmap/work/n001/func_0056B458.c */
/* Task of the colour list: cursor/scroll input, cursor blink and scroll bar, then prints the visible colour names and tints their chips. */
void func_0056B458(Task *task)
{
    TmapWinWork *win = (TmapWinWork *)D_00591B14->state;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 step;

    if (D_00591B18 == 3) {
        D_00591B18 = 1;
    } else if (D_00591B18 == 1) {
        if ((sys_padTrig[0] & 0x40) && D_0064FAC8 != 0) {
            SNDDRV_StartSound(0xFD);
            D_00591B18 = 2;
            D_0064FACC = 1;
        } else if (sys_padTrig[0] & 2) {
            step = D_0064FAE0 - (D_0064FAD8 + D_0064FADC);
            if (D_0064FADC < step) {
                step = D_0064FADC;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8 += step;
            } else if (D_0064FAD0 != D_0064FADC - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0 = D_0064FADC - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            step = D_0064FAD8;
            if (D_0064FADC < step) {
                step = D_0064FADC;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8 -= step;
            } else if (D_0064FAD0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0 = 0;
            }
        } else if (sys_padTrig[0] & 0x1000) {
            if (D_0064FAD0 == 0 && D_0064FAD8 == 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0 = D_0064FADC - 1;
                if (D_0064FAE0 >= D_0064FADC) {
                    D_0064FAD8 = D_0064FAE0 - D_0064FADC;
                }
            } else if (D_0064FAD0 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0--;
            } else if (D_0064FAD8 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8--;
            } else if (D_0064FAD0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0--;
            }
        } else if (sys_padRepeat[0] & 0x1000) {
            if (D_0064FAD0 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0--;
            } else if (D_0064FAD8 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8--;
            } else if (D_0064FAD0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0--;
            }
        } else if (sys_padTrig[0] & 0x4000) {
            if (D_0064FAD0 + D_0064FAD8 == D_0064FAE0 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8 = 0;
                D_0064FAD0 = 0;
            } else if (D_0064FAD0 < D_0064FADC - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0++;
            } else if (D_0064FAD0 + D_0064FAD8 < D_0064FAE0 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8++;
            } else if (D_0064FAD0 < D_0064FADC - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0++;
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            if (D_0064FAD0 < D_0064FADC - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0++;
            } else if (D_0064FAD8 + D_0064FAD0 < D_0064FAE0 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD8++;
            } else if (D_0064FAD0 < D_0064FADC - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAD0++;
            }
        } else if ((sys_padTrig[0] & 0x20) && D_0064FAC8 != 0) {
            SNDDRV_StartSound(0xFE);
            D_00591B18 = 2;
            D_0064FACC = 0;
        }
    }

    /* cursor blink */
    if (D_00591B18 == 2) {
        win->unk16 = 50;
    } else if (D_0064FAD4 != 0) {
        step = win->unk16;
        step += B3D_GetVSyncInterval();
        if (step <= 100) {
            win->unk16 = step;
        } else {
            win->unk16 = 100;
            D_0064FAD4 = 0;
        }
    } else {
        step = win->unk16;
        step -= B3D_GetVSyncInterval();
        if (step < 0) {
            win->unk16 = 0;
            D_0064FAD4 = 1;
        } else {
            win->unk16 = step;
        }
    }
    win->unk10 = D_0059E638[D_0064FAD0];

    /* scroll bar position */
    if (win->unk17 != 0) {
        win->unk1C = D_0064FAC4 * (f32)D_0064FAD8;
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
        FSF_SetPriority((u16)D_00591B20 + 4);
        FSF_SetFontColor(255, 255, 255, 255);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 255);
        for (i = 0; i < D_0064FADC; i++) {
            FSF_MoveFocus(1, 12.0f, D_0059E650[i]);
            FSF_Print(glb_colorName[D_0064FAD8 + i]);
            prim = B3D_Get2DDrawPrim(D_00591B1C + i);
            if (D_0064FAD8 + i == 0) {
                prim->unk8 &= ~1;
            } else {
                prim->unk8 |= 1;
                prim->color = D_00591B28[D_0064FAD8 + i - 1];
            }
        }
    } else {
        for (i = 0; i < D_0064FADC; i++) {
            prim = B3D_Get2DDrawPrim(D_00591B1C + i);
            prim->unk8 &= ~1;
        }
    }
}

/* from ovl/tmap/work/n002/ColorWindow_Open.c */
/* Opens the colour window for unit no (or MS ~no) on the given camera: starts its task and its window frame. */
s32 ColorWindow_Open(s32 no, s32 camera)
{
    ColorWindowWork *work;
    TmapWinWork *win;

    D_00591BC0 = SYS_RgstTask(func_0056C340, sizeof(ColorWindowWork), (u16)D_00591BE0);
    work = (ColorWindowWork *)D_00591BC0->state;
    work->unkC = 0;
    ColorWindow_Refresh(no);
    D_0064FAF4 = 12;
    D_0064FAF0 = 12;
    D_00591BC4 = func_6A0CA8(D_00591BE0 - 1);
    win = (TmapWinWork *)D_00591BC4->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 8;
    win->unk6 = 0x4C;
    win->unk8 = 0xFF;
    win->unkA = 0x13B;
    win->unkE = 5;
    win->unk10 = 12;
    win->unk12 = 0xF2;
    win->unk14 = 0x14;
    win->unk16 = 100;
    win->unk32 = 0;
    win->unk17 = 0;
    win->unk33 = 1;
    win->unkC = 1;
    win->unk24 = D_00591BDC;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = (u16)D_00591BD8;
    D_00591BCC = 1;
    D_00591BC8 = 3;
    D_0064FAEC = 0;
    return 1;
}

/* from ovl/tmap/work/port/ColorWindow_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 ColorWindow_GetStat(void)
{
    return D_00591BC8;
}

/* from ovl/tmap/work/port/CorlorWindow_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 CorlorWindow_GetPressButton(void)
{
    return D_0064FAE8;
}

/* from ovl/tmap/work/port/ColorWindow_GetCursorPos.c */
/* Returns nonzero while the config window is open. */
s32 ColorWindow_GetCursorPos(void)
{
    return D_0064FAEC;
}

/* from ovl/tmap/work/n002/ColorWindow_Close.c */
/* Closes the colour window: deletes its task and tells the window frame to close. */
s32 ColorWindow_Close(void)
{
    SYS_DelTask(D_00591BC0);
    ((TmapWinWork *)D_00591BC4->state)->unk0 = 1;
    D_00591BC8 = 0;
    D_00591BC0 = NULL;
    D_00591BC4 = NULL;
    return 1;
}

/* from ovl/tmap/work/n002/ColorWindow_Refresh.c */
/* Reloads the colour slots of unit no (or of MS ~no when no is negative) into the colour window; -1 marks a slot with no part. */
s32 ColorWindow_Refresh(s32 no)
{
    ColorWindowWork *work;
    s32 isMs;
    s32 i;
    u16 infoNo;
    u8 type;
    u16 mainWeapon;
    u16 subWeapon;
    u16 sub2;
    u16 sub3;
    u16 sub4;

    work = (ColorWindowWork *)D_00591BC0->state;
    work->no = no;
    isMs = 0;
    if (no < 0) {
        isMs = 1;
        no = ~no;
    }
    if (!isMs) {
        if (CW_UNIT(no).parts[0] != 0xFFFF) {
            work->col[0] = CW_UNIT(no).partCol[0];
        } else {
            work->col[0] = -1;
        }
        if (CW_UNIT(no).parts[1] != 0xFFFF) {
            work->col[1] = CW_UNIT(no).partCol[1];
        } else {
            work->col[1] = -1;
        }
        if (CW_UNIT(no).parts[2] != 0xFFFF) {
            work->col[2] = CW_UNIT(no).partCol[2];
        } else {
            work->col[2] = -1;
        }
        if (CW_UNIT(no).parts[3] != 0xFFFF) {
            work->col[3] = CW_UNIT(no).partCol[3];
        } else {
            work->col[3] = -1;
        }
        if (CW_UNIT(no).parts[4] != 0xFFFF) {
            work->col[4] = CW_UNIT(no).partCol[4];
        } else {
            work->col[4] = -1;
        }
        if (CW_UNIT(no).parts[5] != 0xFFFF) {
            work->col[5] = CW_UNIT(no).partCol[5];
        } else {
            work->col[5] = -1;
        }
        sub2 = 0xFFFF;
        sub3 = 0xFFFF;
        sub4 = 0xFFFF;
        subWeapon = 0xFFFF;
        mainWeapon = 0xFFFF;
        for (i = 0; i < 4; i++) {
            if (COLORWIN_GLB->unit[no].weapons[i] != 0xFFFF) {
                infoNo = CW_ITEM(COLORWIN_GLB->unit[no].weapons[i]).infoNo;
                type = CW_WEAPON(infoNo).type;
                if (type == 7 || type == 9 || type == 11 || type == 12) {
                    mainWeapon = COLORWIN_GLB->unit[no].weapons[i];
                }
                type = CW_WEAPON(infoNo).type;
                if (type == 8 || type == 10) {
                    subWeapon = COLORWIN_GLB->unit[no].weapons[i];   /* the unit table, also for an MS (as in the original) */
                }
            }
        }
        if (mainWeapon != 0xFFFF) {
            work->col[6] = CW_UNIT(no).weaponCol[0];
        } else {
            work->col[6] = -1;
        }
        if (subWeapon != 0xFFFF) {
            work->col[7] = CW_UNIT(no).weaponCol[1];
        } else {
            work->col[7] = -1;
        }
        for (i = 0; i < 6; i++) {
            if (CW_UNIT(no).sub[i].kind != 0xFFFF) {
                if (CW_EQUIP(CW_ITEM(CW_UNIT(no).sub[i].id).infoNo).jointType != 5) {
                    switch (CW_UNIT(no).sub[i].kind) {
                    case 2:
                        sub2 = CW_UNIT(no).sub[i].id;
                        break;
                    case 3:
                        sub3 = CW_UNIT(no).sub[i].id;
                        break;
                    case 4:
                        sub4 = CW_UNIT(no).sub[i].id;
                        break;
                    }
                }
            }
        }
        if (sub2 != 0xFFFF) {
            work->col[8] = CW_UNIT(no).subCol[0];
        } else {
            work->col[8] = -1;
        }
        if (sub3 != 0xFFFF) {
            work->col[9] = CW_UNIT(no).subCol[1];
        } else {
            work->col[9] = -1;
        }
        if (sub4 != 0xFFFF) {
            work->col[10] = CW_UNIT(no).subCol[2];
        } else {
            work->col[10] = -1;
        }
    } else {
        if (CW_MS(no).parts[0] != 0xFFFF) {
            work->col[0] = CW_MS(no).partCol[0];
        } else {
            work->col[0] = -1;
        }
        if (CW_MS(no).parts[1] != 0xFFFF) {
            work->col[1] = CW_MS(no).partCol[1];
        } else {
            work->col[1] = -1;
        }
        if (CW_MS(no).parts[2] != 0xFFFF) {
            work->col[2] = CW_MS(no).partCol[2];
        } else {
            work->col[2] = -1;
        }
        if (CW_MS(no).parts[3] != 0xFFFF) {
            work->col[3] = CW_MS(no).partCol[3];
        } else {
            work->col[3] = -1;
        }
        if (CW_MS(no).parts[4] != 0xFFFF) {
            work->col[4] = CW_MS(no).partCol[4];
        } else {
            work->col[4] = -1;
        }
        if (CW_MS(no).parts[5] != 0xFFFF) {
            work->col[5] = CW_MS(no).partCol[5];
        } else {
            work->col[5] = -1;
        }
        subWeapon = 0xFFFF;
        mainWeapon = 0xFFFF;
        for (i = 0; i < 4; i++) {
            if (COLORWIN_GLB->ms[no].weapons[i] != 0xFFFF) {
                infoNo = CW_ITEM(COLORWIN_GLB->ms[no].weapons[i]).infoNo;
                type = CW_WEAPON(infoNo).type;
                if (type == 7 || type == 9 || type == 11 || type == 12) {
                    mainWeapon = COLORWIN_GLB->ms[no].weapons[i];
                }
                type = CW_WEAPON(infoNo).type;
                if (type == 8 || type == 10) {
                    subWeapon = COLORWIN_GLB->unit[no].weapons[i];   /* the unit table, also for an MS (as in the original) */
                }
            }
        }
        if (mainWeapon != 0xFFFF) {
            work->col[6] = CW_MS(no).weaponCol[0];
        } else {
            work->col[6] = -1;
        }
        if (subWeapon != 0xFFFF) {
            work->col[7] = CW_MS(no).weaponCol[1];
        } else {
            work->col[7] = -1;
        }
        work->col[10] = work->col[9] = work->col[8] = -1;
    }
    work->unkD = 1;
    work->unkB = 0;
    return 1;
}

/* from ovl/tmap/work/n002/ColorWindow_Suspend.c */
/* Suspends (on != 0) or resumes the colour window; returns 0 when it is not open. */
s32 ColorWindow_Suspend(s32 on)
{
    if (D_00591BC8 != 0) {
        if (on == 0) {
            D_00591BC8 = 1;
        } else {
            D_00591BC8 = 2;
        }
        return 1;
    }
    return 0;
}

/* from ovl/tmap/work/n003/func_0056C340.c */
/* Task of the colour window: cursor/scroll input, the cursor blink, the "cannot change" message and the list of part colours. */
void func_0056C340(Task *task)
{
    ColorWindowMsg msg;
    s32 n;
    ColorWindowWork *work = (ColorWindowWork *)task->state;
    TmapWinWork *win = (TmapWinWork *)D_00591BC4->state;
    s32 i;
    s32 rest;
    s32 y;
    s32 state;

    if (work->unkD != 0) {
        if (work->unkC != 0) {
            func_6BAA58();
            work->unkC = 0;
        }
        if (work->no >= 0) {
            for (i = 0; (u32)i < 6; i++) {
                if (MS_WORK->unkB89[i] != 0xFF && MS_WORK->unkB90[MS_WORK->unkB89[i]].unk0 == work->no) {
                    if (TownNaibu_PartsColorNameChangeChk(i) == 0) {
                        msg.no = work->no;
                        msg.unk2 = 0xFFFF;
                        func_6BA9D0(0x26, &msg);
                        work->unkC = 1;
                    }
                    break;
                }
            }
            work->unkD = 0;
        }
    }

    state = D_00591BC8;
    if (state == 3) {
        D_00591BC8 = 1;
    } else if (state == 1 && work->unkC == 0) {
        if ((sys_padTrig[0] & 0x40) && D_00591BCC != 0) {
            if (work->col[D_00591BD4 + D_0064FAEC] != -1) {
                SNDDRV_StartSound(0xFD);
                D_00591BC8 = 2;
                D_0064FAE8 = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if ((sys_padTrig[0] & 0x20) && D_00591BCC != 0) {
            SNDDRV_StartSound(0xFE);
            D_00591BC8 = 2;
            D_0064FAE8 = 0;
        } else if (sys_padTrig[0] & 2) {
            rest = D_0064FAF4 - (D_00591BD4 + D_0064FAF0);
            if (rest >= D_0064FAF0) {
                rest = D_0064FAF0;
            }
            n = rest;
            if (n != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4 += n;
            } else if (D_0064FAEC != D_0064FAF0 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC = D_0064FAF0 - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            n = (D_00591BD4 < D_0064FAF0) ? D_00591BD4 : D_0064FAF0;
            if (n != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4 -= n;
            } else if (D_0064FAEC != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC = 0;
            }
        } else if (sys_padTrig[0] & 0x1000) {
            if (D_0064FAEC == 0 && D_00591BD4 == 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC = D_0064FAF0 - 1;
                if (D_0064FAF4 >= D_0064FAF0) {
                    D_00591BD4 = D_0064FAF4 - D_0064FAF0;
                }
            } else {
                goto up;
            }
        } else if (sys_padRepeat[0] & 0x1000) {
        up:
            if (D_0064FAEC >= 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC--;
            } else if (D_00591BD4 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4--;
            } else if (D_0064FAEC != 0) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC--;
            }
        } else if (sys_padTrig[0] & 0x4000) {
            if (D_0064FAEC + D_00591BD4 == D_0064FAF4 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4 = 0;
                D_0064FAEC = 0;
            } else {
                goto down;
            }
        } else if (sys_padRepeat[0] & 0x4000) {
        down:
            if (D_0064FAEC < D_0064FAF0 - 2) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC++;
            } else if (D_00591BD4 + D_0064FAEC < D_0064FAF4 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00591BD4++;
            } else if (D_0064FAEC < D_0064FAF0 - 1) {
                SNDDRV_StartSound(0xFC);
                D_0064FAEC++;
            }
        }
    }

    if (D_00591BC8 == 2) {
        win->unk16 = 50;
    } else if (D_00591BD0 != 0) {
        n = win->unk16;
        n += B3D_GetVSyncInterval();
        if (n > 100) {
            win->unk16 = 100;
            D_00591BD0 = 0;
        } else {
            win->unk16 = n;
        }
    } else {
        n = win->unk16;
        n -= B3D_GetVSyncInterval();
        if (n < 0) {
            win->unk16 = 0;
            D_00591BD0 = 1;
        } else {
            win->unk16 = n;
        }
    }

    if (work->unkC != 0) {
        win->unk1 = 50;
        win->unk16 = 50;
        func_6BAA78(&n);
        if (n != -1) {
            func_6BAA58();
            D_00591BC8 = 2;
            work->unkC = 0;
            D_0064FAE8 = 0;
        }
    } else {
        win->unk1 = 100;
    }

    win->unk10 = D_0064FAEC * 24 + 12;
    if (win->unk17 != 0) {
        win->unk1C = D_0064FAE4 * D_00591BD4;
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
        FSF_SetPriority((u16)D_00591BDC + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        for (i = 0; i < 11; i++) {
            y = i * 24 + 14;
            FSF_MoveFocus(1, 10.0f, y);
            FSF_Print("%s", D_00591BE8[i]);
            FSF_MoveFocus(1, 81.0f, y);
            if (work->col[i] != -1) {
                FSF_Print("%s", glb_colorName[work->col[i]]);
            } else {
                /* "-----" (full-width minus signs) */
                FSF_Print("\201\174\201\174\201\174\201\174\201\174");
            }
        }
        y = i * 24 + 14;
        FSF_MoveFocus(1, 10.0f, y);
        FSF_Print("All");
        FSF_MoveFocus(1, 81.0f, y);
        FSF_Print("Change all part colors");
    }
}

/* from ovl/tmap/work/n003/CreditWindow_Open.c */
/* Opens credit window no (a small window that shows an amount of money) on the given camera. */
s32 CreditWindow_Open(s32 no, s32 camera)
{
    CreditWindowWork *work;
    TmapWinWork *win;

    D_0064FAF8[no] = SYS_RgstTask(func_0056CC60, sizeof(CreditWindowWork), (u16)D_00591C20);
    work = (CreditWindowWork *)D_0064FAF8[no]->state;
    work->no = no;
    work->credit = 0;
    work->win = func_6A0CA8(D_00591C20 - 1);
    win = (TmapWinWork *)work->win->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk17 = 0;
    win->unk32 = 0;
    win->unkC = 0;
    win->unk33 = 0;
    win->unk4 = D_0059E740[no].x;
    win->unk6 = D_0059E740[no].y;
    win->unk8 = 0xC0;
    win->unkA = 0x1E;
    win->unk24 = D_00591C1C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = (u16)D_00591C18 + no * 5;
    return 0;
}

/* from ovl/tmap/work/n003/CreditWindow_SetCredit.c */
/* Sets the amount of money shown in credit window no. */
s32 CreditWindow_SetCredit(s32 no, s32 credit)
{
    Task *task = D_0064FAF8[no];

    if (task != NULL) {
        ((CreditWindowWork *)task->state)->credit = credit;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/n003/CreditWindow_Close.c */
/* Closes credit window no: tells its window frame to close and deletes the task. */
s32 CreditWindow_Close(s32 no)
{
    CreditWindowWork *work;

    if (D_0064FAF8[no] != NULL) {
        work = (CreditWindowWork *)D_0064FAF8[no]->state;
        ((TmapWinWork *)work->win->state)->unk0 = 1;
        SYS_DelTask(D_0064FAF8[no]);
        D_0064FAF8[no] = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/n003/CreditWindow_SetBright.c */
/* Sets the brightness (0-100) of credit window no. */
s32 CreditWindow_SetBright(s32 no, s32 bright)
{
    CreditWindowWork *work;

    if (D_0064FAF8[no] != NULL) {
        work = (CreditWindowWork *)D_0064FAF8[no]->state;
        ((TmapWinWork *)work->win->state)->unk1 = bright;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/n003/func_0056CC60.c */
/* Task of a credit window: prints the label, the amount of money and the unit. */
void func_0056CC60(Task *task)
{
    CreditWindowWork *work = (CreditWindowWork *)task->state;
    TmapWinWork *win = (TmapWinWork *)work->win->state;

    if (win->unk3 != 0) {
        /* the original prototype takes the size as u16 (lhu, no sign extension) */
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(0);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetPriority((u16)D_00591C1C + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        FSF_SetFont(1);
        FSF_MoveFocus(1, 5.0f, 11.0f);
        FSF_Print("<CL=$dcd685ff>%s</CL>", D_00591C28[work->no]);
        FSF_FlagOn(0x8000);
        FSF_SetFont(0);
        FSF_MoveFocus(1, 57.0f, 4.0f);
        FSF_Print("%6d", work->credit);
        FSF_SetFont(1);
        FSF_MoveFocus(1, 172.0f, 11.0f);
        FSF_FlagOff(0x8000);
        FSF_Print("<CL=$dcd685ff>Ct</CL>");
    }
}

/* from ovl/tmap/work/n004/ItemList_Open.c */
/* Opens the shop's item list (buy list of a shop, or the sell list of stock units and items) with its windows. */
s32 ItemList_Open(s32 sell, s32 withInfo, s32 shopNo, s32 camera)
{
    TmapWinWork *win;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 id;
    u16 itemNo;
    s32 price;
    s32 y;

    D_00651B44 = sell;
    D_00651B54 = withInfo;
    D_00651B50 = shopNo;
    D_00651B28 = 1;
    D_00591C44 = 4;
    D_00651B38 = 0;
    D_00651B30 = 0;
    D_00591C30 = SYS_RgstTask(func_0056DED0, 0, (u16)D_00591C50);
    if (D_00591C30 == NULL) {
        return -1;
    }
    for (i = 0; (u32)i < sizeof(D_00651720); i++) {
        D_00651720[i] = -1;
    }
    D_00651B3C = 0;
    D_00651B40 = 0;
    if (D_00651B44 != 0) {
        for (i = 0; i < 45; i++) {
            if (ITEMLIST_STOCK_MS[i].parts[0] != 0xFFFF) {
                D_0064FB00[D_00651B40] = func_0056F3C8(2, ITEMLIST_STOCK_MS[i].parts[0]);
                D_00651720[D_00651B40] = i;
                if (ITEMLIST_STOCK_MS[i].parts[0] == 0x11 || ITEMLIST_STOCK_MS[i].parts[0] == 4) {
                    D_00650308[D_00651B40] = -1;
                    D_00651318[D_00651B40] = 1;
                } else {
                    D_00650308[D_00651B40] = TownNaibu_GetStockUnitSellPrice(i);
                    D_00651318[D_00651B40] = 0;
                }
                D_00651B40++;
            }
        }
        for (i = 0; i < 983; i++) {
            if (ITEMLIST_GLB->itemNum[i] != 0) {
                if (ITEMLIST_GLB->itemNum[i] - sobiChuItemCnt(i) > 0) {
                    D_0064FB00[D_00651B40] = i;
                    if (ITEMLIST_GLB->item[i].unk4 == -1 || ITEMLIST_GLB->credit > 999998) {
                        D_00650308[D_00651B40] = -1;
                        D_00651318[D_00651B40] = 1;
                    } else {
                        D_00650308[D_00651B40] = TownNaibu_GetSellPrice(i, D_00651B50);
                        D_00651318[D_00651B40] = 0;
                    }
                    D_00651B40++;
                }
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            itemNo = glb_shopItemList[D_00651B50][i];
            if (itemNo != 0xFFFF) {
                D_0064FB00[D_00651B40] = itemNo;
                price = TownNaibu_GetBuyPrice(itemNo, D_00651B50);
                D_00650308[D_00651B40] = price;
                if (ITEMLIST_GLB->credit < price || ITEMLIST_GLB->itemNum[itemNo] >= 99) {
                    D_00651318[D_00651B40] = 1;
                } else {
                    D_00651318[D_00651B40] = 0;
                }
                D_00651B40++;
            }
        }
    }
    D_00651B3C = (D_00651B40 >= 9) ? 8 : D_00651B40;
    D_00591C34 = func_6A0CA8(D_00591C50 - 1);
    if (D_00591C34 == NULL) {
        SYS_DelTask(D_00591C30);
        return -1;
    }
    win = (TmapWinWork *)D_00591C34->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 8;
    win->unkA = D_00651B3C * 0x18 + 0x40;
    win->unk33 = 1;
    win->unk6 = 0x38;
    win->unk8 = 0x132;
    if (D_00651B3C > 0) {
        win->unkC = 1;
        win->unkE = 4;
        win->unk10 = D_00651B30 * 0x18 + 0x28;
        win->unk12 = 0xC0;
        win->unk14 = 0x16;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk32 = 1;
    if (D_00651B40 >= 9) {
        win->unk17 = 1;
        win->unk20 = 0x1F;
        win->unk1C = 0.0f;
        win->unk22 = win->unk14 + (D_00651B3C - 1) * 0x18;
        D_00651B24 = (f32)win->unk22 / (f32)D_00651B40;
        win->unk18 = D_00651B24 * (f32)D_00651B3C - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    win->unk24 = D_00591C4C;
    win->unk28 = 0;
    win->unk2C = camera;
    win->unk30 = D_00591C48 + 0xC;
    for (i = 0; i < 8; i++) {
        prim = B3D_Get2DDrawPrim(D_00591C48 + i);
        prim->unkF = 3;
        prim->unkC = camera;
        prim->unkD = 1;
        prim->unk8 = 0x100;
        prim->unkE = D_00591C4C + 4;
        prim->color.r = 0xFF;
        prim->color.g = 0xFF;
        prim->color.b = 0xFF;
        prim->color.a = 0xFF;
        prim->unk28 = -1;
        prim->unk2A = 0;
        prim->unk2C = 0;
        prim->unk2E = 0x14;
        prim->unk30 = 0x14;
        prim->unk32 = 0;
        prim->unk34 = 0;
        prim->unk38 = 1.0f;
        prim->unk3C = 0;
        prim->x = win->unk4 + 7;
        y = win->unk6 + 0x28;
        prim->y = i * 0x18 + y;
        prim->unk48 = ourGlobals.zBufferNear;
        B3D_Link2DDrawPrim(D_00591C48 + i);
    }
    for (i = 0; i < 4; i++) {
        id = i + 8;
        prim = B3D_Get2DDrawPrim(D_00591C48 + id);
        prim->unk8 = (i & 1) ? 0x120 : 0x100;
        prim->unkC = camera;
        prim->unkF = 3;
        prim->unkD = 3;
        prim->color.r = 0xFF;
        prim->color.g = 0xFF;
        prim->color.b = 0xFF;
        prim->color.a = 0xFF;
        prim->unk28 = win_texHList[win_texHIdxList[0x52]];
        prim->unk2E = 0x10;
        prim->unk2A = 0;
        if (i >= 2) {
            prim->unk2C = 0x11;
            prim->unk30 = 7;
            prim->unkE = D_00591C4C + 4;
        } else {
            prim->unk2C = 0x19;
            prim->unk30 = 6;
            prim->unkE = D_00591C4C + 5;
        }
        prim->unk32 = 0;
        prim->unk38 = 1.0f;
        prim->unk34 = 0;
        prim->unk3C = 0;
        prim->x = win->unk4 + 0xFD;
        prim->unk48 = ourGlobals.zBufferNear;
        B3D_Link2DDrawPrim(D_00591C48 + id);
    }
    D_00591C38 = func_6A0CA8(D_00591C50 - 1);
    win = (TmapWinWork *)D_00591C38->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk32 = 0;
    win->unk33 = 0;
    win->unk17 = 0;
    win->unkC = 0;
    win->unk4 = 0x138;
    win->unk6 = 0x59;
    win->unk8 = 0xC0;
    win->unkA = 0x1E;
    win->unk24 = D_00591C4C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = D_00591C48 + 0x18;
    D_00591C3C = func_6A0CA8(D_00591C50 - 1);
    win = (TmapWinWork *)D_00591C3C->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk32 = 0;
    win->unk33 = 0;
    win->unk17 = 0;
    win->unkC = 0;
    win->unk4 = 0x138;
    win->unk6 = 0x7B;
    win->unk8 = 0xC0;
    win->unkA = 0x1E;
    win->unk24 = D_00591C4C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = D_00591C48 + 0x1D;
    if (D_00651B54 != 0) {
        D_00591C40 = func_6A0CA8(D_00591C50 - 1);
        win = (TmapWinWork *)D_00591C40->state;
        win->unk0 = 0;
        win->unk1 = 100;
        win->unk2 = 100;
        win->unk32 = 0;
        win->unk33 = 0;
        win->unk17 = 0;
        win->unkC = 0;
        win->unk4 = 0x138;
        win->unk6 = 0x9D;
        win->unk8 = 0xC0;
        win->unkA = 0x9B;
        win->unk24 = D_00591C4C;
        win->unk28 = 1;
        win->unk2C = camera;
        win->unk30 = D_00591C48 + 0x22;
        func_0056F188(D_0064FB00[0]);
        win->unk3 = D_00651B8E != -1;
    }
    if (D_00651720[0] == -1) {
        D_00651B60 = 1;
    } else {
        D_00651B60 = ITEMLIST_GLB->itemNum[D_0064FB00[0]];
    }
    return 0;
}

/* from ovl/tmap/work/port/ItemList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 ItemList_GetStat(void)
{
    return D_00591C44;
}

/* from ovl/tmap/work/port/ItemList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 ItemList_GetPressButton(void)
{
    return D_00651B2C;
}

/* from ovl/tmap/work/n004/ItemList_GetItemNo.c */
/* Returns the item number under the item list's cursor (-1 when the list is not open). */
s32 ItemList_GetItemNo(void)
{
    if (D_00591C30 == NULL) {
        return -1;
    }
    return D_0064FB00[D_00651B30 + D_00651B38];
}

/* from ovl/tmap/work/n004/ItemList_GetStockUnitIdx.c */
/* Returns the stock unit index of the entry under the item list's cursor (-1: not a unit / list not open). */
s32 ItemList_GetStockUnitIdx(void)
{
    if (D_00591C30 == NULL) {
        return -1;
    }
    return D_00651720[D_00651B30 + D_00651B38];
}

/* from ovl/tmap/work/port/ItemList_GetItemNum.c */
/* Returns nonzero while the config window is open. */
s32 ItemList_GetItemNum(void)
{
    return D_00651B48;
}

/* from ovl/tmap/work/n004/ItemList_Jiko.c */
/* Carries out the confirmed trade in the item list: adds (buy) or removes (sell) the chosen amount. */
s32 ItemList_Jiko(void)
{
    if (D_00591C44 == 3) {
        if (D_00651B44 == 0) {
            D_00651B60 += D_00651B48;
        } else {
            D_00651B60 -= D_00651B48;
        }
        D_00651B5C = 0;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/n005/ItemList_Refresh.c */
/* Rebuilds the shop's item list (sell: stock units and owned items, buy: the shop's goods) with prices and fixes up the scroll bar and cursor. */
s32 ItemList_Refresh(void)
{
    s32 i;
    u16 itemNo;
    GlbStockUnit *stock;
    TmapWinWork *work;

    for (i = 0; i < sizeof(D_00651720); i++) {
        D_00651720[i] = -1;
    }
    D_00651B3C = 0;
    D_00651B40 = 0;
    if (D_00651B44 != 0) {
        for (i = 0; i < 45; i++) {
            stock = &GLB_STOCK->stock[i];
            if (stock->itemNo != 0xFFFF) {
                D_0064FB00[D_00651B40] = func_0056F3C8(2, stock->itemNo);
                D_00651720[D_00651B40] = i;
                if (stock->itemNo == 0x11 || stock->itemNo == 4) {
                    D_00650308[D_00651B40] = -1;
                    D_00651318[D_00651B40] = 1;
                } else {
                    D_00650308[D_00651B40] = TownNaibu_GetStockUnitSellPrice(i);
                    D_00651318[D_00651B40] = 0;
                }
                D_00651B40++;
            }
        }
        for (i = 0; i < 983; i++) {
            if (GLB_ITEM_BOX->count[i] != 0 && GLB_ITEM_BOX->count[i] - sobiChuItemCnt(i) > 0) {
                D_0064FB00[D_00651B40] = i;
                if (GLB_STOCK->item[i].unk24 == -1 || GLB_ITEM_BOX->unk0 > 999998) {
                    D_00650308[D_00651B40] = -1;
                    D_00651318[D_00651B40] = 1;
                } else {
                    D_00650308[D_00651B40] = TownNaibu_GetSellPrice(i, D_00651B50);
                    D_00651318[D_00651B40] = 0;
                }
                D_00651B40++;
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            itemNo = glb_shopItemList[D_00651B50][i];
            if (itemNo != 0xFFFF) {
                D_0064FB00[D_00651B40] = itemNo;
                D_00650308[D_00651B40] = TownNaibu_GetBuyPrice(itemNo, D_00651B50);
                if (GLB_ITEM_BOX->unk0 < D_00650308[D_00651B40] || GLB_ITEM_BOX->count[itemNo] >= 99) {
                    D_00651318[D_00651B40] = 1;
                } else {
                    D_00651318[D_00651B40] = 0;
                }
                D_00651B40++;
            }
        }
    }
    work = (TmapWinWork *)D_00591C34->state;
    D_00651B3C = (D_00651B40 > 8) ? 8 : D_00651B40;
    work->unkA = D_00651B3C * 24 + 0x40;
    if (D_00651B40 > 8) {
        work->unk17 = 1;
        work->unk20 = 0x1F;
        work->unk22 = work->unk14 + (D_00651B3C - 1) * 24;
        D_00651B24 = (f32)work->unk22 / (f32)D_00651B40;
        work->unk18 = D_00651B24 * (f32)D_00651B3C - 8.0f;
        if (work->unk18 < 2.0f) {
            work->unk18 = 2.0f;
        }
        if (D_00651B40 < D_00651B38 + D_00651B3C) {
            D_00651B38 = D_00651B40 - D_00651B3C;
        }
    } else {
        D_00651B38 = 0;
        work->unk17 = 0;
    }
    if (D_00651B3C > 0) {
        if (D_00651B30 >= D_00651B3C) {
            D_00651B30 = D_00651B3C - 1;
        }
    } else {
        work->unkC = 0;
    }
    i = D_0064FB00[D_00651B38 + D_00651B30];
    if (D_00651720[D_00651B38 + D_00651B30] == -1) {
        D_00651B60 = 1;
    } else {
        D_00651B60 = GLB_ITEM_BOX->count[i];
    }
    return D_00651B40;
}

/* from ovl/tmap/work/n005/ItemList_SuspendOff.c */
/* Resumes the suspended item list: back to input (1) or to the redraw state (2). */
s32 ItemList_SuspendOff(s32 redraw)
{
    if (D_00591C44 == 3) {
        if (redraw == 1) {
            D_00591C44 = 2;
        } else {
            D_00591C44 = 1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/n005/ItemList_Close.c */
/* Closes the item list: deletes its task, frees its 12 prims and tells its window tasks to end. */
s32 ItemList_Close(void)
{
    s32 i;
    TmapWinWork *work;

    SYS_DelTask(D_00591C30);
    work = (TmapWinWork *)D_00591C34->state;
    work->unk0 = 1;
    D_00591C44 = 0;
    D_00591C30 = NULL;
    D_00591C34 = NULL;
    for (i = 0; i < 12; i++) {
        B3D_UnLink2DDrawPrim(D_00591C48 + i);
    }
    work = (TmapWinWork *)D_00591C38->state;
    work->unk0 = 1;
    work = (TmapWinWork *)D_00591C3C->state;
    work->unk0 = 1;
    if (D_00651B54 != 0) {
        work = (TmapWinWork *)D_00591C40->state;
        work->unk0 = 1;
    }
    D_00591C38 = NULL;
    D_00591C3C = NULL;
    D_00591C40 = NULL;
    return 0;
}

/* from ovl/tmap/work/n005/ItemList_SetBright.c */
/* Sets the brightness of the item list's four window tasks. */
s32 ItemList_SetBright(s32 bright)
{
    u32 i;
    Task *windows[4] = { D_00591C34, D_00591C38, D_00591C3C, D_00591C40 };

    for (i = 0; i < 4; i++) {
        if (windows[i] != NULL) {
            windows[i]->state[1] = bright;
        }
    }
    return 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0056DED0);

/* from ovl/tmap/work/n007/func_0056F188.c */
/* Prepares the equip comparison for a stock item: per party unit its MS and the best value it has equipped of that kind. */
s32 func_0056F188(s32 itemIdx)
{
    KyokaEquipInfo *equip;
    KyokaEquipInfo *other;
    s32 *msNo;
    KyokaMsRec *ms;
    u32 i;
    u32 j;
    s16 best;

    if (KYOKA_ITEM(itemIdx).kind != 1) {
        D_00651B8E = -1;
        return -1;
    }
    equip = &KYOKA_GLB->equip[KYOKA_ITEM(itemIdx).no];
    for (i = 0; i < 6; i++) {
        if (KYOKA_GLB->unitIndex[i] != 0xFF) {
            msNo = &D_00651B68[i];
            *msNo = KYOKA_UNIT(KYOKA_GLB->unitIndex[i]).msNo;
            if (func_0056F3A0(*msNo, itemIdx) != 0) {
                j = 0;
                best = 0;
                ms = &KYOKA_GLB->ms[*msNo];
                for (; j < 6; j++) {
                    if (ms->parts[j].type != 0xFFFF) {
                        other = &KYOKA_GLB->equip[KYOKA_ITEM(ms->parts[j].item).no];
                        if (equip->unkE == other->unkE) {
                            if (equip->unk2 == 0) {
                                if (other->unkA >= best) {
                                    best = other->unkA;
                                }
                            } else {
                                if ((s16)other->unk2 >= best) {
                                    best = other->unk2;
                                }
                            }
                        }
                    }
                }
                D_00651B80[i] = best;
            } else {
                D_00651B80[i] = -1;
            }
        } else {
            D_00651B68[i] = -1;
        }
    }
    D_00651B8E = equip->unkE;
    if (equip->unk2 != 0) {
        D_00651B8C = equip->unk2;
    } else {
        D_00651B8C = equip->unkA;
    }
    return 0;
}

/* from ovl/tmap/work/n007/func_0056F3A0.c */
/* Tells whether the mobile suit can equip the stock item (wrapper of TownNaibu_KonyujiSobiChk). */
s32 func_0056F3A0(s32 msNo, s32 itemIdx)
{
    return TownNaibu_KonyujiSobiChk((u8)msNo, (s16)itemIdx);
}

/* from ovl/tmap/work/n007/func_0056F3C8.c */
/* Finds the stock slot holding item (kind, no); -1 when there is none. */
s32 func_0056F3C8(u8 kind, u16 no)
{
    u32 i;

    for (i = 0; i < 983; i++) {
        if (KYOKA_ITEM(i).kind == kind && KYOKA_ITEM(i).no == no) {
            return i;
        }
    }
    return -1;
}

/* from ovl/tmap/work/port/Kakunin2_Open.c */
/* Opens the two-choice confirmation window of the given type at (x, y). */
s32 Kakunin2_Open(s32 type, s16 x, s16 y, s32 msg)
{
    Kakunin2Work *work;
    Kakunin2WinParam *param;

    D_00591C70 = SYS_RgstTask(func_0056F680, sizeof(Kakunin2Work), (u16)D_00591C7C);
    work = (Kakunin2Work *)D_00591C70->state;
    work->type = type;
    work->cursor = 0;
    work->stat = 3;
    work->win = func_6A0CA8(D_00591C7C - 1);
    param = (Kakunin2WinParam *)work->win->state;
    param->unk0 = 0;
    param->unk1 = 100;
    param->unk2 = 100;
    param->unk3 = 1;
    param->x = x;
    param->y = y;
    param->unk8 = D_00591C90[type].unk0;
    param->unkA = D_00591C90[type].unk2;
    param->unk32 = 0;
    param->unk33 = 1;
    param->unk17 = 0;
    param->unkC = 1;
    param->unkE = D_00591CB0[type].unk0;
    param->unk10 = D_00591CB0[work->type].unk2;
    param->unk12 = D_00591C98[type].unk0;
    param->unk14 = D_00591C98[type].unk2;
    param->unk16 = 100;
    param->unk24 = D_00591C78;
    param->unk28 = 1;
    param->unk2C = msg;
    param->unk30 = D_00591C74;
    return 0;
}

/* from ovl/tmap/work/port/Kakunin2_GetStat.c */
/* Returns the state of the confirmation window (0 when it is not open). */
s32 Kakunin2_GetStat(void)
{
    if (D_00591C70 != NULL) {
        return ((Kakunin2Work *)D_00591C70->state)->stat;
    }
    return 0;
}

/* from ovl/tmap/work/port/Kakunin2_GetPressButton.c */
/* Returns the button that closed the confirmation window (-1 when it is not open). */
s32 Kakunin2_GetPressButton(void)
{
    if (D_00591C70 != NULL) {
        return ((Kakunin2Work *)D_00591C70->state)->button;
    }
    return -1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", Kakunin2_GetCursorPos);

/* from ovl/tmap/work/port/Kakunin2_Close.c */
/* Closes the two-choice confirmation window: flags its window for closing and deletes the task. */
s32 Kakunin2_Close(void)
{
    Kakunin2Work *work;

    if (D_00591C70 != NULL) {
        work = (Kakunin2Work *)D_00591C70->state;
        *work->win->state = 1;
        work->stat = 0;
        SYS_DelTask(D_00591C70);
        D_00591C70 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/Kakunin2_Suspend.c */
/* Suspends (on != 0) or resumes the open confirmation window. */
s32 Kakunin2_Suspend(s32 on)
{
    Kakunin2Work *work;

    if (D_00591C70 != NULL) {
        work = (Kakunin2Work *)D_00591C70->state;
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

/* from ovl/tmap/work/port/func_0056F680.c */
/* Task of the two-choice confirmation window: pad input, cursor blink and the two choice labels. */
void func_0056F680(Task *task)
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
    param->unk10 = *(u16 *)((u8 *)D_00591CB0 + choice * 2 + work->type * 6);
    if (param->unk3 != 0) {
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(param->x, param->y, param->unk8, param->unkA, 0);
        FSF_SetCanning(-1);
        FSF_SetFont(0);
        FSF_SetPriority((u16)D_00591C78 + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(param->unk1 * 0xFF / 100, param->unk1 * 0xFF / 100, param->unk1 * 0xFF / 100, 0xFF);
        for (i = 0; i < 2; i++) {
            FSF_MoveFocus(1, D_00591CA0[work->type][0], D_00591CA0[work->type][i + 1]);
            FSF_Print(D_00591C80[work->type * 2 + i]);
        }
    }
}

/* from ovl/tmap/work/n007/KyokaMenu_Open.c */
/* Opens the upgrade (kyoka) menu of unit no on the given camera: starts its task, gets the costs and sets up the window frame. */
s32 KyokaMenu_Open(s32 no, s32 kind, s32 camera)
{
    TmapWinWork *win;
    s32 primNo;

    D_00651BB8 = kind;
    D_00591CC0 = SYS_RgstTask(func_0056FC60, 0, (u16)D_00591CE0);
    if (D_00591CC0 != NULL) {
        TownNaibu_MsKyokaCostLevel(no, D_00651BB8, D_00651BA8);
        D_00651BB4 = 24;
        if (func_00570318(no) >= D_00651BB4) {
            D_00651BB4 = -1;
        }
        D_00651BA0 = 3;
        D_00651B9C = 3;
        D_00591CC4 = func_6A0CA8(D_00591CE0 - 1);
        if (D_00591CC4 != NULL) {
            win = (TmapWinWork *)D_00591CC4->state;
            win->unk1 = 100;
            win->unk2 = 100;
            win->unk16 = 100;
            win->unk0 = 0;
            win->unk3 = 1;
            win->unkC = 1;
            win->unk33 = 1;
            win->unk32 = 0;
            win->unk17 = 0;
            primNo = D_00591CDC;
            win->unk28 = 1;
            win->unkE = 4;
            win->unk10 = D_0059E960[0];
            win->unk12 = 0xEF;
            win->unk14 = 0x1A;
            win->unk4 = 8;
            win->unk6 = 0x8C;
            win->unk8 = 0xF7;
            win->unkA = 0x74;
            win->unk24 = primNo;
            win->unk2C = camera;
            win->unk30 = (u16)D_00591CD8;
            D_00591CCC = 1;
            D_00591CC8 = 3;
            D_00651B98 = 0;
            D_00591CD4 = 0;
            return 0;
        }
        SYS_DelTask(D_00591CC0);
    }
    return -1;
}

/* from ovl/tmap/work/port/KyokaMenu_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 KyokaMenu_GetStat(void)
{
    return D_00591CC8;
}

/* from ovl/tmap/work/port/KyokaMenu_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 KyokaMenu_GetPressButton(void)
{
    return D_00651B94;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", KyokaMenu_GetCursorPos);

/* from ovl/tmap/work/port/KyokaMenu_ButtonMode.c */
/* Sets the member list's button mode. */
s32 KyokaMenu_ButtonMode(s32 mode)
{
    D_00591CCC = mode;
    return 0;
}

/* from ovl/tmap/work/n007/KyokaMenu_Reflesh.c */
/* Recomputes the upgrade costs of unit no and makes the upgrade menu redraw. */
s32 KyokaMenu_Reflesh(s32 no)
{
    TownNaibu_MsKyokaCostLevel(no, D_00651BB8, D_00651BA8);
    D_00651BB4 = 24;
    if (func_00570318(no) >= D_00651BB4) {
        D_00651BB4 = -1;
    }
    D_00651BA0 = 3;
    D_00651B9C = 3;
    return 0;
}

/* from ovl/tmap/work/port/KyokaMenu_Suspend.c */
/* Suspends (state 2) or resumes (state 1) the member list; -1 when it is not open. */
s32 KyokaMenu_Suspend(s32 suspend)
{
    if (D_00591CC8 != 0) {
        if (suspend) {
            D_00591CC8 = 2;
        } else {
            D_00591CC8 = 1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/n007/KyokaMenu_Close.c */
/* Closes the upgrade menu: tells its window frame to close and deletes the menu task. */
s32 KyokaMenu_Close(void)
{
    ((TmapWinWork *)D_00591CC4->state)->unk0 = 1;
    D_00591CC4 = NULL;
    SYS_DelTask(D_00591CC0);
    D_00591CC0 = NULL;
    return 0;
}

/* from ovl/tmap/work/n008/func_0056FC60.c */
/* Upgrade (kyoka) menu task: moves the cursor/scrolls the list, handles decide/cancel, blinks the cursor and prints the three upgrade names with their costs. */
void func_0056FC60(Task *task)
{
    char *color[2] = { "<CL=$ffffffff>", "<CL=$8e8e8eff>" };
    TmapWinWork *win = (TmapWinWork *)D_00591CC4->state;
    s32 state = D_00591CC8;
    s32 step;
    s32 blink;
    s32 i;

    if (state == 3) {
        D_00591CC8 = 1;
    } else if (state == 1) {
        if ((sys_padTrig[0] & 0x40) && D_00591CCC != 0) {
            s32 cost = D_00651BA8[D_00591CD4 + D_00651B98];

            if (cost != -1 && D_00651BB4 != -1 && GAME_FIXED_DATA->unk0 >= cost) {
                SNDDRV_StartSound(0xFD);
                D_00591CC8 = 2;
                D_00651B94 = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if ((sys_padTrig[0] & 0x20) && D_00591CCC != 0) {
            SNDDRV_StartSound(0xFE);
            D_00591CC8 = 2;
            D_00651B94 = 0;
        } else if (sys_padTrig[0] & 2) {
            step = D_00651BA0 - (D_00591CD4 + D_00651B9C);
            if (step >= D_00651B9C) {
                step = D_00651B9C;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4 += step;
            } else if (D_00651B98 != D_00651B9C - 1) {
                SNDDRV_StartSound(0xFC);
                D_00651B98 = D_00651B9C - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            step = D_00651B9C;
            if (D_00591CD4 < step) {
                step = D_00591CD4;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4 -= step;
            } else if (D_00651B98 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B98 = 0;
            }
        } else if (sys_padTrig[0] & 0x1000) {
            if (D_00651B98 == 0 && D_00591CD4 == 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B98 = D_00651B9C - 1;
                if (D_00651BA0 >= D_00651B9C) {
                    D_00591CD4 = D_00651BA0 - D_00651B9C;
                }
            } else {
                goto up;
            }
        } else if (sys_padRepeat[0] & 0x1000) {
up:
            if (D_00651B98 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_00651B98--;
            } else if (D_00591CD4 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4--;
            } else if (D_00651B98 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651B98--;
            }
        } else if (sys_padTrig[0] & 0x4000) {
            if (D_00651B98 + D_00591CD4 == D_00651BA0 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4 = 0;
                D_00651B98 = 0;
            } else {
                goto down;
            }
        } else if (sys_padRepeat[0] & 0x4000) {
down:
            if (D_00651B98 < D_00651B9C - 2) {
                SNDDRV_StartSound(0xFC);
                D_00651B98++;
            } else if (D_00591CD4 + D_00651B98 < D_00651BA0 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00591CD4++;
            } else if (D_00651B98 < D_00651B9C - 1) {
                SNDDRV_StartSound(0xFC);
                D_00651B98++;
            }
        }
    }

    if (D_00591CC8 == 2) {
        win->unk16 = 50;
    } else if (D_00591CD0 != 0) {
        blink = win->unk16;
        blink += B3D_GetVSyncInterval();
        if (blink <= 100) {
            win->unk16 = blink;
        } else {
            win->unk16 = 100;
            D_00591CD0 = 0;
        }
    } else {
        blink = win->unk16;
        blink -= B3D_GetVSyncInterval();
        if (blink < 0) {
            win->unk16 = 0;
            D_00591CD0 = 1;
        } else {
            win->unk16 = blink;
        }
    }

    win->unk10 = D_0059E960[D_00651B98];
    if (win->unk17 != 0) {
        f32 limit;

        win->unk1C = D_00651B90 * (f32)D_00591CD4;
        limit = (f32)(win->unk22 - 8);
        if (limit < win->unk1C + win->unk18) {
            win->unk1C = limit - win->unk18;
        }
    }

    if (win->unk3 != 0) {
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetPriority(D_00591CDC + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        for (i = 0; i < 3; i++) {
            FSF_SetFont(0);
            FSF_MoveFocus(1, 7.0f, D_0059E968[i]);
            if (D_00651BA8[i] == -1 || D_00651BB4 == -1 || GAME_FIXED_DATA->unk0 < D_00651BA8[i]) {
                FSF_Print("%s%s</CL>", color[1], D_00591CE8[i]);
            } else {
                FSF_Print("%s%s</CL>", color[0], D_00591CE8[i]);
            }
            FSF_MoveFocus(1, 152.0f, D_0059E968[i]);
            if (D_00651BA8[i] == -1) {
                FSF_Print("%s%s</CL>", color[1], D_00591CE8[4]);
            } else if (D_00651BB4 == -1) {
                /* "%s-----</CL>" (full-width dashes) */
                FSF_Print("%s\201\174\201\174\201\174\201\174\201\174</CL>", color[1]);
            } else if (GAME_FIXED_DATA->unk0 < D_00651BA8[i]) {
                FSF_Print("%s%6d Ct</CL>", color[1], D_00651BA8[i]);
            } else {
                FSF_Print("%s%6d Ct</CL>", color[0], D_00651BA8[i]);
            }
        }
    }
}

/* from ovl/tmap/work/n008/func_00570318.c */
/* Returns the total number of upgrades (three kinds) of a unit: no >= 0 is a custom unit, no < 0 is stock unit -no - 1. */
s32 func_00570318(s32 no)
{
    if (no < 0) {
        GlbRecBD8 *ms = (GlbRecBD8 *)(no * -sizeof(GlbRecBD8) + (0x01FDDBD8 - sizeof(GlbRecBD8)));

        return ms->unk12 + ms->unk13 + ms->unk14;
    } else {
        GlbRec1DA8 *unit = &((GlbRec1DA8 *)0x01FDEDA8)[no];

        return unit->unk12 + unit->unk13 + unit->unk14;
    }
}

/* from ovl/tmap/work/port/MemberList_Open.c */
/* Opens the member list (mode 0: guests that can join, else: party members that can leave) with its window. */
s32 MemberList_Open(s32 mode, s32 camera)
{
    MemberListWork *work;
    BmapWinWork *win;

    D_00651BE4 = mode;
    D_00651BE0 = 1;
    D_00651BD0 = 0;
    D_00651BD8 = 0;
    D_00651BDC = 0;
    D_00651BCC = 0;
    D_00591D04 = 3;
    D_00591D00 = SYS_RgstTask(func_005708E8, 0x28, (u16)D_00591D10);
    if (D_00591D00 == NULL) {
        return -1;
    }
    work = (MemberListWork *)D_00591D00->state;
    D_00651BC4 = 0;
    if (D_00651BE4 == 0) {
        D_00651BC4 = TownNaibu_MakeGuestAddList(work->chara, work->noSelect);
    } else {
        D_00651BC4 = TownNaibu_MakeGuestSubList(work->chara, work->noSelect, work->selFlag);
    }
    D_00651BC8 = (D_00651BC4 >= 7) ? 6 : D_00651BC4;
    /* called with the priority only */
    D_00651BC0 = ((Task *(*)(s32))func_6A0CA8)(D_00591D10 - 1);
    if (D_00651BC0 == NULL) {
        SYS_DelTask(D_00591D00);
        return -1;
    }
    win = (BmapWinWork *)D_00651BC0->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 8;
    win->unk6 = 0x40;
    win->unk8 = 0x1F0;
    win->unkA = D_00651BC8 * 30 + 0x3C;
    if (D_00651BC8 > 0) {
        s32 cursorWidth;
        s32 cursorHeight;
        s32 cursorIndex;
        register u16 cursorY __asm__("$3");
        const u16 *cursorPositions;

        win->unkC = 1;
        cursorPositions = D_0059EA20;
        __asm__ ("" : "+r"(cursorPositions));
        cursorWidth = 0x1E4;
        cursorIndex = D_00651BCC;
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
    win->unk24 = D_00591D0C;
    win->unk28 = 0;
    win->unk2C = camera;
    win->unk30 = D_00591D08;
    if (D_00651BC4 >= 7) {
        win->unk17 = 1;
        win->unk20 = D_0059EA20[0];
        win->unk1C = 0.0f;
        win->unk22 = (u16)win->unk14 + (D_00651BC8 - 1) * 30;
        D_00651BD4 = (f32)win->unk22 / (f32)D_00651BC4;
        win->unk18 = D_00651BD4 * (f32)D_00651BC8 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    return 0;
}

/* from ovl/tmap/work/port/MemberList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 MemberList_GetStat(void)
{
    return D_00591D04;
}

/* from ovl/tmap/work/port/MemberList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 MemberList_GetPressButton(void)
{
    return D_00651BDC;
}

/* from ovl/tmap/work/port/MemberList_GetCharaNo.c */
/* Returns the character number under the member list's cursor. */
s32 MemberList_GetCharaNo(void)
{
    return ((MemberListWork *)D_00591D00->state)->chara[D_00651BD0 + D_00651BCC];
}

/* from ovl/tmap/work/port/MemberList_IsSelect.c */
/* Returns whether the member under the member list's cursor may be selected. */
s32 MemberList_IsSelect(void)
{
    return ((MemberListWork *)D_00591D00->state)->noSelect[D_00651BD0 + D_00651BCC] == 0;
}

/* from ovl/tmap/work/port/MemberList_ButtonMode.c */
/* Sets the member list's button mode. */
s32 MemberList_ButtonMode(s32 mode)
{
    D_00651BE0 = mode;
    return 0;
}

/* from ovl/tmap/work/port/MemberList_Refresh.c */
/* Rebuilds the member list and fixes up its window height, scroll bar, scroll position and cursor. */
s32 MemberList_Refresh(void)
{
    MemberListWork *work;
    BmapWinWork *win;

    work = (MemberListWork *)D_00591D00->state;
    D_00651BC4 = 0;
    if (D_00651BE4 == 0) {
        D_00651BC4 = TownNaibu_MakeGuestAddList(work->chara, work->noSelect);
    } else {
        D_00651BC4 = TownNaibu_MakeGuestSubList(work->chara, work->noSelect, work->selFlag);
    }
    D_00651BC8 = (D_00651BC4 >= 7) ? 6 : D_00651BC4;
    win = (BmapWinWork *)D_00651BC0->state;
    win->unkA = D_00651BC8 * 30 + 0x3C;
    if (D_00651BC4 >= 7) {
        win->unk17 = 1;
        win->unk20 = 0x2A;
        win->unk22 = D_00651BC8 * 30;
        D_00651BD4 = (f32)win->unk22 / (f32)D_00651BC4;
        win->unk18 = D_00651BD4 * (f32)D_00651BC8 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
        if (D_00651BC4 < D_00651BD0 + D_00651BC8) {
            D_00651BD0 = D_00651BC4 - D_00651BC8;
        }
    } else {
        D_00651BD0 = 0;
        win->unk17 = 0;
    }
    if (D_00651BC4 == 0) {
        win->unkC = 0;
    } else if (D_00651BCC >= D_00651BC8) {
        D_00651BCC = D_00651BC8 - 1;
    }
    return 0;
}

/* from ovl/tmap/work/port/MemberList_Suspend.c */
/* Suspends (state 2) or resumes (state 1) the member list; -1 when it is not open. */
s32 MemberList_Suspend(s32 suspend)
{
    if (D_00591D04 != 0) {
        if (suspend) {
            D_00591D04 = 2;
        } else {
            D_00591D04 = 1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/MemberList_Disp.c */
/* Shows or hides the member list window. */
s32 MemberList_Disp(u8 disp)
{
    D_00651BC0->state[3] = disp;
    return 0;
}

/* from ovl/tmap/work/port/MemberList_Close.c */
/* Closes the member list: marks its window for closing and deletes the list task; -1 when it is not open. */
s32 MemberList_Close(void)
{
    if (D_00651BC0 != NULL && D_00591D00 != NULL) {
        D_00651BC0->state[0] = 1;
        D_00651BC0 = NULL;
        SYS_DelTask(D_00591D00);
        D_00591D00 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/func_005708E8.c */
/* Member list task: cursor/page input (with wrap-around), blink and scroll of the window, and the list of pilots with level, name and MS. */
void func_005708E8(Task *task)
{
    MemberListWin *win = (MemberListWin *)D_00651BC0->state;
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

    if (D_00591D04 == 3) {
        D_00591D04 = 1;
    } else if (D_00591D04 == 1) {
        if (D_00651BE0 == 2) {
            if (D_003C98C0 & 4) {
                if (D_00651BCC == 0 && D_00651BD0 == 0) {
                    if (D_00651BC8 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00651BCC = D_00651BC8 - 1;
                    if (D_00651BC4 >= D_00651BC8) {
                        D_00651BD0 = D_00651BC4 - D_00651BC8;
                    }
                } else if (D_00651BCC < 2) {
                    if (D_00651BD0 != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_00651BD0--;
                    } else if (D_00651BCC != 0) {
                        goto cursorUp;
                    }
                } else {
                cursorUp:
                    SNDDRV_StartSound(0xFC);
                    D_00651BCC--;
                }
            } else if (D_003C98C0 & 8) {
                if (D_00651BCC + D_00651BD0 == D_00651BC4 - 1) {
                    if (D_00651BC8 >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00651BD0 = 0;
                    D_00651BCC = 0;
                } else if (D_00651BCC < D_00651BC8 - 2) {
                    SNDDRV_StartSound(0xFC);
                    D_00651BCC++;
                } else if (D_00651BCC + D_00651BD0 < D_00651BC4 - 2) {
                    SNDDRV_StartSound(0xFC);
                    D_00651BD0++;
                } else if (D_00651BCC < D_00651BC8 - 1) {
                    SNDDRV_StartSound(0xFC);
                    D_00651BCC++;
                }
            } else {
                goto anim;
            }
            D_00651BDC = 2;
        } else if ((D_003C98C0 & 0x40) && D_00651BE0 != 0) {
            if (list->noSelect[D_00651BD0 + D_00651BCC] == 0) {
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
            D_00591D04 = 2;
            D_00651BDC = 1;
        } else if ((D_003C98C0 & 0x20) && D_00651BE0 != 0) {
            SNDDRV_StartSound(0xFE);
            D_00591D04 = 2;
            D_00651BDC = 0;
        } else if (D_003C98C0 & 2) {
            step = D_00651BC4 - (D_00651BD0 + D_00651BC8);
            if (step >= D_00651BC8) {
                step = D_00651BC8;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651BD0 += step;
            } else if (D_00651BCC != D_00651BC8 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00651BCC = D_00651BC8 - 1;
            }
        } else if (D_003C98C0 & 1) {
            step = D_00651BC8;
            if (D_00651BD0 < step) {
                step = D_00651BD0;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651BD0 -= step;
            } else if (D_00651BCC != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651BCC = 0;
            }
        } else if ((D_003C98C0 & 0x1000) || (D_003C98A0 & 0x1000)) {
            if ((D_003C98C0 & 0x1000) && D_00651BCC == 0 && D_00651BD0 == 0) {
                if (D_00651BC8 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_00651BCC = D_00651BC8 - 1;
                if (D_00651BC4 >= D_00651BC8) {
                    D_00651BD0 = D_00651BC4 - D_00651BC8;
                }
            } else if (D_00651BCC >= 2) {
                SNDDRV_StartSound(0xFC);
                D_00651BCC--;
            } else if (D_00651BD0 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651BD0--;
            } else if (D_00651BCC != 0) {
                SNDDRV_StartSound(0xFC);
                D_00651BCC--;
            }
        } else if ((D_003C98C0 & 0x4000) || (D_003C98A0 & 0x4000)) {
            if ((D_003C98C0 & 0x4000) && D_00651BCC + D_00651BD0 == D_00651BC4 - 1) {
                if (D_00651BC8 >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_00651BD0 = 0;
                D_00651BCC = 0;
            } else if (D_00651BCC < D_00651BC8 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00651BCC++;
            } else if (D_00651BD0 + D_00651BCC < D_00651BC4 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00651BD0++;
            } else if (D_00651BCC < D_00651BC8 - 1) {
                SNDDRV_StartSound(0xFC);
                D_00651BCC++;
            }
        }
    }
anim:
    if (D_00591D04 == 2) {
        win->blink = 50;
    } else if (D_00651BD8 != 0) {
        blink = win->blink;
        blink += B3D_GetVSyncInterval();
        if (blink < 101) {
            win->blink = blink;
        } else {
            win->blink = 100;
            D_00651BD8 = 0;
        }
    } else {
        blink = win->blink;
        blink -= B3D_GetVSyncInterval();
        if (blink < 0) {
            win->blink = 0;
            D_00651BD8 = 1;
        } else {
            win->blink = blink;
        }
    }
    win->cursorY = D_0059EA20[D_00651BCC];
    if (win->scroll != 0) {
        f32 limit;

        win->scrollY = D_00651BD4 * (f32)D_00651BD0;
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
        FSF_SetPriority((u16)D_00591D0C + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        alpha = win->alpha;
        FSF_SetColor(alpha * 255 / 100, alpha * 255 / 100, alpha * 255 / 100, 0xFF);
        FSF_MoveFocus(1, 22.0f, 9.0f);
        FSF_Print("Member List");
        FSF_MoveFocus(1, 271.0f, 9.0f);
        /* "<CL=$5ed991>(triangle)</CL> button:Status" */
        FSF_Print("<CL=$5ed991>\201\242</CL> button\201FStatus");
        for (i = 0; i < D_00651BC8; i++) {
            y = (f32)D_0059EA30[i];
            entry = D_00651BD0 + i;
            gray = list->noSelect[entry] != 0;
            chara = list->chara[entry];
            FSF_MoveFocus(1, 15.0f, y);
            FSF_SetFont(0);
            FSF_Print("%sLv%2d</CL>", colors[gray], GLB_DATA->unk1880[chara].unkE);
            FSF_MoveFocus(1, 71.0f, y);
            FSF_Print("%s%s</CL>", colors[gray], &GLB_DATA->unk1880[chara]);
            FSF_SetFont(1);
            FSF_MoveFocus(1, 255.0f, (f32)D_0059EA40[i]);
            /* "%s(MS):%s</CL>" */
            FSF_Print("%s\202l\202r\201F%s</CL>", colors[gray], &GLB_DATA->unk1DA8[chara]);
        }
    }
}

/* from ovl/tmap/work/port/MakeMS_TaskStart.c */
/* Starts the MS model build task: clears all part slots and starts loading the base model file. */
s32 MakeMS_TaskStart(u16 priority)
{
    MakeMsWork *work;
    s32 i;
    s32 j;

    D_00593864 = SYS_RgstTask(func_00571F10, sizeof(MakeMsWork), priority);
    work = (MakeMsWork *)D_00593864->state;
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
    D_00651BE8 = 4;
    D_00651BEC = 7;
    D_00651BF0 = 0;
    return 1;
}

/* from ovl/tmap/work/port/MakeMS_Close.c */
/* Asks the MS model build task to close. */
s32 MakeMS_Close(void)
{
    ((MakeMsWork *)D_00593864->state)->stat = 2;
    return 1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MakeMS_SetCharaUnitNo);

/* from ovl/tmap/work/port/MakeMS_SetStockUnitNo.c */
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
    work = (MakeMsWork *)D_00593864->state;
    stock = &GLB_DATA->unkBD8[stockNo];
    for (i = 0; i < 16; i++) {
        work->unk8[2][i] = 0xFFFF;
        work->unk88[2][i] = 0xFFFF;
        if (work->unk8[0][i] != 0xFFFF) {
            func_005735C8(work, i);
            work->unk8[0][i] = 0xFFFF;
            work->unk88[0][i] = 0xFFFF;
        }
    }
    if (work->cloned == 0) {
        B3D_CloneModel(boneModelHandle, 3);
        work->cloned = 1;
    }
    work->unk8[2][0] = stock->unk20[0];
    work->unk88[2][0] = D_00591D18[stock->unk20[0]].txdFileId + stock->unk34[0];
    if (stock->unk20[5] != 0xFFFF) {
        work->unk8[2][1] = stock->unk20[5];
        work->unk88[2][1] = D_00591D18[stock->unk20[5]].txdFileId + stock->unk34[5];
    } else if (work->unk8[0][1] != 0xFFFF || work->unk8[1][1] != 0xFFFF) {
        work->unk88[2][1] = work->unk8[2][1] = 0xFFFE;
    }
    if (stock->unk20[4] != 0xFFFF) {
        work->unk8[2][2] = stock->unk20[4];
        work->unk88[2][2] = D_00591D18[stock->unk20[4]].txdFileId + stock->unk34[4];
    } else if (work->unk8[0][2] != 0xFFFF || work->unk8[1][2] != 0xFFFF) {
        work->unk88[2][2] = work->unk8[2][2] = 0xFFFE;
    }
    if (stock->unk20[3] != 0xFFFF) {
        work->unk8[2][3] = stock->unk20[3];
        work->unk88[2][3] = D_00591D18[stock->unk20[3]].txdFileId + stock->unk34[3];
    } else if (work->unk8[0][3] != 0xFFFF || work->unk8[1][3] != 0xFFFF) {
        work->unk88[2][3] = work->unk8[2][3] = 0xFFFE;
    }
    if (stock->unk20[2] != 0xFFFF) {
        work->unk8[2][4] = stock->unk20[2];
        work->unk88[2][4] = D_00591D18[stock->unk20[2]].txdFileId + stock->unk34[2];
    } else if (work->unk8[0][4] != 0xFFFF || work->unk8[1][4] != 0xFFFF) {
        work->unk88[2][4] = work->unk8[2][4] = 0xFFFE;
    }
    if (stock->unk20[1] != 0xFFFF) {
        work->unk8[2][5] = stock->unk20[1];
        work->unk88[2][5] = D_00591D18[stock->unk20[1]].txdFileId + stock->unk34[1];
    } else if (work->unk8[0][5] != 0xFFFF || work->unk8[1][5] != 0xFFFF) {
        work->unk88[2][5] = work->unk8[2][5] = 0xFFFE;
    }

    for (i = 0; i < 4; i++) {
        if (stock->unk20[6 + i] != 0xFFFF && D_00592418[stock->unk20[6 + i] - 0x15F].fileId != -1) {
            kind = ((GlbRecF6A8 *)0x01FEC6A8)[GLB_DATA->unk22FC[stock->unk20[6 + i]].unk20].unk0;
            if (kind != 8 && kind != 10) {
                color = stock->unk34[6];
            } else {
                color = stock->unk34[7];
            }
            work->unk8[2][12 + i] = stock->unk20[6 + i];
            work->unk88[2][12 + i] = D_00592418[stock->unk20[6 + i] - 0x15F].txdFileId + color;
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

/* from ovl/tmap/work/port/MakeMS_Reflesh.c */
/* Rebuilds the MS model from the unit (chara or stock, bit 15) that is currently set. */
s32 MakeMS_Reflesh(void)
{
    MakeMsWork *work = (MakeMsWork *)D_00593864->state;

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

/* from ovl/tmap/work/port/MakeMS_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 MakeMS_GetStat(void)
{
    return D_00651BE8;
}

/* from ovl/tmap/work/port/MakeMS_SceneSetModel.c */
/* Puts the MS model (handle 3) and its light models into the given scene and shows the lights. */
void MakeMS_SceneSetModel(s8 scene)
{
    MakeMsWork *work = (MakeMsWork *)D_00593864->state;
    s32 i;
    s32 handle = 10;
    B3dModel *model;

    B3D_GetModel(3)->unk8 = scene;
    for (i = 0; i < 3; i++) {
        if (D_005922A0[work->unk8[0][0]][i] != 0) {
            model = B3D_GetModel(handle);
            handle++;
            model->unk8 = scene;
            model->unkE |= 1;
        }
    }
}

/* from ovl/tmap/work/port/MakeMS_LightDispOFF.c */
/* Hides the light models (handles 10..) of the current MS body. */
void MakeMS_LightDispOFF(void)
{
    MakeMsWork *work = (MakeMsWork *)D_00593864->state;
    s32 i;
    s32 handle = 10;
    B3dModel *model;

    for (i = 0; i < 3; i++) {
        if (D_005922A0[work->unk8[0][0]][i] != 0) {
            model = B3D_GetModel(handle);
            handle++;
            model->unkE = (u16)model->unkE & ~1;
        }
    }

}

/* from ovl/tmap/work/port/func_00571F10.c */
/* MakeMS loader task: loads the build animation and steps the per-part model/texture read state machines; mode 2 cancels the reads and frees the build model. */
void func_00571F10(Task *task)
{
    MakeMsWork *work;
    B3dModelParam *model;
    s32 i;
    s32 j;
    s32 k;
    s32 busy;
    s32 ready;
    s32 handle;
    s32 result;
    s32 modelId;
    s32 txdId;
    u8 state;
    u16 req2;
    u8 state2;

    work = (MakeMsWork *)task->state;
    if (work->readId != -0x80 && work->readId != -0x7F) {
        if (work->readId < 0) {
            work->readId = _DISC_RegistReadFile(0x3E58, 4, 0xFFFFFFFF);
        } else if (DISC_ReadEndChk(work->readId) == 1) {
            B3D_SetAnimation(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(0x3E58))), 0x16);
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x3E58)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x3E58)));
            work->readId = -0x80;
        }
    }
    if (work->readId == -0x80) {
        model = (B3dModelParam *)B3D_GetModel(3);
        model->animParam[0] = 0;
        model->animHn[0] = 0x16;
        model->animParam[1] = B3D_GetAnimationDuration(0x16);
        model->animParam[3] = 1.0f;
        model->animParam[2] = 0;
        model->world = D_00651BEC;
        work->readId = -0x7F;
    }

    if (work->stat == 1) {
        for (j = 0; j < 16; j++) {
            switch (work->unk68[j]) {
            case 0:
            case 3:
                if (work->unk8[2][j] == 0xFFFE) {
                    func_005735C8(work, j);
                    work->unk8[2][j] = 0xFFFF;
                    work->unk8[0][j] = 0xFFFF;
                    work->unk68[j] = 0;
                } else if (work->unk8[2][j] != 0xFFFF) {
                    if (work->unk8[0][j] != work->unk8[2][j] || work->unk88[0][j] != work->unk88[2][j]) {
                        MKMS_PART_REGIST(work, j)
                        if (work->unk78[j] >= 0) {
                            work->unk68[j] = 1;
                            work->unk8[1][j] = work->unk8[2][j];
                            work->unk8[2][j] = 0xFFFF;
                        } else {
                            work->unk68[j] = 3;
                        }
                    } else {
                        work->unk8[2][j] = 0xFFFF;
                        work->unk68[j] = 0;
                    }
                }
                break;
            case 1:
                if (DISC_ReadEndChk(work->unk78[j]) == 1) {
                    work->unk68[j] = 4;
                    if (work->unk8[1][j] == work->unk8[2][j]) {
                        work->unk8[2][j] = 0xFFFF;
                    }
                }
                /* fallthrough */
            case 4:
                if (work->unk8[2][j] != 0xFFFF) {
                    if (work->unk8[0][j] != work->unk8[2][j]) {
                        state = work->unk68[j];
                        if (state == 4) {
                            MKMS_PART_HANDLE(handle, j, work->unk8[1][j])
                            FIFO_UnLockMemory(handle);
                            FIFO_OpenMemory(handle);
                            work->unk8[1][j] = 0xFFFF;
                            if (work->unk8[2][j] == 0xFFFE) {
                                func_005735C8(work, j);
                                work->unk8[2][j] = 0xFFFF;
                                work->unk8[0][j] = 0xFFFF;
                                work->unk68[j] = 0;
                            } else {
                                MKMS_PART_REGIST(work, j)
                                if (work->unk78[j] >= 0) {
                                    work->unk8[1][j] = work->unk8[2][j];
                                    work->unk8[2][j] = 0xFFFF;
                                    work->unk68[j] = 1;
                                } else {
                                    work->unk68[j] = 3;
                                }
                            }
                        } else if (state == 1) {
                            if (work->unk8[1][j] != work->unk8[2][j]) {
                                if (DISC_ReadCancel(work->unk78[j]) == state) {
                                    work->unk68[j] = 2;
                                }
                            } else {
                                work->unk8[2][j] = 0xFFFF;
                            }
                        }
                        break;
                    }
                    if (work->unk8[0][j] != 0xFFFF && work->unk8[1][j] != work->unk8[0][j]) {
                        state = work->unk68[j];
                        if (state == 1) {
                            if (DISC_ReadCancel(work->unk78[j]) == state) {
                                work->unk68[j] = 2;
                            }
                        } else {
                            /* the original reads the requested (not the loading) id for the 6..11 parts here */
                            if (j < 6) {
                                handle = FIFO_GetHandle(DISC_GetFifoId(D_00591D18[work->unk8[1][j]].fileId));
                            } else if (j < 12) {
                                handle = FIFO_GetHandle(DISC_GetFifoId(D_00592510[work->unk8[2][j] - 0x19C].fileId));
                            } else {
                                handle = FIFO_GetHandle(DISC_GetFifoId(D_00592418[work->unk8[1][j] - 0x15F].fileId));
                            }
                            FIFO_UnLockMemory(handle);
                            FIFO_OpenMemory(handle);
                            work->unk8[1][j] = 0xFFFF;
                            work->unk68[j] = 0;
                        }
                        break;
                    }
                }
                ready = 0;
                if (work->unk68[j] == 4) {
                    ready = work->unkE8[j] == 4;
                }
                if (ready == 1) {
                    func_00572E48(work, j);
                    work->unk8[0][j] = work->unk8[1][j];
                    work->unk8[1][j] = 0xFFFF;
                    work->unk88[0][j] = work->unk88[1][j];
                    work->unk88[1][j] = 0xFFFF;
                    work->unk68[j] = 0;
                    work->unkE8[j] = 0;
                    D_00651BF0 = ready;
                }
                work->unk8[2][j] = 0xFFFF;
                break;
            case 2:
                if (DISC_CancelChk(work->unk78[j]) == 1) {
                    work->unk68[j] = 0;
                    work->unk8[1][j] = 0xFFFF;
                    if (work->unk8[2][j] == 0xFFFE) {
                        func_005735C8(work, j);
                        work->unk8[2][j] = 0xFFFF;
                        work->unk8[0][j] = 0xFFFF;
                    } else if (work->unk8[2][j] != 0xFFFF) {
                        MKMS_PART_REGIST(work, j)
                        if (work->unk78[j] >= 0) {
                            work->unk8[1][j] = work->unk8[2][j];
                            work->unk8[2][j] = 0xFFFF;
                            work->unk68[j] = 1;
                        } else {
                            work->unk68[j] = 3;
                        }
                    }
                }
                break;
            }
        }

        for (k = 0; k < 16; k++) {
            switch (work->unkE8[k]) {
            case 0:
            case 3:
                if (work->unk88[2][k] != 0xFFFF) {
                    if (work->unk88[2][k] == 0xFFFE) {
                        work->unk88[2][k] = 0xFFFF;
                        work->unkE8[k] = 0;
                    } else if ((work->unk118[k] = _DISC_RegistReadFile(work->unk88[2][k], 4, 0xFFFFFFFF)) >= 0) {
                        work->unkE8[k] = 1;
                        work->unk88[1][k] = work->unk88[2][k];
                        work->unk88[2][k] = 0xFFFF;
                    } else {
                        work->unkE8[k] = 3;
                    }
                }
                break;
            case 1:
                if (DISC_ReadEndChk(work->unk118[k]) == 1) {
                    work->unkE8[k] = 4;
                }
                /* fallthrough */
            case 4:
                req2 = work->unk88[2][k];
                if (req2 != 0xFFFF) {
                    state2 = work->unkE8[k];
                    if (state2 == 4) {
                        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][k])));
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][k])));
                        work->unk88[1][k] = 0xFFFF;
                        if (work->unk88[2][k] == 0xFFFE) {
                            work->unk88[2][k] = 0xFFFF;
                            work->unkE8[k] = 0;
                        } else if ((work->unk118[k] = _DISC_RegistReadFile(work->unk88[2][k], 4, 0xFFFFFFFF)) >= 0) {
                            work->unk88[1][k] = work->unk88[2][k];
                            work->unk88[2][k] = 0xFFFF;
                            work->unkE8[k] = 1;
                        } else {
                            work->unkE8[k] = 3;
                        }
                    } else if (state2 == 1) {
                        if (work->unk68[k] == 2 || req2 == 0xFFFE) {
                            if (DISC_ReadCancel(work->unk118[k]) == state2) {
                                work->unkE8[k] = 2;
                            }
                        } else if (work->unk88[1][k] != req2) {
                            if (DISC_ReadCancel(work->unk118[k]) == state2) {
                                work->unkE8[k] = 2;
                            }
                        } else {
                            work->unk88[2][k] = 0xFFFF;
                        }
                    }
                    break;
                }
                if (work->unk68[k] == 4 && work->unkE8[k] == 4) {
                    func_00572E48(work, k);
                    work->unk8[0][k] = work->unk8[1][k];
                    work->unk88[0][k] = work->unk88[1][k];
                    work->unk8[1][k] = 0xFFFF;
                    work->unk88[1][k] = 0xFFFF;
                    work->unkF8[k] = -1;
                    work->unk68[k] = 0;
                    work->unkE8[k] = 0;
                    D_00651BF0 = 1;
                }
                work->unk88[2][k] = 0xFFFF;
                break;
            case 2:
                result = DISC_CancelChk(work->unk118[k]);
                if (result == 1) {
                    work->unkE8[k] = 0;
                    work->unk88[1][k] = 0xFFFF;
                    if (work->unk88[2][k] != 0xFFFF) {
                        if (work->unk88[2][k] == 0xFFFE) {
                            work->unk88[2][k] = 0xFFFF;
                        } else if ((work->unk118[k] = _DISC_RegistReadFile(work->unk88[2][k], 4, 0xFFFFFFFF)) >= 0) {
                            work->unk88[1][k] = work->unk88[2][k];
                            work->unk88[2][k] = 0xFFFF;
                            work->unkE8[k] = result;
                        } else {
                            work->unkE8[k] = 3;
                        }
                    }
                }
                break;
            }
        }

        busy = 0;
        for (j = 0; j < 16; j++) {
            if (work->unk68[j] != 0) {
                busy = 1;
                break;
            }
        }
        if (busy == 0) {
            for (k = 0; k < 16; k++) {
                if (work->unkE8[k] != 0) {
                    busy = 1;
                    break;
                }
            }
        }
        if (busy == 0) {
            if (D_00651BF0 == 1 && work->readId == -0x7F) {
                model = (B3dModelParam *)B3D_GetModel(3);
                model->flags |= 0xE;
                D_00651BF0 = 0;
                if (D_00651BE8 != 4) {
                    D_00651BE8 = 1;
                }
            } else if (D_00651BE8 != 2 && D_00651BE8 != 4) {
                D_00651BE8 = 1;
            }
        } else {
            D_00651BE8 = 2;
        }
    } else if (work->stat == 2) {
        busy = 0;
        for (j = 0; j < 16; j++) {
            state = work->unk68[j];
            if (state == 1) {
                if (DISC_ReadCancel(work->unk78[j]) == state) {
                    work->unk68[j] = 2;
                }
                busy = 1;
            } else if (state == 2) {
                if (DISC_CancelChk(work->unk78[j]) == 1) {
                    work->unk68[j] = 0;
                } else {
                    busy = 1;
                }
            } else if (state == 4) {
                MKMS_PART_HANDLE(handle, j, work->unk8[1][j])
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
                work->unk68[j] = 0;
            }
        }
        for (k = 0; k < 16; k++) {
            if (work->unkE8[k] == 1) {
                if (DISC_ReadCancel(work->unk118[k]) == 1) {
                    work->unkE8[k] = 2;
                }
                busy = 1;
            } else if (work->unkE8[k] == 2) {
                if (DISC_CancelChk(work->unk118[k]) == 1) {
                    work->unkE8[k] = 0;
                } else {
                    busy = 1;
                }
            } else if (work->unkE8[k] == 4) {
                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][k])));
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][k])));
                work->unkE8[k] = 0;
            }
        }
        if (busy == 0) {
            txdId = 0x36;
            modelId = 10;
            for (i = 0; i < 3; i++) {
                if (D_005922A0[work->unk8[0][0]][i] != 0) {
                    B3D_RemoveChildModel(modelId);
                    B3D_DelModel(modelId);
                    modelId++;
                    B3D_DelTextureDictionary(txdId);
                    txdId++;
                }
            }
            B3D_RemoveGeometry(3, -1);
            B3D_DelModel(3);
            work->cloned = 0;
            for (j = 0; j < 16; j++) {
                if (work->unk8[0][j] != 0xFFFF) {
                    B3D_DelTextureDictionary(j + 0x26);
                }
            }
            B3D_DelAnimation(0x16);
            SYS_DelTask(D_00593864);
            D_00651BE8 = 0;
        }
    }
}

/* from ovl/tmap/work/port/func_00572E48.c */
/* Loads the model and texture dictionary of MS part slot `part` into the build model (and the body's weapon sub models). */
void func_00572E48(MakeMsWork *work, u8 part)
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
        func_005735C8(work, part);
        MKMS_PART_HANDLE(modelHandle, part, modelHandle)
    }
    txdHandle = FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][part]));
    txd = FIFO_GetAddress(txdHandle);
    if (part == 0) {
        model = func_005739B8(FIFO_GetAddress(modelHandle), 0);
    } else {
        model = FIFO_GetAddress(modelHandle);
    }
    B3D_SetTextureDictionary(txd, part + 0x26);
    B3D_SetModel(model, part + 0x26, 0xD);
    func_005730C8(work, part);
    if (part == 0 && work->unk6 == 0) {
        txdNo = 0x36;
        modelNo = 10;
        for (i = 0; i < 3; i++) {
            sub = D_005922A0[work->unk8[1][0]][i];
            if (sub != 0) {
                model = func_005739B8(FIFO_GetAddress(modelHandle), sub);
                B3D_SetTextureDictionary(func_005739B8(FIFO_GetAddress(modelHandle), sub + 1), txdNo);
                B3D_SetModel(model, txdNo, modelNo);
                txdNo++;
                B3D_JointModel(3, modelNo, D_00592298[i], D_00592298[i]);
                modelNo++;
            }
        }
    }
    FIFO_UnLockMemory(txdHandle);
    FIFO_OpenMemory(txdHandle);
    FIFO_UnLockMemory(modelHandle);
    FIFO_OpenMemory(modelHandle);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005730C8);

/* from ovl/tmap/work/port/func_005735C8.c */
/* Removes the geometry, sub models and texture dictionary that MS part slot `part` added to the build model. */
void func_005735C8(MakeMsWork *work, u8 part)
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
            if (D_00592C70[partId][i] == 1) {
                B3D_RemoveGeometry(3, D_00592C48[i]);
            }
        }
        txdNo = 0x36;
        modelNo = 10;
        for (j = 0; j < 3; j++) {
            if (D_005922A0[partId][j] != 0) {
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
            if (D_00592DD0[partId - 0x27][i] == 1) {
                B3D_RemoveGeometry(3, D_00592C58[i]);
            }
        }
        break;
    case 2:
        for (i = 0; i < 5; i++) {
            if (D_00593060[partId - 0x7F][i] == 1) {
                B3D_RemoveGeometry(3, D_00592C68[i]);
            }
        }
        break;
    case 3:
        for (i = 0; i < 5; i++) {
            if (D_00592F68[partId - 0x4E][i] == 1) {
                B3D_RemoveGeometry(3, D_00592C60[i]);
            }
        }
        break;
    case 4:
        if (D_00592F38[partId - 0xDD] == 1) {
            B3D_RemoveGeometry(3, 0x14);
        }
        break;
    case 5:
        if (D_00592F08[partId - 0xAE] == 1) {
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
            B3D_RemoveGeometry(3, D_00593608[partId]);
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        B3D_RemoveGeometry(3, D_005937D8[partId - 0x15F]);
        if (partId >= 0x16B && partId < 0x174) {
            if (bodyId != 0xFFFF && D_00592C70[bodyId][2] == 1) {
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

/* from ovl/tmap/work/port/func_005739B8.c */
/* Returns the address of entry index of a packed file (offset table starts at word 3). */
B3dChunkHeader *func_005739B8(void *pack, s32 index)
{
    return (B3dChunkHeader *)((u8 *)pack + ((s32 *)pack)[index + 3]);
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSDispWindow_Open);

/* from ovl/tmap/work/port/MSDispWindow_SetUnitNo.c */
/* Sets the unit shown by the viewer: a chara unit number, or a stock unit as its bitwise complement (~no). */
s32 MSDispWindow_SetUnitNo(s32 unitNo)
{
    if (unitNo >= 0) {
        D_00651BFC = unitNo;
        D_00651BF8 = 0;
    } else {
        D_00651BF8 = 1;
        D_00651BFC = ~unitNo;
    }
    return 0;
}

/* from ovl/tmap/work/port/MSDispWindow_Refresh.c */
/* Asks the viewer task to rebuild the MS model. */
s32 MSDispWindow_Refresh(void)
{
    D_00651C04 = 1;
    return 0;
}

/* from ovl/tmap/work/port/MSDispWindow_Rotation.c */
/* Sets the member list's button mode. */
s32 MSDispWindow_Rotation(s32 mode)
{
    D_00651C08 = mode;
    return 0;
}

/* from ovl/tmap/work/port/MSDispWindow_ResetDir.c */
/* Asks the viewer task to rebuild the MS model. */
s32 MSDispWindow_ResetDir(void)
{
    D_00651C0C = 1;
    return 0;
}

/* from ovl/tmap/work/port/MSDispWindow_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 MSDispWindow_GetStat(void)
{
    return D_00651C14;
}

/* from ovl/tmap/work/port/MSDispWindow_Close.c */
/* Closes the MS viewer: restores the camera, deletes its scene and lights, unlinks the panels, ends the model task. */
s32 MSDispWindow_Close(void)
{
    MsDispCamera *cam;
    u32 i;

    D_00651C10 = 1;
    cam = B3D_GetCamera(D_00651C44);
    cam->world = D_00651C18.world;
    cam->nearPlane = D_00651C18.nearPlane;
    cam->farPlane = D_00651C18.farPlane;
    cam->viewX = D_00651C18.viewX;
    cam->viewY = D_00651C18.viewY;
    cam->offsetX = D_00651C18.offsetX;
    cam->offsetY = D_00651C18.offsetY;
    cam->flags = D_00651C18.flags;
    cam->unk50 = D_00651C18.unk50;
    cam->fogPlane = D_00651C18.fogPlane;
    cam->unk58 = D_00651C18.unk58;
    B3D_DelScene(7);
    B3D_DelLight(6);
    B3D_DelLight(7);
    B3D_DelLight(8);
    for (i = 0; i < 75; i++) {
        B3D_UnLink2DDrawPrim(D_0059386C + i);
    }
    return 0;
}

/* from ovl/tmap/work/port/func_005740D8.c */
/* MS viewer task: shows the model once built, turns it with the right stick, applies unit changes and refreshes, closes, and prints the title. */
void func_005740D8(Task *task)
{
    B3dModel *model = B3D_GetModel(3);

    if (D_00651C14 == 1) {
        if (MakeMS_GetStat() == 1 && D_00651BF8 == -1) {
            if (D_00651C00 != 0) {
                func_00574388();
                model->unk8 = 7;
                D_00651C0C = 1;
                D_00651C00 = 0;
            }
            model->unkE |= 1;
            MakeMS_SceneSetModel(7);
        }
        if (D_00651C00 == 0 && D_00651C08 != 0) {
            model = B3D_GetModel(3);
            B3D_RotateObject(model->matrix, &D_0059ECD8, &D_0059ECC8, (f32)sys_padR3X[0] * 0.0078125f * 4.0f / 360.0f, 0);
        }
        if (D_00651BF8 != -1) {
            model->unkE &= ~1;
            MakeMS_LightDispOFF();
            D_00593878[D_00651BF8](D_00651BFC);
            D_00651BF8 = -1;
        } else if (D_00651C04 == 1) {
            MakeMS_Reflesh();
            D_00651C04 = 0;
        }
        if (D_00651C0C != 0) {
            func_00574388();
            D_00651C0C = 0;
        }
        if (D_00651C10 != 0) {
            MakeMS_Close();
            D_00651C10 = 0;
            D_00651C14 = 2;
        }
    } else if (D_00651C14 == 2) {
        if (MakeMS_GetStat() == 0) {
            SYS_DelTask(D_00593868);
            D_00651C14 = 0;
        }
    }
    FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
    FSF_SetFontColor(0x18, 0x2B, 0x1A, 0xFF);
    FSF_ChangeCamera(D_00651C44);
    FSF_SetFont(1);
    FSF_SetPriority(D_00593870 + 6);
    FSF_MoveFocus(1, 427.0f, 391.0f);
    FSF_SetFontScale(0.5f);
    FSF_FlagOn(0x4000);
    FSF_SetTiming(0);
    FSF_Print("CUSTOMIZE VIEWER");
}

/* from ovl/tmap/work/port/func_00574388.c */
/* Puts the MS model (handle 3) in front of the viewer camera: fixed orientation and position in camera space, then a slight turn. */
void func_00574388(void)
{
    B3dModel *model = B3D_GetModel(3);
    MsDispCamera *cam = B3D_GetCamera(D_00651C44);
    B3dAlignedMatrix *ltm;

    if (model->matrix != NULL) {
        ltm = RwFrameGetLTM((B3dRwFrame *)cam->camera->parent);
        B3D_QuatConvertToMatrix((B3dMatrix *)model->matrix, D_0059EC58.imag.x, D_0059EC58.imag.y, D_0059EC58.imag.z, D_0059EC58.real);
        model->matrix->pos = D_0059EC68;
        RwV3dTransformVector(&model->matrix->up, &model->matrix->up, (B3dMatrix *)ltm);
        RwV3dTransformVector(&model->matrix->at, &model->matrix->at, (B3dMatrix *)ltm);
        RwV3dCrossProduct(&model->matrix->right, &model->matrix->up, &model->matrix->at);
        RwV3dTransformPoint(&model->matrix->pos, &model->matrix->pos, (B3dMatrix *)ltm);
        RwMatrixUpdate((B3dMatrix *)model->matrix);
        RwMatrixOrthoNormalize((B3dMatrix *)model->matrix, (B3dMatrix *)model->matrix);
        B3D_RotateObject(model->matrix, &D_0059ECD8, &D_0059ECC8, -0.022222223f, 0);
    }
}

/* from ovl/tmap/work/port/MSList_Open.c */
/* Opens the MS list (party MS, then stored MS) for the given mode with its window. */
s32 MSList_Open(s32 mode, s32 curMs, s32 camera)
{
    MSListWork *work;
    BmapWinWork *win;
    s32 i;
    u8 ms;

    D_00593880 = SYS_RgstTask(func_00574F60, sizeof(MSListWork), (u16)D_005938A0);
    work = (MSListWork *)D_00593880->state;
    D_0059388C = 1;
    D_00593888 = 3;
    D_00651C50 = 0;
    D_00593894 = 0;
    D_00651C60 = curMs;
    D_00651C5C = mode;
    D_00651C58 = 0;
    for (i = 0; i < sizeof(GLB_DATA->unkB89) && GLB_DATA->unkB89[i] != 0xFF; i++) {
        ms = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;
        if (D_00651C5C == 4) {
            if (curMs == ms) {
                continue;
            }
            work->enable[D_00651C58] = TownNaibu_MsNorikaeKanoChk(i);
        } else if ((u32)(D_00651C5C - 1) < 3) {
            work->enable[D_00651C58] = TownNaibu_PartsColorNameChangeChk(i);
        } else {
            work->enable[D_00651C58] = 1;
        }
        work->kind[D_00651C58] = i + 1;
        work->msNo[D_00651C58] = ms;
        work->total[D_00651C58] = GLB_DATA->unk1DA8[ms].unk12 + GLB_DATA->unk1DA8[ms].unk13 + GLB_DATA->unk1DA8[ms].unk14;
        sprintf(work->name[D_00651C58], D_0059F4D0, &GLB_DATA->unk1DA8[ms]);
        D_00651C58++;
    }
    for (i = 0; i < 45; i++) {
        if (GLB_DATA->unkBD8[i].unk20[0] != 0xFFFF) {
            if (mode == 4 && (GLB_DATA->unkBD8[i].unk20[3] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[4] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[5] == 0xFFFF)) {
                work->kind[D_00651C58] = -1;
            } else {
                work->kind[D_00651C58] = 0;
            }
            work->enable[D_00651C58] = 1;
            work->msNo[D_00651C58] = -(i + 1);
            work->total[D_00651C58] = GLB_DATA->unkBD8[i].unk12 + GLB_DATA->unkBD8[i].unk13 + GLB_DATA->unkBD8[i].unk14;
            sprintf(work->name[D_00651C58], D_0059F4D0, &GLB_DATA->unkBD8[i]);
            D_00651C58++;
        }
    }
    D_00651C54 = (D_00651C58 >= 7) ? 6 : D_00651C58;
    D_00593884 = func_6A0CA8(D_005938A0 - 1);
    win = (BmapWinWork *)D_00593884->state;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk33 = 1;
    if (D_00651C58 > 0) {
        win->unkC = 1;
        win->unkE = D_0059F4A8[0];
        win->unk10 = D_0059F4A8[1];
        win->unk12 = 0x10B;
        win->unk14 = 0x14;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk4 = 0xD8;
    win->unk6 = 0x38;
    win->unk8 = 0x120;
    win->unkA = D_00651C54 * 0x18 + 0x35;
    win->unk32 = 1;
    if (D_00651C58 >= 7) {
        win->unk17 = 1;
        win->unk20 = D_0059F4A8[1];
        win->unk1C = 0.0f;
        win->unk22 = win->unk14 + (D_00651C54 - 1) * 0x18;
        D_00651C48 = (f32)win->unk22 / (f32)D_00651C58;
        win->unk18 = D_00651C48 * (f32)D_00651C54 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    win->unk24 = D_0059389C;
    win->unk28 = 0;
    win->unk2C = camera;
    win->unk30 = D_00593898;
    return 0;
}

/* from ovl/tmap/work/port/MSList_ButtonMode.c */
/* Sets the member list's button mode. */
s32 MSList_ButtonMode(s32 mode)
{
    D_0059388C = mode;
    return 0;
}

/* from ovl/tmap/work/port/MSList_Suspend.c */
/* Suspends (state 2) or resumes (state 1) the member list; -1 when it is not open. */
s32 MSList_Suspend(s32 suspend)
{
    if (D_00593888 != 0) {
        if (suspend) {
            D_00593888 = 2;
        } else {
            D_00593888 = 1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/MSList_GetSata.c */
/* Returns nonzero while the config window is open. */
s32 MSList_GetSata(void)
{
    return D_00593888;
}

/* from ovl/tmap/work/port/MSList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 MSList_GetPressButton(void)
{
    return D_00651C4C;
}

/* from ovl/tmap/work/port/MSList_GetMSNo.c */
/* Returns the MS number under the cursor (party MS: MS index, stored MS: -(slot + 1)). */
s32 MSList_GetMSNo(void)
{
    return ((MSListWork *)D_00593880->state)->msNo[D_00593894 + D_00651C50];
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSList_IsSelect);

/* from ovl/tmap/work/port/MSList_Disp.c */
/* Shows or hides the MS list window; -1 when it is not open. */
s32 MSList_Disp(s32 disp)
{
    if (D_00593884 != NULL) {
        ((BmapWinWork *)D_00593884->state)->unk3 = disp;
        return 0;
    }
    return -1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MSList_Bright);

/* from ovl/tmap/work/port/MSList_Close.c */
/* Closes the event list: deletes its task and tells the window to close. */
s32 MSList_Close(void)
{
    if (D_00593888 != 0) {
        SYS_DelTask(D_00593880);
        ((BmapWinWork *)D_00593884->state)->unk0 = 1;
        D_00593888 = 0;
        D_00593880 = NULL;
        D_00593884 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/MSList_Refresh.c */
/* Rebuilds the MS list and fixes up its window height, scroll bar, scroll position and cursor. */
s32 MSList_Refresh(void)
{
    MSListWork *work;
    BmapWinWork *win;
    s32 i;
    u8 ms;

    work = (MSListWork *)D_00593880->state;
    win = (BmapWinWork *)D_00593884->state;
    D_00651C58 = 0;
    for (i = 0; i < 6 && GLB_DATA->unkB89[i] != 0xFF; i++) {
        ms = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;
        if (D_00651C5C == 4) {
            if (D_00651C60 == ms) {
                continue;
            }
            work->enable[D_00651C58] = TownNaibu_MsNorikaeKanoChk(i);
        } else if ((u32)(D_00651C5C - 1) < 3) {
            work->enable[D_00651C58] = TownNaibu_PartsColorNameChangeChk(i);
        } else {
            work->enable[D_00651C58] = 1;
        }
        work->kind[D_00651C58] = i + 1;
        work->msNo[D_00651C58] = ms;
        work->total[D_00651C58] = GLB_DATA->unk1DA8[ms].unk12 + GLB_DATA->unk1DA8[ms].unk13 + GLB_DATA->unk1DA8[ms].unk14;
        sprintf(work->name[D_00651C58], D_0059F4D0, &GLB_DATA->unk1DA8[ms]);
        D_00651C58++;
    }
    for (i = 0; i < 45; i++) {
        if (GLB_DATA->unkBD8[i].unk20[0] != 0xFFFF) {
            if (D_00651C5C == 4 && (GLB_DATA->unkBD8[i].unk20[3] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[4] == 0xFFFF || GLB_DATA->unkBD8[i].unk20[5] == 0xFFFF)) {
                work->kind[D_00651C58] = -1;
            } else {
                work->kind[D_00651C58] = 0;
            }
            work->enable[D_00651C58] = 1;
            work->msNo[D_00651C58] = -(i + 1);
            work->total[D_00651C58] = GLB_DATA->unkBD8[i].unk12 + GLB_DATA->unkBD8[i].unk13 + GLB_DATA->unkBD8[i].unk14;
            sprintf(work->name[D_00651C58], D_0059F4D0, &GLB_DATA->unkBD8[i]);
            D_00651C58++;
        }
    }
    D_00651C54 = (D_00651C58 >= 7) ? 6 : D_00651C58;
    win->unkA = D_00651C54 * 0x18 + 0x35;
    if (D_00651C58 >= 7) {
        win->unk17 = 1;
        win->unk20 = D_0059F4C0;
        win->unk22 = win->unk14 + (D_00651C54 - 1) * 0x18;
        D_00651C48 = (f32)win->unk22 / (f32)D_00651C58;
        win->unk18 = D_00651C48 * (f32)D_00651C54 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
        if (D_00651C58 < D_00593894 + D_00651C54) {
            D_00593894 = D_00651C58 - D_00651C54;
        }
    } else {
        D_00593894 = 0;
        win->unk17 = 0;
    }
    if (D_00651C58 == 0) {
        win->unkC = 0;
    } else if (D_00651C50 >= D_00651C54) {
        D_00651C50 = D_00651C54 - 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00574F60);

/* from ovl/tmap/work/port/PartsList_Open.c */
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

    D_005938B0 = 1;
    D_005938AC = 3;
    D_006527F8 = 0;
    D_005938B8 = 0;
    D_00652804 = kindTbl[slot];
    D_00652808 = ms < 0;
    D_005938A4 = SYS_RgstTask(func_005762C0, 1, (u16)D_005938C4);
    D_00652800 = 0;
    if (D_00652808 == 0) {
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
    if ((D_00652808 == 1 || (u32)(D_00652804 - 1) >= 3) && equipped != 0xFFFF) {
        D_00651C68[D_00652800] = 0xFFFF;
    } else {
        D_00651C68[D_00652800] = 0xFFFE;
    }
    D_00652418[D_00652800] = 1;
    D_00652800++;
    for (i = 0; i < 983; i++) {
        item = GLB_DATA->unk4[i];
        if (item != 0xFFFF && (s8)GLB_DATA->unk7B2[item] > 0) {
            if (GLB_DATA->unk22FC[item].unk1F == 2) {
                kind = GLB_DATA->unk22FC[item].unk20;
                if ((D_00652804 == 6 && GLB_DATA->unkF6A8[kind].unk0 >= D_00652804) || D_00652804 == GLB_DATA->unkF6A8[kind].unk0) {
                    count = (s8)GLB_DATA->unk7B2[item] - sobiChuItemCnt(item);
                    if (count < 0) {
                        count = 0;
                    }
                    if (count != 0) {
                        D_00651C68[D_00652800] = item;
                        D_00652418[D_00652800] = count;
                        D_00652800++;
                    }
                }
            }
        }
    }
    D_006527FC = (D_00652800 >= 15) ? 14 : D_00652800;
    task = func_6A0CA8(D_005938C4 - 1);
    win = (BmapWinWork *)task->state;
    D_005938A8 = task;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 0x101;
    win->unk6 = 0x38;
    win->unk8 = 0xF7;
    win->unkA = D_006527FC * 0x18 + 0x1E;
    win->unk33 = 1;
    if (D_00652800 > 0) {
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
    if (D_00652800 >= 15) {
        win->unk17 = 1;
        win->unk20 = D_0059F528[0];
        win->unk1C = 0.0f;
        win->unk22 = win->unk14 + (D_006527FC - 1) * 0x18;
        D_006527F0 = (f32)win->unk22 / (f32)D_00652800;
        win->unk18 = D_006527F0 * (f32)D_006527FC - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    win->unk24 = D_005938C0;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = D_005938BC + 0xE;
    for (i = 0; i < 14; i++) {
        prim = B3D_Get2DDrawPrim(D_005938BC + i);
        prim->unk8 = 0x100;
        prim->unkC = camera;
        prim->unkF = 3;
        prim->unkD = 1;
        prim->unkE = D_005938C0 + 4;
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
        B3D_Link2DDrawPrim(D_005938BC + i);
    }
    return 0;
}

/* from ovl/tmap/work/port/PartsList_Refresh.c */
/* Rebuilds the parts list after a change (stock counts) and refits its window and scroll position. */
s32 PartsList_Refresh(void)
{
    BmapWinWork *win;
    s32 item;
    s32 count;
    s32 i;
    s32 kind;

    win = (BmapWinWork *)D_005938A8->state;
    D_00652800 = 0;
    if (D_00652808 == 1 || (u32)(D_00652804 - 1) >= 3) {
        D_00651C68[D_00652800] = 0xFFFF;
        D_00652418[D_00652800] = 1;
        D_00652800++;
    }
    for (i = 0; i < 983; i++) {
        item = GLB_DATA->unk4[i];
        if (item != 0xFFFF && (s8)GLB_DATA->unk7B2[item] > 0) {
            if (GLB_DATA->unk22FC[item].unk1F == 2) {
                kind = GLB_DATA->unk22FC[item].unk20;
                if ((D_00652804 == 6 && GLB_DATA->unkF6A8[kind].unk0 >= D_00652804) || D_00652804 == GLB_DATA->unkF6A8[kind].unk0) {
                    count = (s8)GLB_DATA->unk7B2[item] - sobiChuItemCnt(item);
                    if (count < 0) {
                        count = 0;
                    }
                    D_00651C68[D_00652800] = item;
                    D_00652418[D_00652800] = count;
                    D_00652800++;
                }
            }
        }
    }
    D_006527FC = (D_00652800 >= 15) ? 14 : D_00652800;
    win->unkA = D_006527FC * 0x18 + 0x1E;
    if (D_00652800 >= 15) {
        win->unk17 = 1;
        win->unk20 = D_0059F528[0];
        win->unk22 = win->unk14 + (D_006527FC - 1) * 0x18;
        D_006527F0 = (f32)win->unk22 / (f32)D_00652800;
        win->unk18 = D_006527F0 * (f32)D_006527FC - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
        if (D_00652800 < D_005938B8 + D_006527FC) {
            D_005938B8 = D_00652800 - D_006527FC;
        }
    } else {
        D_005938B8 = 0;
        win->unk17 = 0;
    }
    if (D_00652800 == 0) {
        win->unkC = 0;
    } else if (D_006527F8 >= D_00652800) {
        D_006527F8 = D_00652800 - 1;
    }
    return 0;
}

/* from ovl/tmap/work/port/PartsList_GetStat.c */
/* Returns nonzero while the config window is open. */
s32 PartsList_GetStat(void)
{
    return D_005938AC;
}

/* from ovl/tmap/work/port/PartsList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 PartsList_GetPressButton(void)
{
    return D_006527F4;
}

/* from ovl/tmap/work/port/PartsList_GetSelectItem.c */
/* Returns the item under the parts list cursor (-1: list not open, -2: disabled entry). */
s32 PartsList_GetSelectItem(void)
{
    if (D_005938A4 != NULL) {
        if (D_00651C68[D_005938B8 + D_006527F8] == 0xFFFE) {
            return -2;
        }
        return D_00651C68[D_005938B8 + D_006527F8];
    }
    return -1;
}

/* from ovl/tmap/work/port/PartsInfoPanel_Suspend.c */
/* Suspends (state 2) or resumes (state 1) the member list; -1 when it is not open. */
s32 PartsInfoPanel_Suspend(s32 suspend)
{
    if (D_005938AC != 0) {
        if (suspend) {
            D_005938AC = 2;
        } else {
            D_005938AC = 1;
        }
        return 0;
    }
    return -1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", PartsList_SetBright);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", PartsList_Close);

/* from ovl/tmap/work/port/func_005762C0.c */
/* Task of the parts list: cursor/scroll input, cursor blink and scroll bar, then prints the visible parts with their stock counts and sets their kind icons. */
void func_005762C0(Task *task)
{
    const char *colors[2] = { "<CL=$8e8e8eff>", "<CL=$ffffffff>" };
    BmapWinWork *win = (BmapWinWork *)D_005938A8->state;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 step;
    s32 kind;
    f32 y;

    if (D_005938AC == 3) {
        D_005938AC = 1;
    } else if (D_005938AC == 1) {
        if ((sys_padTrig[0] & 0x40) && D_005938B0 != 0) {
            if (D_00652418[D_005938B8 + D_006527F8] > 0) {
                SNDDRV_StartSound(0xFD);
                D_005938AC = 2;
                D_006527F4 = 1;
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if ((sys_padTrig[0] & 0x20) && D_005938B0 != 0) {
            SNDDRV_StartSound(0xFE);
            D_005938AC = 2;
            D_006527F4 = 0;
        } else if (sys_padTrig[0] & 2) {
            step = D_00652800 - (D_005938B8 + D_006527FC);
            step = (step >= D_006527FC) ? D_006527FC : step;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_005938B8 += step;
            } else if (D_006527F8 != D_006527FC - 1) {
                SNDDRV_StartSound(0xFC);
                D_006527F8 = D_006527FC - 1;
            }
        } else if (sys_padTrig[0] & 1) {
            step = (D_005938B8 < D_006527FC) ? D_005938B8 : D_006527FC;
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_005938B8 -= step;
            } else if (D_006527F8 != 0) {
                SNDDRV_StartSound(0xFC);
                D_006527F8 = 0;
            }
        } else if ((sys_padTrig[0] & 0x1000) || (sys_padRepeat[0] & 0x1000)) {
            if ((sys_padTrig[0] & 0x1000) && D_006527F8 == 0 && D_005938B8 == 0) {
                if (D_006527FC >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_006527F8 = D_006527FC - 1;
                if (D_00652800 >= D_006527FC) {
                    D_005938B8 = D_00652800 - D_006527FC;
                }
            } else if (D_006527F8 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_006527F8--;
            } else if (D_005938B8 != 0) {
                SNDDRV_StartSound(0xFC);
                D_005938B8--;
            } else if (D_006527F8 != 0) {
                SNDDRV_StartSound(0xFC);
                D_006527F8--;
            }
        } else if ((sys_padTrig[0] & 0x4000) || (sys_padRepeat[0] & 0x4000)) {
            if ((sys_padTrig[0] & 0x4000) && D_006527F8 + D_005938B8 == D_00652800 - 1) {
                if (D_006527FC >= 2) {
                    SNDDRV_StartSound(0xFC);
                }
                D_006527F8 = 0;
                D_005938B8 = 0;
            } else if (D_006527F8 < D_006527FC - 2) {
                SNDDRV_StartSound(0xFC);
                D_006527F8++;
            } else if (D_005938B8 + D_006527F8 < D_00652800 - 2) {
                SNDDRV_StartSound(0xFC);
                D_005938B8++;
            } else if (D_006527F8 < D_006527FC - 1) {
                SNDDRV_StartSound(0xFC);
                D_006527F8++;
            }
        }
    } else if (D_005938AC == 4) {
        SYS_DelTask(D_005938A4);
        win = (BmapWinWork *)D_005938A8->state;
        win->unk0 = 1;
        D_005938AC = 0;
        D_005938A4 = NULL;
        D_005938A8 = NULL;
        for (i = 0; i < 14; i++) {
            B3D_UnLink2DDrawPrim(D_005938BC + i);
        }
        return;
    }

    /* cursor blink */
    if (D_005938AC == 2) {
        win->unk16 = 50;
    } else if (D_005938B4 != 0) {
        step = win->unk16;
        step += B3D_GetVSyncInterval();
        if (step <= 100) {
            win->unk16 = step;
        } else {
            win->unk16 = 100;
            D_005938B4 = 0;
        }
    } else {
        step = win->unk16;
        step -= B3D_GetVSyncInterval();
        if (step < 0) {
            win->unk16 = 0;
            D_005938B4 = 1;
        } else {
            win->unk16 = step;
        }
    }
    win->unk10 = D_0059F528[D_006527F8];

    /* scroll bar position */
    if (win->unk17 != 0) {
        win->unk1C = D_006527F0 * (f32)D_005938B8;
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
        FSF_SetPriority((u16)D_005938C0 + 4);
        FSF_SetFontColor(255, 255, 255, 255);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 255);
        for (i = 0; i < D_006527FC; i++) {
            y = D_0059F548[i];
            FSF_MoveFocus(1, 29.0f, y);
            if (D_00651C68[D_005938B8 + i] == 0xFFFE) {
                FSF_Print("Cancel");
            } else if (D_00651C68[D_005938B8 + i] == 0xFFFF) {
                FSF_Print("Remove Part");
            } else {
                kind = D_00652418[D_005938B8 + i] > 0;
                FSF_Print("%s%s</CL>", colors[kind], (char *)&GLB_DATA->unk22FC[D_00651C68[D_005938B8 + i]]);
                FSF_MoveFocus(1, 200.0f, y);
                FSF_FlagOn(0x8000);
                if (D_00652418[D_005938B8 + i] > 0) {
                    FSF_Print("%2d", D_00652418[D_005938B8 + i]);
                } else {
                    FSF_Print("<CL=$8e8e8eff>\201\100\201\174</CL>"); /* grey full-width space + dash */
                }
                FSF_FlagOff(0x8000);
            }
        }
    }
    if (win->unk3 != 0 && D_00652804 == 6) {
        for (i = 0; i < D_006527FC; i++) {
            prim = B3D_Get2DDrawPrim(D_005938BC + i);
            prim->unk8 |= 1;
            if (D_00651C68[D_005938B8 + i] != 0xFFFE && D_00651C68[D_005938B8 + i] != 0xFFFF) {
                kind = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[D_00651C68[D_005938B8 + i]].unk20].unk1;
            } else {
                kind = 0;
            }
            prim = B3D_Get2DDrawPrim(D_005938BC + i);
            if (kind == 0) {
                prim->unk8 &= ~1;
            } else {
                u16 u = D_0059F568[kind * 2];
                u16 v = (D_0059F568 + 1)[kind * 2]; /* the v half of the pair */
                prim->unk2C = v;
                prim->unk2A = u;
            }
        }
    } else {
        for (i = 0; i < D_006527FC; i++) {
            prim = B3D_Get2DDrawPrim(D_005938BC + i);
            prim->unk8 &= ~1;
        }
    }
}

/* from ovl/tmap/work/port/sobiChuItemCnt.c */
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

/* from ovl/tmap/work/port/PilotList_Open.c */
/* Opens the pilot list (party pilots and their MS names) with its window. */
s32 PilotList_Open(s32 mode, s32 camera)
{
    Task *listTask;
    Task *winTask;
    PilotListWork *work;
    BmapWinWork *win;
    u32 i;
    u8 slot;

    if (D_005938D0 != 0) {
        return 0;
    }
    listTask = SYS_RgstTask(func_005773B0, sizeof(PilotListWork), (u16)D_005938E4);
    work = (PilotListWork *)listTask->state;
    D_005938C8 = listTask;
    D_00652820 = 0;
    for (i = 0; i < 6; i++) {
        slot = GLB_DATA->unkB89[i];
        if (slot != 0xFF) {
            work->charNo[D_00652820] = GLB_DATA->unkB90[slot].unk0;
            work->kind[D_00652820] = i + 1;
            work->enable[D_00652820] = TownNaibu_MsNorikaeKanoChk(i);
            sprintf(work->name[D_00652820], D_0059F600, &GLB_DATA->unk1880[work->charNo[D_00652820]]);
            sprintf(work->msName[D_00652820], D_0059F600, &GLB_DATA->unk1DA8[work->charNo[D_00652820]]);
            D_00652820++;
        }
    }
    D_0065281C = (D_00652820 >= 7) ? 6 : D_00652820;
    /* the window task creator takes only the priority (see MemberList_Open / Kakunin2_Open) */
    winTask = func_6A0CA8(D_005938E4 - 1);
    win = (BmapWinWork *)winTask->state;
    D_005938CC = winTask;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk4 = 0xD8;
    win->unk6 = 0x38;
    win->unk8 = 0x120;
    win->unk3 = 1;
    win->unkA = D_0065281C * 0x18 + 0x35;
    if (D_0065281C > 0) {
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
    win->unk24 = D_005938E0;
    win->unk28 = 0;
    win->unk22 = 0;
    win->unk30 = D_005938DC;
    win->unk2C = camera;
    D_00652814 = 0;
    D_005938D4 = 1;
    D_00652818 = 0;
    D_005938D0 = 3;
    return 0;
}

/* from ovl/tmap/work/port/PilotList_GetSata.c */
/* Returns nonzero while the config window is open. */
s32 PilotList_GetSata(void)
{
    return D_005938D0;
}

/* from ovl/tmap/work/port/PilotList_ButtonMode.c */
/* Sets the member list's button mode. */
s32 PilotList_ButtonMode(s32 mode)
{
    D_005938D4 = mode;
    return 0;
}

/* from ovl/tmap/work/port/PilotList_GetPressButton.c */
/* Returns nonzero while the config window is open. */
s32 PilotList_GetPressButton(void)
{
    return D_00652810;
}

/* from ovl/tmap/work/port/PilotList_GetCharNo.c */
/* Returns the character number under the pilot list cursor (0xFF when the list is closed). */
s32 PilotList_GetCharNo(void)
{
    if (D_005938C8 != NULL) {
        return ((PilotListWork *)D_005938C8->state)->charNo[D_00652814];
    }
    return 0xFF;
}

/* from ovl/tmap/work/port/PilotList_IsSelect.c */
/* Returns whether the pilot under the cursor may be selected (0 when the list is closed). */
s32 PilotList_IsSelect(void)
{
    if (D_005938C8 != NULL) {
        return ((PilotListWork *)D_005938C8->state)->enable[D_00652814];
    }
    return 0;
}

/* from ovl/tmap/work/port/PilotList_Suspend.c */
/* Suspends (state 2) or resumes (state 1) the member list; -1 when it is not open. */
s32 PilotList_Suspend(s32 suspend)
{
    if (D_005938D0 != 0) {
        if (suspend) {
            D_005938D0 = 2;
        } else {
            D_005938D0 = 1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/PilotList_Disp.c */
/* Shows or hides the MS list window; -1 when it is not open. */
s32 PilotList_Disp(s32 disp)
{
    if (D_005938CC != NULL) {
        ((BmapWinWork *)D_005938CC->state)->unk3 = disp;
        return 0;
    }
    return -1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", PilotList_Bright);

/* from ovl/tmap/work/port/PilotList_Refresh.c */
/* Rebuilds the pilot list (party pilots and their MS names) and resizes its window. */
s32 PilotList_Refresh(void)
{
    PilotListWork *work;
    BmapWinWork *win;
    u32 i;
    u8 slot;

    work = (PilotListWork *)D_005938C8->state;
    D_00652820 = 0;
    for (i = 0; i < 6; i++) {
        slot = GLB_DATA->unkB89[i];
        if (slot != 0xFF) {
            work->charNo[D_00652820] = GLB_DATA->unkB90[slot].unk0;
            work->kind[D_00652820] = i + 1;
            work->enable[D_00652820] = TownNaibu_MsNorikaeKanoChk(i);
            sprintf(work->name[D_00652820], D_0059F600, &GLB_DATA->unk1880[work->charNo[D_00652820]]);
            sprintf(work->msName[D_00652820], D_0059F600, &GLB_DATA->unk1DA8[work->charNo[D_00652820]]);
            D_00652820++;
        }
    }
    D_0065281C = (D_00652820 >= 7) ? 6 : D_00652820;
    win = (BmapWinWork *)D_005938CC->state;
    win->unkA = D_0065281C * 0x18 + 0x35;
    if (D_00652820 == 0) {
        win->unkC = 0;
    } else {
        win->unkC = 1;
        if (D_00652814 >= D_0065281C) {
            D_00652814 = D_0065281C - 1;
        }
    }
    return 0;
}

/* from ovl/tmap/work/port/PilotList_Close.c */
/* Closes the event list: deletes its task and tells the window to close. */
s32 PilotList_Close(void)
{
    if (D_005938D0 != 0) {
        SYS_DelTask(D_005938C8);
        ((BmapWinWork *)D_005938CC->state)->unk0 = 1;
        D_005938D0 = 0;
        D_005938C8 = NULL;
        D_005938CC = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/func_005773B0.c */
/* Pilot list task: moves the cursor/scroll with the pad, blinks the cursor bar and prints the pilots. */
void func_005773B0(Task *task)
{
    PilotListWork *work;
    BmapWinWork *win;
    s32 step;
    s32 value;
    s32 i;
    s32 shade;

    work = (PilotListWork *)D_005938C8->state;
    win = (BmapWinWork *)D_005938CC->state;
    if (D_005938D0 == 3) {
        D_005938D0 = 1;
    } else if (D_005938D0 == 1) {
        if (D_005938D4 == 2) {
            if (D_003C98C0 & 4) {
                if (D_00652814 == 0 && D_00652818 == 0) {
                    if (D_0065281C >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00652814 = D_0065281C - 1;
                    if ((s32)D_00652820 >= D_0065281C) {
                        D_00652818 = D_00652820 - D_0065281C;
                    }
                } else if (D_00652814 < 2) {
                    if (D_00652818 != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_00652818--;
                    } else if (D_00652814 != 0) {
                        SNDDRV_StartSound(0xFC);
                        D_00652814--;
                    }
                } else {
                    SNDDRV_StartSound(0xFC);
                    D_00652814--;
                }
                D_00652810 = 2;
            } else if (D_003C98C0 & 8) {
                if (D_00652814 + D_00652818 == D_00652820 - 1) {
                    if (D_0065281C >= 2) {
                        SNDDRV_StartSound(0xFC);
                    }
                    D_00652818 = 0;
                    D_00652814 = 0;
                } else if (D_00652814 >= D_0065281C - 2) {
                    if (D_00652814 + D_00652818 < (s32)D_00652820 - 2) {
                        SNDDRV_StartSound(0xFC);
                        D_00652818++;
                    } else if (D_00652814 < D_0065281C - 1) {
                        SNDDRV_StartSound(0xFC);
                        D_00652814++;
                    }
                } else {
                    SNDDRV_StartSound(0xFC);
                    D_00652814++;
                }
                D_00652810 = 2;
            }
        } else if ((D_003C98C0 & 0x40) && D_005938D4 != 0) {
            if (work->enable[D_00652818 + D_00652814] == 1) {
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
            D_00652810 = 1;
            D_005938D0 = 2;
        } else if ((D_003C98C0 & 0x20) && D_005938D4 != 0) {
            SNDDRV_StartSound(0xFE);
            D_005938D0 = 2;
            D_00652810 = 0;
        } else if (D_003C98C0 & 2) {
            step = D_00652820 - (D_00652818 + D_0065281C);
            if (step >= D_0065281C) {
                step = D_0065281C;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00652818 += step;
            } else if (D_00652814 != D_0065281C - 1) {
                SNDDRV_StartSound(0xFC);
                D_00652814 = D_0065281C - 1;
            }
        } else if (D_003C98C0 & 1) {
            step = D_0065281C;
            if (D_00652818 < D_0065281C) {
                step = D_00652818;
            }
            if (step != 0) {
                SNDDRV_StartSound(0xFC);
                D_00652818 -= step;
            } else if (D_00652814 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00652814 = 0;
            }
        } else if (D_003C98C0 & 0x1000) {
            if (D_00652814 != 0 || D_00652818 != 0) {
                goto cursor_up;
            }
            SNDDRV_StartSound(0xFC);
            D_00652814 = D_0065281C - 1;
            if ((s32)D_00652820 >= D_0065281C) {
                D_00652818 = D_00652820 - D_0065281C;
            }
        } else if (D_003C98A0 & 0x1000) {
        cursor_up:
            if (D_00652814 >= 2) {
                SNDDRV_StartSound(0xFC);
                D_00652814--;
            } else if (D_00652818 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00652818--;
            } else if (D_00652814 != 0) {
                SNDDRV_StartSound(0xFC);
                D_00652814--;
            }
        } else if (D_003C98C0 & 0x4000) {
            if (D_00652814 + D_00652818 != D_00652820 - 1) {
                goto cursor_down;
            }
            SNDDRV_StartSound(0xFC);
            D_00652818 = 0;
            D_00652814 = 0;
        } else if (D_003C98A0 & 0x4000) {
        cursor_down:
            if (D_00652814 < D_0065281C - 2) {
                SNDDRV_StartSound(0xFC);
                D_00652814++;
            } else if (D_00652818 + D_00652814 < (s32)D_00652820 - 2) {
                SNDDRV_StartSound(0xFC);
                D_00652818++;
            } else if (D_00652814 < D_0065281C - 1) {
                SNDDRV_StartSound(0xFC);
                D_00652814++;
            }
        }
    }

    if (D_005938D0 == 2) {
        win->unk16 = 50;
    } else if (D_005938D8 != 0) {
        value = win->unk16;
        value += B3D_GetVSyncInterval();
        if (value < 101) {
            win->unk16 = value;
        } else {
            win->unk16 = 100;
            D_005938D8 = 0;
        }
    } else {
        value = win->unk16;
        value -= B3D_GetVSyncInterval();
        if (value < 0) {
            win->unk16 = 0;
            D_005938D8 = 1;
        } else {
            win->unk16 = value;
        }
    }
    win->unk10 = D_00652814 * 24 + 41;

    if (win->unk3 != 0) {
        /* called with the window's unsigned width/height unconverted */
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetFont(1);
        FSF_SetPriority(D_005938E0 + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 255 / 100, win->unk1 * 255 / 100, win->unk1 * 255 / 100, 0xFF);
        FSF_MoveFocus(1, 22.0f, 9.0f);
        FSF_Print(D_0059F608);
        FSF_MoveFocus(1, 108.0f, 9.0f);
        FSF_Print(D_0059F610);
        for (i = 0; i < (s32)D_00652820; i++) {
            shade = work->enable[i] ? 0xFF : 0x80;
            FSF_SetFontColor(shade, shade, shade, 0xFF);
            FSF_MoveFocus(1, 9.0f, i * 24 + 43);
            FSF_Print(D_0059F638, (s8)work->kind[i], work->name[i]);
            FSF_MoveFocus(1, 150.0f, i * 24 + 43);
            FSF_Print(D_0059F600, work->msName[i]);
        }
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", ShopMenu_Open);

/* from ovl/tmap/work/port/ShopMenu_Suspend.c */
/* Suspends (2) or resumes (1) the shop menu; returns -1 when it is not open. */
s32 ShopMenu_Suspend(s32 suspend)
{
    ShopMenuWork *work;

    if (D_005938F8 != NULL) {
        work = (ShopMenuWork *)D_005938F8->state;
        work->state = suspend ? 2 : 1;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/ShopMenu_GetSata.c */
/* Returns the shop menu's state (0 when it is not open). */
s32 ShopMenu_GetSata(void)
{
    if (D_005938F8 != NULL) {
        return ((ShopMenuWork *)D_005938F8->state)->state;
    }
    return 0;
}

/* from ovl/tmap/work/port/ShopMenu_GetPressButton.c */
/* Returns the button that closed the shop menu (-1 when it is not open). */
s32 ShopMenu_GetPressButton(void)
{
    if (D_005938F8 != NULL) {
        return ((ShopMenuWork *)D_005938F8->state)->pressButton;
    }
    return -1;
}

/* from ovl/tmap/work/port/ShopMenu_GetCurosrPos.c */
/* Returns the menu entry id under the cursor (-1 when the menu is not open). */
s32 ShopMenu_GetCurosrPos(void)
{
    ShopMenuWork *work;

    if (D_005938F8 != NULL) {
        work = (ShopMenuWork *)D_005938F8->state;
        return D_0059F748[work->kind][work->item[work->cursor]];
    }
    return -1;
}

/* from ovl/tmap/work/port/ShopMenu_SetCursorPos.c */
/* Puts the cursor on the menu entry with the given id; returns -1 when the menu is not open or has no such entry. */
s32 ShopMenu_SetCursorPos(s32 pos)
{
    ShopMenuWork *work;
    s32 i;
    s32 j;

    if (D_005938F8 != NULL) {
        work = (ShopMenuWork *)D_005938F8->state;
        for (i = 0; i < 6; i++) {
            if (D_0059F748[work->kind][i] == pos) {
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

/* from ovl/tmap/work/port/ShopMenu_Disp.c */
/* Shows or hides the MS list window; -1 when it is not open. */
s32 ShopMenu_Disp(s32 disp)
{
    if (D_005938F4 != NULL) {
        ((BmapWinWork *)D_005938F4->state)->unk3 = disp;
        return 0;
    }
    return -1;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", ShopMenu_Bright);

/* from ovl/tmap/work/port/ShopMenu_Close.c */
/* Closes the shop menu: tells its window to close and deletes the menu task. */
s32 ShopMenu_Close(void)
{
    BmapWinWork *win;

    if (D_005938F8 != NULL && D_005938F4 != NULL) {
        win = (BmapWinWork *)D_005938F4->state;
        win->unk0 = 1;
        SYS_DelTask(D_005938F8);
        D_005938F8 = NULL;
        D_005938F4 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/ShopMenu_Refresh.c */
/* Rebuilds the shop menu's item list from the town's available facilities and clamps the cursor. */
s32 ShopMenu_Refresh(void)
{
    ShopMenuWork *work;
    u8 sel[2];
    s32 i;

    if (D_005938F8 != NULL) {
        work = (ShopMenuWork *)D_005938F8->state;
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
            TownNaibu_GetYadoyaCredit(work->shopNo, D_00652828);
        }
        ((BmapWinWork *)D_005938F4->state)->unkC = work->count != 0;
        if (work->cursor >= work->count) {
            work->cursor = work->count - 1;
        }
        return 1;
    }
    return 0;
}

/* from ovl/tmap/work/port/func_005780D8.c */
/* Shop menu task: moves the cursor with the pad, picks or cancels, blinks the cursor bar and prints the items. */
void func_005780D8(Task *task)
{
    ShopMenuWork *work = (ShopMenuWork *)task->state;
    u8 state = work->state;
    BmapWinWork *win = (BmapWinWork *)D_005938F4->state;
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
    } else if (D_005938FC != 0) {
        value = win->unk16;
        value += B3D_GetVSyncInterval();
        if (value < 101) {
            win->unk16 = value;
        } else {
            win->unk16 = 100;
            D_005938FC = 0;
        }
    } else {
        value = win->unk16;
        value -= B3D_GetVSyncInterval();
        if (value < 0) {
            win->unk16 = 0;
            D_005938FC = 1;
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
        FSF_SetPriority(D_005938F0 + 4);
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
                FSF_Print(D_0059F770, D_00593900[work->kind][work->item[i]]);
                if (D_00652828[0] != 0) {
                    FSF_FlagOn(0x8000);
                    FSF_PrintRegion(D_0059F778, D_00652828[0]);
                    FSF_FlagOff(0x8000);
                }
            } else if (work->kind == 0 && work->item[i] == 1) {
                FSF_Print(D_0059F770, D_00593900[work->kind][work->item[i]]);
                if (D_00652828[1] != 0) {
                    FSF_FlagOn(0x8000);
                    FSF_PrintRegion(D_0059F778, D_00652828[1]);
                    FSF_FlagOff(0x8000);
                }
            } else {
                FSF_Print(D_0059F770, D_00593900[work->kind][work->item[i]]);
            }
        }
        FSF_SetRegion(0, 0, 1);
    }
}

/* from ovl/tmap/work/port/SosaGuide_Open.c */
/* Opens the controls guide ("Right analog stick: Rotate", ...) with its window. */
s32 SosaGuide_Open(s32 camera)
{
    Task *task;
    BmapWinWork *win;

    D_00593990 = SYS_RgstTask(func_005786B0, 0, (u16)D_005939A0);
    task = func_6A0CA8(D_005939A0 - 1);
    win = (BmapWinWork *)task->state;
    D_00593994 = task;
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
    win->unk24 = D_0059399C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = D_00593998;
    return 0;
}

/* from ovl/tmap/work/port/SosaGuide_Close.c */
/* Closes the controls guide: tells its window to close and deletes the guide task. */
s32 SosaGuide_Close(void)
{
    if (D_00593990 != NULL) {
        ((BmapWinWork *)D_00593994->state)->unk0 = 1;
        SYS_DelTask(D_00593990);
        D_00593990 = NULL;
        return 0;
    }
    return -1;
}

/* from ovl/tmap/work/port/func_005786B0.c */
/* Task of the controls guide: once its window is open, prints the two guide lines inside it. */
void func_005786B0(Task *task)
{
    BmapWinWork *win = (BmapWinWork *)D_00593994->state;

    if (win->unk3 != 0) {
        ((s32 (*)(s16, s16, u16, u16, s16))FSF_SetDispArea)(win->unk4, win->unk6, win->unk8, win->unkA, 0);
        FSF_SetCanning(-1);
        FSF_ChangeCamera(win->unk2C);
        FSF_SetPriority(D_0059399C + 4);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
        FSF_SetColor(win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, win->unk1 * 0xFF / 100, 0xFF);
        FSF_SetFont(1);
        FSF_MoveFocus(1, 6.0f, 4.0f);
        FSF_Print(D_0059F788);
        FSF_MoveFocus(1, 6.0f, 23.0f);
        FSF_Print(D_0059F7A8);
    }
}

/* from ovl/tmap/work/port/CE_CmpData.c */
/* Packs the structure described by def from data into the bit stream; returns the number of bits written. */
s32 CE_CmpData(s32 *def, u8 *data, u8 *bits)
{
    D_00652830.dataOfs = 0;
    D_00652830.defIdx = 0;
    D_00652830.bitPos = 0;
    func_00578830(def, data, bits);
    return D_00652830.bitPos;
}

/* from ovl/tmap/work/port/CE_ExtData.c */
/* Unpacks the bit stream into the structure described by def. */
void CE_ExtData(s32 *def, u8 *bits, u8 *data)
{
    D_00652830.dataOfs = 0;
    D_00652830.defIdx = 0;
    D_00652830.bitPos = 0;
    func_00578CE8(def, data, bits);
}

/* from ovl/tmap/work/port/func_00578830.c */
/* Packs every member of the structure described by def into the bit stream (nested structures one level deep). */
s32 func_00578830(s32 *def, u8 *data, u8 *bits)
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

    while ((D_00652830.dataOfs = def[D_00652830.defIdx]) != -1) {
        type = def[D_00652830.defIdx + 1];
        if (func_00579238(type) == 0) {
            count = func_00579240(type, 0);
            size = func_00579260(type, 0);
            bitCount = func_00579280(type);
            for (i = 0; i < count; i++) {
                src = data + D_00652830.dataOfs;
                switch (size) {
                case 1:
                    value = func_005792A0(*src, bitCount);
                    break;
                case 2:
                    value = func_005792C0(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_005792E0(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_005792F8(bits, D_00652830.bitPos, (value >> (bitCount - j)) & 1);
                    D_00652830.bitPos++;
                }
                D_00652830.dataOfs += size;
            }
            D_00652830.defIdx += 2;
        } else {
            baseOfs = def[D_00652830.defIdx];
            count = func_00579240(type, 1);
            size = func_00579260(type, 1);
            D_00652830.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_00652830.dataOfs = def[D_00652830.defIdx];
                next = func_00578B00(def, data + baseOfs + D_00652830.dataOfs + i * size, bits, &D_00652830);
            }
            D_00652830.defIdx = next + 2;
        }
    }
}

/* from ovl/tmap/work/port/func_00578B00.c */
/* Packs the plain members of one nested structure element; returns the definition index after them. */
s32 func_00578B00(s32 *def, u8 *data, u8 *bits, CeWork *work)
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
        if (func_00579238(type) == 0) {
            count = func_00579240(type, 0);
            size = func_00579260(type, 0);
            bitCount = func_00579280(type);
            for (i = 0; i < count; i++) {
                src = data + work->dataOfs;
                switch (size) {
                case 1:
                    value = func_005792A0(*src, bitCount);
                    break;
                case 2:
                    value = func_005792C0(*(u16 *)src, bitCount);
                    break;
                case 4:
                    value = func_005792E0(*(u32 *)src, bitCount);
                    break;
                }
                for (j = 1; j < bitCount + 1; j++) {
                    func_005792F8(bits, work->bitPos, (value >> (bitCount - j)) & 1);
                    work->bitPos++;
                }
                work->dataOfs += size;
            }
            idx += 2;
        }
    }
    return idx;
}

/* from ovl/tmap/work/port/func_00578CE8.c */
/* Unpacks every member of the structure described by def from the bit stream (nested structures one level deep). */
s32 func_00578CE8(s32 *def, u8 *data, u8 *bits)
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

    while ((D_00652830.dataOfs = def[D_00652830.defIdx]) != -1) {
        type = def[D_00652830.defIdx + 1];
        if (func_00579238(type) == 0) {
            count = func_00579240(type, 0);
            size = func_00579260(type, 0);
            bitCount = func_00579280(type);
            for (i = 0; i < count; i++) {
                value = func_005793A8(bits, D_00652830.bitPos, type);
                value = func_00579448(func_00579290(type), value, bitCount);
                dst = data + D_00652830.dataOfs;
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
                D_00652830.bitPos += bitCount;
                D_00652830.dataOfs += size;
            }
            D_00652830.defIdx += 2;
        } else {
            baseOfs = def[D_00652830.defIdx];
            count = func_00579240(type, 1);
            size = func_00579260(type, 1);
            D_00652830.defIdx += 2;
            for (i = 0; i < count; i++) {
                D_00652830.dataOfs = def[D_00652830.defIdx];
                next = func_00578F48(def, data + baseOfs + D_00652830.dataOfs + i * size, bits, &D_00652830);
            }
            D_00652830.defIdx = next + 2;
        }
    }
}

/* from ovl/tmap/work/port/func_00578F48.c */
/* Unpacks the plain members of one nested structure element; returns the definition index after them. */
s32 func_00578F48(s32 *def, u8 *data, u8 *bits, CeWork *work)
{
    s32 idx = work->defIdx;

    while ((work->dataOfs = def[idx]) != -1) {
        u32 type = def[idx + 1];

        if (func_00579238(type) == 0) {
            s32 count = func_00579240(type, 0);
            u32 size = func_00579260(type, 0);
            u16 bitCount = func_00579280(type);
            s32 i;

            for (i = 0; i < count; i++) {
                s32 value = func_005793A8(bits, work->bitPos, type);
                u8 *dst;

                value = func_00579448(func_00579290(type), value, bitCount);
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

/* from ovl/tmap/work/port/func_005790D8.c */
/* Unpacks one plain member (all its elements) from the bit stream into the output record. */
void func_005790D8(u8 *data, u8 *bits, u32 type, CeWork *work)
{
    s32 i;
    s32 value;
    u8 *dst;

    for (i = 0; i < func_00579240(type, 0); i++) {
        value = func_005793A8(bits, work->bitPos, type);
        value = func_00579448(func_00579290(type), value, func_00579280(type));
        dst = data + work->dataOfs;
        switch (func_00579260(type, 0)) {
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
        work->bitPos += func_00579280(type);
        work->dataOfs += func_00579260(type, 0);
    }
}

/* from ovl/tmap/work/port/func_00579238.c */
/* Returns 1 when the value is negative (sign bit set). */
s32 func_00579238(s32 value)
{
    if (value < 0) {
        return 1;
    }
    return 0;
}

/* from ovl/tmap/work/port/func_00579240.c */
/* Element count of a packed field descriptor (10-bit count, or 15-bit when wide is set). */
s32 func_00579240(u32 desc, u8 wide)
{
    s32 count;

    if (wide == 0) {
        count = (desc >> 16) & 0x3FF;
    } else {
        count = (desc >> 16) & 0x7FFF;
    }
    return count + 1;
}

/* from ovl/tmap/work/port/func_00579260.c */
/* Element size in bytes of a packed field descriptor (or its raw low 16 bits when wide is set). */
u32 func_00579260(u32 desc, u8 wide)
{
    if (wide != 0) {
        return desc & 0xFFFF;
    }
    return ((desc & 0xC00) >> 10) + 1;
}

/* from ovl/tmap/work/port/func_00579280.c */
/* Number of bits each element of a packed field descriptor occupies in the bit stream. */
u16 func_00579280(u32 desc)
{
    return ((desc >> 26) & 0x1F) + 1;
}

/* from ovl/tmap/work/port/func_00579290.c */
/* Element type (sign-extension mode) of a packed field descriptor. */
u16 func_00579290(u32 desc)
{
    return (desc & 0x3000) >> 12;
}

/* from ovl/tmap/work/port/func_005792A0.c */
/* Sign-extends the low "bits" bits of a byte within 8 bits. */
u8 func_005792A0(u8 value, s32 bits)
{
    s32 shift = 8 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/tmap/work/port/func_005792C0.c */
/* Sign-extends the low "bits" bits of a halfword within 16 bits. */
u16 func_005792C0(u16 value, s32 bits)
{
    s32 shift = 16 - bits;

    return ((s32)(value << shift)) >> shift;
}

/* from ovl/tmap/work/port/func_005792E0.c */
/* Keeps only the low "bits" bits of a word. */
u32 func_005792E0(u32 value, s32 bits)
{
    s32 shift = 32 - bits;

    return (value << shift) >> shift;
}

/* from ovl/tmap/work/port/func_005792F8.c */
/* Clears (0) or sets (1) one bit of an MSB-first bit stream. */
void func_005792F8(u8 *buf, s32 bitPos, s32 value)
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

/* from ovl/tmap/work/port/func_00579370.c */
/* Returns bit number bitPos (MSB first) of a byte stream. */
s32 func_00579370(u8 *data, s32 bitPos)
{
    return (data[bitPos / 8] >> (7 - bitPos % 8)) & 1;
}

/* from ovl/tmap/work/port/func_005793A8.c */
/* Reads a field of func_00517640(code) bits (MSB first) from a bit stream starting at bitPos. */
u32 func_005793A8(u8 *data, s32 bitPos, u32 code)
{
    s32 i;
    u32 value = 0;

    for (i = 0; i < func_00579280(code); i++) {
        s32 bit = func_00579370(data, bitPos + i);
        s32 top = func_00579280(code) - 1;

        value |= bit << (top - i);
    }
    return value;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00579448);

/* from ovl/tmap/work/port/func_005794A0.c */
/* Keeps the low "bits" bits of value (unsigned field). */
u32 func_005794A0(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    mask = mask << (32 - bits) >> (32 - bits);
    return value & mask;
}

/* from ovl/tmap/work/port/func_005794C8.c */
/* Sign-extends a "bits" wide field. */
u32 func_005794C8(u32 value, u16 bits)
{
    u32 mask = 0xFFFFFFFF;

    if (value >> (bits - 1) == 1) {
        mask = mask >> bits << bits;
        value |= mask;
    }
    return value;
}

/* from ovl/tmap/work/port/func_005794F8.c */
/* Unsigned field where all bits set means "no value" (0xFFFFFFFF). */
u32 func_005794F8(u32 value, u16 bits)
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
    return func_005794A0(value, bits);
}

/* from ovl/tmap/work/port/func_00579558.c */
/* Unsigned field where all bits but the lowest set means 0xFFFFFFFE; otherwise as func_005178B8. */
u32 func_00579558(u32 value, u16 bits)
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
    return func_005794F8(value, bits);
}

/* from ovl/tmap/work/port/BIT_ADDSUM.c */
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

/* from ovl/tmap/work/port/BIT_CHKSUM.c */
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

/* from ovl/tmap/work/port/SL_StartGameDataLoad.c */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_006539C8 = SYS_RgstTask(func_0057D010, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_006539C8->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_006539D8 = 0;
    D_006539DC = 0;
    D_00654688 = 0;
    SYS_SetValResetKyokaFlag(0);
}

/* from ovl/tmap/work/port/SL_GetGameDataLoadStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataLoadStat(void)
{
    return ((SlLoadWork *)D_006539C8->state)->stat;
}

/* from ovl/tmap/work/port/SL_GameDataLoadPadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataLoadPadOn(void)
{
    ((ItemSortWinWork *)D_006539C8->state)->closing = 1;
}

/* from ovl/tmap/work/port/SL_EndGameDataLoad.c */
/* Deletes the game-data load task and allows soft reset again. */
void SL_EndGameDataLoad(void)
{
    SYS_DelTask(D_006539C8);
    D_006539C8 = NULL;
    SYS_SetValResetKyokaFlag(1);
}

/* from ovl/tmap/work/port/SL_StartSaveKakunin.c */
/* Registers the save confirmation task, forbids soft reset and stops the play-time counter. */
void SL_StartSaveKakunin(void)
{
    SlKakuninWork *work;

    D_006539C4 = SYS_RgstTask(func_0057D970, sizeof(SlKakuninWork), 0xFF);
    work = (SlKakuninWork *)D_006539C4->state;
    work->unkC = 1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00654688 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", SL_SaveKakuninPadOn);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", SL_GetSaveKakuninStat);

/* from ovl/tmap/work/port/SL_EndSaveKakunin.c */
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
    SYS_DelTask(D_006539C4);
    D_006539C4 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/tmap/work/port/SL_StartGameDataSave.c */
/* Starts the save-game screen task and stops the play-time counter while it runs. */
void SL_StartGameDataSave(s16 arg0, s16 arg1)
{
    SlSaveWork *work;
    Task *task;

    task = SYS_RgstTask(func_0057DFC8, sizeof(SlSaveWork), 0xFF);
    work = (SlSaveWork *)task->state;
    D_006539C8 = task;
    work->unk22 = arg1;
    work->unk20 = arg0;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->unk0 = 0;
    D_006539D8 = 0;
    D_006539DC = 0;
    D_00654688 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}

/* from ovl/tmap/work/port/SL_GetGameDataSaveStat.c */
/* Returns the status of the game-data load task. */
s32 SL_GetGameDataSaveStat(void)
{
    return ((SlLoadWork *)D_006539C8->state)->stat;
}

/* from ovl/tmap/work/port/SL_GameDataSavePadOn.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SL_GameDataSavePadOn(void)
{
    ((ItemSortWinWork *)D_006539C8->state)->closing = 1;
}

/* from ovl/tmap/work/port/SL_EndGameDataSave.c */
/* Deletes the save screen task and restarts the play-time counter. */
void SL_EndGameDataSave(void)
{
    SYS_DelTask(D_006539C8);
    D_006539C8 = NULL;
    SYS_SetValResetKyokaFlag(1);
    GAME_PlayTimeCountStart();
}

/* from ovl/tmap/work/port/SL_SlotSosaDispOn.c */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00654688 = 1;
}

/* from ovl/tmap/work/port/func_00579C30.c */
/* Starts the black full-screen fade panel (prim 0x71C): fadeOut != 0 starts opaque and fades out, 0 fades in. */
void func_00579C30(s8 fadeOut)
{
    Task *task;
    SlFadeWork *work;
    B3d2DDrawPrim *prim;

    task = SYS_RgstTask(func_00579D40, sizeof(SlFadeWork), 0xFF);
    work = (SlFadeWork *)task->state;
    D_006539D4 = task;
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00579D40);

/* from ovl/tmap/work/port/func_00579DD8.c */
/* If the fade has finished, removes the fade panel and its task and returns 1; otherwise returns 0. */
s32 func_00579DD8(void)
{
    if (((SlFadeWork *)D_006539D4->state)->done != 1) {
        return 0;
    }
    B3D_UnLink2DDrawPrim(0x71C);
    SYS_DelTask(D_006539D4);
    D_006539D4 = NULL;
    return 1;
}

/* from ovl/tmap/work/port/func_00579E28.c */
/* Loads the save screen's three textures from file fileNo and sets up the background quad and the bar/line prims. */
void func_00579E28(u16 fileNo)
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
    B3D_SetImageTexture(func_0057CFF0(data, 0), 1, 0, -1, 0x40);
    B3D_SetImageTexture(func_0057CFF0(data, 1), 1, 0, -1, 0x41);
    B3D_SetImageTexture(func_0057CFF0(data, 2), 1, 0, -1, 0x42);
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

/* from ovl/tmap/work/port/func_0057A1D8.c */
/* Removes the save screen background prims (0x6CA-0x6CE) and deletes its three textures. */
void func_0057A1D8(void)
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

/* from ovl/tmap/work/port/func_0057A250.c */
/* Marks all 16 save file entries as unused (slot 0xFF). */
void func_0057A250(void)
{
    s32 i;

    for (i = 0; i < 16; i++) {
        D_00653CE0[i].slot = 0xFF;
    }
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0057A288);

/* from ovl/tmap/work/port/func_0057A2C0.c */
/* Save file list state machine: finds the save directories on the memory card, checks the files of each
   one and reads its header. Returns 0 while busy, 1 when done and -1 when there is no card. */
s32 func_0057A2C0(void)
{
    s32 ret;
    s32 i;
    s32 blocks;
    s32 count;
    s32 slot;
    char *name;

    switch (D_00593E28) {
    case 0:
        func_0057A250();
        func_0057A288();
        D_006541F0 = 0;
        strcpy(D_006541B0, "/BASLUS-21270G*");
        D_00593E28 = 1;
        break;
    case 1:
        ret = MC_GetDir(D_006541B0, 0x10, D_00652880);
        if (ret > 0) {
            D_006541F0 = ret;
            for (i = 0; i < D_006541F0; i++) {
                strcpy(D_00653CE0[i].path, "/");
                strcat(D_00653CE0[i].path, D_00652880[i].name);
                D_00653CE0[i].year = D_00652880[i].modified.year;
                D_00653CE0[i].month = D_00652880[i].modified.month;
                D_00653CE0[i].day = D_00652880[i].modified.day;
                D_00653CE0[i].hour = D_00652880[i].modified.hour;
                D_00653CE0[i].min = D_00652880[i].modified.min;
                D_00653CE0[i].sec = D_00652880[i].modified.sec;
                D_00653CE0[i].slot = slot; /* not set yet here in the original either; case 2 fills it in */
            }
            D_006530C0 = 0;
            D_00593E28 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00593E28 = 0;
            return 1;
        } else if (ret == -2 || ret == -1) {
            D_00593E28 = 0;
            return -1;
        }
        break;
    case 2:
        strcpy((char *)D_00653080, D_00653CE0[D_006530C0].path);
        strcat((char *)D_00653080, "/*");
        slot = (D_00653080[0x10] - '0') * 10 + (D_00653080[0x11] - '0');
        D_00593E28 = 3;
        D_00653CE0[D_006530C0].slot = slot;
        break;
    case 3:
        ret = MC_GetDir((char *)D_00653080, 6, D_00652C80);
        if (ret > 0) {
            blocks = 0;
            for (i = 0; i < ret; i++) {
                blocks += (D_00652C80[i].size + 0x3FF) >> 10;
            }
            blocks += (ret - 1) / 2;
            blocks += 2;
            if (blocks != 0x5E) {
                D_00653A00[D_006530C0].unk0 = 0xFF;
                D_006530C0++;
                if (D_006530C0 >= D_006541F0) {
                    D_00593E28 = 0;
                    return 1;
                }
                D_00593E28 = 2;
            } else {
                count = 0;
                for (i = 0; i < ret; i++) {
                    name = D_00652C80[i].name;
                    if (strncmp(name, "BASLUS-21270G", 13) == 0 && D_00652C80[i].size == 0xF200) {
                        count++;
                    }
                    if (strncmp(name, "icon.sys", 8) == 0 && D_00652C80[i].size == 0x3C4) {
                        count++;
                    }
                    if (strncmp(name, "pad.bin", 7) == 0 && D_00652C80[i].size == 0x400) {
                        count++;
                    }
                    if (strncmp(name, "user.ico", 8) == 0 && D_00652C80[i].size == 0x6A96) {
                        count++;
                    }
                }
                if (count == 4 && ret == 6) {
                    strcpy((char *)D_00653080, D_00653CE0[D_006530C0].path);
                    strcat((char *)D_00653080, "/");
                    strcat((char *)D_00653080, "pad.bin");
                    D_00593E28 = 4;
                } else {
                    D_00653A00[D_006530C0].unk0 = 0xFF;
                    D_006530C0++;
                    if (D_006530C0 >= D_006541F0) {
                        D_00593E28 = 0;
                        return 1;
                    }
                    D_00593E28 = 2;
                }
            }
        } else if (ret == -4 || ret == -3) {
            D_00653A00[D_006530C0].unk0 = 0xFF;
            D_006530C0++;
            if (D_006530C0 >= D_006541F0) {
                D_00593E28 = 0;
                return 1;
            }
            D_00593E28 = 2;
        } else if (ret == -2 || ret == -1) {
            D_00593E28 = 0;
            D_006541F0 = 0;
            return -1;
        }
        break;
    case 4:
        ret = MC_Read((char *)D_00653080, (u8 *)&D_00653A00[D_006530C0], sizeof(SlFileHead));
        if (ret == 1) {
            D_006530C0++;
            if (D_006530C0 >= D_006541F0) {
                D_00593E28 = 0;
                return 1;
            }
            D_00593E28 = 2;
        } else if (ret == -4 || ret == -3) {
            D_00653A00[D_006530C0].unk0 = 0xFF;
            D_006530C0++;
            if (D_006530C0 >= D_006541F0) {
                D_00593E28 = 0;
                return 1;
            }
            D_00593E28 = 2;
        } else if (ret == -2 || ret == -1) {
            D_00593E28 = 0;
            D_006541F0 = 0;
            return -1;
        }
        break;
    }
    return 0;
}

/* from ovl/tmap/work/port/func_0057A808.c */
/* Sorts the save file entries and their headers by save slot number; unused slots become empty. */
void func_0057A808(void)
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
            if (D_00653CE0[j].slot == i) {
                entries[i] = D_00653CE0[j];
                headers[i] = D_00653A00[j];
            }
        }
    }
    for (i = 0; i < 16; i++) {
        D_00653CE0[i] = entries[i];
        D_00653A00[i] = headers[i];
    }
}

/* from ovl/tmap/work/port/func_0057AB40.c */
/* Registers the memory card slot selection task and sets up its work. */
void func_0057AB40(void)
{
    SlPortSelWork *work;

    D_006539CC = SYS_RgstTask(func_0057ABF0, sizeof(SlPortSelWork), 0xFF);
    work = (SlPortSelWork *)D_006539CC->state;
    work->cursor = D_006539D8;
    work->state = 0;
    work->result = 0;
    work->done = 0;
    work->slot = D_006539DC;
}

/* from ovl/tmap/work/port/func_0057AB98.c */
/* When the memory card slot selection task is done, returns its result in *result, deletes the task and returns 1. */
s32 func_0057AB98(s32 *result)
{
    SlPortSelWork *work;

    work = (SlPortSelWork *)D_006539CC->state;
    if (work->done == 1) {
        *result = work->result;
        SYS_DelTask(D_006539CC);
        D_006539CC = NULL;
        return 1;
    }
    return 0;
}

/* from ovl/tmap/work/port/func_0057ABF0.c */
/* Task of the memory card slot selection: two windows and a cursor quad, up/down moves, circle picks the port, cross cancels. */
void func_0057ABF0(Task *task)
{
    SlPortSelWork *work = (SlPortSelWork *)task->state;
    B3d2DQuadPrim *prim;
    s32 i;

    switch (work->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            D_006541F8[i].unk0 = 3;
            D_006541F8[i].unk4 = i * 5 + 0x6CF;
            D_006541F8[i].unkC = i * 0x40 + 0x50;
            D_006541F8[i].unk8 = 0x28;
            D_006541F8[i].unk10 = 0xCE;
            D_006541F8[i].unk14 = 0x28;
            D_006541F8[i].unk18 = 0xFF;
            D_006541F8[i].unk1C = 0xFF;
            D_006541F8[i].unk20 = 1;
            D_006541F8[i].unk38 = D_00654278[i];
            D_006541F8[i].unk3C = D_00654308[i];
            func_69E290(&D_006541F8[i]);
            func_69E930(&D_006541F8[i]);
        }
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x6D9);
        prim->unk8 = 0x4F85;
        prim->unkD = 2;
        prim->unkE = 0xA;
        prim->unkC = 3;
        prim->unkF = 3;
        for (i = 0; i < 4; i++) {
            prim->colors[i].r = D_00593DD8[i].r;
            prim->colors[i].g = D_00593DD8[i].g;
            prim->colors[i].b = D_00593DD8[i].b;
            prim->colors[i].a = D_00593DD8[i].a;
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
            D_006539D8 = work->cursor;
            D_006539DC = work->slot;
            MC_SetPort(D_006539D8);
            MC_SetSlot(D_006539DC);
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
        if ((s8)D_00654688 == 1) {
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

/* from ovl/tmap/work/port/func_0057B0D8.c */
/* Starts the save-file list task and puts the cursor on the newest file (or, when saving, on the file last used). */
void func_0057B0D8(s32 mode)
{
    SlFileListWork *work;
    s32 file;
    s32 i;

    D_006539D0 = SYS_RgstTask(func_0057B9D8, sizeof(SlFileListWork), 0xFF);
    work = (SlFileListWork *)D_006539D0->state;
    work->unk18 = 0xFF;
    work->state = 0;
    work->unk4 = 0;
    work->unk8 = 0;
    work->result = -1;
    work->mode = mode;
    if (mode == 0) {
        file = func_0057F960();
    } else {
        file = func_0057F960();
        if ((s8)SL_LAST_SAVE->slot != -1) {
            for (i = 0; i < 16; i++) {
                if (D_00653CE0[i].slot == (s8)SL_LAST_SAVE->slot) {
                    SlFileHead *head = &D_00653A00[i];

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
        if (file + 1 < D_006541F1) {
            work->top++;
            work->cursor--;
        }
    } else {
        work->top = 0;
        work->cursor = file;
        if (file == 4 && file + 1 < D_006541F1) {
            work->top++;
            work->cursor--;
        }
    }
}

/* from ovl/tmap/work/port/func_0057B298.c */
/* Closes the save-file list: ends its five windows, unlinks its draw prims and deletes the task. */
void func_0057B298(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        func_69EC60(&D_00654348[i]);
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
    SYS_DelTask(D_006539D0);
    D_006539D0 = NULL;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0057B380);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0057B3C8);

/* from ovl/tmap/work/port/func_0057B3E0.c */
/* Returns the index of the file under the cursor of the save-file list. */
s32 func_0057B3E0(void)
{
    SlFileListWork *work = (SlFileListWork *)D_006539D0->state;

    return work->top + work->cursor;
}

/* from ovl/tmap/work/port/func_0057B400.c */
/* Makes the save-file list active again: clears its result and redraws its windows and prims at full brightness. */
void func_0057B400(void)
{
    SlFileListWork *work = (SlFileListWork *)D_006539D0->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 1;
    work->result = -1;
    work->unk18 = 0xFF;
    for (i = 0; i < 5 && i < D_006541F1; i++) {
        D_00654348[i].unk18 = work->unk18;
        func_69E930(&D_00654348[i]);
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
                quad->colors[k].r = D_00593DE8[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_00593DE8[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_00593DE8[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_00593DD8[i].r * work->unk18 / 255;
        quad->colors[i].g = D_00593DD8[i].g * work->unk18 / 255;
        quad->colors[i].b = D_00593DD8[i].b * work->unk18 / 255;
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

/* from ovl/tmap/work/port/func_0057B6F0.c */
/* Makes the save-file list inactive: redraws its windows and prims at half brightness. */
void func_0057B6F0(void)
{
    SlFileListWork *work = (SlFileListWork *)D_006539D0->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 2;
    work->unk18 = 0x80;
    for (i = 0; i < 5 && i < D_006541F1; i++) {
        D_00654348[i].unk18 = work->unk18;
        func_69E930(&D_00654348[i]);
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
                quad->colors[k].r = D_00593DE8[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_00593DE8[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_00593DE8[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_00593DD8[i].r * work->unk18 / 255;
        quad->colors[i].g = D_00593DD8[i].g * work->unk18 / 255;
        quad->colors[i].b = D_00593DD8[i].b * work->unk18 / 255;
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0057B9D8);

/* from ovl/tmap/work/port/func_0057CFF0.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_0057CFF0(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

/* from ovl/tmap/work/port/func_0057D010.c */
/* Game-data load screen task: loads the screen, asks for confirmation, checks the memory card, lists the files, reads the chosen one and closes. */
void func_0057D010(Task *task)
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
            func_00579E28(0x6489);
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_00579C30(1);
            func_6A6620(-1, NULL);
            work->state = 2;
        }
        break;
    case 2:
        if (func_00579DD8() == 1) {
            work->state = 3;
        }
        break;
    case 3:
        if (work->padOn == 1) {
            work->state = 4;
        }
        break;
    case 4:
        func_0057AB40();
        func_6A6990(0x56, NULL);
        work->state = 5;
        break;
    case 5:
        if (func_0057AB98(&result) == 1) {
            if (result == 1) {
                func_6A6990(-1, NULL);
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
        ret = MC_GetInfo(&D_006539E0, &D_006539E4, &D_006539E8);
        if (ret == 1) {
            if (D_006539E0 == 2) {
                if (D_006539E8 == 1) {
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
        if (MC_GetInfo(&D_006539E0, NULL, NULL) == 1 && D_006539E0 == 2) {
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
        ret = func_0057A2C0();
        if (ret == 1) {
            if (D_006541F0 == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 2;
                work->nextState = 0xB;
                work->state = 0x14;
            } else {
                func_0057A808();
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
        D_006541F1 = 0x10;
        func_0057B0D8(0);
        func_6A6990(0x57, NULL);
        work->state = 0xD;
        break;
    case 13:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_0057B3C8();

            if (sel == 0) {
                file = func_0057B3E0();
                if (D_00653A00[file].unk0 == 0xFF) {
                    SNDDRV_StartSound(0xFD);
                    func_0057B6F0();
                    MCW_OpenMcWindow(0xF);
                    work->nextState = 0xE;
                    work->state = 0x13;
                } else if (D_00653A00[file].unk0 != 0xFE) {
                    SNDDRV_StartSound(0xFD);
                    func_0057B6F0();
                    D_00654687 = file;
                    strcpy(D_006530C8, D_00653CE0[file].path);
                    strcat(D_006530C8, D_00653CE0[file].path);
                    MC_InitSLSize();
                    MCW_OpenMcWindow(3);
                    work->nextState = 0xF;
                    work->state = 0x13;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            } else if (sel == 1) {
                func_0057B298();
                func_6A6990(-1, NULL);
                work->state = 4;
            }
        } else if (ret == -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x12;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 8;
            work->state = 0x13;
        }
        break;
    case 14:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                func_0057B400();
                MCW_CloseMcWindow();
                work->nextState = 0xD;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 15:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Read(D_006530C8, FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            func_0057F870();
            SL_LAST_SAVE->slot = D_00653CE0[D_00654687].slot;
            head = &D_00653A00[D_00654687];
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
            func_0057B298();
            func_6A6990(-1, NULL);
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
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x16;
            work->state = 0x14;
        }
        break;
    case 17:
        if (MCW_GetMcWindowKey() != -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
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
        func_00579C30(0);
        func_6A6E88();
        work->state = 0x17;
        break;
    case 23:
        if (func_00579DD8() == 1 && func_6A6EA0() == 1) {
            func_0057A1D8();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 1;
            work->state = 0x1A;
        }
        break;
    case 24:
        func_00579C30(0);
        func_6A6E88();
        work->state = 0x19;
        break;
    case 25:
        if (func_00579DD8() == 1 && func_6A6EA0() == 1) {
            func_0057A1D8();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->state = 0x1A;
        }
        break;
    }
}

/* from ovl/tmap/work/port/func_0057D970.c */
/* Task of the "save your progress?" confirmation: builds its bars, lines and cursor, moves the cursor and reports Yes/No. */
void func_0057D970(Task *task)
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

/* from ovl/tmap/work/port/func_0057DFC8.c */
/* Game-data save screen task: loads the screen, asks for confirmation, checks/formats the memory card, lists the files, writes the chosen one and closes. */
void func_0057DFC8(Task *task)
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
            func_00579E28(0x6489);
            FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(0x648A)));
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_0057F720();
            func_00579C30(1);
            func_6A6620(-1, NULL);
            work->unk0 = 3;
        }
        break;
    case 3:
        if (func_00579DD8() == 1) {
            work->unk0 = 4;
        }
        break;
    case 4:
        if (work->padOn == 1) {
            work->unk0 = 5;
        }
        break;
    case 5:
        func_0057AB40();
        func_6A6990(0x32, NULL);
        work->unk0 = 6;
        break;
    case 6:
        if (func_0057AB98(&result) == 1) {
            if (result == 1) {
                func_6A6990(-1, NULL);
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
        ret = MC_GetInfo(&D_006539E0, &D_006539E4, &D_006539E8);
        if (ret == 1) {
            if (D_006539E0 == 2) {
                if (D_006539E8 == 1) {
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
        if (MC_GetInfo(&D_006539E0, NULL, NULL) == 1 && D_006539E0 == 2) {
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
        ret = func_0057A2C0();
        if (ret == 1) {
            func_0057A808();
            MCW_CloseMcWindow();
            work->nextState = 0x10;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            work->unk0 = 8;
        }
        break;
    case 14:
        if (MC_GetInfo(&D_006539E0, &D_006539E4, &D_006539E8) == 1) {
            work->unk0 = 0xF;
        }
        break;
    case 15:
        ret = func_0057A2C0();
        if (ret == 1) {
            func_0057A808();
            work->unk0 = 0x10;
        } else if (ret == -1) {
            work->unk0 = 0xE;
        }
        break;
    case 16:
        D_006541F1 = 0x10;
        func_0057B0D8(1);
        func_6A6990(0x33, NULL);
        work->unk0 = 0x12;
        break;
    case 17:
        func_0057B400();
        work->unk0 = 0x12;
        break;
    case 18:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_0057B3C8();

            if (sel == 0) {
                SNDDRV_StartSound(0xFD);
                MC_InitSLSize();
                file = func_0057B3E0();
                D_00654687 = file;
                if (D_00653A00[file].unk0 == 0xFE) {
                    if (D_006539E4 >= 0x5EU) {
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
                func_0057B6F0();
            } else if (sel == 1) {
                func_0057B298();
                func_6A6990(-1, NULL);
                work->unk0 = 5;
            }
        } else if (ret == -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_OpenMcWindow(0);
            work->nextState = 8;
            work->unk0 = 0x1C;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 9;
            work->unk0 = 0x1C;
        }
        break;
    case 19:
        if (MCW_GetMcWindowKey() != -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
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
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 21:
        ret = func_0057EAF8(0, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            D_00654687 = D_00654686;
            SL_LAST_SAVE->slot = D_00653CE0[D_00654687].slot;
            head = &D_00653A00[D_00654687];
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
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 22:
        if (MCW_GetMcWindowKey() != -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x1F;
            work->unk0 = 0x1D;
        }
        break;
    case 23:
    case 24:
        if (MCW_GetMcWindowKey() != -1) {
            func_0057B298();
            MCW_CloseMcWindow();
            func_6A6990(-1, NULL);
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
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 26:
        ret = func_0057EAF8(1, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            SL_LAST_SAVE->slot = D_00653CE0[D_00654687].slot;
            head = &D_00653A00[D_00654687];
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
            func_0057B298();
            func_6A6990(-1, NULL);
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
        func_00579C30(0);
        func_6A6E88();
        work->unk0 = 0x20;
        break;
    case 32:
        ret = func_00579DD8();
        if (ret == 1) {
            s32 end = func_6A6EA0();

            if (end == ret) {
                func_0057A1D8();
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
        func_00579C30(0);
        func_6A6E88();
        work->unk0 = 0x22;
        break;
    case 34:
        if (func_00579DD8() == 1 && func_6A6EA0() == 1) {
            func_0057A1D8();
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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_0057EAF8);

/* from ovl/tmap/work/port/func_0057F720.c */
/* Builds the save file image: compresses the global data, then scrambles it with a key made from the clock; returns the image. */
u8 *func_0057F720(void)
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
    CE_CmpData(D_005939A8, (u8 *)0x01FDD000, packed);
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

/* from ovl/tmap/work/port/func_0057F870.c */
/* Unpacks the loaded save file image: unscrambles it, expands it into the global data and fixes up a few fields. */
void func_0057F870(void)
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
    CE_ExtData(D_005939A8, packed, (u8 *)0x01FDD000);
    SL_LAST_SAVE->unk25AE = SL_LAST_SAVE->unk25AD;
    SL_LAST_SAVE->unk2870 = -1;
    SL_LAST_SAVE->unk2D22 = 1;
    FIFO_UnLockMemory(FIFO_GetHandle(0xD836));
    FIFO_UnLockMemory(FIFO_GetHandle(0xD838));
}

/* from ovl/tmap/work/port/func_0057F960.c */
/* Returns the index of the valid save file with the newest time stamp. */
s32 func_0057F960(void)
{
    s32 newest;
    s32 i;

    newest = 0;
    for (i = 1; i < 16; i++) {
        if (D_00653CE0[i].slot == 0xFF) {
            continue;
        }
        if (D_00653A00[i].unk0 == 0xFF) {
            continue;
        }
        if (D_00653CE0[newest].year < D_00653CE0[i].year) {
            newest = i;
        } else if (D_00653CE0[newest].year == D_00653CE0[i].year) {
            if (D_00653CE0[newest].month < D_00653CE0[i].month) {
                newest = i;
            } else if (D_00653CE0[newest].month == D_00653CE0[i].month) {
                if (D_00653CE0[newest].day < D_00653CE0[i].day) {
                    newest = i;
                } else if (D_00653CE0[newest].day == D_00653CE0[i].day) {
                    if (D_00653CE0[newest].hour < D_00653CE0[i].hour) {
                        newest = i;
                    } else if (D_00653CE0[newest].hour == D_00653CE0[i].hour) {
                        if (D_00653CE0[newest].min < D_00653CE0[i].min) {
                            newest = i;
                        } else if (D_00653CE0[newest].min == D_00653CE0[i].min) {
                            if (D_00653CE0[newest].sec < D_00653CE0[i].sec) {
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

/* from ovl/tmap/work/port/MCW_OpenMcWindow.c */
/* Opens the memory card message window for the given message. */
void MCW_OpenMcWindow(s32 message)
{
    McWinWork *work;

    D_00654700 = SYS_RgstTask(func_0057FC28, 0x20, 0xFF);
    work = (McWinWork *)D_00654700->state;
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

/* from ovl/tmap/work/port/MCW_OpenMcWindowIsEnd.c */
/* Returns 1 once the memory card window has finished opening. */
s32 MCW_OpenMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00654700->state;

    return work->unk1D == 1;
}

/* from ovl/tmap/work/port/MCW_CloseMcWindow.c */
/* Starts closing the memory card window. */
void MCW_CloseMcWindow(void)
{
    McWinWork *work = (McWinWork *)D_00654700->state;

    work->state = 2;
    work->unk1D = 2;
}

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MCW_CloseMcWindowIsEnd);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", MCW_GetMcWindowKey);

/* from ovl/tmap/work/port/func_0057FC28.c */
/* Task of the memory card message window: builds the frame, the Yes/No cursor and the progress bar, prints the
   message, handles the confirm / Yes-No input or advances the progress bar, and removes the prims on close. */
void func_0057FC28(Task *task)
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
        D_00654708.unk0 = 3;
        D_00654708.unk4 = 0x6BF;
        D_00654708.unk8 = 0x50;
        D_00654708.unkC = work->unk10;
        D_00654708.unk10 = 0x160;
        D_00654708.unk14 = work->unk14;
        D_00654708.unk18 = 0xFF;
        D_00654708.unk1C = 0xFF;
        D_00654708.unk20 = 0xD;
        D_00654708.unk38 = D_00654748;
        D_00654708.unk3C = D_00654790;
        func_69E290(&D_00654708);
        func_69E930(&D_00654708);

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

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __do_global_dtors);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __do_global_ctors);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __main);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __pack_d);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __unpack_d);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_005809C8);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", dpadd);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", dpsub);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", dpmul);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", dpdiv);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __fpcmp_parts_d);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", dpcmp);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", litodp);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", dptoli);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", dptoul);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __negdf2);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __make_dp);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", dptofp);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __pack_f);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __unpack_f);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00581690);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", fpadd);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", fpsub);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", fpmul);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", fpdiv);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __fpcmp_parts_f);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", fpcmp);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sitofp);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", fptosi);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", fptoui);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __negsf2);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __make_fp);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", fptodp);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", __muldi3);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ApplyMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0MulMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0OuterProduct);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0InnerProduct);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0Normalize);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0TransposeMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0InversMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0DivVector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0DivVectorXYZ);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0InterVector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0AddVector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0SubVector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0MulVector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ScaleVector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0TransMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0CopyVector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0CopyMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0FTOI4Vector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0FTOI0Vector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ITOF4Vector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ITOF0Vector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0UnitMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", func_00582AB0);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0RotMatrixZ);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0RotMatrixX);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0RotMatrixY);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0RotMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ClampVector);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0CameraMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0NormalLightMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0LightColorMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ViewScreenMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0DropShadowMatrix);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0RotTransPersN);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0RotTransPers);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0CopyVectorXYZ);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0InterVectorXYZ);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ScaleVectorXYZ);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ClipScreen);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ClipScreen3);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVu0ClipAll);

INCLUDE_ASM("ovl/tmap/asm/nonmatchings/tmap", sceVpu0Reset);
