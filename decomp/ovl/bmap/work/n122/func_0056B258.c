#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; u8 padE[2]; s16 unk10; u8 pad12[0xC]; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; u8 pad50[4]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 func_0056CAF8(MnmfMapMenuWork *work);
extern void func_0056D7C8(MnmfMapMenuWork *work, s32 arg1);
extern void func_0056D838(MnmfMapMenuWork *work);
extern void func_0056F310(s16 arg0);
extern s32 Kakunin2_Close(void);
extern s32 MSF_MsgOff(s32 id);
extern s32 CMMV_hbgm_plane;
extern s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color);
extern s32 ESEF_LFilterSetDispChunk(s32 chunk);
extern void FMAP_TaskDispOff(void);
extern void FMAP_TaskDispOn(void);
extern void SL_SaveKakuninPadOn(void);
extern s32 SL_GetSaveKakuninStat(void);
/* code */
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
