#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[2]; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; u8 pad70[4]; s32 unk74; u8 pad78[4]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; u8 pad90[2]; s16 unk92; } CmmvMainWork;
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; } FmapChengInfo;
typedef struct CmmvReturnSave { u8 pad0[0x257A]; s16 mapNo; f32 pos[3]; f32 rot[3]; u8 pad2594[0x1B]; u8 unk25AF; u8 unk25B0; u8 pad25B1[0x2C7]; s32 bgm[2]; u8 pad2880[0x4A1]; u8 unk2D21; u8 unk2D22; } CmmvReturnSave;
#define CMMV_RETURN_SAVE ((CmmvReturnSave *)0x01FFD000)
typedef struct CmmvBattleResult { u16 unk0; u16 unk2; u16 unk4; u8 unk6; } CmmvBattleResult;
extern CmmvBattleResult D_6C2B18;
extern s32 D_00594DB8;
extern s32 D_00594DBC;
extern u8 *D_00594DE0[];
extern u8 D_00633248[];
extern s32 CMMV_hbgm_plane;
extern s32 CMMV_hbgm_map;
extern s32 FMAP_TaskStatusChk(void);
extern s32 FMAP_TaskOpen(void);
extern s32 FMAP_TaskWakeup(void);
extern s32 FMAP_IventOpenDoor(s16 id, FmapChengInfo *info);
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
extern s32 ESEF_ScreenEffectStart(s32 id);
extern void ESEF_LFilterRemove(void);
extern void HFaceAnimInit(void);
extern void HFaceAnimRegistTask(void);
extern void EVPF_PachiStart(void);
extern void CPT_RgstTask(void);
extern void CPT_DelTask(void);
extern void MNMF_GSysMenuMainSend(s32 open);
extern void SWEF_SetLFilterForBattle(s32 on);
extern s32 CMMF_DoEvent_CheckItemBox(s16 id);
extern s32 func_00551150(s32 kind, s32 arg1);
extern s32 func_00552360(CmmvMainWork *work);
extern s16 func_00553BB0(CmmvMainWork *work, s16 id);
extern s16 func_00553C20(CmmvMainWork *work, s16 id);
extern s16 func_00553CD0(s16 id);
extern void func_00553D08(FmapIventInfo *info);
extern s32 func_00553D18(s16 id, s16 *arg1, s16 *arg2, s16 *arg3, s16 *arg4, s32 mode);
extern s32 func_00553E98(s16 id);
extern s32 func_00553F78(s16 id);
extern s32 func_00553FF8(s16 id, s16 *arg1, s16 *arg2, s16 *arg3);
extern void func_00555348(FmapIventInfo *info);
extern void func_00555500(CmmvMainWork *work);
/* code */
/* Map event state: starts the map's event script, runs it, then handles doors, item boxes and BGM and picks the next main state; returns 1 when the main state did not change. */
s32 func_00552F10(CmmvMainWork *work)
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
        if (!(work->ivent.active & 4) || func_00553F78(work->ivent.unk28) != 0) {
            func_00555500(work);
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
            work->unk86 = func_00553BB0(work, work->ivent.unk30);
            if (work->flags & 0x100000) {
                D_00594DBC = (u16)CMMV_RETURN_SAVE->mapNo;
                EvtSetHensu(0x22, 1);
            }
        } else if (work->ivent.active & 4) {
            work->unk86 = func_00553C20(work, work->ivent.unk28);
            if (work->flags & 0x100000) {
                D_00594DBC = (u16)CMMV_RETURN_SAVE->mapNo;
                EvtSetHensu(0x22, 1);
            }
            EvtSetHensu(0x23, 1);
        } else if (work->ivent.active & 8) {
            work->unk86 = func_00553CD0(work->ivent.unk2C);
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
                EvtSetHensu(0, D_6C2B18.unk2);
                EvtSetHensu(1, D_6C2B18.unk0 != 1);
                EvtSetHensu(2, 4);
                value = -1;
                if (D_6C2B18.unk6 == 1) {
                    value = D_6C2B18.unk4;
                }
                EvtSetHensu(3, value);
                work->unk86 = 3;
            }
        }
        if ((work->ivent.active & 0xE) && !(work->flags & 0x100000)) {
            /* the original passes an argument (0) that func_00555420 does not take */
            ((void (*)(s32))func_00555420)(0);
        }
        CPT_RgstTask();
        EVTHI_StartEvent(D_00633248, D_00594DE0[D_00594DB8][work->unk86]);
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
                    CMMV_hbgm_map = func_00551150(D_00594DB8, 0);
                    CMMV_RETURN_SAVE->unk2D21 = 0;
                } else {
                    s32 bgm[2] = { -1, -1 };

                    CMMV_hbgm_map = func_00551150(D_00594DB8, 0);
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
                    if (D_00594DBC >= 0) {
                        CMMV_RETURN_SAVE->mapNo = D_00594DBC;
                    }
                    work->ivent.active = 0;
                    goto map_main;
                }
                if (CMMV_RETURN_SAVE->unk25AF == 0) {
                    if (work->flags & 0x100000) {
                        FMAP_IventOpenDoor(work->ivent.unk30, (FmapChengInfo *)&work->ivent.kind);
                        func_00555348(&work->ivent);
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
                    if (CMMV_RETURN_SAVE->unk2D22 == 0 && D_00594DB8 == 2
                        && func_00553D18(work->ivent.unk2C, &work->unk4, &work->unk8, &work->unk6, &work->unk92, 5) == 1) {
                        work->unk0 = 4;
                        work->unkA = work->ivent.unk2C;
                        work->step = 0;
                        break;
                    }
                    if (EvtGetHensu(0x56) == 0
                        && func_00553FF8(work->ivent.unk2C, &work->unk4, &work->unk8, &work->unk6) == 1) {
                        work->step = 0;
                        work->unk0 = 13;
                        break;
                    }
                }
                hensu = EvtGetHensu(0x23);
                if (hensu == 1 && (work->ivent.active & 4)) {
                    id = work->ivent.unk28;
                    if ((work->unk6C = func_00553E98(id)) != 0) {
                        work->unk0 = 9;
                        work->step = 0;
                        work->flags |= 0x8000;
                        break;
                    }
                    if ((work->unk74 = CMMF_DoEvent_CheckItemBox(id)) != 0 && func_00553F78(id) == hensu) {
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
                if (func_00552360(work) != 1) {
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
                    func_00553D08(&work->ivent);
                    FMAP_getMapAreaNo(CMMV_RETURN_SAVE->mapNo, &fmapNo[0], NULL, NULL);
                    fmapNo[1] = -1;
                    if (D_00594DBC >= 0) {
                        FMAP_getMapAreaNo(D_00594DBC, &fmapNo[1], NULL, NULL);
                    }
                    if (fmapNo[0] >= 0x1B) {
                        D_00594DBC = (u16)CMMV_RETURN_SAVE->mapNo;
                    }
                    if (work->ivent.kind == D_00594DB8 && fmapNo[0] == fmapNo[1]) {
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
                    if (func_00553D18(work->ivent.unk28, &work->unk4, &work->unk8, &work->unk6, &work->unk92, mode) != 1) {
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
        EVTHI_RestartEvent(D_00633248, work->unk86);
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
