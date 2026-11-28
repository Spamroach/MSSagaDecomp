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

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00517538);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00517688);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CALL_Test);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", initMsModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", cameraMsModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", endMsModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", openMsModel2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", openMsModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", waitMsModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", cutMsModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", closeMsModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", setMsModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", sceneMsModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EvtScene_SetSceneAdr);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EvtScene_Init);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EvtScene_EndChk);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00518E48);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519408);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005196B0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519890);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519A40);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519B10);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519BC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519CB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519D08);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519DB8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00519F50);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051A1C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051A290);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051A650);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051A700);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051A758);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051A7D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051A830);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051ADF0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051AEB8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051AEE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051AFB8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051AFF8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051B568);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_PlayerWorkGet);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_PlayerSet);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_ChengSet);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_ChengGet);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_PlayerMode);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskModeSet);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskModeReset);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskOpen);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskClose);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskReset);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskStatusChk);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskSuspend);

/* from ovl/fmap/work/port/FMAP_TaskSleep.c */
/* Removes the fade task and its resources. */
void FMAP_TaskSleep(void)
{
    FMAP_TaskStatusChk();
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskWakeup);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskDispOff);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskDispOn);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_CameraMode);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_CameraAngle);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_CameraAngle2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MsReload);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051C0C0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkMsReloadIsEnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MsFree);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskPad);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskTrg);

/* from ovl/fmap/work/port/FMAP_TaskInit.c */
/* Clears the info window task pointer. */
void FMAP_TaskInit(void)
{
    FMAP_glb_task_info = NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_Encount);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_EncountTeam);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_EncountChk);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_EncountHendou);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_EncountRitsu);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051C898);

/* from ovl/fmap/work/port/func_0051C8F0.c */
/* Turns on the slot operation guide display. */
void func_0051C8F0(void)
{
    D_006463B2 = 1;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051C900);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051C940);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051D4A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051D5D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051D818);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051D850);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051D948);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051E490);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051E4B0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_GetTikeiZokusei);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051EFB8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051F248);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_GetPlayerTikei);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_GetPlayerIriguchiPosition);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_GetSavePointPosition);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051F4E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051F8C0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051F930);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0051FF80);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00520180);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00520288);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00520930);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventChk);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_ChkID);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getMapAreaNo);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getFmapNo);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005213C0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00521408);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventOpenDoor);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventCloseDoor);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventOpenDoor2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventOpenBox);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventCloseBox);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventMoveElevator);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventStatElevator);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00521B90);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getHoukouKeyVector);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00521FC8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005221B8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MoveVectorCamera_calc);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MoveVectorCamera);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00522458);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005226B0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005226F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00522720);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00522F98);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00523AB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00523BD8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00523CD8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00523E48);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00525C60);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_NpcDelete);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00525F38);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00526080);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getNpcData);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcDisp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcLink);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcXYZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcXZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcY);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcZmode);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getNpcXYZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcRoteto);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcRotetoY);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_calcNpcRotetoYV);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_calcNpcRotetoYR);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getNpcRoteto);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getNpcRoteto2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcAnime);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getNpcAnime);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkNpcAnimeIsEnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getNpcModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkNpcLoadIsEnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkNpcAtari);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00526988);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005269D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00526AF0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00526C20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00527460);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkNpcIdoHosei);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcLookAtNpc);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcLookAtNpc2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcLookAtPos);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcLook);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkNpcLookAtIsEnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcMoveXZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcSlidXZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcShiftXYZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcMoveNPC);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcStop);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkNpcMoveIsEnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcMoveOFF);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcMoveAUTO);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getCokpitID);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00528120);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00528790);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00529A30);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00529AA8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00529C58);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00529F08);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00529FD0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052A4E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052A738);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052ADE8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052AEC8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052B3C0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052B418);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052B448);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052B470);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052B4A0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052B968);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052B9E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052BA58);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052BA90);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052BF20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052BFA8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052CC08);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052D2C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052DF10);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052E0C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MdlSerch);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_AnHandleSerch);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TxHandleSerch);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MlHandleSerch);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getModelTaikei);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052E418);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052EC30);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052ED78);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052EEB8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052EFE8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052F068);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052F228);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052F250);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052F380);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_B3D_SetAnimation);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_B3D_DelAnimation);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_LDMS_SetModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_LDMS_RemoveModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_LDMS_LightModelDisp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052F810);

void func_0052F8B0(void) {
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052F8B8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052F9B8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052FAE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052FBE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_maddress);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052FCC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052FD00);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052FD08);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052FD28);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052FD90);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_DISC_RegistReadFile);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052FEA0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0052FEF0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_DISC_ReadCancelIsEnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_DISC_ReadCancel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_sakiyomi_open);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_sakiyomi_close);

