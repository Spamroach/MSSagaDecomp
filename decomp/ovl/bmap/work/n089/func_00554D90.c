#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; } FmapChengInfo;
typedef struct CmapMainWork { s16 unk0; s16 state; u8 pad4[0xC]; u32 flags; u8 pad14[4]; FmapChengInfo cheng; u8 pad38[0x42]; s16 msgNo; s16 npcMsgNo; s16 bgFileId; s16 sceneFileId; s16 bgReadId; s16 sceneReadId; u8 pad86[2]; u16 loadFlags; } CmapMainWork;
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvTalkEvent { s16 id; s16 npcId; s16 hairetsuNo; u16 type; u16 msgNo[1]; } CmmvTalkEvent;
typedef struct CmmvBoxEvent { s16 boxId; s8 kind; u8 pad3; s16 itemNo; s16 count; u16 msgNo; s16 needItem; } CmmvBoxEvent;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; CmmvTalkEvent *talk; f32 talkRotY; CmmvBoxEvent *box; s16 eventMsg; u8 pad7A[2]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
typedef struct CmmvReturnSave { u8 pad0[0x257A]; s16 mapNo; f32 pos[3]; f32 rot[3]; u8 pad2594[0x1B]; u8 unk25AF; u8 unk25B0; u8 pad25B1[0x2C7]; s32 bgm[2]; u8 pad2880[0x4A1]; u8 unk2D21; u8 unk2D22; } CmmvReturnSave;
#define CMMV_RETURN_SAVE ((CmmvReturnSave *)0x01FFD000)
extern s32 D_00594DB8;
extern s32 CMMV_hbgm_map;
extern s32 CMMV_hbgm_plane;
extern s32 ESEF_ScreenEffectQuery(s32 id);
extern void ESEF_LFilterRemove(void);
extern void HFaceAnimDelTask(void);
extern s32 FMAP_TaskClose(void);
extern void FMAP_ChengSet(FmapChengInfo *info);
extern s32 EVMF_ResetMsg(s16 msgNo, s32 mode);
extern s32 func_00551150(s32 kind, s32 checkFlag);
extern s32 func_00551390(s32 kind);
extern s32 func_00551710(s32 kind);
extern s32 func_00551D68(CmmvMainWork *work);
extern s32 func_00551E10(CmmvMainWork *work);
extern s32 func_00550F18(CmapMainWork *work, s32 kind);
extern s32 func_00550FF0(CmapMainWork *work);
extern void func_00555500(CmmvMainWork *work);
extern void func_00555270(FmapChengInfo *info, s32 kind);
/* code */
/* Main state 10: leaves the current map (bgm, effects, field task), loads the next one and requests the map change. */
s32 func_00554D90(CmapMainWork *work)
{
    s32 bgm;
    s32 newBgm;

    switch (work->state) {
    case 0:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        if ((work->flags & 0x100000) && ESEF_ScreenEffectQuery(0xB) != 0) {
            return 1;
        }
        bgm = CMMV_hbgm_map;
        if (GLB_DATA->unkB8F & 0x80) {
            bgm = CMMV_RETURN_SAVE->bgm[0];
        }
        if (bgm >= 0) {
            if ((u32)(SNDDRV_GetStat(bgm) - 1) < 2) {
                if ((CMMV_RETURN_SAVE->unk2D21 == 0 && (work->flags & 0x10000) && func_00551150(D_00594DB8, 1) < 0)
                    || ((newBgm = func_00551150(D_00594DB8, 1)) >= 0 && bgm != newBgm)) {
                    if (EvtGetHairetsu(0x66, 0) == 0) {
                        SNDDRV_StopSound(bgm);
                        if (newBgm == 3) {
                            work->flags |= 4;
                            CMMV_hbgm_plane = newBgm;
                        }
                        work->flags |= 1;
                    }
                }
            }
        }
        func_00551710(work->cheng.unk0);
        work->flags &= ~0x300000;
        EVPF_PachiStop();
        HFaceAnimDelTask();
        func_00555500((CmmvMainWork *)work);
        ESEF_LFilterRemove();
        SWEF_FadeCancel();
        work->state++;
    case 1:
        if (FMAP_TaskClose() != 0) {
            return 1;
        }
        if (work->flags & 0x10000) {
            work->loadFlags = 0;
            work->bgFileId = -1;
            work->sceneFileId = -1;
            work->bgReadId = -1;
            work->sceneReadId = -1;
        }
        func_00551D68((CmmvMainWork *)work);
        work->state++;
        break;
    case 2:
        if (func_00551E10((CmmvMainWork *)work) == 0) {
            return 1;
        }
        work->state++;
    case 3:
        if (work->flags & 0x10000) {
            if (func_00550F18(work, work->cheng.unk0) == 0) {
                return 1;
            }
            work->state++;
            break;
        }
        if (work->msgNo == func_00551390(D_00594DB8)) {
            goto change;
        }
        work->state = 5;
        goto reset;
    case 4:
        if (func_00550FF0(work) == 0) {
            return 1;
        }
        work->state++;
    case 5:
    reset:
        work->msgNo = func_00551390(work->cheng.unk0);
        if (EVMF_ResetMsg(work->msgNo, 0) != 0) {
            return 1;
        }
    change:
        func_00555270(&work->cheng, (work->flags & 0x10000) ? work->cheng.unk0 : D_00594DB8);
        FMAP_ChengSet(&work->cheng);
        work->unk0 = 7;
        work->flags = (work->flags | 0x1800000) & ~0x10000;
        work->state = 0;
        return 0;
    }
    return 1;
}
