#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24[6]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; u8 pad4[0xA]; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; u8 pad6C[0x10]; s16 unk7C; u8 pad7E[0xE]; f32 unk8C; } CmmvMainWork;
typedef struct FmapPlayerWork { u16 unk0; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[4]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
typedef struct CmmvReturnSave { u8 pad0[0x257A]; s16 mapNo; f32 pos[3]; f32 rot[3]; } CmmvReturnSave;
#define CMMV_RETURN_SAVE ((CmmvReturnSave *)0x01FFD000)
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
extern FmapPlayerWork *FMAP_PlayerWorkGet(void);
extern void FMAP_TaskDispOff(void);
extern void ESEF_LFilterSetDispChunk(s32 chunk);
extern s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color);
extern s32 SWEF_BlurStop(u32 type);
extern void TownNaibu_ShukuhakuShuri(s32 credit);
extern void func_00552900(CmmvMainWork *work);
extern void func_00555500(CmmvMainWork *work);
extern s32 SL_GetSaveKakuninStat(void);
extern void SL_SaveKakuninPadOn(void);
extern s32 CMMV_hbgm_plane;
extern s32 CMMV_hbgm_map;
extern s32 D_00633240;
/* code */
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