/* from ovl/fmap/work/port/FMAP_sakiyomi_closeIsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 FMAP_sakiyomi_closeIsEnd(void)
{
    return FMAP_glb_task_saki_info == 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530230);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530288);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005304D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005305E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530700);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005308A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530930);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530A68);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530AE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530C60);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530CD8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00530F60);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MoveAutoOFF);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MoveAutoON);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_PreloadObj);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005314A0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_CreateObj);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_CreateObjStatAll);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005316F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_DeleteObj);

/* from ovl/fmap/work/port/FMAP_PreloadObjCancelAll.c */
/* Removes the fade task and its resources. */
void FMAP_PreloadObjCancelAll(void)
{
    func_005308A8();
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setSceneModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setLocateModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setLocateModelXYZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setRotetoModelXYZ);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setRotetoModelQut);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setTurnModel1);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setTurnModel2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setTurnModel3);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setTurnModel4);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_statTurnModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_playMotionModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_playKihonMotionModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_seekMotionModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_cancelMotionModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_taikiMotionModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_statMotionModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_playNeckModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_cancelNeckModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_statNeckModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setWalkModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setRunModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setFlyModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setFlyModel4);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_statMoveModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setFaceModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setKageModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskSleepOn);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_TaskSleepOff);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_DisebleKorijyon);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00533598);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_worldMoveLimit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_worldMoveLimitCancel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_worldTimeLimit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_worldTimeLimitCancel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00533728);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getCharaALL);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getModelHandle);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getModelHandle2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getAnimeHandle);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_CameraClearColor);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setIdoScriptModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setEyeLightModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getSpeed);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNomalCameraTarget);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00533B28);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventSetTyakuriku);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventStatTyakuriku);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventSetOriru);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventStatOriru);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventSetToujyo);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventStatToujyo);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventSetRiriku);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventStatRiriku);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventSetUtyuido);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_IventStatUtyuido);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_mapMsFree);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_MS_close);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_getTargetColor);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005345B8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkShagewki);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00534798);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcFollowOnNpc);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_setNpcFollowOffNpc);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_chkNpcFollowIsEnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00534968);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005349A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00534A08);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00534AD0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00534B40);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00534F18);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00535130);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005352D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00535970);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_effect_woldMSalphaStart);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00535AF0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00535D68);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_effect_town_ev_camera_set);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00535E90);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00535FF0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005360D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005360F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00536120);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00536148);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00536AD0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00537528);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005376A0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00537800);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005379A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_effect_task);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_effect_init);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_effect_close);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_effect_DispOff);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", FMAP_effect_DispOn);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00538400);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005384A0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00538560);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005385A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005385E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005386D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00538798);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005387D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00538818);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00538858);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00538860);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00538880);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005388E8);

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

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_SetFGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_EndFGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_OpenBigFGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_CloseBigFGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_GetJotaiBigFGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_SetPadBigFGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_OpenSmallFGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_CloseSmallFGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_SetDGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_EndDGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_OpenBigDGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_CloseBigDGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_GetJotaiBigDGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_SetPadBigDGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_OpenSmallDGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", GM_CloseSmallDGMap);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053B8B8);

/* from ovl/fmap/work/port/func_0053B9C0.c */
/* Returns the address of a section of a global data file from its offset table (offset rounded down to 4 bytes). */
u8 *func_0053B9C0(void *data, s32 index)
{
    return (u8 *)data + (((u32 *)data)[(u8)index + 3] >> 2 << 2);
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053B9E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053BF50);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053C078);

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

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053C160);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053C190);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053C4B8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053C570);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053C878);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053CC28);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053CCC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053CEF0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053D818);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053E0D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0053E148);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00540A80);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00541FA0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00542000);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005420D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00542A88);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00542CA8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00542D78);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00542F50);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MapNaibu_AcidJikko);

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

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", SNTEND_LoadStart);

/* from ovl/fmap/work/port/SNTEND_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEndLoad(void)
{
    return D_00585BBC == 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", SNTEND_LoadReset);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054A2A0);

/* from ovl/fmap/work/port/SMENU_LoadInit.c */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_00585BBC = NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", SMENU_LoadStart);

