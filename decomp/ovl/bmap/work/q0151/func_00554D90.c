#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvReturnSave { u8 pad0[0x257A]; s16 mapNo; f32 pos[3]; f32 rot[3]; u8 pad2594[0x2DC]; s16 unk2870; u8 pad2872[2]; s16 unk2874; u8 pad2876[2]; s32 bgm[2]; u8 pad2880[0x4A1]; u8 unk2D21; u8 unk2D22; } CmmvReturnSave;
extern s32 D_00594DB8;
extern s32 CMMV_hbgm_map;
extern s32 CMMV_hbgm_plane;
extern s32 ESEF_ScreenEffectQuery(s32 id);
extern void ESEF_LFilterRemove(void);
extern void HFaceAnimDelTask(void);
extern s32 FMAP_TaskClose(void);
extern s32 EVMF_ResetMsg(s16 msgNo, s32 mode);
extern s32 func_00551150(s32 kind, s32 checkFlag);
extern s32 func_00551390(s32 kind);
extern s32 func_00551710(s32 kind);
/* code */
/* Main state 10: leaves the current map (bgm, effects, field task), loads the next one and requests the map change. */
s32 func_00554D90(CmmvMainWork *work)
{
    s32 bgm;
    s32 newBgm;

    switch (work->step) {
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
        func_00551710(work->ivent.kind);
        work->flags &= ~0x300000;
        EVPF_PachiStop();
        HFaceAnimDelTask();
        func_00555500(work);
        ESEF_LFilterRemove();
        SWEF_FadeCancel();
        work->step++;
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
        func_00551D68(work);
        work->step++;
        break;
    case 2:
        if (func_00551E10(work) == 0) {
            return 1;
        }
        work->step++;
    case 3:
        if (work->flags & 0x10000) {
            if (func_00550F18(work, work->ivent.kind) == 0) {
                return 1;
            }
            work->step++;
            break;
        }
        if (work->msgNo == func_00551390(D_00594DB8)) {
            goto change;
        }
        work->step = 5;
        goto reset;
    case 4:
        if (func_00550FF0(work) == 0) {
            return 1;
        }
        work->step++;
    case 5:
    reset:
        work->msgNo = func_00551390(work->ivent.kind);
        if (EVMF_ResetMsg(work->msgNo, 0) != 0) {
            return 1;
        }
    change:
        func_00555270((FmapChengInfo *)&work->ivent.kind, (work->flags & 0x10000) ? work->ivent.kind : D_00594DB8);
        FMAP_ChengSet((FmapChengInfo *)&work->ivent.kind);
        work->unk0 = 7;
        work->flags = (work->flags | 0x1800000) & ~0x10000;
        work->step = 0;
        return 0;
    }
    return 1;
}