/* from ovl/fmap/work/port/SMENU_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SMENU_IsEndLoad(void)
{
    return D_00585BBC == 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054A450);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", SMENU_LoadReset);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", SUBGAMEN_LoadStart);

/* from ovl/fmap/work/port/SUBGAMEN_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SUBGAMEN_IsEndLoad(void)
{
    return D_006210B0 == 0;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", SUBGAME_LoadReset);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054A9C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CharaHaichiCheck);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CMMF_CMapMainBoot);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CMMF_CMapMainSetVisitFlag);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CMMF_Rand);

/* from ovl/fmap/work/port/func_0054B0C8.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_0054B0C8(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_00587150[work->unk0](work) != 1);
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054B128);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054B368);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054B440);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054B4E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054B568);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054B5A0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054B7E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054B9D0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054BB60);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054BC18);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054BFF8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C030);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CMMF_GetSwEffectInfo);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C1B8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C260);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C298);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C2D0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C560);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C5F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C7B0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054C888);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054CAB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054CD50);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054CE50);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054D110);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054D360);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E000);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E070);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E120);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E158);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E168);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E2E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CMMF_DoEvent_CheckItemBox);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E3C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E448);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E4D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E930);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054E9E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054EB78);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F058);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F1E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F508);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F568);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F590);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F6C0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F728);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F798);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F7F8);

/* from ovl/fmap/work/port/func_0054F870.c */
/* Removes the fade task and its resources. */
void func_0054F870(void)
{
    func_0054F728();
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F890);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054F950);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FA08);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FA68);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FAA8);

/* from ovl/fmap/work/port/func_0054FB20.c */
/* Returns 1 while the sub-screen main task exists. */
s32 func_0054FB20(void)
{
    return D_00585C74 != NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FB30);

/* from ovl/fmap/work/port/func_0054FBC0.c */
/* Removes the fade task and its resources. */
void func_0054FBC0(void)
{
    func_0054FB30();
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FBE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FD38);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FDA8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FDD0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FE00);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FE20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FE88);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FEB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FED8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FEF8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FFB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0054FFE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550028);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550088);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005500F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550118);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550140);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550160);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005501C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005501F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550218);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550238);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005502A0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005502C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005502F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550310);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00550390);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005503E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005503E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_RgstTask);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_SetModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_RemoveModel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_SetCameraParam);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_OpenCockpitGamen);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_OpenCockpitGamen1);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_OpenCockpitGamen2);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_CloseCockpitGamen);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_OpenMonitor);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_CloseMonitor);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_GetMonitorStat);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_DelTask);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_StartShindoCockpit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_EndShindoCockpit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00551AC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00552230);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00552450);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00552560);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00552A00);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00552CB8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_StartEffectModelAnime);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_StopEffectModelAnime);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00553200);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00553398);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_EffectInit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00553678);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00553B00);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00553B28);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00553F58);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005540A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00554930);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00554970);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_PauseOnEffectModelAnime);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", CPT_PauseOffEffectModelAnime);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ENCRADAR_RegistData);

/* from ovl/fmap/work/port/ENCRADAR_RegistCheck.c */
/* Returns nonzero while the config window is open. */
s32 ENCRADAR_RegistCheck(void)
{
    return D_00587B3C;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ENCRADAR_Open);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ENCRADAR_Close);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ENCRADAR_DelData);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00554FC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005550D0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVENT_funcM);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558208);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005582A0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558310);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558380);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005583F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558460);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558548);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558650);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005586F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558778);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558800);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005588B0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558920);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558990);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558D90);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558E08);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558E98);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558F10);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558F88);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00558FF8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00559068);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005590E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00559158);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005591D0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00559248);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005592C0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00559898);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00559910);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00559978);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005599B0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_InitMsg);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_InitNpcMsg);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_IsUseMsg);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_ResetMsg);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_ExitMsg);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_GetMsgAddr);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_GetNpcInfo);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_GetItemBoxInfo);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_SetCharMsg);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_SetMsg);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_DelMsg);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_SetInsVal);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_GetInsVal);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_SetPriority);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_SetPageCursor);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_SetCamera);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_GetCamera);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_SetTrigger);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_SetWndPos);

/* from ovl/fmap/work/port/EVMF_SetInsWord.c */
/* Removes the fade task and its resources. */
void EVMF_SetInsWord(void)
{
    EVMF_SetInsVal();
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055A720);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055A870);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055A958);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055AA18);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055ABB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055ABD0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_MsgAnimCallBack);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055B078);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055B390);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_MsgAnimCallBack_Pgcur);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVMF_MsgAnimCallBack_Edcur);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055B5F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", LFaceAnimInit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", LFaceAnimGetBuf);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", LFaceAnimSetDefaultBuf);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", LFaceAnimCallbackFunc);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", HFaceAnimInit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", HFaceAnimGetBuf);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", HFaceAnimGetAnimDuration);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", HFaceAnimGetPakDuration);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", HFaceAnimRegistTask);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", HFaceAnimDelTask);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055BCD8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055C558);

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

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MMSF_ApplyItemCount);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_Init);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_SozaiRegist);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_SozaiGetStat);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_SozaiRegistCancel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_SozaiDel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_EffectStart);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_EffectGetWork);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_EffectDel);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_GetStat);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MEFFECT_Term);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055D050);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055D3E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055D650);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055DA28);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055DFA8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055E2A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055E570);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055E7E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055EAC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055EFC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055F720);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055F788);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055F8E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055FCC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055FE50);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0055FF20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560210);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005603C0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560498);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560500);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560650);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560930);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_MapMenuMainBoot);

/* from ovl/fmap/work/port/MNMF_MapMenuMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 MNMF_MapMenuMainQuery(void)
{
    return D_00589658 != NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_MapMenuMainBreak);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_MapMenuMsgInit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_MapMenuMsgExit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_MapMenuMsgSpeed);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_GSysMenuMainBoot);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_GSysMenuMainQuery);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_GSysMenuMainStockIndex);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_GSysMenuMainSend);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560D10);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560DA0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00560E88);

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

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00564FE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565068);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005650F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565170);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005651E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565260);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565360);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565430);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565500);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565580);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565648);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005656A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565728);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005657F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565870);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565970);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005659E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565A40);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565A80);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565AF0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565B20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565B50);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565B80);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565BB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565BE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565C20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565CB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565D20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565DC0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565E40);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565EB0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565F10);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565F20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565F28);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565F70);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565FA8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00565FE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00566168);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00566208);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005662A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005662F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005663F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00566560);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00566840);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00566CF8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005671D0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567388);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005676A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567748);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005677D0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567820);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567868);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005678F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567940);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567988);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005679E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567A38);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567A78);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567AA8);

/* from ovl/fmap/work/port/func_00567B70.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_00567B70(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_00589D80[work->unk0](work) != 1);
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567BD0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567C58);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567C90);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00567FD0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005683B0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005684C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MNMF_GSysCreateStockMS);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_SetupForm);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_UpdateForm);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_RemoveForm);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSM_AttrForm);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_Setup2DColWnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_Setup2DGrdWnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_Setup2DSprite);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_Update2D);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_Remove2D);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00569178);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_Init);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_Exit);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgCreate);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgDestroy);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgAdd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetInsertCallBack);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetSelectCallBack);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetSoundCallBack);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetPakCallBack);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetAnimCallBack_Wnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetAnimCallBack_Pgcur);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetAnimCallBack_Edcur);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetAnimCallBack_Slcur);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgOn);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgOff);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgReqOff);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgGetStatus);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgGeBusy);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgGetWndStatus);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgGetContext);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetPosition);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetOffset);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetColor);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetSpeed);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetPriority);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetSpkColor);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetSpaceSize);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetCamera);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgGetCamera);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetFlag);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgTriggerAssign);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgGetTrigger);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgTriggerOn);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgTriggerAutoOn);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetFade);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgGetSizeMax);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetRegion);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgSetRegionFlag);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", MSF_MsgGetLetterNum);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056AC60);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056AD30);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056AF98);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056B0C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056B190);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056B270);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056C030);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056C0C0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056C270);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056C4F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056C5F0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056C870);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056C980);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056D000);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056D138);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056DE90);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056E480);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056E518);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056E8E8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056E998);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056EA50);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PakStart);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PakStartSnd);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PakStop);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PakPause);

/* from ovl/fmap/work/port/EVPF_PakQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PakQuery(void)
{
    return D_00589ED0 != NULL;
}

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PachiStart);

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

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PachiCharaFaceStart);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PachiCharaSleep);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PachiCharaGetStat);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", EVPF_PachiGetHandle);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056F338);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056F4D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_0056F518);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00570110);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00570300);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005703A8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005704F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00570B08);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00570E08);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_ScreenEffectStart);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_ScreenEffectStop);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571200);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_ScreenEffectQuery);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_ScreenEffectPause);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterMakeChunk);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterMake);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterRemove);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterQuery);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterGetData);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterSetData);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterSetDispChunk);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterSetDisp);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterMakeForBattle);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", ESEF_LFilterMakeForEventBtl);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571BD0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571C58);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571CA0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571CE8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571D20);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571D58);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00571DB8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572098);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005720F8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005723C8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572428);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572510);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572570);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572818);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572878);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572980);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005729E0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572B10);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572B70);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572C80);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00572CE0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00573188);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00573740);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00573F10);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00574120);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005741D8);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_005742B0);

INCLUDE_ASM("ovl/fmap/asm/nonmatchings/fmap", func_00574450);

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
